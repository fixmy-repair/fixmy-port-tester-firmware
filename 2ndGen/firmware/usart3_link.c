/* Stock USBFIX V0.4.6 uses USART3 at 0x40021000. Its RX interrupt reads
 * RDR and calls the packet parser; send waits for TC after every byte.
 * The hardware startup configuration is intentionally a separate module.
 */
#include "usart3_link.h"

#define USART3_BASE 0x40021000u
#define USART_SR (USART3_BASE + 0u)
#define USART_DATA (USART3_BASE + 4u)
#define USART_CR1 (USART3_BASE + 0x0cu)
#define USART_RXNE (1u << 5)
#define USART_TC (1u << 6)
#define USART_ERRORS 0x0bu
#define USART_DEFAULT_POLL_LIMIT 1000000u

static uint32_t rd(const OtaUsartBus *bus, uint32_t address)
{
    return bus->read32(address, bus->context);
}

static void wr(const OtaUsartBus *bus, uint32_t address, uint32_t value)
{
    bus->write32(address, value, bus->context);
}

static int send_byte(const OtaUsartBus *bus, uint8_t byte)
{
    wr(bus, USART_DATA, (rd(bus, USART_DATA) & ~0x1ffu) | byte);
    uint32_t limit = bus->poll_limit ? bus->poll_limit : USART_DEFAULT_POLL_LIMIT;
    for (uint32_t count = 0; count < limit; ++count) {
        if ((rd(bus, USART_SR) & USART_TC) != 0u)
            return 1;
    }
    return 0;
}

int ota_usart3_service(OtaUsart3Link *link)
{
    if (link == 0 || link->runtime == 0 || link->bus == 0 ||
        link->bus->read32 == 0 || link->bus->write32 == 0)
        return 0;
    OtaUsartBus *bus = link->bus;
    uint32_t status = rd(bus, USART_SR);
    if ((status & USART_ERRORS) != 0u) {
        wr(bus, USART_CR1, rd(bus, USART_CR1) |
            ((status & USART_ERRORS) << 16));
        if ((status & USART_RXNE) != 0u)
            (void)rd(bus, USART_DATA);
        ota_rx_reset(&link->runtime->rx);
        return -2;
    }
    if ((status & USART_RXNE) == 0u)
        return 0;
    uint8_t byte = (uint8_t)(rd(bus, USART_DATA) >> 16);
    uint8_t response[6];
    int length = ota_runtime_feed(link->runtime, byte, response);
    if (length == 0) {
        /* Stock RX callback 0xD9D0 calls its USART control helper with
         * selector 8 after the parser, setting TE and TXEIE in CR1. */
        wr(bus, USART_CR1, rd(bus, USART_CR1) | 0x88u);
        return 0;
    }
    for (int i = 0; i < length; ++i) {
        if (!send_byte(bus, response[i]))
            return -1;
    }
    if (link->runtime->reset_after_ack && bus->reset != 0) {
        link->runtime->reset_after_ack = 0u;
        bus->reset(bus->context);
    }
    wr(bus, USART_CR1, rd(bus, USART_CR1) | 0x88u);
    return 1;
}

static uint32_t direct_read32(uint32_t address, void *context)
{
    (void)context;
    return *(volatile uint32_t *)(uintptr_t)address;
}

static void direct_write32(uint32_t address, uint32_t value, void *context)
{
    (void)context;
    *(volatile uint32_t *)(uintptr_t)address = value;
}

OtaUsartBus ota_usart3_direct_bus(OtaUsartReset reset, void *context)
{
    OtaUsartBus bus = {direct_read32, direct_write32, reset,
                       context, 0u};
    return bus;
}

void ota_hc32_system_reset(void *context)
{
    (void)context;
    volatile uint32_t *aircr = (volatile uint32_t *)(uintptr_t)0xe000ed0cu;
    __asm__ volatile ("dsb sy" ::: "memory");
    *aircr = (*aircr & 0x700u) | 0x05fa0004u;
    __asm__ volatile ("dsb sy" ::: "memory");
    for (;;) { }
}
