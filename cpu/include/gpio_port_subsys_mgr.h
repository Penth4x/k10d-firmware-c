#ifndef K10D_GPIO_PORT_SUBSYS_MGR_H
#define K10D_GPIO_PORT_SUBSYS_MGR_H

#include <stdint.h>
#include "structs.h"
#include "irq_driver_base.h"

/*
 * GpioPortSubsysMgr (cls_105a0468, 0x248 bytes, SDRAM singleton 0x8001ebe8).
 * Derives from SubsystemBase (cls_1059e380) and owns 119 (0x77) GPIO pin drivers
 * (cls_105a023c) spanning 16 FR-V GPIO ports (PDR 0x50000100..010f, DDR 0x50000200..020f,
 * PFR 0x50000300..030f), 9 per-port RTOS mutexes, and 16-byte direction/init shadow masks.
 */
typedef struct GpioPortSubsysMgr {
    uint32_t     vtable;         /* +0x000: ROM vtable (0x105a0468) */
    ServiceBase *pins[119];      /* +0x004..+0x1dc: 119 owned cls_105a023c GPIO pin drivers */
    cls_105a2be0 locks[9];       /* +0x1e0..+0x227: 9 per-bank RTOS mutexes */
    uint8_t      ddr_shadow[16]; /* +0x228..+0x237: per-port DDR shadow masks */
    uint8_t      pdr_shadow[16]; /* +0x238..+0x247: per-port PDR shadow masks */
} GpioPortSubsysMgr;
_Static_assert(sizeof(GpioPortSubsysMgr) == 0x248, "GpioPortSubsysMgr size");

GpioPortSubsysMgr *gpio_port_subsys_mgr_get_instance(void);
uint32_t gpio_port_subsys_mgr_init_pins(GpioPortSubsysMgr *self);
uint32_t gpio_port_subsys_mgr_start_pins(GpioPortSubsysMgr *self);
void gpio_port_subsys_mgr_stop_pins(GpioPortSubsysMgr *self);
GpioPortSubsysMgr *gpio_port_subsys_mgr_new(GpioPortSubsysMgr *self);
void gpio_port_subsys_mgr_delete(GpioPortSubsysMgr *self, uint32_t flags);

#endif /* K10D_GPIO_PORT_SUBSYS_MGR_H */
