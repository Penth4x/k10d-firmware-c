#ifndef K10D_SPI_BUS_SUBSYS_MGR_H
#define K10D_SPI_BUS_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

#define SPI_BUS_CHANNEL_COUNT 3U

/*
 * SpiBusSubsysMgr (cls_105a0b64, 0x10 bytes, SDRAM singleton 0x8001ef10).
 * Derives from SubsystemBase (cls_1059e380) and owns 3 SPI bus channel drivers
 * (cls_105a0b0c): ch0 0x5c004000 (ID 0xb4, IRQ 0x41), ch1 0x5c004020 (ID 0xb5,
 * IRQ 0x42), and ch2 0x5c004040 SPI-CPUCOM (ID 0xb6, IRQ 0x43).
 */
typedef struct SpiBusSubsysMgr {
    uint32_t     vtable;                          /* +0x00: ROM vtable (0x105a0b64) */
    ServiceBase *channels[SPI_BUS_CHANNEL_COUNT]; /* +0x04..+0x0f: 3 SPI channels */
} SpiBusSubsysMgr;
_Static_assert(sizeof(SpiBusSubsysMgr) == 0x10, "SpiBusSubsysMgr size");

SpiBusSubsysMgr *spi_bus_subsys_mgr_get_instance(void);
uint32_t spi_bus_subsys_mgr_init_channels(SpiBusSubsysMgr *self);
uint32_t spi_bus_subsys_mgr_start_channels(SpiBusSubsysMgr *self);
void spi_bus_subsys_mgr_stop_channels(SpiBusSubsysMgr *self);
SpiBusSubsysMgr *spi_bus_subsys_mgr_new(SpiBusSubsysMgr *self);
void spi_bus_subsys_mgr_delete(SpiBusSubsysMgr *self, uint32_t flags);

#endif /* K10D_SPI_BUS_SUBSYS_MGR_H */
