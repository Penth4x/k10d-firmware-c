#ifndef K10D_MULTI_TIMER_IRQ_MUX_H
#define K10D_MULTI_TIMER_IRQ_MUX_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "structs.h"
#include "rtos_mutex.h"

/*
 * MultiTimerIrqMux (cls_105a0920, 0x114 bytes) — IRQ 0x24 multiplexer for the
 * 3 groups x 4 multi-timer channels (0x5c00300a..0x5c003122, events 0x31..0x3c),
 * inheriting IrqMuxDriverBase (+0x00..+0x10b, service ID 0x0d) with an embedded
 * RTOS mutex (cls_105a2be0) at +0x10c protecting group mask register 0x6b000014.
 */
typedef struct MultiTimerIrqMux {
    IrqMuxDriverBase base;  /* +0x000..+0x10b (primary vt 0x105a0920, secondary 0x105a0950) */
    RtosMutex        mutex; /* +0x10c..+0x113: RTOS mutex protecting _DAT_6b000014 */
} MultiTimerIrqMux;

_Static_assert(sizeof(MultiTimerIrqMux) == 0x114, "MultiTimerIrqMux size");
_Static_assert(offsetof(MultiTimerIrqMux, base)  == 0x000, "MultiTimerIrqMux.base");
_Static_assert(offsetof(MultiTimerIrqMux, mutex) == 0x10c, "MultiTimerIrqMux.mutex");

MultiTimerIrqMux *multi_timer_irq_mux_new(MultiTimerIrqMux *self);
void              multi_timer_irq_mux_delete(MultiTimerIrqMux *self, uint32_t flags);
uint32_t          multi_timer_irq_mux_init(MultiTimerIrqMux *self);
uint32_t          multi_timer_irq_mux_start(void);
uint32_t          multi_timer_irq_mux_stop_noop(uint32_t self_raw);
uint32_t          multi_timer_irq_mux_irq_handler(MultiTimerIrqMux *self, int32_t irq_num);
uint32_t          multi_timer_irq_mux_dispatch_event(MultiTimerIrqMux *self, int32_t event_id, uint32_t arg);
void              multi_timer_irq_mux_set_group0_mask(MultiTimerIrqMux *self, int32_t unmask);
void              multi_timer_irq_mux_set_group1_mask(MultiTimerIrqMux *self, int32_t unmask);
void              multi_timer_irq_mux_set_group2_mask(MultiTimerIrqMux *self, int32_t unmask);
void              multi_timer_irq_mux_lock(MultiTimerIrqMux *self);
void              multi_timer_irq_mux_unlock(MultiTimerIrqMux *self);

#endif /* K10D_MULTI_TIMER_IRQ_MUX_H */
