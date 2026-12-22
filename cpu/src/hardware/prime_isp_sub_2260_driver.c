/* Target #179A: PrimeIspSub2260Driver (cls_105a2260, 0x10451706..0x10451792) verbatim consolidation (6 -> 1).
 * Consolidated from cpu/src/127_rtos_kernel_services/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a2260_new @ 0x10451706
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a2260; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2260 (vtable 0x105a2260, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a2260; returns param_1
 * @end */

cls_1059e2e0 * cls_105a2260_new(cls_105a2260 *param_1)

{
  if ((param_1 != (cls_105a2260 *)0x0) ||
     (param_1 = (cls_105a2260 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a2260/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a2290/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a2260_delete @ 0x10451746
 * name: verified (structural evidence: stores vtable 0x105a2260 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2260 (vtable 0x105a2260): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2260 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a2260_delete(cls_105a2260 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2260 *)0x0) {
    param_1->field_0x4 = 0x105a2260/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a2290/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d virtual_slot2_stub @ 0x10451788
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 as virtual method slot 2 of class cls_105a2260.
 * summary:
 *   The function body consists solely of returning the integer 1. It is identified as
 *   virtual method slot 2 of class cls_105a2260, which derives from cls_1059e2e0. No other
 *   operations, memory accesses, or kernel calls are performed.
 * @end */

uint32_t virtual_slot2_stub(void)

{
  return 1;
}

/* @k10d virtual_slot3_return_one @ 0x1045178c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t virtual_slot3_return_one(void)

{
  return 1;
}

/* @k10d empty_stub_10451790 @ 0x10451790
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after virtual_slot3_return_one 0x1045178c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10451790(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_10451792 @ 0x10451792
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object.
 * summary:
 *   Takes an object pointer in param_1, loads the member pointer at offset 8, and
 *   dispatches to virtual slot 2 of class cls_1059e408 via irq_source_slot_dispatch. This is
 *   a one-line wrapper that forwards a virtual call to an embedded sub-object. No other
 *   side effects are visible.
 * @end */

void call_virtual_slot_two_on_member_10451792(cls_105a2260 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}
