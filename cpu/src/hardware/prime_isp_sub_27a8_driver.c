#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a27a8_new @ 0x10456ef6
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a27a8; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a27a8 (vtable 0x105a27a8, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a27a8; returns param_1
 * @end */

cls_1059e2e0 * cls_105a27a8_new(cls_105a27a8 *param_1)

{
  if ((param_1 != (cls_105a27a8 *)0x0) ||
     (param_1 = (cls_105a27a8 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a27a8/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a27d8/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a27a8_delete @ 0x10456f36
 * name: verified (structural evidence: stores vtable 0x105a27a8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a27a8 (vtable 0x105a27a8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a27a8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a27a8_delete(cls_105a27a8 *param_1,uint param_2)

{
  if (param_1 != (cls_105a27a8 *)0x0) {
    param_1->field_0x4 = 0x105a27a8/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a27d8/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_10456f78 @ 0x10456f78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10456f78(void)

{
  return 1;
}

/* @k10d return_constant_one_10456f7c @ 0x10456f7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10456f7c(void)

{
  return 1;
}

/* @k10d empty_stub_10456f80 @ 0x10456f80
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after return_constant_one_10456f7c 0x10456f7c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10456f80(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_10456f82 @ 0x10456f82
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object
 *   pointer.
 * summary:
 *   Takes an object pointer in param_1, loads the member at offset 8, and dispatches a
 *   virtual call to slot 2 of class cls_1059e408 via irq_source_slot_dispatch. It is a thin
 *   one-line wrapper that forwards to a single virtual method on a sub-object. No other
 *   side effects or globals are touched.
 * @end */

void call_virtual_slot_two_on_member_10456f82(cls_105a27a8 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d FUN_10456f92 @ 0x10456f92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10456f82 0x10456f82)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10456f92(uint32_t param_1,int param_2)

{
  uint16_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x8000;
  }
  DAT_40090000/*RTC*/ = uVar1;
  return;
}

/* @k10d FUN_10456fbe @ 0x10456fbe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10456f82 0x10456f82)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10456fbe(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40090002/*RTC*/;
  DAT_40090002/*RTC*/ = uVar1 & 1 | param_2 << 0xe;
  return;
}

/* @k10d FUN_1045700a @ 0x1045700a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10456f82 0x10456f82)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1045700a(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40090002/*RTC*/;
  uVar1 = uVar1 & 0xc000;
  if (param_2 == 0) {
    uVar1 = uVar1 | 1;
  }
  DAT_40090002/*RTC*/ = uVar1;
  return;
}

/* @k10d read_watch_counter_low_bits @ 0x1045704a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t read_watch_counter_low_bits(uint32_t param_x0)

{
  ushort uVar1;
  uint32_t uVar2;
  
  uVar1 = _DAT_40090006/*RTC*/ & 7;
  uVar2 = 3;
  if (uVar1 == 0) {
    uVar2 = 0;
  }
  else if (uVar1 == 1) {
    uVar2 = 1;
  }
  else if (uVar1 == 2) {
    uVar2 = 2;
  }
  else if (uVar1 == 3) {
    uVar2 = 3;
  }
  return uVar2;
}

/* @k10d FUN_10457084 @ 0x10457084
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10457084(uint32_t param_1,ushort param_2)

{
  DAT_40090008/*RTC*/ = param_2 & 0x1fe0;
  return;
}

/* @k10d FUN_104570a6 @ 0x104570a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104570a6(uint32_t param_1,ushort param_2)

{
  DAT_4009000a/*RTC*/ = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104570c8 @ 0x104570c8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104570c8(uint32_t param_1,uint param_2)

{
  DAT_4009000c/*RTC*/ = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_104570ec @ 0x104570ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104570ec(uint32_t param_1,uint param_2)

{
  DAT_40090010/*RTC*/ = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_10457110 @ 0x10457110
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10457110(uint32_t param_1,ushort param_2)

{
  DAT_40090014/*RTC*/ = param_2 & 0x3ff;
  return;
}

/* @k10d FUN_10457132 @ 0x10457132
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 294 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10457132(uint32_t param_1,short *param_2)

{
  DAT_40090016/*RTC*/ = *param_2 << 4 | param_2[1] & 0xfU;
  DAT_40090018/*RTC*/ = param_2[2] << 4 | param_2[3] & 0xfU;
  DAT_4009001a/*RTC*/ = param_2[4] << 4 | param_2[5] & 0xfU;
  DAT_4009001c/*RTC*/ = param_2[6] << 4 | param_2[7] & 0xfU;
  DAT_4009001e/*RTC*/ = param_2[8] << 4 | param_2[9] & 0xfU;
  DAT_40090020/*RTC*/ = param_2[10] << 4 | param_2[0xb] & 0xfU;
  DAT_40090022/*RTC*/ = param_2[0xc] << 4 | param_2[0xd] & 0xfU;
  DAT_40090024/*RTC*/ = param_2[0xe] << 4 | param_2[0xf] & 0xfU;
  DAT_40090026/*RTC*/ = param_2[0x10] << 4 | param_2[0x11] & 0xfU;
  DAT_40090028/*RTC*/ = param_2[0x12] << 4 | param_2[0x13] & 0xfU;
  DAT_4009002a/*RTC*/ = param_2[0x14] << 4 | param_2[0x15] & 0xfU;
  DAT_4009002c/*RTC*/ = param_2[0x16] << 4 | param_2[0x17] & 0xfU;
  DAT_4009002e/*RTC*/ = param_2[0x18] << 4 | param_2[0x19] & 0xfU;
  return;
}

/* @k10d FUN_1045742a @ 0x1045742a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1045742a(uint32_t param_1,uint param_2)

{
  DAT_40090030/*RTC*/ = param_2 & 0x3ffffc0;
  return;
}

/* @k10d FUN_1045744e @ 0x1045744e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_1045744e(uint32_t param_x0)

{
  uint uVar1;
  
  uVar1 = DAT_40090034/*RTC*/;
  return uVar1 & 0x3ffffff;
}
