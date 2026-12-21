#ifndef K10D_RELOAD_TIMER_IRQ_MUX_H
#define K10D_RELOAD_TIMER_IRQ_MUX_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "structs.h"

/*
 * ReloadTimerIrqMux (cls_105a071c, 0x10c bytes) — IRQ 0x25 multiplexer for the
 * 4 reload-timer channels (0x5c002000/10/20/30, events 0x2c..0x2f), inheriting
 * IrqMuxDriverBase (+0x00..+0x10b, service ID 0x0c). No embedded mutex.
 */
typedef struct ReloadTimerIrqMux {
    IrqMuxDriverBase base;  /* +0x000..+0x10b (primary vt 0x105a071c, secondary 0x105a074c) */
} ReloadTimerIrqMux;

_Static_assert(sizeof(ReloadTimerIrqMux) == 0x10c, "ReloadTimerIrqMux size");
_Static_assert(offsetof(ReloadTimerIrqMux, base) == 0x000, "ReloadTimerIrqMux.base");

ReloadTimerIrqMux *reload_timer_irq_mux_new(ReloadTimerIrqMux *self);
void               reload_timer_irq_mux_delete(ReloadTimerIrqMux *self, uint32_t flags);
uint32_t           reload_timer_irq_mux_init(void);
uint32_t           reload_timer_irq_mux_start(void);
uint32_t           reload_timer_irq_mux_stop_noop(uint32_t self_raw);
uint32_t           reload_timer_irq_mux_irq_handler(ReloadTimerIrqMux *self, int32_t irq_num);
uint32_t           reload_timer_irq_mux_dispatch_event(ReloadTimerIrqMux *self, int32_t event_id, uint32_t arg);

#endif /* K10D_RELOAD_TIMER_IRQ_MUX_H */
