/* Target #135 Phase A: PrimeMemCtrl4005 (cls_105a1bec + cls_105a1c3c) verbatim consolidation (29 -> 1).
 * 0x1044c064..0x1044ce88 consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "object_base.h"

/* @k10d cls_105a1bec_new @ 0x1044c064
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a1bec; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1bec (vtable 0x105a1bec, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a1bec; returns param_1
 * @end */

cls_1059e2e0 * cls_105a1bec_new(cls_105a1bec *param_1)

{
  if ((param_1 != (cls_105a1bec *)0x0) ||
     (param_1 = (cls_105a1bec *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a1bec/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a1c14/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a1bec_delete @ 0x1044c0a4
 * name: verified (structural evidence: stores vtable 0x105a1bec to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1bec (vtable 0x105a1bec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1bec to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a1bec_delete(cls_105a1bec *param_1,uint param_2)

{
  if (param_1 != (cls_105a1bec *)0x0) {
    param_1->field_0x4 = 0x105a1bec/*ROM*/;
    ((uint32_t *)&((param_1->field_0x8)))[0] = 0x105a1c14/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_1_stub_1044c0e6 @ 0x1044c0e6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after cls_105a1bec_delete 0x1044c0a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1044c0e6(void)

{
  return 1;
}

/* @k10d return_1_stub_1044c0ea @ 0x1044c0ea
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after cls_105a1bec_delete 0x1044c0a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1044c0ea(void)

{
  return 1;
}

/* @k10d empty_stub_1044c0ee @ 0x1044c0ee
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after cls_105a1bec_delete 0x1044c0a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1044c0ee(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d get_or_init_sram_object_1044c0f0 @ 0x1044c0f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t get_or_init_sram_object_1044c0f0(void)

{
  if (iRam8002eff4 == 0) {
    iRam8002eff4 = 1;
    cls_105a1c3c_new((cls_105a1c3c *)0x8002efec/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fe0c/*SDRAM*/);
  }
  return 0x8002efec/*SDRAM*/;
}

/* @k10d init_object_with_heap_subobject @ 0x1044c122
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void init_object_with_heap_subobject(cls_105a1c3c *param_1)

{
  cls_105a1bec *pcVar1;
  int iVar2;
  
  pcVar1 = (cls_105a1bec *)heap_alloc((void *)0x10);
  if (pcVar1 == (cls_105a1bec *)0x0) {
    pcVar1 = (cls_105a1bec *)0x0;
  }
  else {
    cls_105a1bec_new(pcVar1);
  }
  param_1->field_0x4 = (uintptr_t)((void *)pcVar1);
  irq_source_driver_base_register_service((IrqSourceDriverBase *)(&pcVar1->base_1059e2b8),0x88);
  iVar2 = *(int *)(param_1->field_0x4 + 4);
  (((vtbl_entry*)(iVar2))[2].fn)(param_1->field_0x4 + ((vtbl_entry*)(iVar2))[2].adj,0);
  return;
}

/* @k10d invoke_virtual_slot_two_with_zero_1044c174 @ 0x1044c174
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_two_with_zero_1044c174(cls_105a1c3c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x4 + 4);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0x4 + ((vtbl_entry*)(iVar1))[3].adj,0);
  return 1;
}

/* @k10d release_child_and_notify @ 0x1044c192
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 3 and 1 on a child object, then clears the parent's child
 *   pointer.
 * summary:
 *   The function reads a pointer from offset 4 of the input object. If non-null, it
 *   performs a virtual call to slot 3 (offset 0x24) on the child object, then a virtual
 *   call to slot 1 (offset 0xc) with argument 3. Finally, it sets the parent's offset 4 to
 *   0. This pattern suggests a cleanup or detach operation where the child is notified
 *   before the link is severed.
 * @end */

void release_child_and_notify(cls_105a1c3c *param_1)

{
  void *puVar1;
  
  puVar1 = (void *)((uintptr_t)(param_1->field_0x4));
  if (puVar1 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar1 + 4)))[4].fn)((char*)puVar1 + ((vtbl_entry*)(*(int *)((char*)puVar1 + 4)))[4].adj);
  }
  puVar1 = (void *)((uintptr_t)(param_1->field_0x4));
  if (puVar1 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar1 + 4)))[1].fn)((char*)puVar1 + *(short *)(*(int *)((char*)puVar1 + 4) + 8),3);
  }
  param_1->field_0x4 = (uintptr_t)((void *)0x0);
  return;
}

/* @k10d empty_stub_1044c1d8 @ 0x1044c1d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after release_child_and_notify 0x1044c192)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1044c1d8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105a1c3c_new @ 0x1044c1da
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a1c3c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1c3c (vtable 0x105a1c3c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a1c3c; returns param_1
 * @end */

cls_1059e380 * cls_105a1c3c_new(cls_105a1c3c *param_1)

