/* Second-generation HDMI contact-mapping diagnostic.
 *
 * This code is linked after the stock application and calls stock drawing
 * routines. It does not allocate global RAM or change the scan/OTA paths.
 * The numbered rows are scan channels, NOT confirmed HDMI pin numbers.
 */
#include <stdint.h>

#define PAGE_STATE (*(volatile uint8_t *)0x1fff84b4u)
#define HDMI_MODE 0x80u
#define RAW_MODE 0x40u
#define RESULTS ((volatile uint8_t *)0x1fff81fcu)

typedef void (*page_fn)(unsigned);
typedef void (*draw_fn)(void);
typedef void (*fill_fn)(int, int, int, int, unsigned);
typedef void (*text_fn)(unsigned, unsigned, const char *, unsigned, unsigned,
                        int, unsigned);
typedef void (*number_fn)(float, int, unsigned, unsigned, unsigned, unsigned,
                          int);
typedef void (*key_fn)(int);

#define stock_show_page ((page_fn)0x0000e8c1u)
#define stock_draw_type_c ((draw_fn)0x0000ab6du)
#define stock_key1_event ((key_fn)0x0000eae1u)
#define stock_fill ((fill_fn)0x00009a41u)
#define stock_text ((text_fn)0x0000a231u)
#define stock_number ((number_fn)0x0000a119u)

#define WHITE 0xffffu
#define BLACK 0x0000u
#define BLUE 0x0b95u
#define RED 0xf800u

static void draw_channel(unsigned scan_position, unsigned x, unsigned y,
                         unsigned raw)
{
    unsigned result_slot = scan_position <= 10u ? scan_position + 9u
                                                  : scan_position - 11u;
    volatile uint8_t *record = RESULTS + result_slot * 0x20u;
    uint8_t state = record[0x20];
    char label[4] = {'S', '0', '0', 0};
    label[1] = (char)('0' + scan_position / 10u);
    label[2] = (char)('0' + scan_position % 10u);
    stock_text(x, y, label,
               raw ? (state == 1u || state == 3u ? RED :
                      state == 2u ? BLUE : BLACK) : BLACK,
               WHITE, 16, 0);
    if (raw || state == 0u) {
        /* The five-sample finalizer saves this average for every state,
         * including values which the Type-C rules classify as OL or GND. */
        float value = *(volatile float *)(record + 0x1c);
        stock_number(value, (int)x + 32, y, 4u, BLUE, WHITE, 16);
    } else if (state == 1u || state == 2u) {
        /* Stock state 1 is an anomalous open; state 2 is an accepted open. */
        stock_text(x + 32u, y, "OL", state == 1u ? RED : BLUE,
                   WHITE, 16, 0);
    } else if (state == 3u) {
        stock_text(x + 32u, y, "GND", RED, WHITE, 16, 0);
    }
}

static void draw_hdmi_probe(unsigned raw)
{
    stock_fill(0, 0, 240, 284, WHITE);
    stock_text(67, 7, raw ? "HDMI RAW" : "HDMI PROBE", BLUE, WHITE, 16, 0);
    stock_text(13, 29, raw ? "5-SAMPLE AVERAGE" : "SCAN RESULTS",
               BLACK, WHITE, 12, 0);
    for (unsigned row = 0; row < 10u; ++row) {
        unsigned y = 52u + row * 18u;
        draw_channel(row + 1u, 7u, y, raw);
        draw_channel(row + 11u, 125u, y, raw);
    }
    stock_text(12, 250, "BTN2 RETEST", BLUE, WHITE, 12, 0);
    stock_text(12, 265, "PIN MAP PENDING", RED, WHITE, 12, 0);
}

/* Called instead of the stock button-1 event from one verified BL site. */
void hdmi_key1_event(int event)
{
    if (event == 1) {
        uint8_t state = PAGE_STATE;
        uint8_t view = state & (HDMI_MODE | RAW_MODE);
        PAGE_STATE = (state & (uint8_t)~(HDMI_MODE | RAW_MODE)) |
                     (view == 0u ? HDMI_MODE :
                      view == HDMI_MODE ? HDMI_MODE | RAW_MODE : 0u);
        stock_show_page(3u);
    } else {
        stock_key1_event(event);
    }
}

/* Called instead of the stock Type-C drawing function from show_page(3). */
void draw_type_c_or_hdmi(void)
{
    if ((PAGE_STATE & HDMI_MODE) != 0u)
        draw_hdmi_probe((PAGE_STATE & RAW_MODE) != 0u);
    else
        stock_draw_type_c();
}
