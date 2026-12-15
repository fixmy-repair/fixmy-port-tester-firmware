#include "lcd_hardware.h"
#include "board_gpio.h"
#include "lcd_init.h"

static int prepare_spi(void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    return gen2_lcd_spi_prepare(&hardware->spi);
}

static int prepare_gpio(void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    return gen2_board_gpio_lcd(&hardware->gpio);
}

static void pin_set(uint8_t port, uint16_t mask, void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    hardware->transport.pin_set(port, mask, hardware->transport.context);
}

static void pin_reset(uint8_t port, uint16_t mask, void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    hardware->transport.pin_reset(port, mask, hardware->transport.context);
}

static void delay(uint32_t ticks, void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    const uint32_t loops = hardware->core_clock_hz / 10000u;
    for (uint32_t tick = 0u; tick < ticks; ++tick) {
        for (volatile uint32_t count = 0u; count < loops; ++count)
            __asm__ volatile("nop");
    }
}

static int command(uint8_t value, void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    return gen2_lcd_command(&hardware->transport, value,
                            hardware->poll_limit);
}

static int data(uint8_t value, void *context)
{
    Gen2LcdHardware *hardware = (Gen2LcdHardware *)context;
    return gen2_lcd_data(&hardware->transport, value, hardware->poll_limit);
}

int gen2_lcd_hardware_initialize(Gen2LcdHardware *hardware,
                                 uint8_t rotation)
{
    if (hardware == 0 || hardware->core_clock_hz < 10000u ||
        hardware->poll_limit == 0u ||
        hardware->spi.read16 == 0 || hardware->spi.write16 == 0 ||
        hardware->spi.read32 == 0 || hardware->spi.write32 == 0 ||
        hardware->gpio.read16 == 0 || hardware->gpio.write16 == 0 ||
        hardware->transport.read32 == 0 ||
        hardware->transport.write32 == 0 ||
        hardware->transport.pin_set == 0 ||
        hardware->transport.pin_reset == 0 ||
        hardware->transport.settle == 0)
        return 0;
    const Gen2LcdInitBus bus = {
        prepare_spi, prepare_gpio, pin_reset, pin_set, delay,
        command, data, hardware,
    };
    return gen2_lcd_initialize(&bus, rotation);
}

Gen2LcdHardware gen2_lcd_hardware_direct(uint32_t core_clock_hz,
                                         uint32_t poll_limit)
{
    Gen2LcdHardware hardware;
    hardware.spi = gen2_lcd_spi_direct_startup_bus();
    hardware.gpio = scan_gpio_direct_bus();
    hardware.transport = gen2_lcd_direct_transport();
    hardware.core_clock_hz = core_clock_hz;
    hardware.poll_limit = poll_limit;
    return hardware;
}
