/* Stock sound path: task1_init 0xFB74, PWM callback 0xD198, single-beep
 * request 0xE490. PB4 is idle high and pulled low for one of every ten
 * TIMERA1 interrupts while a sound is requested. */
#include "buzzer.h"
#include "board_gpio.h"

#define PWC_FCG1 0x40048008u
#define PWC_FCG0 0x40048000u
#define PWC_UNLOCK 0x40048010u
#define TIMERA1_PERIOD 0x40015804u
#define TIMERA1_CTL 0x40015880u
#define INTC_SEL6 0x40051074u
#define NVIC_IPR6 0xe000e406u
#define NVIC_ICPR0 0xe000e280u
#define NVIC_ISER0 0xe000e100u
#define GPIO_SET_B 0x4005381au
#define GPIO_RESET_B 0x40053818u

static int valid(const Timer4Bus *timer, const ScanGpioBus *gpio)
{
    return timer != 0 && timer->read32 != 0 && timer->write32 != 0 &&
           timer->write8 != 0 && gpio != 0 && gpio->read16 != 0 &&
           gpio->write16 != 0;
}

int gen2_buzzer_prepare(const Timer4Bus *timer, const ScanGpioBus *gpio)
{
    if (!valid(timer, gpio) || !gen2_board_gpio_buzzer(gpio))
        return 0;
    void *context = timer->context;
    timer->write32(PWC_FCG1,
                   timer->read32(PWC_FCG1, context) & ~0x10u, context);
    timer->write32(PWC_UNLOCK, 0xa5a50001u, context);
    timer->write32(PWC_FCG0,
                   timer->read32(PWC_FCG0, context) & ~0x20000u, context);
    timer->write32(PWC_UNLOCK, 0xa5a50000u, context);
    timer->write32(TIMERA1_CTL, 0x30u, context);
    timer->write32(TIMERA1_CTL, 0x32u, context);
    timer->write32(TIMERA1_PERIOD, 0x20du, context);
    timer->write32(TIMERA1_CTL, 0x1032u, context);
    timer->write32(INTC_SEL6,
                   (timer->read32(INTC_SEL6, context) & ~0x1ffu) |
                   0x106u, context);
    timer->write32(NVIC_ICPR0, 0x40u, context);
    timer->write8(NVIC_IPR6, 0xf0u, context);
    timer->write32(NVIC_ISER0, 0x40u, context);
    timer->write32(TIMERA1_CTL, 0x1033u, context);
    return 1;
}

void gen2_buzzer_start(Gen2Buzzer *buzzer, uint32_t now,
                       uint32_t duration_ticks)
{
    if (buzzer == 0 || duration_ticks == 0u)
        return;
    buzzer->until_tick = now + duration_ticks;
    buzzer->active = 1u;
}

void gen2_buzzer_poll(Gen2Buzzer *buzzer, uint32_t now)
{
    if (buzzer != 0 && buzzer->active != 0u &&
        (int32_t)(now - buzzer->until_tick) >= 0)
        buzzer->active = 0u;
}

int gen2_buzzer_irq(const Timer4Bus *timer, const ScanGpioBus *gpio,
                    Gen2Buzzer *buzzer)
{
    if (!valid(timer, gpio) || buzzer == 0)
        return 0;
    void *const gpio_context = gpio->context;
    if (buzzer->active == 0u) {
        gpio->write16(GPIO_SET_B,
                      gpio->read16(GPIO_SET_B, gpio_context) | 0x10u,
                      gpio_context);
    } else {
        const uint16_t phase = (uint16_t)(buzzer->phase + 1u);
        buzzer->phase = phase;
        const uint32_t output = phase < 2u ? GPIO_RESET_B : GPIO_SET_B;
        gpio->write16(output,
                      gpio->read16(output, gpio_context) | 0x10u,
                      gpio_context);
        if (phase >= 10u) {
            gpio->write16(GPIO_RESET_B,
                          gpio->read16(GPIO_RESET_B, gpio_context) | 0x10u,
                          gpio_context);
            buzzer->phase = 0u;
        }
    }
    void *const timer_context = timer->context;
    timer->write32(TIMERA1_CTL,
                   timer->read32(TIMERA1_CTL, timer_context) & ~0x4000u,
                   timer_context);
    return 1;
}
