#ifndef GEN2_SCAN_ADC_H
#define GEN2_SCAN_ADC_H

#include <stdint.h>

typedef uint8_t (*ScanAdcRead8)(uint32_t address, void *context);
typedef void (*ScanAdcWrite8)(uint32_t address, uint8_t value, void *context);
typedef uint16_t (*ScanAdcRead16)(uint32_t address, void *context);
typedef void (*ScanAdcWrite16)(uint32_t address, uint16_t value, void *context);
typedef uint32_t (*ScanAdcRead32)(uint32_t address, void *context);
typedef void (*ScanAdcWrite32)(uint32_t address, uint32_t value, void *context);

typedef struct {
    ScanAdcRead8 read8;
    ScanAdcWrite8 write8;
    ScanAdcRead16 read16;
    ScanAdcWrite16 write16;
    ScanAdcRead32 read32;
    ScanAdcWrite32 write32;
    void *context;
} ScanAdcBus;

/* Configure the stock six-channel ADC1 sequence, channels 2..7. */
int scan_adc_prepare(const ScanAdcBus *bus);
/* Capture six values in ascending channel order and convert to volts. A
 * timeout leaves the caller's output unchanged. */
int scan_adc_sample(const ScanAdcBus *bus, uint32_t poll_limit, float volts[6]);
ScanAdcBus scan_adc_direct_bus(void);

#endif
