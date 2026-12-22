#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a2524_new @ 0x10453754
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a2524; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2524 (vtable 0x105a2524, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a2524; returns param_1
 * @end */

cls_1059e2e0 * cls_105a2524_new(cls_105a2524 *param_1)

{
  if ((param_1 != (cls_105a2524 *)0x0) ||
     (param_1 = (cls_105a2524 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a2524/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a2554/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a2524_delete @ 0x10453794
 * name: verified (structural evidence: stores vtable 0x105a2524 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2524 (vtable 0x105a2524): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2524 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a2524_delete(cls_105a2524 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2524 *)0x0) {
    param_1->field_0x4 = 0x105a2524/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a2554/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_one_stub_104537d6 @ 0x104537d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_one_stub_104537d6(void)

{
  return 1;
}

/* @k10d return_constant_one_104537da @ 0x104537da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_104537da(void)

{
  return 1;
}

/* @k10d empty_stub_104537de @ 0x104537de
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after return_constant_one_104537da 0x104537da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104537de(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_104537e0 @ 0x104537e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object.
 * summary:
 *   Takes an object pointer in param_1, loads the member pointer at offset 8, and
 *   dispatches to virtual slot 2 of class cls_1059e408 via irq_source_slot_dispatch. No other
 *   side effects or state changes are visible in this wrapper.
 * @end */

void call_virtual_slot_two_on_member_104537e0(cls_105a2524 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d FUN_104537f0 @ 0x104537f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104537f0(uint32_t param_1,int param_2)

{
  uint16_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x8000;
  }
  DAT_400e0000 = uVar1;
  return;
}

/* @k10d FUN_1045381c @ 0x1045381c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1045381c(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0002;
  DAT_400e0002 = uVar1 & 0x103 | param_2 << 0xe;
  return;
}

/* @k10d FUN_1045385e @ 0x1045385e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1045385e(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0002;
  uVar1 = uVar1 & 0xc003;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x100;
  }
  DAT_400e0002 = uVar1;
  return;
}

/* @k10d FUN_104538a2 @ 0x104538a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104538a2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0002;
  uVar1 = uVar1 & 0xc101;
  if (param_2 == 0) {
    uVar1 = uVar1 | 2;
  }
  DAT_400e0002 = uVar1;
  return;
}

/* @k10d FUN_104538e2 @ 0x104538e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104538e2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0002;
  uVar1 = uVar1 & 0xc102;
  if (param_2 == 0) {
    uVar1 = uVar1 | 1;
  }
  DAT_400e0002 = uVar1;
  return;
}

/* @k10d FUN_10453922 @ 0x10453922
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10453922(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0004;
  return (int)(uVar1 & 0xf00) >> 8;
}

/* @k10d FUN_10453936 @ 0x10453936
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort FUN_10453936(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0004;
  return uVar1 & 0xf;
}

/* @k10d FUN_10453946 @ 0x10453946
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10453946(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0006;
  return (int)(uVar1 & 0xf00) >> 8;
}

/* @k10d FUN_1045395a @ 0x1045395a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort FUN_1045395a(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0006;
  return uVar1 & 0xf;
}

/* @k10d FUN_1045396a @ 0x1045396a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1045396a(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0008;
  return (int)(uVar1 & 0xf00) >> 8;
}

/* @k10d FUN_1045397e @ 0x1045397e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort FUN_1045397e(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e0008;
  return uVar1 & 0xf;
}

/* @k10d FUN_1045398e @ 0x1045398e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1045398e(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e000a;
  return (int)(uVar1 & 0xf00) >> 8;
}

/* @k10d FUN_104539a2 @ 0x104539a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort FUN_104539a2(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400e000a;
  return uVar1 & 0xf;
}

/* @k10d FUN_104539b2 @ 0x104539b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_104539b2(uint32_t param_x0)

{
  uint16_t uVar1;
  
  uVar1 = DAT_400e000c;
  return uVar1;
}

/* @k10d FUN_104539c4 @ 0x104539c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_104539c4(uint32_t param_x0)

{
  uint16_t uVar1;
  
  uVar1 = DAT_400e000e;
  return uVar1;
}

/* @k10d FUN_104539d6 @ 0x104539d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_104539d6(uint32_t param_x0)

{
  uint16_t uVar1;
  
  uVar1 = DAT_400e0010;
  return uVar1;
}

/* @k10d FUN_104539e8 @ 0x104539e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_104537e0 0x104537e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_104539e8(uint32_t param_x0)

{
  uint16_t uVar1;
  
  uVar1 = DAT_400e0012;
  return uVar1;
}
