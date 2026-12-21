#ifndef K10D_EEPROM_SUBSYS_MGR_H
#define K10D_EEPROM_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * EepromSubsysMgr (cls_105a1698, 0x08 bytes, SDRAM singleton 0x8002ef8c).
 * Derives from SubsystemBase (cls_1059e380) and owns the serial EEPROM driver
 * instance (cls_105a1648, 0x38 bytes).
 */
typedef struct EepromSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a1698) */
    ServiceBase *driver; /* +0x04: owned cls_105a1648 EEPROM driver */
} EepromSubsysMgr;
_Static_assert(sizeof(EepromSubsysMgr) == 0x8, "EepromSubsysMgr size");

EepromSubsysMgr *eeprom_subsys_mgr_get_instance(void);
void eeprom_subsys_mgr_init_driver(EepromSubsysMgr *self);
uint32_t eeprom_subsys_mgr_start_driver(EepromSubsysMgr *self);
void eeprom_subsys_mgr_stop_driver(EepromSubsysMgr *self);
EepromSubsysMgr *eeprom_subsys_mgr_new(EepromSubsysMgr *self);
void eeprom_subsys_mgr_delete(EepromSubsysMgr *self, uint32_t flags);

#endif /* K10D_EEPROM_SUBSYS_MGR_H */
