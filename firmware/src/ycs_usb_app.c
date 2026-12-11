/* Tail-specific replacement for the vendor CDC UART bridge.
 * The original image's OUT path uses a 924-byte ring (0x12248/0x1180E),
 * smaller than its 0x500-byte maximum payload plus frame header. This
 * reconstruction gives the OUT path room for one complete maximum frame.
 * The IN path uses the vendor class's 2048-byte ring (0x1F1FC). */
#include "ycs_usb_app.h"
#include "cdc_data_process.h"

#define YCS_USB_RX_CAPACITY 2048u

static uint8_t rx_buffer[YCS_USB_RX_CAPACITY];
static volatile uint32_t rx_read;
static volatile uint32_t rx_write;
static LINE_CODING line_coding = {115200u, 0u, 0u, 8u};

void vcp_init(void)
{
    rx_read = 0;
    rx_write = 0;
}

void vcp_deinit(void)
{
}

void vcp_ctrlpare(uint32_t command, uint8_t *buffer, uint32_t length)
{
    if (buffer == 0 || length < 7u) {
        return;
    }
    if (command == SET_LINE_CODING) {
        line_coding.bitrate = (uint32_t)buffer[0] | ((uint32_t)buffer[1] << 8) |
                              ((uint32_t)buffer[2] << 16) | ((uint32_t)buffer[3] << 24);
        line_coding.format = buffer[4];
        line_coding.paritytype = buffer[5];
        line_coding.datatype = buffer[6];
    } else if (command == GET_LINE_CODING) {
        buffer[0] = (uint8_t)line_coding.bitrate;
        buffer[1] = (uint8_t)(line_coding.bitrate >> 8);
        buffer[2] = (uint8_t)(line_coding.bitrate >> 16);
        buffer[3] = (uint8_t)(line_coding.bitrate >> 24);
        buffer[4] = line_coding.format;
        buffer[5] = line_coding.paritytype;
        buffer[6] = line_coding.datatype;
    }
}

void vcp_txdata(void)
{
    /* The Tail Plug has no UART source to forward to USB. */
}

void vcp_rxdata(uint8_t *buffer, uint32_t length)
{
    uint32_t i;
    if (buffer == 0) {
        return;
    }
    for (i = 0; i < length; ++i) {
        uint32_t next = rx_write + 1u;
        if (next == YCS_USB_RX_CAPACITY) {
            next = 0;
        }
        if (next == rx_read) {
            break;
        }
        rx_buffer[rx_write] = buffer[i];
        rx_write = next;
    }
}

int ycs_usb_take(uint8_t *byte)
{
    uint32_t next;
    if (byte == 0 || rx_read == rx_write) {
        return 0;
    }
    *byte = rx_buffer[rx_read];
    next = rx_read + 1u;
    rx_read = next == YCS_USB_RX_CAPACITY ? 0u : next;
    return 1;
}

size_t ycs_usb_send(const uint8_t *data, size_t length)
{
    size_t accepted = 0;
    if (data == 0) {
        return 0;
    }
    while (accepted < length) {
        uint32_t read = APP_Rx_ptr_out;
        uint32_t next = APP_Rx_ptr_in + 1u;
        /* The vendor IN callback can leave its read pointer one past the
         * ring until the next SOF normalizes it. Treat that as index zero. */
        if (read == APP_RX_DATA_SIZE) {
            read = 0u;
        }
        if (next == APP_RX_DATA_SIZE) {
            next = 0;
        }
        if (next == read) {
            break;
        }
        uart_rx_buffer[APP_Rx_ptr_in] = data[accepted++];
        APP_Rx_ptr_in = next;
    }
    return accepted;
}
