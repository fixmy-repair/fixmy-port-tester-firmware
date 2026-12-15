#ifndef GEN2_SCAN_MODEL_H
#define GEN2_SCAN_MODEL_H

#include <stdint.h>

/* Bit order: PA8, PB15, PB14, PC13, PC14, PC15.
 * A set bit selects the stock driver's 0x4005380A register write; a clear
 * bit selects its 0x40053808 write. Physical high/low is not assumed. */
uint8_t scan_selector_bits(unsigned position);

/* One stock scan tick: save the previously selected position, then advance
 * to and return the next selector pattern. Position starts at zero. The
 * caller applies the returned GPIO writes and obtains the next ADC sample. */
uint8_t scan_step(uint8_t *position, const float adc[6], float latest[20]);

/* Return the Type-C result slot for scan position 1..20, or -1 if invalid. */
int scan_result_slot(unsigned position);

/* Scan positions 13-19 also populate seven distinct Lightning slots from
 * ADC channel 7 (+0x14 in the stock measurement record). */
int scan_lightning_slot(unsigned position);
float scan_lightning_result_from_adc(unsigned position, const float adc[6]);

/* Recovered stock arithmetic for one scan position's six ADC voltages. */
float scan_result_from_adc(unsigned position, const float adc[6]);

/* Recovered stock scaling of a 12-bit ADC count. */
float scan_adc_volts(uint16_t count);

/* Stock state before signal-specific Type-C open-line rules: 0 numeric,
 * 1 anomalous/open, 3 ground. The average is supplied by the five-sample
 * finalizer and the samples supply its population spread. */
uint8_t scan_classify_samples(float average, const float samples[5]);

/* Finalize a completed Type-C sweep. Samples are grouped by result slot,
 * five consecutive floats per slot. Outputs contain 20 averages and states.
 * State 2 is the stock accepted-open state for selected Type-C slots. */
void scan_finalize_type_c(const float samples[100], float averages[20],
                          uint8_t states[20]);

typedef struct {
    uint8_t capture_count;
    uint8_t active;
    uint8_t reserved[2];
    float latest[20];
    float samples[100];
    float averages[20];
    uint8_t states[20];
} ScanTypeCState;

/* The stock finalizer copies latest into five sample banks on calls 1–5,
 * then calculates the result and clears count/active on call 6. */
void scan_capture_type_c(ScanTypeCState *state);

typedef struct {
    uint8_t capture_count;
    uint8_t active;
    uint8_t reserved[2];
    float latest[7];
    float samples[35];
    float averages[7];
    uint8_t states[7];
} ScanLightningState;

/* The stock Lightning finalizer accepts OL for slots 2, 3, and 6. An
 * unstable five-sweep set leaves capture active and restarts collection. */
uint8_t scan_finalize_lightning(const float samples[35], float averages[7],
                                uint8_t states[7]);
void scan_capture_lightning(ScanLightningState *state);

#endif
