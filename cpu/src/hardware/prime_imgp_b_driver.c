#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a2928_new @ 0x10458150
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a2928; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2928 (vtable 0x105a2928, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a2928; returns param_1
 * @end */

cls_1059e2e0 * cls_105a2928_new(cls_105a2928 *param_1)

{
  if ((param_1 != (cls_105a2928 *)0x0) ||
     (param_1 = (cls_105a2928 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a2928/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a2958/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a2928_delete @ 0x10458190
 * name: verified (structural evidence: stores vtable 0x105a2928 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2928 (vtable 0x105a2928): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2928 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a2928_delete(cls_105a2928 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2928 *)0x0) {
    param_1->field_0x4 = 0x105a2928/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a2958/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105a2928_vslot2_stub @ 0x104581d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 2 of cls_105a2928 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no side effects, and no
 *   callees. It is identified as virtual slot 2 of class cls_105a2928 (vtable 0x105a2928).
 *   The constant return value 1 likely indicates a success status or a boolean true, but
 *   the specific semantic role within the class hierarchy is not determinable from the code
 *   alone.
 * @end */

uint32_t cls_105a2928_vslot2_stub(void)

{
  return 1;
}

/* @k10d cls_105a2928_vslot3_stub @ 0x104581d6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 3 of cls_105a2928 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no callees, and no side
 *   effects. It is identified as virtual slot 3 of class cls_105a2928 (vtable 0x105a2928).
 *   The constant return value likely serves as a default or no-op response for an interface
 *   method, but the specific semantic role is not determinable from the code alone.
 * @end */

uint32_t cls_105a2928_vslot3_stub(void)

{
  return 1;
}

/* @k10d empty_stub_104581da @ 0x104581da
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after cls_105a2928_vslot3_stub 0x104581d6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104581da(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_104581dc @ 0x104581dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at offset 8 of the given pointer.
 * summary:
 *   Takes a pointer in param_1, adds 8 to it, and passes the result to
 *   irq_source_slot_dispatch, which is verified as virtual method slot 2 of class
 *   cls_1059e408. This is a one-line wrapper that forwards to a virtual call on a member
 *   object. No other side effects or globals are touched.
 * @end */

void call_virtual_slot_two_on_member_104581dc(cls_105a2928 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d imgp_b_start @ 0x104581ec
 * name: verified (structural evidence: d313: register write; 0x104fe72c enables completion bit 0x04 before calling it)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Start (bit 14) / stop operation engine B of the image processor (control 0x40060100).
 * summary:
 *   VERIFIED: d313: register write; 0x104fe72c enables completion bit 0x04 before calling
 *   it
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_start(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40060100 & 0x1f;
  if (param_2 != 0) {
    uMmio = uMmio | 0x4000;
  }
  _DAT_40060100 = uMmio;
  return;
}

/* @k10d imgp_b_set_mode @ 0x10458234
 * name: verified (structural evidence: d313: register write (0x40060100 & 0xc000 | value))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set the operation/mode field of control 0x40060100.
 * summary:
 *   VERIFIED: d313: register write (0x40060100 & 0xc000 | value)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_mode(uint32_t param_1,ushort param_2)

{
  _DAT_40060100 = _DAT_40060100 & 0xc000 | param_2;
  return;
}

/* @k10d imgp_b_set_addr0 @ 0x10458266
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set address 0x40060104 (16-byte aligned).
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_addr0(uint32_t param_1,uint param_2)

{
  _DAT_40060104 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d imgp_b_set_addr1 @ 0x1045828a
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set address 0x40060108 (16-byte aligned).
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_addr1(uint32_t param_1,uint param_2)

{
  _DAT_40060108 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d imgp_b_set_stride0 @ 0x104582ae
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set stride 0x4006010c (16-byte aligned).
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_stride0(uint32_t param_1,ushort param_2)

{
  _DAT_4006010c = param_2 & 0x1ff0;
  return;
}

/* @k10d imgp_b_set_stride1_104582d0 @ 0x104582d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set stride 0x4006010e (16-byte aligned).
 * summary:
 *   Writes the lower 12 bits of param_2 (masked with 0x1ff0) to MMIO offset 0x4006010e,
 *   which is the stride-1 register for image-processor engine B. This is the sibling of
 *   imgp_b_set_stride0 (0x4006010c) and sits in the same control block
 *   (0x40060100..0x4006010f) used by imgp_b_set_mode, imgp_b_set_addr0/1, and imgp_b_start.
 *   No callees; single MMIO store.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_stride1_104582d0(uint32_t param_1,ushort param_2)

{
  _DAT_4006010e = param_2 & 0x1ff0;
  return;
}

/* @k10d imgp_b_set_stride1_104582f2 @ 0x104582f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set stride 0x40060110 (16-byte aligned).
 * summary:
 *   Writes the lower 12 bits of param_2 into MMIO register 0x40060110, which sits in the
 *   same 0x40060100 control block as the verified imgp_b_set_stride0 (0x4006010c),
 *   imgp_b_set_addr0/1, and imgp_b_set_mode. The mask 0x1ff0 enforces 16-byte alignment,
 *   matching the stride semantics of the neighboring stride0 setter. No callees; single
 *   MMIO store.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_stride1_104582f2(uint32_t param_1,ushort param_2)

{
  _DAT_40060110 = param_2 & 0x1ff0;
  return;
}

/* @k10d imgp_b_set_stride1_10458314 @ 0x10458314
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine B: set stride 0x40060112 (16-byte aligned).
 * summary:
 *   Writes the lower 12 bits of param_2 to MMIO address 0x40060112, which is the stride
 *   register for image-processor engine B. This follows the pattern of neighboring
 *   functions imgp_b_set_addr0, imgp_b_set_addr1, and imgp_b_set_stride0, which configure
 *   addresses and strides for the same engine. The caller imgp_b_program_and_start uses
 *   this to configure the engine before starting it.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_b_set_stride1_10458314(uint32_t param_1,ushort param_2)

{
  _DAT_40060112 = param_2 & 0x1ff0;
  return;
}