{
  if ((param_1 != (cls_105a1c3c *)0x0) ||
     (param_1 = (cls_105a1c3c *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105a1c3c/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105a1c3c_delete @ 0x1044c214
 * name: verified (structural evidence: stores vtable 0x105a1c3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1c3c (vtable 0x105a1c3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1c3c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a1c3c_delete(cls_105a1c3c *param_1,uint param_2)

{
  void *puVar1;
  
  if (param_1 != (cls_105a1c3c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105a1c3c/*ROM*/);
    puVar1 = (void *)((uintptr_t)(param_1->field_0x4));
    if (puVar1 != 0) {
      (((vtbl_entry*)(*(int *)((char*)puVar1 + 4)))[1].fn)((char*)puVar1 + *(short *)(*(int *)((char*)puVar1 + 4) + 8),3);
    }
    object_base_delete((ObjectBase *)(void *)(&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d alloc_one_byte_if_null_1044c264 @ 0x1044c264
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_one_byte_if_null_1044c264(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_1044c278 @ 0x1044c278
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1044c278(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d set_bit_15_if_check_passes @ 0x1044c290
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 15 of a 16-bit register at 0x40050000 based on param_2, if a status
 *   check returns zero.
 * summary:
 *   Calls check_ram40050004_bits_15_14 to perform a status check. If the check returns 0,
 *   it modifies the 16-bit value at 0x40050000 by clearing bit 15 and setting it if param_2
 *   is non-zero. Returns true if the check passed (returned 0), false otherwise. The
 *   register at 0x40050000 is not listed in the verified memory regions, so its specific
 *   role is unknown.
 * @end */

bool set_bit_15_if_check_passes(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050000 = uRam40050000 & 0x7fff | (ushort)(param_2 != 0) << 0xf;
  }
  return iVar1 == 0;
}

/* @k10d set_bit_11_if_check_passes @ 0x1044c2dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_bit_11_if_check_passes(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050002 = uRam40050002 & 0xf7ff | (ushort)(param_2 != 0) << 0xb;
  }
  return iVar1 == 0;
}

/* @k10d set_bit7_if_gate_zero @ 0x1044c32e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_bit7_if_gate_zero(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050002 = uRam40050002 & 0xff7f | (ushort)(param_2 != 0) << 7;
  }
  return iVar1 == 0;
}

/* @k10d set_bit6_if_gate_ok @ 0x1044c380
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_bit6_if_gate_ok(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050002 = uRam40050002 & 0xffbf | (ushort)(param_2 != 0) << 6;
  }
  return iVar1 == 0;
}

/* @k10d set_bit5_if_check_passes @ 0x1044c3d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_bit5_if_check_passes(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050002 = uRam40050002 & 0xffdf | (ushort)(param_2 != 0) << 5;
  }
  return iVar1 == 0;
}

/* @k10d set_bit4_if_check_passes @ 0x1044c420
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_bit4_if_check_passes(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050002 = uRam40050002 & 0xffef | (ushort)(param_2 != 0) << 4;
  }
  return iVar1 == 0;
}

/* @k10d check_ram40050004_bits_15_14 @ 0x1044c496
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_ram40050004_bits_15_14(void)

{
  return uRam40050004 >> 0xe == 3;
}

/* @k10d set_bit_15_if_gate_clear @ 0x1044c78a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 15 of uRam40050040 based on param_2 when a gate function returns
 *   zero.
 * summary:
 *   Calls check_ram40050004_bits_15_14 as a gate; if it returns 0, updates bit 15 of
 *   uRam40050040 to reflect whether param_2 is zero. Returns true when the gate is clear
 *   (iVar1 == 0). The role of uRam40050040 and check_ram40050004_bits_15_14 is not
 *   determinable from the pseudocode alone.
 * @end */

bool set_bit_15_if_gate_clear(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050040 = uRam40050040 & 0x7fff | (ushort)(param_2 == 0) << 0xf;
  }
  return iVar1 == 0;
}

/* @k10d set_low_twelve_bits_if_flag_clear @ 0x1044c7d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_low_twelve_bits_if_flag_clear(uint32_t param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050040 = uRam40050040 & 0xf000 | param_2 & 0xfff;
  }
  return iVar1 == 0;
}

/* @k10d update_ram_40050042_low_bits @ 0x1044c81a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Merges the lower 12 bits of param_2 into RAM 0x40050042 if a status check passes.
 * summary:
 *   Calls check_ram40050004_bits_15_14 to check a condition. If the result is zero, it
 *   performs a read-modify-write on the global uRam40050042, preserving the upper 4 bits
 *   and replacing the lower 12 bits with the value from param_2 (masked with 0xffe).
 *   Returns true if the initial check passed.
 * @end */

bool update_ram_40050042_low_bits(uint32_t param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050042 = uRam40050042 & 0xf000 | param_2 & 0xffe;
  }
  return iVar1 == 0;
}

/* @k10d set_bit8_if_check_passes @ 0x1044c864
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_bit8_if_check_passes(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050044 = uRam40050044 & 0xfeff | (ushort)(param_2 != 0) << 8;
  }
  return iVar1 == 0;
}

/* @k10d set_low_five_bits_if_flag_clear @ 0x1044c8b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_low_five_bits_if_flag_clear(uint32_t param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = check_ram40050004_bits_15_14();
  if (iVar1 == 0) {
    uRam40050044 = uRam40050044 & 0xffe0 | param_2 & 0x1f;
  }
  return iVar1 == 0;
}

/* @k10d set_low_byte_if_flag_zero @ 0x1044c8f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t set_low_byte_if_flag_zero(uint32_t param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = check_ram40050004_bits_15_14();
  if ((iVar1 == 0) && (param_2 != 0)) {
    uRam40050046 = uRam40050046 & 0xff00 | (ushort)param_2 & 0xff;
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d cls_105a1c6c_delete @ 0x1044ce46
 * name: verified (structural evidence: stores vtable 0x105a1c6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1c6c (vtable 0x105a1c6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1c6c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a1c6c_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x105a1c6c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a1ddc/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1044ce88 @ 0x1044ce88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1044ce88(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x105a1e04/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
