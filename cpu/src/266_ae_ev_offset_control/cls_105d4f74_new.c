/* @k10d cls_105d4f74_new @ 0x10504df6
 * name: verified (structural evidence: heap_alloc(0x50) when NULL; stores vtable 0x105d4f74; returns param_1)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4f74 (vtable 0x105d4f74, 0x50 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x50) when NULL; stores vtable 0x105d4f74; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"

uint32_t * cls_105d4f74_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x50), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d4f74/*ROM*/;
    param_1[1] = 0x105d4fa4/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 8)));
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 0xe)));
  }
  return param_1;
}
