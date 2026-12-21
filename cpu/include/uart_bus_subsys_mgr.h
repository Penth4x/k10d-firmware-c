#ifndef K10D_UART_BUS_SUBSYS_MGR_H
#define K10D_UART_BUS_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * UartBusSubsysMgr (cls_105a0adc, 0x08 bytes, SDRAM singleton 0x8001ef04).
 * Derives from SubsystemBase (cls_1059e380) and owns the 0x5c005000..0x5c00500a
 * serial controller driver (cls_105a0a84, IRQ 0x47, ServiceRegistry ID 0xb0).
 */
typedef struct UartBusSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a0adc) */
    ServiceBase *driver; /* +0x04: owned cls_105a0a84 driver */
} UartBusSubsysMgr;
_Static_assert(sizeof(UartBusSubsysMgr) == 0x8, "UartBusSubsysMgr size");

UartBusSubsysMgr *uart_bus_subsys_mgr_get_instance(void);
uint32_t uart_bus_subsys_mgr_init_driver(UartBusSubsysMgr *self);
uint32_t uart_bus_subsys_mgr_start_driver(UartBusSubsysMgr *self);
void uart_bus_subsys_mgr_stop_driver(UartBusSubsysMgr *self);
UartBusSubsysMgr *uart_bus_subsys_mgr_new(UartBusSubsysMgr *self);
void uart_bus_subsys_mgr_delete(UartBusSubsysMgr *self, uint32_t flags);

#endif /* K10D_UART_BUS_SUBSYS_MGR_H */
