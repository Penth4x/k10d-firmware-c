/*
 * ReloadTimerIrqMux (cls_105a071c, 0x10c bytes) — IRQ 0x25 reload-timer mux.
 * Consolidated from cpu/src/126_companion_spi_driver/ (7 functions).
 */
#include "reload_timer_irq_mux.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* @k10d cls_105a071c_new @ 0x1043cdc2
 * name: verified (structural evidence: heap_alloc(0x10c) when NULL; stores vtable 0x105a071c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a071c (vtable 0x105a071c, 0x10c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10c) when NULL; stores vtable 0x105a071c; returns param_1
 * @end */
ReloadTimerIrqMux *reload_timer_irq_mux_new(ReloadTimerIrqMux *self)
{
    if ((self != (ReloadTimerIrqMux *)0) ||
        (self = (ReloadTimerIrqMux *)heap_alloc((void *)sizeof(ReloadTimerIrqMux)),
         self != (ReloadTimerIrqMux *)0)) {
        irq_mux_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a071cU/*ROM*/;
        self->base.irq_mux.vtable = 0x105a074cU/*ROM*/;
    }
    return self;
}

/* @k10d cls_105a071c_delete @ 0x1043ce04
 * name: verified (structural evidence: stores vtable 0x105a071c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a071c (vtable 0x105a071c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a071c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void reload_timer_irq_mux_delete(ReloadTimerIrqMux *self, uint32_t flags)
{
    if (self != (ReloadTimerIrqMux *)0) {
        self->base.base.vtable = 0x105a071cU/*ROM*/;
        self->base.irq_mux.vtable = 0x105a074cU/*ROM*/;
        irq_mux_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d return_true_stub_1043ce46 @ 0x1043ce46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 (true) with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 2
 *   of class cls_105a071c, which derives from cls_1059e330. No callees are present, and no
 *   memory accesses or state modifications occur.
 * @end */
uint32_t reload_timer_irq_mux_init(void)
{
    return 1U;
}

/* @k10d return_true_stub_1043ce4a @ 0x1043ce4a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 (true) with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a071c, which derives from cls_1059e330. No callees are present and no
 *   memory or register state is modified.
 * @end */
uint32_t reload_timer_irq_mux_start(void)
{
    return 1U;
}

/* @k10d empty_stub_1043ce4e @ 0x1043ce4e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1043ce4a 0x1043ce4a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t reload_timer_irq_mux_stop_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d reload_timer_irq_dispatch @ 0x1043ce50
 * name: verified (structural evidence: decomp + timer driver model validated in the emulator)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Timer interrupt handler: for interrupt 0x25, checks each of the four reload timers at
 *   0x5c002000/10/20/30 for INTE|UF (ctrl&0xc) and posts event 0x2c+channel. These
 *   registers are timers, not display status.
 * summary:
 *   VERIFIED: decomp + timer driver model validated in the emulator
 * @end */
uint32_t reload_timer_irq_mux_irq_handler(ReloadTimerIrqMux *self, int32_t irq_num)
{
    uint32_t ret = 0U;

    if (irq_num == 0x25) {
        if ((uRam5c002000 & 0xcU) == 0xcU) {
            ret = reload_timer_irq_mux_dispatch_event(self, 0x2c, 0U);
        }
        if ((uRam5c002010 & 0xcU) == 0xcU) {
            ret = reload_timer_irq_mux_dispatch_event(self, 0x2d, 0U);
        }
        if ((uRam5c002020 & 0xcU) == 0xcU) {
            ret = reload_timer_irq_mux_dispatch_event(self, 0x2e, 0U);
        }
        if ((uRam5c002030 & 0xcU) == 0xcU) {
            ret = reload_timer_irq_mux_dispatch_event(self, 0x2f, 0U);
        }
    }
    return ret;
}

/* @k10d osdc_event_dispatch @ 0x1043cec4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_event_to_subscribers)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates a 32-slot subscriber table and invokes the virtual handler for any slot whose
 *   ID matches the given event.
 * summary:
 *   The function loops 7 times over a 4-slot block (32 total) within the object pointed to
 *   by param_1. For each slot, it compares the ID at offset 0x8c against param_2. If they
 *   match and the handler object pointer at offset 0xc is non-null, it performs a virtual
 *   call to slot 2 (vtable offset 0x14) on that handler object, passing the event ID and
 *   param_3. The return value of the last matching handler call is returned.
 * @end */
uint32_t reload_timer_irq_mux_dispatch_event(ReloadTimerIrqMux *self, int32_t event_id, uint32_t arg)
{
    uint32_t ret = 0U;
    int i;

    for (i = 0; i < 32; i++) {
        if (((int32_t)(uintptr_t)self->base.irq_mux.contexts[i] == event_id) &&
            (self->base.irq_mux.listeners[i] != (void *)0)) {
            int *obj = (int *)self->base.irq_mux.listeners[i];
            vtbl_entry *vt = (vtbl_entry *)(uintptr_t)(*obj);
            ret = vt[2].fn((int)vt[2].adj + (int)(uintptr_t)obj, event_id, arg);
        }
    }
    return ret;
}
