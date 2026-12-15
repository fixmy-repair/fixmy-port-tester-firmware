/* HC32F46x EFM addresses/modes match stock USBFIX_V0.4.6 and the local
 * Xiaohua HC32F460 device header (BSD-3-Clause). No chip erase is exposed.
 * This driver is not yet linked into a complete second-generation image.
 */
#include "ota_efm_hc32.h"

#define EFM_BASE 0x40010400u
#define EFM_FAPRT (EFM_BASE + 0x00u)
#define EFM_FSTP (EFM_BASE + 0x04u)
#define EFM_FRMC (EFM_BASE + 0x08u)
#define EFM_FWMC (EFM_BASE + 0x0cu)
#define EFM_FSR (EFM_BASE + 0x10u)
#define EFM_FSCLR (EFM_BASE + 0x14u)
#define EFM_CACHE (1u << 16)
#define EFM_MODE_MASK (7u << 4)
#define EFM_MODE_PROGRAM (1u << 4)
#define EFM_MODE_ERASE (4u << 4)
#define EFM_READY (1u << 8)
#define EFM_ERRORS 0x2fu
#define EFM_DEFAULT_POLL_LIMIT 10000000u
#define OTA_STAGE_END (OTA_STAGE_BASE + OTA_STAGE_SECTOR * OTA_STAGE_SECTORS)

static uint32_t rd(const OtaEfmBus *bus, uint32_t address)
{
    return bus->read32(address, bus->context);
}

static void wr(const OtaEfmBus *bus, uint32_t address, uint32_t value)
{
    bus->write32(address, value, bus->context);
}

static int ready(const OtaEfmBus *bus)
{
    uint32_t limit = bus->poll_limit ? bus->poll_limit : EFM_DEFAULT_POLL_LIMIT;
    for (uint32_t count = 0; count < limit; ++count) {
        uint32_t status = rd(bus, EFM_FSR);
        if (status & EFM_ERRORS)
            return 0;
        if (status & EFM_READY)
            return 1;
    }
    return 0;
}

static int begin(const OtaEfmBus *bus, uint32_t *cache)
{
    *cache = rd(bus, EFM_FRMC) & EFM_CACHE;
    wr(bus, EFM_FAPRT, 0x0123u);
    wr(bus, EFM_FAPRT, 0x3210u);
    if ((rd(bus, EFM_FAPRT) & 0xffffu) != 1u)
        return 0;
    wr(bus, EFM_FSTP, rd(bus, EFM_FSTP) & ~1u);
    wr(bus, EFM_FSCLR, 0x3fu);
    if (!ready(bus))
        return 0;
    wr(bus, EFM_FRMC, rd(bus, EFM_FRMC) & ~EFM_CACHE);
    return 1;
}

static void finish(const OtaEfmBus *bus, uint32_t cache)
{
    wr(bus, EFM_FWMC, rd(bus, EFM_FWMC) & ~(EFM_MODE_MASK | 1u));
    wr(bus, EFM_FRMC, (rd(bus, EFM_FRMC) & ~EFM_CACHE) | cache);
    wr(bus, EFM_FSCLR, 0x3fu);
    wr(bus, EFM_FAPRT, 0u);
}

static int valid_bus(const OtaEfmBus *bus)
{
    return bus != 0 && bus->read32 != 0 && bus->write32 != 0 &&
           ((bus->enter_critical == 0) == (bus->leave_critical == 0));
}

int ota_hc32_erase(uint32_t sector_address, void *context)
{
    OtaEfmBus *bus = (OtaEfmBus *)context;
    uint32_t cache = 0u;
    if (!valid_bus(bus) || sector_address < OTA_STAGE_BASE ||
        sector_address >= OTA_STAGE_END ||
        (sector_address & (OTA_STAGE_SECTOR - 1u)) != 0u)
        return 0;
    uint32_t saved = bus->enter_critical ?
        bus->enter_critical(bus->context) : 0u;
    if (!begin(bus, &cache)) {
        finish(bus, cache);
        if (bus->leave_critical)
            bus->leave_critical(saved, bus->context);
        return 0;
    }
    wr(bus, EFM_FSCLR, 0x3fu);
    wr(bus, EFM_FWMC,
       (rd(bus, EFM_FWMC) & ~EFM_MODE_MASK) | EFM_MODE_ERASE | 1u);
    wr(bus, sector_address, 0u);
    int ok = ready(bus);
    finish(bus, cache);
    if (ok) {
        for (uint32_t offset = 0; offset < OTA_STAGE_SECTOR; offset += 4u) {
            if (rd(bus, sector_address + offset) != 0xffffffffu) {
                ok = 0;
                break;
            }
        }
    }
    if (bus->leave_critical)
        bus->leave_critical(saved, bus->context);
    return ok;
}

int ota_hc32_write(uint32_t address, const uint8_t *data,
                   uint32_t length, void *context)
{
    OtaEfmBus *bus = (OtaEfmBus *)context;
    uint32_t cache = 0u;
    if (!valid_bus(bus) || data == 0 || length == 0u ||
        ((address | length) & 3u) != 0u ||
        !((address >= OTA_STAGE_BASE && address < OTA_STAGE_END &&
           length <= OTA_STAGE_END - address) ||
          (address == OTA_BOOT_RECORD_ADDRESS && length == 8u)))
        return 0;
    if (address == OTA_BOOT_RECORD_ADDRESS &&
        (data[0] != 0x5au || data[7] != 0u))
        return 0;
    uint32_t saved = bus->enter_critical ?
        bus->enter_critical(bus->context) : 0u;
    if (!begin(bus, &cache)) {
        finish(bus, cache);
        if (bus->leave_critical)
            bus->leave_critical(saved, bus->context);
        return 0;
    }
    int ok = 1;
    for (uint32_t offset = 0; offset < length; offset += 4u) {
        uint32_t value = (uint32_t)data[offset] |
                         ((uint32_t)data[offset + 1u] << 8) |
                         ((uint32_t)data[offset + 2u] << 16) |
                         ((uint32_t)data[offset + 3u] << 24);
        wr(bus, EFM_FSCLR, 0x3fu);
        wr(bus, EFM_FWMC,
           (rd(bus, EFM_FWMC) & ~EFM_MODE_MASK) | EFM_MODE_PROGRAM | 1u);
        wr(bus, address + offset, value);
        if (!ready(bus)) {
            ok = 0;
            break;
        }
        wr(bus, EFM_FWMC, rd(bus, EFM_FWMC) & ~EFM_MODE_MASK);
        if (rd(bus, address + offset) != value) {
            ok = 0;
            break;
        }
    }
    finish(bus, cache);
    if (bus->leave_critical)
        bus->leave_critical(saved, bus->context);
    return ok;
}

OtaFlashOps ota_hc32_flash_ops(OtaEfmBus *bus)
{
    OtaFlashOps ops = {ota_hc32_erase, ota_hc32_write, bus};
    return ops;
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

static uint32_t direct_enter_critical(void *context)
{
    (void)context;
    uint32_t saved;
    __asm__ volatile ("mrs %0, primask\n cpsid i" : "=r"(saved) :: "memory");
    return saved;
}

static void direct_leave_critical(uint32_t saved, void *context)
{
    (void)context;
    __asm__ volatile ("msr primask, %0" :: "r"(saved) : "memory");
}

OtaEfmBus ota_hc32_direct_bus(void)
{
    OtaEfmBus bus = {direct_read32, direct_write32, 0, 0u,
                     direct_enter_critical, direct_leave_critical};
    return bus;
}
