#ifndef K10D_SPI_REG_SUBSYS_MGR_H
#define K10D_SPI_REG_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * SpiRegSubsysMgr (cls_105a0f58, 0x08 bytes, SDRAM singleton 0x8001ef74).
 * Derives from SubsystemBase (cls_1059e380) and owns the SPI register-bank
 * driver instance (cls_105a0f08, 0x88 bytes, ServiceRegistry ID 0xa9).
 */
typedef struct SpiRegSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a0f58) */
    ServiceBase *driver; /* +0x04: owned cls_105a0f08 SPI register driver */
} SpiRegSubsysMgr;
_Static_assert(sizeof(SpiRegSubsysMgr) == 0x8, "SpiRegSubsysMgr size");

SpiRegSubsysMgr *spi_reg_subsys_mgr_get_instance(void);
void spi_reg_subsys_mgr_init_driver(SpiRegSubsysMgr *self);
uint32_t spi_reg_subsys_mgr_start_driver(SpiRegSubsysMgr *self);
void spi_reg_subsys_mgr_stop_driver(SpiRegSubsysMgr *self);
SpiRegSubsysMgr *spi_reg_subsys_mgr_new(SpiRegSubsysMgr *self);
void spi_reg_subsys_mgr_delete(SpiRegSubsysMgr *self, uint32_t flags);

#endif /* K10D_SPI_REG_SUBSYS_MGR_H */
