#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a20cc_new @ 0x10450eba
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a20cc; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a20cc (vtable 0x105a20cc, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a20cc; returns param_1
 * @end */

cls_1059e2e0 * cls_105a20cc_new(cls_105a20cc *param_1)

{
  if ((param_1 != (cls_105a20cc *)0x0) ||
     (param_1 = (cls_105a20cc *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a20cc/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a20fc/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a20cc_delete @ 0x10450efa
 * name: verified (structural evidence: stores vtable 0x105a20cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a20cc (vtable 0x105a20cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a20cc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a20cc_delete(cls_105a20cc *param_1,uint param_2)

{
  if (param_1 != (cls_105a20cc *)0x0) {
    param_1->field_0x4 = 0x105a20cc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a20fc/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_10450f3c @ 0x10450f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10450f3c(void)

{
  return 1;
}

/* @k10d virtual_slot3_check_and_notify @ 0x10450f40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Checks a condition via read_gpio_key_bit15 and calls set_gpio_key_port_bit15 with
 *   param_1 and 0 if true, always returning 1.
 * summary:
 *   This is virtual method slot 3 of class cls_105a20cc. It calls read_gpio_key_bit15 to
 *   test a condition; if non-zero, it invokes set_gpio_key_port_bit15 passing the input
 *   parameter and 0. The function unconditionally returns 1. The specific roles of the
 *   callees are unknown, so the behavior is described mechanically.
 * @end */

uint32_t virtual_slot3_check_and_notify(cls_105a20cc *param_1)

{
  int iVar1;
  
  iVar1 = read_gpio_key_bit15();
  if (iVar1 != 0) {
    set_gpio_key_port_bit15((int)param_1,0);
  }
  return 1;
}

/* @k10d empty_stub_10450f5a @ 0x10450f5a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after virtual_slot3_check_and_notify 0x10450f40)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10450f5a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_10450f5c @ 0x10450f5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at offset 8 of the given pointer.
 * summary:
 *   Takes a pointer in param_1, adds 8 to reach a member object, and calls its virtual
 *   method slot 2 (class cls_1059e408). The function is a thin one-line wrapper with no
 *   other side effects. The camera subsystem role of the target member is not determinable
 *   from this code alone.
 * @end */

void call_virtual_slot_two_on_member_10450f5c(cls_105a20cc *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d set_gpio_key_port_bit15 @ 0x10450f6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_gpio_key_port_bit15(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_40060000/*KEYPAD*/ = 0;
  }
  else {
    _DAT_40060000/*KEYPAD*/ = 0x8000;
  }
  return;
}

/* @k10d read_gpio_key_bit15 @ 0x10450f82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool read_gpio_key_bit15(void)

{
  return (_DAT_40060000/*KEYPAD*/ & 0x8000) != 0;
}

/* @k10d set_gpio_key_port_bit6 @ 0x10450f98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void set_gpio_key_port_bit6(uint32_t param_1,int param_2)

{
  uRam40060004 = 0x40;
  if (param_2 == 0) {
    uRam40060004 = 0;
  }
  return;
}

/* @k10d FUN_10450faa @ 0x10450faa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_gpio_key_port_bit6 0x10450f98)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_10450faa(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = (*(volatile uint16_t *)0x40060004);
  return (uVar1 & 0x40) != 0;
}

/* @k10d write_nibble_to_gpio_port @ 0x10450fbe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10450fce) overlaps instruction at (ram,0x10450fcc)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_nibble_to_gpio_port(uint32_t param_1,uint32_t param_2,uint param_3)

{
  ushort uVar1;
  uint uVar2;
  
  uVar2 = param_3 & 0xffff;
  uVar1 = (ushort)param_3;
  switch(param_2) {
  case 0:
    _DAT_40060012/*KEYPAD*/ = _DAT_40060012/*KEYPAD*/ & 0xff | (ushort)(uVar2 << 0xc);
    break;
  case 1:
    _DAT_40060012/*KEYPAD*/ = _DAT_40060012/*KEYPAD*/ & 0xf00f | (ushort)(uVar2 << 4);
    break;
  case 2:
    _DAT_40060012/*KEYPAD*/ = _DAT_40060012/*KEYPAD*/ & 0xf0f0 | uVar1;
    break;
  case 3:
    _DAT_40060014/*KEYPAD*/ = _DAT_40060014/*KEYPAD*/ & 0xfff | (ushort)(uVar2 << 0xc);
    break;
  case 4:
    _DAT_40060014/*KEYPAD*/ = _DAT_40060014/*KEYPAD*/ & 0xf0ff | (ushort)(uVar2 << 8);
    break;
  case 5:
    _DAT_40060014/*KEYPAD*/ = _DAT_40060014/*KEYPAD*/ & 0xff0f | (ushort)(uVar2 << 4);
    break;
  case 6:
    _DAT_40060014/*KEYPAD*/ = _DAT_40060014/*KEYPAD*/ & 0xfff0 | uVar1;
    break;
  case 7:
    _DAT_40060016/*KEYPAD*/ = _DAT_40060016/*KEYPAD*/ & 0xff | (ushort)(uVar2 << 8);
    break;
  case 8:
    _DAT_40060016/*KEYPAD*/ = _DAT_40060016/*KEYPAD*/ & 0xf0f | (ushort)(uVar2 << 4);
    break;
  case 9:
    _DAT_40060016/*KEYPAD*/ = _DAT_40060016/*KEYPAD*/ & 0xff0 | uVar1;
    break;
  case 10:
    _DAT_40060018/*KEYPAD*/ = _DAT_40060018/*KEYPAD*/ & 0xf00 | (ushort)(uVar2 << 0xc);
    break;
  case 0xb:
    _DAT_40060018/*KEYPAD*/ = _DAT_40060018/*KEYPAD*/ & 0xf000 | (ushort)(uVar2 << 8);
    break;
  case 0xc:
    _DAT_4006001a/*KEYPAD*/ = _DAT_4006001a/*KEYPAD*/ & 0xfff | (ushort)(uVar2 << 0xc);
    break;
  case 0xd:
    _DAT_4006001a/*KEYPAD*/ = _DAT_4006001a/*KEYPAD*/ & 0xf0ff | (ushort)(uVar2 << 8);
    break;
  case 0xe:
    _DAT_4006001a/*KEYPAD*/ = _DAT_4006001a/*KEYPAD*/ & 0xff0f | (ushort)(uVar2 << 4);
    break;
  case 0xf:
    _DAT_4006001a/*KEYPAD*/ = _DAT_4006001a/*KEYPAD*/ & 0xfff0 | uVar1;
    break;
  case 0x10:
    _DAT_4006001c/*KEYPAD*/ = _DAT_4006001c/*KEYPAD*/ & 0xff0 | (ushort)(uVar2 << 0xc);
    break;
  case 0x11:
    _DAT_4006001c/*KEYPAD*/ = _DAT_4006001c/*KEYPAD*/ & 0xf0f0 | (ushort)(uVar2 << 8);
    break;
  case 0x12:
    _DAT_4006001c/*KEYPAD*/ = _DAT_4006001c/*KEYPAD*/ & 0xff00 | (ushort)(uVar2 << 4);
    break;
  case 0x13:
    _DAT_4006001e/*KEYPAD*/ = _DAT_4006001e/*KEYPAD*/ & 0xff0 | (ushort)(uVar2 << 0xc);
    break;
  case 0x14:
    _DAT_4006001e/*KEYPAD*/ = _DAT_4006001e/*KEYPAD*/ & 0xf0f0 | (ushort)(uVar2 << 8);
    break;
  case 0x15:
    _DAT_4006001e/*KEYPAD*/ = _DAT_4006001e/*KEYPAD*/ & 0xff0 | (ushort)(uVar2 << 4);
    break;
  case 0x16:
    _DAT_40060022/*KEYPAD*/ = _DAT_40060022/*KEYPAD*/ & 0xf00 | (ushort)(uVar2 << 0xc);
    break;
  case 0x17:
    _DAT_40060022/*KEYPAD*/ = _DAT_40060022/*KEYPAD*/ & 0xf000 | (ushort)(uVar2 << 8);
    break;
  case 0x18:
    _DAT_40060024/*KEYPAD*/ = _DAT_40060024/*KEYPAD*/ & 0xff | (ushort)(uVar2 << 0xc);
    break;
  case 0x19:
    _DAT_40060024/*KEYPAD*/ = _DAT_40060024/*KEYPAD*/ & 0xf00f | (ushort)(uVar2 << 4);
    break;
  case 0x1a:
    _DAT_40060024/*KEYPAD*/ = _DAT_40060024/*KEYPAD*/ & 0xf0f0 | uVar1;
    break;
  case 0x1b:
    _DAT_40060026/*KEYPAD*/ = _DAT_40060026/*KEYPAD*/ & 0xf00 | (ushort)(uVar2 << 0xc);
    break;
  case 0x1c:
    _DAT_40060026/*KEYPAD*/ = _DAT_40060026/*KEYPAD*/ & 0xf000 | (ushort)(uVar2 << 8);
    break;
  case 0x1d:
    _DAT_40060028/*KEYPAD*/ = _DAT_40060028/*KEYPAD*/ & 0xfff | (ushort)(uVar2 << 0xc);
    break;
  case 0x1e:
    _DAT_40060028/*KEYPAD*/ = _DAT_40060028/*KEYPAD*/ & 0xf0ff | (ushort)(uVar2 << 8);
    break;
  case 0x1f:
    _DAT_40060028/*KEYPAD*/ = _DAT_40060028/*KEYPAD*/ & 0xff0f | (ushort)(uVar2 << 4);
    break;
  case 0x20:
    _DAT_40060028/*KEYPAD*/ = _DAT_40060028/*KEYPAD*/ & 0xfff0 | uVar1;
    break;
  case 0x21:
    _DAT_4006002a/*KEYPAD*/ = _DAT_4006002a/*KEYPAD*/ & 0xf00 | (ushort)(uVar2 << 0xc);
    break;
  case 0x22:
    _DAT_4006002a/*KEYPAD*/ = _DAT_4006002a/*KEYPAD*/ & 0xf000 | (ushort)(uVar2 << 8);
    break;
  default:
  }
  return;
}

/* @k10d FUN_104516b8 @ 0x104516b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_nibble_to_gpio_port 0x10450fbe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104516b8(void)

{
  ushort uVar1;
  
  uVar1 = DAT_4006002a/*KEYPAD*/;
  return (int)(uVar1 & 0xf00) >> 8;
}

/* @k10d write_key_port_masked @ 0x104516cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 12 bits of param_2 to the byte-addressed GPIO/key port at 0x4006002c.
 * summary:
 *   The function masks param_2 with 0xfff and stores the result into uRam4006002c, which
 *   maps to the 0x40060000..0x4006003f GPIO/key port region. It has no callees and performs
 *   a single MMIO store. The specific key or control function of this port offset is not
 *   determinable from the pseudocode alone.
 * @end */

void write_key_port_masked(uint32_t param_1,ushort param_2)

{
  uRam4006002c = param_2 & 0xfff;
  return;
}
