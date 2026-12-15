#ifndef GEN2_USART3_LINK_H
#define GEN2_USART3_LINK_H

#include "ota_runtime.h"

typedef uint32_t (*OtaUsartRead32)(uint32_t address, void *context);
typedef void (*OtaUsartWrite32)(uint32_t address, uint32_t value, void *context);
typedef void (*OtaUsartReset)(void *context);
typedef struct {
    OtaUsartRead32 read32;
    OtaUsartWrite32 write32;
    OtaUsartReset reset;
    void *context;
    uint32_t poll_limit;
} OtaUsartBus;

typedef struct {
    OtaRuntime *runtime;
    OtaUsartBus *bus;
} OtaUsart3Link;

/* USART3 must already have its clock, PB12/PB13 mux, baud, and RX enabled.
 * Call on RX interrupt or from a polling loop. 0: no response; 1: response
 * sent; -1: transmit timeout; -2: receive error. */
int ota_usart3_service(OtaUsart3Link *link);
OtaUsartBus ota_usart3_direct_bus(OtaUsartReset reset, void *context);
void ota_hc32_system_reset(void *context);

#endif
