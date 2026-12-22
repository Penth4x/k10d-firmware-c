#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a2a34_new @ 0x10458f6c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a2a34; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2a34 (vtable 0x105a2a34, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a2a34; returns param_1
 * @end */

cls_1059e2e0 * cls_105a2a34_new(cls_105a2a34 *param_1)

{
  if ((param_1 != (cls_105a2a34 *)0x0) || (param_1 = (cls_105a2a34 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a2a34/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a2a64/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a2a34_delete @ 0x10458fac
 * name: verified (structural evidence: stores vtable 0x105a2a34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2a34 (vtable 0x105a2a34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2a34 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a2a34_delete(cls_105a2a34 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2a34 *)0x0) {
    param_1->field_0x4 = 0x105a2a34/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a2a64/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105a2a34_vslot2_stub @ 0x10458fee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 2 of cls_105a2a34 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no callees, and no side
 *   effects. It occupies virtual slot 2 of class cls_105a2a34 (vtable 0x105a2a34). The
 *   constant return value 1 may indicate a success/true status or a fixed configuration
 *   value, but the specific semantic role cannot be determined from the code alone.
 * @end */

uint32_t cls_105a2a34_vslot2_stub(void)

{
  return 1;
}

/* @k10d cls_105a2a34_slot3_stub @ 0x10458ff2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 3 of cls_105a2a34 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no callees, and no side
 *   effects. It is the third virtual slot of class cls_105a2a34 (vtable 0x105a2a34),
 *   sitting between a verified slot-2 method and the image-processor engine A control
 *   functions. The constant return value 1 likely signals a default/unsupported or 'true'
 *   status, but the specific semantic role cannot be determined from the code alone.
 * @end */

uint32_t cls_105a2a34_slot3_stub(void)

{
  return 1;
}

/* @k10d empty_stub_10458ff6 @ 0x10458ff6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after cls_105a2a34_slot3_stub 0x10458ff2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10458ff6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_10458ff8 @ 0x10458ff8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object.
 * summary:
 *   Takes an object pointer in param_1, loads the member pointer at offset 8, and
 *   dispatches to virtual slot 2 of class cls_1059e408 via irq_source_slot_dispatch. No other
 *   side effects are visible in the pseudocode.
 * @end */

void call_virtual_slot_two_on_member_10458ff8(cls_105a2a34 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d imgp_a_start @ 0x10459008
 * name: verified (structural evidence: d313: register write; with the qemu model, completion -> status 0x40060032 bit 0x20 -> vector 35 -> event 0x400001)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Start (bit 14) / stop operation engine A of the image processor (control 0x40060080).
 * summary:
 *   VERIFIED: d313: register write; with the qemu model, completion -> status 0x40060032
 *   bit 0x20 -> vector 35 -> event 0x400001
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t imgp_a_start(uint32_t param_1,int param_2)

{
  uint16_t uVar1;

  /* one read and ONE store, as stock: an intermediate store to the control register is an event */
  uVar1 = _DAT_40060080 & 0x7ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  _DAT_40060080 = uVar1;
  return param_1;
}

/* @k10d imgp_a_set_mode_10459050 @ 0x10459050
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sets the low 8-bit mode field of image-processor engine A control register 0x40060080.
 * summary:
 *   Writes param_2 into the low byte of the MMIO control word at 0x40060080, masking out
 *   bits 0-7 and preserving the upper 24 bits. This is the same register and field used by
 *   the verified neighbour imgp_a_set_mode, indicating this function configures the
 *   operation mode of the PRIME image-processor engine A. No other side effects or callees
 *   are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_mode_10459050(uint32_t param_1,ushort param_2)

{
  _DAT_40060080 = _DAT_40060080 & 0xc0ff | param_2;
  return;
}

/* @k10d imgp_a_set_mode_10459082 @ 0x10459082
 * name: verified (structural evidence: d313: register write (0x40060080 & 0xc700 | value))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the operation/mode field (low byte) of control
 *   0x40060080.
 * summary:
 *   VERIFIED: d313: register write (0x40060080 & 0xc700 | value)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_mode_10459082(uint32_t param_1,ushort param_2)

{
  _DAT_40060080 = _DAT_40060080 & 0xc700 | param_2;
  return;
}

/* @k10d imgp_a_set_f82_hi @ 0x104590b0
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the 5-bit field at bits 8-12 of 0x40060082.
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_f82_hi(uint32_t param_1,ushort param_2)

{
  _DAT_40060082 = _DAT_40060082 & 0x1f | (param_2 & 0x1f) << 8;
  return;
}

/* @k10d imgp_a_set_f82_lo @ 0x104590ea
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the 5-bit field at bits 0-4 of 0x40060082.
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_f82_lo(uint32_t param_1,ushort param_2)

{
  _DAT_40060082 = _DAT_40060082 & 0x1f00 | param_2 & 0x1f;
  return;
}

/* @k10d imgp_a_set_w84 @ 0x1045911e
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the 32-bit parameter at 0x40060084.
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_w84(uint32_t param_1,uint32_t param_2)

{
  _DAT_40060084 = param_2;
  return;
}

/* @k10d imgp_a_set_w88 @ 0x10459132
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the 32-bit parameter at 0x40060088.
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_w88(uint32_t param_1,uint32_t param_2)

{
  _DAT_40060088 = param_2;
  return;
}

/* @k10d imgp_a_set_stride0 @ 0x10459146
 * name: verified (structural evidence: d313: register write; multiplied by y in the address computation of 0x104fe398)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set stride 0 (0x4006008c, 16-byte aligned).
 * summary:
 *   VERIFIED: d313: register write; multiplied by y in the address computation of
 *   0x104fe398
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_stride0(uint32_t param_1,ushort param_2)

{
  _DAT_4006008c = param_2 & 0x1ff0;
  return;
}

/* @k10d imgp_a_set_stride1 @ 0x10459168
 * name: verified (structural evidence: d313: register write; multiplied by y in the address computation of 0x104fe398)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set stride 1 (0x4006008e, 16-byte aligned).
 * summary:
 *   VERIFIED: d313: register write; multiplied by y in the address computation of
 *   0x104fe398
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_stride1(uint32_t param_1,ushort param_2)

{
  _DAT_4006008e = param_2 & 0x1ff0;
  return;
}

/* @k10d imgp_a_set_size0 @ 0x1045918a
 * name: verified (structural evidence: d313: register write; boot values 0x280/0x140 (widths))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the 13-bit size field 0x40060090.
 * summary:
 *   VERIFIED: d313: register write; boot values 0x280/0x140 (widths)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_size0(uint32_t param_1,ushort param_2)

{
  _DAT_40060090 = param_2 & 0x1fff;
  return;
}

/* @k10d imgp_a_set_size1 @ 0x104591ac
 * name: verified (structural evidence: d313: register write; boot values 0x1e0/0xf0 (heights))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set the 12-bit size field 0x40060092.
 * summary:
 *   VERIFIED: d313: register write; boot values 0x1e0/0xf0 (heights)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_size1(uint32_t param_1,ushort param_2)

{
  _DAT_40060092 = param_2 & 0xfff;
  return;
}

/* @k10d imgp_a_set_addr0 @ 0x104591ce
 * name: verified (structural evidence: d313: register write; 0x104fe398 passes base + y*stride + x)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set rectangle address 0 (0x40060094, 30-bit).
 * summary:
 *   VERIFIED: d313: register write; 0x104fe398 passes base + y*stride + x
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_addr0(uint32_t param_1,uint param_2)

{
  _DAT_40060094 = param_2 & 0x3fffffff;
  return;
}

/* @k10d imgp_a_set_addr1 @ 0x104591f2
 * name: verified (structural evidence: d313: register write; 0x104fe398 passes base + y*stride + x)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set rectangle address 1 (0x40060098, 30-bit).
 * summary:
 *   VERIFIED: d313: register write; 0x104fe398 passes base + y*stride + x
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_addr1(uint32_t param_1,uint param_2)

{
  _DAT_40060098 = param_2 & 0x3fffffff;
  return;
}

/* @k10d imgp_a_set_opt @ 0x10459216
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Image-processor engine A: set or clear bit 15 of 0x4006009c.
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_a_set_opt(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_4006009c & 0xff;
  if (param_2 != 0) {
    uMmio = uMmio | 0x8000;
  }
  _DAT_4006009c = uMmio;
  return;
}

/* @k10d imgp_a_get_opt @ 0x10459258
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads the current value of the image-processor engine A option/status byte at
 *   0x4006009c.
 * summary:
 *   Returns the byte at 0x4006009c, which is the same register used by the verified
 *   neighbor imgp_a_set_opt to set or clear bit 15. This function acts as the getter
 *   counterpart for that image-processor control/status register. No kernel calls or other
 *   side effects are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint8_t imgp_a_get_opt(uint32_t param_x0)

{
  return (char)_DAT_4006009c;
}

/* @k10d return_gpio_base_address @ 0x10459266
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_gpio_base_address(uint32_t param_x0)

{
  return 0x40060400;
}
