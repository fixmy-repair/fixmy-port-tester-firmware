/* TMRA1 setup at 0x1CF38 and previously missed ISR at 0x1CC40.
 * The ISR counts 3000 underflow events per selected shutdown choice. */
#include "ycs_timer.h"
#include "ycs_power.h"
#include "hc32_ll_fcg.h"
#include "hc32_ll_interrupts.h"
#include "hc32_ll_tmra.h"

static volatile uint32_t inactivity_ticks;
static volatile uint8_t shutdown_minutes;
static volatile uint8_t refresh_ticks;
static volatile uint8_t refresh_ready;
static volatile uint32_t monitor_ticks;
static volatile uint32_t mode_ticks;
static volatile uint32_t telemetry_ticks;

static void ycs_timer_irq(void)
{
    uint8_t minutes;
    TMRA_ClearStatus(CM_TMRA_1, TMRA_FLAG_UDF);
    if (++refresh_ticks >= 50U) {
        refresh_ticks = 0U;
        refresh_ready = 1U;
    }
    ++monitor_ticks;
    ++mode_ticks;
    ++telemetry_ticks;
    ++inactivity_ticks;
    minutes = shutdown_minutes;
    if (minutes != 0U &&
        inactivity_ticks >= (uint32_t)minutes * 3000U) {
        ycs_power_off();
    }
    /* Original ISR 0x1CC40 bounds the mode counter at 10000 while all
     * other counters keep their independent schedules. */
    if (mode_ticks > 10000U) {
        mode_ticks = 0U;
    }
}

void ycs_timer_init(void)
{
    stc_tmra_init_t timer;
    stc_irq_signin_config_t irq;
    inactivity_ticks = 0U;
    refresh_ticks = 0U;
    refresh_ready = 0U;
    monitor_ticks = 0U;
    mode_ticks = 0U;
    telemetry_ticks = 0U;
    FCG_Fcg2PeriphClockCmd(FCG2_PERIPH_TMRA_1, ENABLE);
    (void)TMRA_StructInit(&timer);
    timer.sw_count.u8ClockDiv = TMRA_CLK_DIV16;
    timer.sw_count.u8CountMode = TMRA_MD_SAWTOOTH;
    timer.sw_count.u8CountDir = TMRA_DIR_DOWN;
    timer.u32PeriodValue = 0xF423U;
    (void)TMRA_Init(CM_TMRA_1, &timer);
    irq.enIntSrc = INT_SRC_TMRA_1_UDF;
    irq.enIRQn = INT080_IRQn;
    irq.pfnCallback = ycs_timer_irq;
    (void)INTC_IrqSignIn(&irq);
    NVIC_ClearPendingIRQ(INT080_IRQn);
    NVIC_SetPriority(INT080_IRQn, DDL_IRQ_PRIO_03);
    NVIC_EnableIRQ(INT080_IRQn);
    TMRA_IntCmd(CM_TMRA_1, TMRA_INT_UDF, ENABLE);
}

void ycs_timer_start(void)
{
    TMRA_Start(CM_TMRA_1);
}

void ycs_timer_set_shutdown_minutes(uint8_t minutes)
{
    shutdown_minutes = minutes;
}

void ycs_timer_note_button(void)
{
    inactivity_ticks = 0U;
}

uint8_t ycs_timer_take_refresh(void)
{
    uint8_t ready = refresh_ready;
    refresh_ready = 0U;
    return ready;
}

uint8_t ycs_timer_take_monitor(void)
{
    if (monitor_ticks <= 50U) {
        return 0U;
    }
    monitor_ticks = 0U;
    return 1U;
}

uint8_t ycs_timer_take_mode(void)
{
    if (mode_ticks <= 50U) {
        return 0U;
    }
    mode_ticks = 0U;
    return 1U;
}

void ycs_timer_reset_mode(void)
{
    mode_ticks = 0U;
}

uint8_t ycs_timer_take_telemetry(void)
{
    /* ISR 0x1CC40 only increments the 32-bit +0x34 counter. Routine
     * 0x17AFC resets it when it exceeds nine, even when telemetry is off. */
    if (telemetry_ticks <= 9U) {
        return 0U;
    }
    telemetry_ticks = 0U;
    return 1U;
}
