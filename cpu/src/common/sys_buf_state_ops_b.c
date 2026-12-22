/*
 * SysBufStateOpsB (56 system buffer state helpers from 251_, VA 0x104e1578..0x104e32e6)
 * Consolidated from 251_buffer_state_manager (56 functions).
 * VA range: 0x104e1578..0x104e32e6.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sys_buf_state_ops_b.h"
#include "sys_buf_state_ops_a.h"
#include "settings_mgr_275.h"
#include "camera_model_info.h"
#include "rom_product_info.h"
#include "settings_handle_mgr.h"
#include "shooting_param_mgr.h"
#include "event_queue_mgr_285.h"
#include "img_proc_subsys_mgr.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "shooting_ctrl_ops_b.h"
#include "state_buf_ops_b.h"
#include "event_node_ops_a.h"

/* @k10d copy_field_and_clear_offset @ 0x104e1578
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies the 4-byte value at offset 0xc into offset 8 and zeroes the 4-byte field at
 *   offset 0x14 of the object.
 * summary:
 *   Takes a pointer in param_1 and performs two simple 32-bit writes: it duplicates the
 *   word at param_1+0xc into param_1+8, then sets param_1+0x14 to zero. No callees or MMIO
 *   accesses are present, so the operation is a pure in-memory struct field update. The
 *   specific meaning of the fields is not determinable from the code alone.
 * @end */

__attribute__((noinline, noipa)) void copy_field_and_clear_offset(int param_1)

{
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(param_1 + 0xc);
  return;
}

/* @k10d cls_105bdba0_new @ 0x104e158a
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105bdba0; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bdba0 (vtable 0x105bdba0, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105bdba0; returns param_1
 * @end */

int cls_105bdba0_new(cls_105bdba0 *param_1)

{
  if ((param_1 != (cls_105bdba0 *)0x0) ||
     (param_1 = (cls_105bdba0 *)heap_alloc((void *)0x18), param_1 != (cls_105bdba0 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uint32_t)((void *)0x105bdba0/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105bdba0_delete @ 0x104e15c0
 * name: verified (structural evidence: stores vtable 0x105bdba0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bdba0 (vtable 0x105bdba0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bdba0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bdba0_delete(cls_105bdba0 *param_1,uint param_2)

{
  if (param_1 != (cls_105bdba0 *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105bdba0/*ROM*/);
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_state_and_flags @ 0x104e15f8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two setup routines and setting a field to 6.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls two unnamed
 *   initialization functions, release_object_members and validate_sequence_counter, passing
 *   the object pointer to both. It then writes the value 6 to the memory location at offset
 *   0x34 from the pointer stored in param_1[1]. Finally, it returns 1. The specific roles
 *   of the callees and the meaning of the field at offset 0x34 are not determinable from
 *   the provided information.
 * @end */

__attribute__((noinline, noipa)) uint32_t init_object_state_and_flags(cls_105bdba0 *param_1)

{
  release_object_members(&param_1->base_105bbbb4);
  validate_sequence_counter(&param_1->base_105bbbb4);
  *(uint32_t *)(param_1->field_0x4 + 0x34) = 6;
  return 1;
}

/* @k10d FUN_104e1622 @ 0x104e1622
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 251_buffer_state_manager (address-natural: after init_object_state_and_flags 0x104e15f8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104e1622(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (0 < param_3) {
    do {
      iVar2 = uVar1 * 2;
      *(uint8_t *)(iVar2 + param_2) = *(uint8_t *)(param_1 + uVar1);
      uVar1 = uVar1 + 1 & 0xff;
      *(uint8_t *)(iVar2 + param_2 + 1) = 0;
    } while ((int)uVar1 < param_3);
  }
  param_3 = param_3 * 2;
  *(uint8_t *)(param_2 + param_3) = 0;
  *(uint8_t *)(param_2 + param_3 + 1) = 0;
  return param_3 + 2;
}

/* @k10d FUN_104e1658 @ 0x104e1658
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 251_buffer_state_manager (address-natural: after init_object_state_and_flags 0x104e15f8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104e1658(int param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = 0;
  if (0 < param_3) {
    do {
      *(uint8_t *)(param_2 + uVar1) = *(uint8_t *)(param_1 + uVar1 * 2);
      uVar1 = uVar1 + 1 & 0xff;
    } while ((int)uVar1 < param_3);
  }
  *(uint8_t *)(param_2 + param_3) = 0;
  return param_3;
}

/* @k10d extract_two_byte_fields @ 0x104e167c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two 8-bit fields from param_1 and stores them in param_2 via helper calls.
 * summary:
 *   The function computes the first byte as (param_1 / 10) & 0xff and the second as
 *   (param_1 % 10) & 0xff. It calls format_string_to_buffer_10545140 twice with these
 *   values and fixed addresses (0x105bdbc0 and 0x105bdbc4) to retrieve results, storing
 *   them in param_2[0] and param_2[1]. The exact role of format_string_to_buffer_10545140
 *   is unknown, but the mechanical operation is decomposing an integer into two decimal
 *   digits.
 * @end */

void extract_two_byte_fields(int param_1,uint8_t *param_2,uint32_t param_3,void *param_4)

{
  void *pvVar1;
  uint8_t uStack_9;
  
  pvVar1 = (void *)(param_1 / 10 & 0xff);
  format_string_to_buffer_10545140(&uStack_9,(char *)0x105bdbc0/*ROM*/,pvVar1,param_4);
  *param_2 = uStack_9;
  format_string_to_buffer_10545140(&uStack_9,(char *)0x105bdbc4/*ROM*/,(char *)(param_1 + (int)pvVar1 * -10 & 0xff),param_4);
  param_2[1] = uStack_9;
  return;
}

/* @k10d copy_bytes_forward @ 0x104e171c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void copy_bytes_forward(void *param_1_p,void *param_2_p,uint param_3)

{
  uint8_t *param_1 = param_1_p;
  uint8_t *param_2 = param_2_p;
  int iVar1;
  
  if (param_3 < 2) {
    if (param_3 == 1) {
      *param_2 = *param_1;
    }
  }
  else {
    iVar1 = 0;
    do {
      param_3 = param_3 - 1;
      param_2[param_3] = param_1[iVar1]; /* NOLINT(clang-analyzer-core.uninitialized.Assign) -- RegionStore FP: caller serialize_and_send_object initializes all 4 bytes via 32-bit store to frame_.auStack_14[1], which the analyzer cannot split into uint8_t reads */
      iVar1 = iVar1 + 1;
    } while (param_3 != 0);
  }
  return;
}

/* @k10d cls_105bde1c_new @ 0x104e173e
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105bde1c; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bde1c (vtable 0x105bde1c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105bde1c; returns param_1
 * @end */

int cls_105bde1c_new(cls_105bde1c *param_1)

{
  if ((param_1 != (cls_105bde1c *)0x0) ||
     (param_1 = (cls_105bde1c *)heap_alloc((void *)0x24), param_1 != (cls_105bde1c *)0x0)) {
    cls_105bd93c_new((cls_105bd93c *)param_1);
    param_1->field_0x8 = (uint32_t)&DAT_105bde1c/*ROM*/;
    param_1->field_0xc = 0;
    param_1->field_0x20 = (uint32_t)(void *)0x0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = (uint32_t)(void *)0x0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105bde1c_delete @ 0x104e1790
 * name: verified (structural evidence: stores vtable 0x105bde1c to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bde1c (vtable 0x105bde1c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bde1c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bde1c_delete(cls_105bde1c *param_1,uint param_2)

{
  if (param_1 != (cls_105bde1c *)0x0) {
    param_1->field_0x8 = (uintptr_t)(&DAT_105bde1c/*ROM*/);
    cls_105bd93c_delete((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_on_object_104e17c8 @ 0x104e17c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function using the first argument as its parameter.
 * summary:
 *   This function is a thin wrapper that passes its sole argument directly to
 *   copy_field_and_clear_offset and returns. It is identified as a virtual method shared by
 *   four vtable slots, likely serving as a default or inherited implementation. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

void call_single_helper_on_object_104e17c8(cls_10621600 *param_1)

{
  copy_field_and_clear_offset(param_1->field_0x0);
  return;
}

/* @k10d serialize_and_send_object @ 0x104e17d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

void serialize_and_send_object(cls_10621600 *param_1)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_34[4];
    uint8_t auStack_30[2];
    uint8_t auStack_2e[2];
    uint8_t auStack_2c[4];
    uint8_t auStack_28[20];
    uint32_t auStack_14[2];
    uint8_t pad_0_[2];
    uint16_t uStack_a;
  } frame_;
  frame_.auStack_14[0] = 0xffffffff;
  frame_.uStack_a = 4;
  param_1->field_0x10 = 0;
  param_1->field_0x14 = (uintptr_t)((void *)0x0);
  param_1->field_0x18 = 0;
  param_1->field_0x1c = 0;
  (((vtbl_entry*)(param_1->field_0x8))[4].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x8))[4].adj);
  (*(int *)&frame_.auStack_14[1]) = (int)param_1->field_0x20 * 4 + 0xc;
  copy_bytes_forward((int *)&frame_.auStack_14[1],frame_.auStack_34,4);
  copy_bytes_forward(&frame_.uStack_a,frame_.auStack_30,2);
  copy_bytes_forward(&param_1->field_0xc,frame_.auStack_2e,2);
  copy_bytes_forward(&frame_.auStack_14[0],frame_.auStack_2c,4);
  iVar2 = 0;
  if (0 < (int)param_1->field_0x20) {
    iVar1 = 0;
    do {
      copy_bytes_forward((uint8_t *)((int)&param_1->field_0x10 + iVar1),(uint8_t *)(frame_.auStack_28 + iVar1),(uint)(4));
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 4;
    } while (iVar2 < (int)param_1->field_0x20);
  }
  iVar2 = bounded_byte_copy((uint *)(param_1->field_0x0),(void *)(frame_.auStack_34),(int)param_1->field_0x20 * 4 + 0xc,(int)(0));
  if (iVar2 == 1) {
    invoke_virtual_slot_5_104e18cc(param_1,(*(int *)&frame_.auStack_14[1]));
  }
  return;
}

/* @k10d invoke_virtual_slot_5_104e18cc @ 0x104e18cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_slot_5_104e18cc(cls_10621600 *_self_p1,uint32_t param_2)

{
  int *param_1 = (int *)(void *)_self_p1;
  int iVar1;
  
  iVar1 = *(int *)param_1[1];
  (((vtbl_entry*)(iVar1))[5].fn)
            (param_1[1] + (int)((vtbl_entry*)(iVar1))[5].adj,*(uint32_t *)(*param_1 + 8),param_2);
  return;
}

/* @k10d FUN_104e18ee @ 0x104e18ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after invoke_virtual_slot_5_104e18cc 0x104e18cc)
 * purpose:
 *   Reached from the candidate only through 4 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e18ee(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  return 1;
}

/* @k10d cls_105be0a0_new @ 0x104e18f8
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105be0a0; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105be0a0 (vtable 0x105be0a0, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105be0a0; returns param_1
 * @end */

int cls_105be0a0_new(cls_105be0a0 *param_1)

{
  if ((param_1 != (cls_105be0a0 *)0x0) ||
     (param_1 = (cls_105be0a0 *)heap_alloc((void *)0x18), param_1 != (cls_105be0a0 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105be0a0/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105be0a0_delete @ 0x104e192e
 * name: verified (structural evidence: stores vtable 0x105be0a0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105be0a0 (vtable 0x105be0a0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105be0a0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105be0a0_delete(cls_105be0a0 *param_1,uint param_2)

{
  if (param_1 != (cls_105be0a0 *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105be0a0/*ROM*/);
    if (iRam80010a40 != 0) {
      heap_free_2((cls_105c0074 *)iRam80010a40);
    }
    if (iRam80010a44 != 0) {
      heap_free_2((cls_105c0074 *)iRam80010a44);
    }
    if (iRam80010a48 != 0) {
      heap_free_2((cls_105c0074 *)iRam80010a48);
    }
    if (iRam80010a4c != 0) {
      heap_free_2((cls_105c0074 *)iRam80010a4c);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_event_with_state_update @ 0x104e19ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event object by calling a helper, conditionally updating a global counter,
 *   and dispatching a result via a callee.
 * summary:
 *   The function takes an object pointer, calls release_object_members, then checks two
 *   fields at offsets 8 and 0xc against a global counter _DAT_80010908. If conditions are
 *   met, it calls initialize_linked_struct_fields with argument 0x2004 and resets the
 *   counter. It then calls serialize_variable_length_record to get a value, passes it to
 *   dispatch_virtual_slot_two_104df936 with flags 0x1001, sets a field at offset 0x48 to 3,
 *   and returns 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_event_with_state_update(cls_105be0a0 *param_1)

{
  int iVar1;
  int iVar2;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar2 = _DAT_80010908/*SDRAM*/;
  if (((*(int *)(param_1->field_0x0 + 8) != 0) &&
      (iVar1 = *(int *)(param_1->field_0x0 + 0xc), iVar1 != 0)) &&
     (iVar2 = _DAT_80010908/*SDRAM*/ + 1, iVar1 != (int)(_DAT_80010908/*SDRAM*/ + 1))) {
    initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2004);
    iVar2 = _DAT_80010908/*SDRAM*/;
  }
  _DAT_80010908/*SDRAM*/ = iVar2;
  iVar2 = serialize_variable_length_record(param_1);
  dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1001,iVar2);
  *(uint32_t *)(param_1->field_0x10 + 0x48) = 3;
  return 1;
}

/* @k10d build_three_buffer_struct @ 0x104e1a16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

void build_three_buffer_struct(uint32_t param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  uint8_t *puVar3;
  uint8_t *puVar4;
  uint8_t *puVar5;
  uint8_t *puVar6;
  ushort *puVar7;
  byte *pbVar8;
  void *pvVar9;
  uint uVar10;
  uint8_t uStack_9;
  
  iVar1 = read_byte_from_table_104e1efa(param_2,0);
  iVar1 = iVar1 + 1;
  iVar2 = read_byte_from_table_104e1efa(param_2,2);
  iVar2 = iVar2 + 1;
  puVar3 = (uint8_t *)heap_alloc_2(iVar1 * 2 + 1);
  puVar4 = (uint8_t *)heap_alloc_2(iVar2 * 2 + 1);
  puVar5 = (uint8_t *)heap_alloc_2(0xb);
  puVar6 = (uint8_t *)heap_alloc_2(1);
  *puVar3 = (char)iVar1;
  *puVar4 = (char)iVar2;
  *puVar5 = 4;
  *puVar6 = 0;
  fill_byte_array(puVar3 + 1,0,iVar1 * 2);
  fill_byte_array(puVar4 + 1,0,iVar2 * 2);
  puVar5[1] = 0;
  puVar5[2] = 0;
  puVar5[3] = 0;
  puVar5[4] = 0;
  puVar5[5] = 0;
  puVar5[6] = 0;
  puVar5[7] = 0;
  puVar5[8] = 0;
  puVar5[9] = 0;
  puVar5[10] = 0;
  puVar7 = (ushort *)heap_alloc_2(iVar1 * 2);
  pbVar8 = (byte *)read_nested_pointer_field(param_2,0);
  pvVar9 = (void *)(uintptr_t)read_byte_from_table_104e1efa(param_2,0);
  copy_byte_array_with_optional_transform(puVar7,pbVar8,pvVar9,0);
  iVar1 = read_byte_from_table_104e1efa(param_2,0);
  iVar1 = iVar1 * 2;
  while (iVar1 != 0) {
    iVar1 = iVar1 + -1;
    (puVar3 + 1)[iVar1] = *(uint8_t *)(iVar1 + (int)puVar7);
  }
  heap_free_2((void *)puVar7);
  puVar7 = (ushort *)heap_alloc_2(iVar2 * 2);
  pbVar8 = (byte *)read_nested_pointer_field(param_2,2);
  pvVar9 = (void *)(uintptr_t)read_byte_from_table_104e1efa(param_2,2);
  copy_byte_array_with_optional_transform(puVar7,pbVar8,pvVar9,0);
  iVar1 = read_byte_from_table_104e1efa(param_2,2);
  iVar1 = iVar1 * 2;
  while (iVar1 != 0) {
    iVar1 = iVar1 + -1;
    (puVar4 + 1)[iVar1] = *(uint8_t *)(iVar1 + (int)puVar7);
  }
  heap_free_2((void *)puVar7);
  puVar7 = (ushort *)heap_alloc_2(10);
  pbVar8 = (byte *)heap_alloc_2(6);
  camera_model_info_new((int)&uStack_9);
  uVar10 = rom_info_get_dcf_version((uint32_t)(&uStack_9));
  format_string_to_buffer_10545140(pbVar8,(char *)0x105be0c0/*ROM*/,(void *)((int)uVar10 >> 8),(void *)(uVar10 & 0xff));
  copy_byte_array_with_optional_transform(puVar7,pbVar8,(void *)0x4,0);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -1;
    puVar5[iVar1] = *(uint8_t *)(iVar2 + (int)puVar7);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  heap_free_2((void *)pbVar8);
  heap_free_2((void *)puVar7);
  puRam80010a40 = puVar3;
  puRam80010a44 = puVar4;
  puRam80010a48 = puVar5;
  puRam80010a4c = puVar6;
  camera_model_info_delete(&uStack_9,2);
  return;
}

/* @k10d serialize_variable_length_record @ 0x104e1c20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Serializes a structured record from SDRAM into a stream using length-prefixed fields.
 * summary:
 *   The function reads a series of fixed and variable-length fields from SDRAM (starting at
 *   0x80010a00) and writes them sequentially to a destination object via
 *   copy_bytes_if_flag_set and bounded_byte_copy. It handles variable-length arrays by
 *   reading a count from SDRAM and then iterating to write each element. The final return
 *   value appears to be the total number of bytes or units written to the stream.
 * @end */

__attribute__((noinline, noipa)) int serialize_variable_length_record(void *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint16_t uStack_a;
  
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a00/*SDRAM*/,2,0xc);
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a04/*SDRAM*/,4,0xe);
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a08/*SDRAM*/,2,0x12);
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a0c/*SDRAM*/,1,0x14);
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a14/*SDRAM*/,2,0x15);
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a18/*SDRAM*/,4,0x17);
  uVar3 = 0;
  iVar1 = 0x1b;
  if (uRam80010a18 != 0) {
    iVar2 = 0;
    do {
      uStack_a = *(uint16_t *)(iVar2 + -0x7ffef62c);
      copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),&uStack_a,2,iVar1);
      iVar2 = iVar2 + 2;
      uVar3 = uVar3 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar3 < uRam80010a18);
  }
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a20/*SDRAM*/,4,iVar1);
  uVar3 = 0;
  iVar1 = iVar1 + 4;
  if (uRam80010a20 != 0) {
    iVar2 = 0;
    do {
      copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(char *)(iVar2 + -0x7ffef60e),2,iVar1);
      iVar2 = iVar2 + 2;
      uVar3 = uVar3 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar3 < uRam80010a20);
  }
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a28/*SDRAM*/,4,iVar1);
  uVar3 = 0;
  iVar1 = iVar1 + 4;
  if (uRam80010a28 != 0) {
    iVar2 = 0;
    do {
      copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(char *)(iVar2 + -0x7ffef60a),2,iVar1);
      iVar2 = iVar2 + 2;
      uVar3 = uVar3 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar3 < uRam80010a28);
  }
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a30/*SDRAM*/,4,iVar1);
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(void *)0x80010a38/*SDRAM*/,4,iVar1 + 4);
  uVar3 = 0;
  iVar1 = iVar1 + 8;
  if (uRam80010a38 != 0) {
    iVar2 = 0;
    do {
      copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),(char *)(iVar2 + -0x7ffef608),2,iVar1);
      iVar2 = iVar2 + 2;
      uVar3 = uVar3 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar3 < uRam80010a38);
  }
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),pbRam80010a40,1,iVar1);
  bounded_byte_copy(*(uint **)((int)param_1 + 0xc),pbRam80010a40 + 1,(uint)*pbRam80010a40 << 1,iVar1 + 1)
  ;
  iVar1 = iVar1 + 1 + (uint)*pbRam80010a40 * 2;
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),pbRam80010a44,1,iVar1);
  iVar1 = iVar1 + 1;
  bounded_byte_copy(*(uint **)((int)param_1 + 0xc),pbRam80010a44 + 1,(uint)*pbRam80010a44 << 1,iVar1);
  iVar1 = iVar1 + (uint)*pbRam80010a44 * 2;
  copy_bytes_if_flag_set(*(int *)((int)param_1 + 0xc),pbRam80010a48,1,iVar1);
  iVar1 = iVar1 + 1;
  bounded_byte_copy(*(uint **)((int)param_1 + 0xc),pbRam80010a48 + 1,(uint)*pbRam80010a48 << 1,iVar1);
  iVar1 = iVar1 + (uint)*pbRam80010a48 * 2;
  copy_bytes_if_flag_set((int)(*(int *)((int)param_1 + 0xc)),(void *)(pvRam80010a4c),(int)(1),(int)(iVar1));
  return iVar1 + 1;
}

/* @k10d read_byte_from_table_104e1efa @ 0x104e1efa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint8_t read_byte_from_table_104e1efa(int param_1,int param_2)

{
  return **(uint8_t **)(*(int *)(param_1 + 4) + param_2 * 4);
}

/* @k10d read_nested_pointer_field @ 0x104e1f06
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer chain to return a 32-bit value at offset 4 of a nested
 *   structure.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). It reads a pointer
 *   from param_1+4, adds param_2*4 to it, dereferences that to get another pointer, and
 *   finally returns the 32-bit value at offset 4 of that final structure. No callees are
 *   present, and the specific data structures involved are not identifiable from the
 *   pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t read_nested_pointer_field(int param_1,int param_2)

{
  return *(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + param_2 * 4) + 4);
}

/* @k10d cls_105be3a8_new @ 0x104e1f16
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105be3a8; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105be3a8 (vtable 0x105be3a8, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105be3a8; returns param_1
 * @end */

int cls_105be3a8_new(cls_105be3a8 *param_1)

{
  if ((param_1 != (cls_105be3a8 *)0x0) ||
     (param_1 = (cls_105be3a8 *)heap_alloc((void *)0x18), param_1 != (cls_105be3a8 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105be3a8/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105be3a8_delete @ 0x104e1f4c
 * name: verified (structural evidence: stores vtable 0x105be3a8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105be3a8 (vtable 0x105be3a8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105be3a8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105be3a8_delete(cls_105be3a8 *param_1,uint param_2)

{
  if (param_1 != (cls_105be3a8 *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105be3a8/*ROM*/);
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_method_by_id @ 0x104e1f84
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual method call on an object based on an ID retrieved from the
 *   object's state.
 * summary:
 *   The function calls release_object_members and validate_sequence_counter on the input
 *   object, then retrieves an ID via get_field_at_offset_0x18. It branches on this ID
 *   (e.g., 0x3002, 0x3001, 0x3801) to invoke specific function pointers stored in the
 *   object or global vtable-like structures. On success, it updates fields at offsets 0xc
 *   and 0x30 of a sub-object and returns 1; otherwise, it calls
 *   initialize_linked_struct_fields with an error code and returns 9.
 * @end */

uint32_t dispatch_virtual_method_by_id(cls_105be3a8 *param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint32_t uVar5;
  
  bVar1 = false;
  release_object_members(&param_1->base_105bbbb4);
  iVar2 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar2 == 0) {
    return 9;
  }
  uVar3 = get_field_at_offset_0x18(param_1->field_0x0);
  if (uVar3 == 0x3002) {
    iVar2 = 1;
LAB_104e204e:
    FUN_104e0e6c((int)(param_1->field_0x4), (uint32_t)(iVar2));
    bVar1 = true;
  }
  else {
    if (uVar3 < 0x3003) {
      if (uVar3 == 0) {
        iVar2 = FUN_104e048a((int)(param_1->field_0x0));
        if (iVar2 == 0) {
          iVar2 = FUN_104e4b88((int)(param_1->field_0x8));
          if (iVar2 != 0) {
            iVar2 = iVar2 + -1;
          }
        }
        else {
          iVar2 = FUN_104e048a((int)(param_1->field_0x0));
          if (iVar2 == -1) {
            iVar2 = 100;
          }
          iVar2 = FUN_104e4b8e((int)(param_1->field_0x8), (int)(iVar2));
        }
        goto LAB_104e204e;
      }
      if (uVar3 == 0x3001) goto LAB_104e205c;
LAB_104e2062:
      uVar5 = 0x200b;
    }
    else {
      if (uVar3 != 0x3006) {
        if (uVar3 == 0x3801) {
          iVar4 = FUN_104e4b88((int)(param_1->field_0x8));
          iVar2 = FUN_104e4bc4((int)(param_1->field_0x8));
          iVar2 = (iVar4 + -1) - iVar2;
          goto LAB_104e204e;
        }
        if (uVar3 != 0xffffffff) goto LAB_104e2062;
      }
LAB_104e205c:
      uVar5 = 0x2014;
    }
    initialize_linked_struct_fields(&param_1->base_105bbbb4,uVar5);
  }
  uVar5 = 1;
  if (bVar1) {
    *(uint32_t *)(param_1->field_0x4 + 0xc) = 0xc;
    *(uint32_t *)(param_1->field_0x4 + 0x30) = 1;
  }
  else {
    uVar5 = 9;
  }
  return uVar5;
}

/* @k10d cls_105be63c_new @ 0x104e2094
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105be63c; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105be63c (vtable 0x105be63c, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105be63c; returns param_1
 * @end */

int cls_105be63c_new(cls_105be63c *param_1)

{
  void *pvVar1;
  
  if ((param_1 != (cls_105be63c *)0x0) ||
     (param_1 = (cls_105be63c *)heap_alloc((void *)0x20), param_1 != (cls_105be63c *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    param_1->field_0x14 = (uintptr_t)((void *)0x105be63c/*ROM*/);
    param_1->field_0x18 = (uintptr_t)((void *)0x0);
    param_1->field_0x1c = 0;
    pvVar1 = (void *)heap_alloc((void *)0x2f4);
    if (pvVar1 == 0) {
      pvVar1 = (void *)0x0;
    }
    else {
      init_0x2f4_byte_object(pvVar1);
    }
    param_1->field_0x18 = (uintptr_t)(pvVar1);
  }
  return (int)param_1;
}

/* @k10d cls_105be63c_delete @ 0x104e20fa
 * name: verified (structural evidence: stores vtable 0x105be63c to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105be63c (vtable 0x105be63c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105be63c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105be63c_delete(cls_105be63c *param_1,uint param_2)

{
  if (param_1 != (cls_105be63c *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105be63c/*ROM*/);
    if (param_1->field_0x18 != 0) {
      heap_free((void *)param_1->field_0x18);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d process_event_and_update_state_104e2142 @ 0x104e2142
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event object, updates internal state fields, and returns a status code.
 * summary:
 *   The function calls an initialization or reset routine on the object, then checks a
 *   status via validate_sequence_counter. If the status is non-zero, it retrieves a value
 *   from get_object_field_at_offset_0x14 and calls dispatch_param_by_index_104e4d00 with
 *   parameters from the object. Depending on the result, it either logs an error (0x2009)
 *   or updates multiple fields in the object and related structures (param_1[1],
 *   param_1[4], param_1[6], param_1[7]). It returns 0, 1, or 2 based on the outcome and a
 *   specific value (0x3801) read from param_1[6].
 * @end */

uint32_t process_event_and_update_state_104e2142(cls_105be63c *param_1)

{
  short sVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar2 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar2 == 0) {
    uVar3 = 9;
  }
  else {
    uVar3 = get_object_field_at_offset_0x14(param_1->field_0x0);
    iVar4 = param_1->field_0x10;
    iVar2 = dispatch_param_by_index_104e4d00(param_1->field_0x8,uVar3,param_1->field_0x18);
    if (iVar2 == 0) {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
      uVar3 = 9;
    }
    else {
      *(uint32_t *)(param_1->field_0x4 + 0x34) = 4;
      dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1009,*(int *)((int)param_1->field_0x18 + 0x2c0) + 0xc);
      *(uint32_t *)(iVar4 + 0x28) = uVar3;
      sVar1 = *(short *)((int)param_1->field_0x18 + 700);
      advance_state_machine((int *)(param_1->field_0x1c),(int)(uVar3));
      *(uint32_t *)(param_1->field_0x4 + 0x34) = 4;
      *(uint32_t *)(param_1->field_0x4 + 0x38) = uVar3;
      uVar3 = 0;
      if (sVar1 != 0x3801) {
        uVar3 = 2;
      }
      *(uint32_t *)(iVar4 + 0x48) = uVar3;
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d cls_105be9a0_new @ 0x104e2208
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105be9a0; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105be9a0 (vtable 0x105be9a0, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105be9a0; returns param_1
 * @end */

int cls_105be9a0_new(cls_105be9a0 *param_1)

{
  if ((param_1 != (cls_105be9a0 *)0x0) ||
     (param_1 = (cls_105be9a0 *)heap_alloc((void *)0x18), param_1 != (cls_105be9a0 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105be9a0/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105be9a0_delete @ 0x104e223e
 * name: verified (structural evidence: stores vtable 0x105be9a0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105be9a0 (vtable 0x105be9a0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105be9a0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105be9a0_delete(cls_105be9a0 *param_1,uint param_2)

{
  if (param_1 != (cls_105be9a0 *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105be9a0/*ROM*/);
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d allocate_and_fill_buffer_104e2276 @ 0x104e2276
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer of size determined by a parameter, fills it via helper calls, and
 *   updates object state.
 * summary:
 *   The function checks a status via validate_sequence_counter. If non-zero, it calculates
 *   a size (aiStack_14[0] * 4), allocates memory using heap_alloc_2, and calls
 *   query_object_array_for_value or iterate_vtable_entries_104e506e to populate the buffer.
 *   It then updates the object's state via dispatch_virtual_slot_two_104df936 and
 *   copy_row_blocks_to_buffer. Returns a status code (1 or 9).
 * @end */

/* WARNING: Type propagation algorithm not settling */

uint32_t allocate_and_fill_buffer_104e2276(cls_105be9a0 *param_1)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[1];
    uint8_t pad_0_[16];
    uint32_t uStack_18;
    int aiStack_14[3];
  } frame_;
  piVar6 = (int *)frame_.auStack_2c;
  frame_.aiStack_14[0] = 0;
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar1 == 0) {
    frame_.uStack_18 = 9;
  }
  else {
    *(uint32_t *)(param_1->field_0x10 + 0x48) = 3;
    iVar1 = get_object_field_at_offset_0x14(param_1->field_0x0);
    if ((iVar1 == 0x10001) || (iVar1 = get_object_field_at_offset_0x14(param_1->field_0x0), iVar1 == -1)) {
      uVar4 = 0x2001;
    }
    else {
      uVar4 = 0x2008;
    }
    initialize_linked_struct_fields(&param_1->base_105bbbb4,uVar4);
    iVar1 = get_field_at_offset_0x18(param_1->field_0x0);
    if (iVar1 == 0x3002) {
      frame_.aiStack_14[0] = 1;
    }
    else if (iVar1 == 0) {
      iVar1 = FUN_104e048a((int)(param_1->field_0x0));
      if (iVar1 == 0) {
        frame_.aiStack_14[0] = FUN_104e4b88((int)(param_1->field_0x8));
      }
      else {
        iVar1 = FUN_104e048a((int)(param_1->field_0x0));
        if (iVar1 == -1) {
          iVar1 = 100;
        }
        frame_.aiStack_14[0] = FUN_104e4b8e((int)(param_1->field_0x8), (int)(iVar1));
      }
    }
    else {
      if (iVar1 != 0x3801) {
        initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2014);
        return 9;
      }
      frame_.aiStack_14[0] = FUN_104e4b88((int)(param_1->field_0x8));
      iVar1 = FUN_104e4bc4((int)(param_1->field_0x8));
      frame_.aiStack_14[0] = frame_.aiStack_14[0] - iVar1;
    }
    uVar5 = frame_.aiStack_14[0] * 4;
    frame_.uStack_18 = 1;
    iVar1 = get_field_at_offset_0x18(param_1->field_0x0);
    if (iVar1 == 0x3002) {
      dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1007,frame_.aiStack_14[0] * 4 + 0x10);
      copy_bytes_if_flag_set(param_1->field_0xc,frame_.aiStack_14,4,0xc);
      frame_.aiStack_14[1] = 1;
      puVar2 = (uint *)param_1->field_0xc;
      *piVar6 = 1;
      copy_row_blocks_to_buffer(puVar2,(int)(frame_.aiStack_14 + 1),0x10,4,*piVar6);
      frame_.uStack_18 = 1;
    }
    else {
      frame_.aiStack_14[2] = 0;
      iVar1 = heap_alloc_2(uVar5 + 4);
      iVar3 = FUN_104e048a((int)(param_1->field_0x0));
      if (iVar3 == 0) {
        iVar3 = param_1->field_0x8;
        *piVar6 = 0;
        iVar3 = query_object_array_for_value(iVar3,iVar1,uVar5,frame_.aiStack_14 + 2,*piVar6);
      }
      else {
        iVar3 = FUN_104e048a((int)(param_1->field_0x0));
        if (iVar3 == -1) {
          iVar3 = 100;
        }
        iVar3 = iterate_vtable_entries_104e506e(param_1->field_0x8,iVar1,uVar5,iVar3);
      }
      if (iVar3 == 0) {
        initialize_linked_struct_fields(&param_1->base_105bbbb4,0x201d);
        frame_.uStack_18 = 9;
      }
      else {
        frame_.aiStack_14[0] = frame_.aiStack_14[0] - frame_.aiStack_14[2];
        dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1007,frame_.aiStack_14[0] * 4 + 0x10);
        copy_bytes_if_flag_set(param_1->field_0xc,frame_.aiStack_14,4,0xc);
        puVar2 = (uint *)param_1->field_0xc;
        *piVar6 = frame_.aiStack_14[0];
        copy_row_blocks_to_buffer(puVar2,iVar1,0x10,4,*piVar6);
      }
      if (iVar1 != 0) {
        heap_free_2((cls_105c0074 *)iVar1);
      }
    }
  }
  return frame_.uStack_18;
}

/* @k10d cls_105bec34_new @ 0x104e24b8
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105bec34; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bec34 (vtable 0x105bec34, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105bec34; returns param_1
 * @end */

int cls_105bec34_new(cls_105bec34 *param_1)

{
  void *pvVar1;
  
  if ((param_1 != (cls_105bec34 *)0x0) ||
     (param_1 = (cls_105bec34 *)heap_alloc((void *)0x20), param_1 != (cls_105bec34 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    param_1->field_0x14 = (uintptr_t)((void *)0x105bec34/*ROM*/);
    param_1->field_0x18 = (uintptr_t)((void *)0x0);
    param_1->field_0x1c = 0;
    pvVar1 = (void *)heap_alloc((void *)0x2f4);
    if (pvVar1 == 0) {
      pvVar1 = (void *)0x0;
    }
    else {
      init_0x2f4_byte_object(pvVar1);
    }
    param_1->field_0x18 = (uintptr_t)(pvVar1);
  }
  return (int)param_1;
}

/* @k10d cls_105bec34_delete @ 0x104e251e
 * name: verified (structural evidence: stores vtable 0x105bec34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bec34 (vtable 0x105bec34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bec34 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bec34_delete(cls_105bec34 *param_1,uint param_2)

{
  if (param_1 != (cls_105bec34 *)0x0) {
    param_1->field_0x14 = (uint32_t)((void *)0x105bec34/*ROM*/);
    if (param_1->field_0x18 != 0) {
      heap_free((void *)param_1->field_0x18);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_call_on_success @ 0x104e2566
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on a sub-object after a conditional check, storing
 *   results in the parent object.
 * summary:
 *   The function first calls release_object_members and checks the result of
 *   validate_sequence_counter. If the check fails (non-zero), it retrieves a value via
 *   get_object_field_at_offset_0x14, validates it with set_field_and_call_helper_104e25fc,
 *   and if valid, invokes a virtual method (slot 5) on the object at param_1[7]. It then
 *   updates fields at offsets 0x34 and 0x38 of param_1[1] and returns 1. If the initial
 *   check passes or validation fails, it returns 9.
 * @end */

uint32_t dispatch_virtual_call_on_success(cls_105bec34 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  uVar3 = 9;
  if (iVar1 == 0) {
    uVar3 = 9;
  }
  else {
    uVar2 = get_object_field_at_offset_0x14(param_1->field_0x0);
    iVar1 = set_field_and_call_helper_104e25fc((int)param_1,uVar2);
    if (iVar1 == 0) {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
    }
    else {
      iVar1 = serialize_struct_to_buffer((uint32_t)param_1);
      dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1008,iVar1 + 0xc);
      iVar1 = *(int *)(param_1->field_0x1c + 0xc);
      (((vtbl_entry*)(iVar1))[5].fn)
                (param_1->field_0x1c + (int)((vtbl_entry*)(iVar1))[5].adj,uVar2,param_1->field_0x18);
      *(uint32_t *)(param_1->field_0x4 + 0x34) = 3;
      *(uint32_t *)(param_1->field_0x4 + 0x38) = uVar2;
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d set_field_and_call_helper_104e25fc @ 0x104e25fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes constants to offsets in a sub-object and calls a helper with the object's
 *   fields.
 * summary:
 *   The function writes the value 0x10001 to offset 0x2b8 and 0 to offset 0x2be of the
 *   object pointed to by *(param_1 + 0x18). It then calls dispatch_param_by_index_104e4d00
 *   with *(param_1 + 8), param_2, and *(param_1 + 0x18). If the helper returns non-zero, it
 *   writes 0 to offset 0x2ec of the same sub-object. The function returns the helper's
 *   result.
 * @end */

__attribute__((noinline, noipa)) int set_field_and_call_helper_104e25fc(int param_1,uint32_t param_2)

{
  int iVar1;
  
  *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2b8) = 0x10001;
  *(uint16_t *)(*(int *)(param_1 + 0x18) + 0x2be) = 0;
  iVar1 = dispatch_param_by_index_104e4d00(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x18));
  if (iVar1 != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2ec) = 0;
  }
  return iVar1;
}

/* @k10d serialize_struct_to_buffer @ 0x104e2642
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies fields from a source struct into a destination buffer at specified offsets,
 *   handling a conditional string block.
 * summary:
 *   The function reads a pointer from param_1+0x18 and copies a series of 2-byte and 4-byte
 *   values into the buffer pointed to by param_1+0xc using copy_bytes_if_flag_set. It then
 *   processes a string pointer from offset 0x224, writing its length and content. Based on
 *   a check of the value at offset 0x2aa (0x3002), it either writes a zero byte or
 *   constructs a larger block using string formatting helpers
 *   (format_string_to_buffer_10545140, copy_string_to_buffer) with static string literals.
 *   It returns the final offset in the destination buffer.
 * @end */

__attribute__((noinline, noipa)) int serialize_struct_to_buffer(int param_1)

{
  struct {
    uint32_t uStack_10;
    ushort uStack_c;
    byte bStack_9;
  } _cfg_10;
  int iVar1;
  void *pvVar2;
  char *pcVar3;
  int iStack_48;
  uint8_t auStack_30 [6];
  uint8_t auStack_2a [6];
  char acStack_24 [20];
  auStack_30[0] = 0; auStack_30[1] = 0; auStack_30[2] = 0;
  auStack_30[3] = 0; auStack_30[4] = 0; auStack_30[5] = 0;
  auStack_2a[0] = 0; auStack_2a[1] = 0; auStack_2a[2] = 0;
  auStack_2a[3] = 0; auStack_2a[4] = 0; auStack_2a[5] = 0;
  _cfg_10.uStack_c = 0;
  _cfg_10.uStack_10 = 0;
  fill_byte_array(acStack_24,0,0x14);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2b8);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0xc);
  _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 700);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_c,2,0x10);
  _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2be);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_c,2,0x12);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2c0);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x14);
  _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2c4);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_c,2,0x18);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2c8);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x1a);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2cc);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x1e);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2d0);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x22);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2d4);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x26);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2d8);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x2a);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2dc);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x2e);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2e0);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x32);
  _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2e4);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_c,2,0x36);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2e8);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x38);
  _cfg_10.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x18) + 0x2ec);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.uStack_10,4,0x3c);
  pcVar3 = *(char **)(*(int *)(param_1 + 0x18) + 0x224);
  iVar1 = count_string_bytes(pcVar3);
  _cfg_10.bStack_9 = (char)iVar1 + 1;
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.bStack_9,1,0x40);
  call_indirect_and_return_double_plus_one(*(int *)(param_1 + 0xc),pcVar3,0x41,(uint)_cfg_10.bStack_9);
  iStack_48 = (uint)_cfg_10.bStack_9 * 2;
  if (*(short *)(*(int *)(param_1 + 0x18) + 700) == 0x3002) {
    _cfg_10.bStack_9 = 0;
    copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.bStack_9,1,iStack_48 + 0x41);
    iStack_48 = iStack_48 + 2;
  }
  else {
    _cfg_10.bStack_9 = 0x10;
    pvVar2 = (void *)(iStack_48 + 0x41);
    copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.bStack_9,1,(int)pvVar2);
    _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2aa);
    format_string_to_buffer_10545140(auStack_30,(char *)0x105becbc/*ROM*/,(void *)(uint)_cfg_10.uStack_c,pvVar2);
    copy_string_to_buffer(acStack_24,auStack_30);
    _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2ac);
    format_string_to_buffer_10545140(auStack_2a,(char *)0x105becc4/*ROM*/,(void *)(uint)_cfg_10.uStack_c,pvVar2);
    copy_string_to_buffer(acStack_24,auStack_2a);
    _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2ae);
    format_string_to_buffer_10545140(auStack_2a,(char *)0x105beccc/*ROM*/,(void *)(uint)_cfg_10.uStack_c,pvVar2);
    copy_string_to_buffer(acStack_24,auStack_2a);
    copy_string_to_buffer(acStack_24,(void *)0x105becd4/*ROM*/);
    _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2b0);
    format_string_to_buffer_10545140(auStack_2a,(char *)0x105becd8/*ROM*/,(void *)(uint)_cfg_10.uStack_c,pvVar2);
    copy_string_to_buffer(acStack_24,auStack_2a);
    _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2b2);
    format_string_to_buffer_10545140(auStack_2a,(char *)0x105bece0/*ROM*/,(void *)(uint)_cfg_10.uStack_c,pvVar2);
    copy_string_to_buffer(acStack_24,auStack_2a);
    _cfg_10.uStack_c = *(ushort *)(*(int *)(param_1 + 0x18) + 0x2b4);
    format_string_to_buffer_10545140(auStack_2a,(char *)0x105bece8/*ROM*/,(void *)(uint)_cfg_10.uStack_c,pvVar2);
    copy_string_to_buffer(acStack_24,auStack_2a);
    iVar1 = call_indirect_and_return_double_plus_one(*(int *)(param_1 + 0xc),acStack_24,iStack_48 + 0x42,0xf);
    iStack_48 = iVar1 + iStack_48 + 2;
  }
  _cfg_10.bStack_9 = 0;
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.bStack_9,1,iStack_48 + 0x40);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&_cfg_10.bStack_9,1,iStack_48 + 0x41);
  return iStack_48 + 0x36;
}

/* @k10d cls_105befcc_new @ 0x104e2a88
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105befcc; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105befcc (vtable 0x105befcc, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105befcc; returns param_1
 * @end */

int cls_105befcc_new(cls_105befcc *param_1)

{
  void *pvVar1;
  
  if ((param_1 != (cls_105befcc *)0x0) ||
     (param_1 = (cls_105befcc *)heap_alloc((void *)0x1c), param_1 != (cls_105befcc *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    param_1->field_0x14 = (uintptr_t)((void *)0x105befcc/*ROM*/);
    param_1->field_0x18 = (uintptr_t)((void *)0x0);
    pvVar1 = (void *)heap_alloc((void *)0x2f4);
    if (pvVar1 == 0) {
      pvVar1 = (void *)0x0;
    }
    else {
      init_0x2f4_byte_object(pvVar1);
    }
    param_1->field_0x18 = (uintptr_t)(pvVar1);
  }
  return (int)param_1;
}

/* @k10d cls_105befcc_delete @ 0x104e2aea
 * name: verified (structural evidence: stores vtable 0x105befcc to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105befcc (vtable 0x105befcc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105befcc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105befcc_delete(cls_105befcc *param_1,uint param_2)

{
  if (param_1 != (cls_105befcc *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105befcc/*ROM*/);
    if (param_1->field_0x18 != 0) {
      heap_free((void *)param_1->field_0x18);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d compute_and_store_readout_params @ 0x104e2b32
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calculates a clamped value from object fields and stores it along with derived flags
 *   into a sub-object.
 * summary:
 *   The function first calls an initialization or reset routine (release_object_members)
 *   and checks a status via validate_sequence_counter. If the status is non-zero, it
 *   retrieves three values from the object, calls dispatch_param_by_index_104e4d00 with a
 *   field and a computed offset, and if successful, clamps a difference between a field at
 *   offset 0x2c0 and another value. It then writes these values and a flag (derived from a
 *   short at offset 700) into a sub-object pointed to by param_1[4], and updates fields in
 *   param_1[1]. The specific camera subsystem is not identifiable from the provided callees
 *   or code structure.
 * @end */

uint32_t compute_and_store_readout_params(cls_105befcc *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar1 == 0) {
    uVar2 = 9;
  }
  else {
    uVar2 = get_object_field_at_offset_0x14(param_1->field_0x0);
    iVar1 = get_field_at_offset_0x18(param_1->field_0x0);
    uVar3 = FUN_104e048a((int)(param_1->field_0x0));
    iVar6 = param_1->field_0x10;
    iVar4 = dispatch_param_by_index_104e4d00(param_1->field_0x8,uVar2,param_1->field_0x18);
    if (iVar4 == 0) {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
      uVar2 = 9;
    }
    else {
      uVar5 = *(int *)((int)param_1->field_0x18 + 0x2c0) - iVar1;
      if (uVar5 <= uVar3) {
        uVar3 = uVar5;
      }
      dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x101b,uVar3 + 0xc);
      *(int *)(iVar6 + 0x50) = iVar1;
      *(uint32_t *)(iVar6 + 0x28) = uVar2;
      uVar2 = 0;
      if (*(short *)((int)param_1->field_0x18 + 700) != 0x3801) {
        uVar2 = 2;
      }
      *(uint32_t *)(iVar6 + 0x48) = uVar2;
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2001);
      *(uint32_t *)(param_1->field_0x4 + 0xc) = 0xc;
      FUN_104e0e6c((int)(param_1->field_0x4), (uint32_t)(uVar3));
      *(uint32_t *)(param_1->field_0x4 + 0x30) = 1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d cls_105bf240_new @ 0x104e2c30
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105bf240; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bf240 (vtable 0x105bf240, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105bf240; returns param_1
 * @end */

int cls_105bf240_new(cls_105bf240 *param_1)

{
  if ((param_1 != (cls_105bf240 *)0x0) ||
     (param_1 = (cls_105bf240 *)heap_alloc((void *)0x18), param_1 != (cls_105bf240 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105bf240/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105bf240_delete @ 0x104e2c66
 * name: verified (structural evidence: stores vtable 0x105bf240 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bf240 (vtable 0x105bf240): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bf240 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bf240_delete(cls_105bf240 *param_1,uint param_2)

{
  if (param_1 != (cls_105bf240 *)0x0) {
    param_1->field_0x14 = (uint)0x105bf240/*ROM*/;
    reset_vtable_and_free_if_owned_104df8f6((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_ids_104e2c9e @ 0x104e2c9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling setup helpers and conditionally setting fields at
 *   offsets 0x24 and 0x48.
 * summary:
 *   Calls release_object_members and validate_sequence_counter on param_1. If
 *   validate_sequence_counter returns non-zero, calls dispatch_virtual_slot_two_104df936
 *   with constants 0x1004 and 0x14, invokes two function pointers at 0x104e0324 and
 *   0x104e032c with param_3, and writes 2 and 3 to offsets 0x24 and 0x48 of param_3.
 *   Returns 1 on success, 9 otherwise.
 * @end */

uint32_t init_object_with_two_ids_104e2c9e(cls_105bf240 *param_1,uint32_t param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  uVar2 = 9;
  if (iVar1 != 0) {
    dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1004,0x14);
    FUN_104e0324((int)(param_3), (uint32_t)(1));
    FUN_104e032c((int)(param_3), (uint32_t)(0x10001));
    *(uint32_t *)(param_3 + 0x24) = 2;
    *(uint32_t *)(param_3 + 0x48) = 3;
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d cls_105bf53c_new @ 0x104e2cfc
 * name: verified (structural evidence: heap_alloc(0x3c) when NULL; stores vtable 0x105bf53c; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bf53c (vtable 0x105bf53c, 0x3c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3c) when NULL; stores vtable 0x105bf53c; returns param_1
 * @end */

int cls_105bf53c_new(cls_105bf53c *param_1)

{
  void *pv_alloc_;
  int iVar1;
  
  if ((param_1 != (cls_105bf53c *)0x0) ||
     (param_1 = (cls_105bf53c *)heap_alloc((void *)0x3c), param_1 != (cls_105bf53c *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    param_1->field_0x14 = (uintptr_t)((void *)0x105bf53c/*ROM*/);
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = (uintptr_t)((void *)0x0);
    param_1->field_0x30 = 0;
    param_1->field_0x34 = 0;
    param_1->field_0x38 = 0;
    pv_alloc_ = heap_alloc((void *)0x10);
    iVar1 = (uintptr_t)pv_alloc_;
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      init_or_alloc_zeroed_block((uint32_t *)(iVar1));
    }
    param_1->field_0x18 = iVar1;
  }
  return (int)param_1;
}

/* @k10d cls_105bf53c_delete @ 0x104e2d7e
 * name: verified (structural evidence: stores vtable 0x105bf53c to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bf53c (vtable 0x105bf53c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bf53c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bf53c_delete(cls_105bf53c *param_1,uint param_2)

{
  if (param_1 != (cls_105bf53c *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105bf53c/*ROM*/);
    if (param_1->field_0x18 != 0) {
      heap_free((void *)param_1->field_0x18);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_ids_104e2dc6 @ 0x104e2dc6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x3c-byte object by zeroing fields, setting type/status words, and
 *   copying data from a pointer if a lookup succeeds.
 * summary:
 *   The function calls an initialization routine and a check function on the object. If the
 *   check passes, it zeros a block of fields, sets specific 16-bit values (4 and 3), and
 *   calls a helper to populate a field. It then calls a lookup function with two object
 *   fields; if successful, it copies four integers from the result pointer into the object
 *   and calls a finalization helper. Returns 1 on success or 9 on failure.
 * @end */

uint32_t init_object_with_two_ids_104e2dc6(cls_105bf53c *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  uVar2 = 9;
  if (iVar1 != 0) {
    dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1005,0x28);
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = (uintptr_t)((void *)0x0);
    param_1->field_0x1c = 0x0;
    param_1->field_0x20 = 0x0;
    param_1->field_0x24 = 0x0;
    param_1->field_0x28 = 0x0;
    param_1->field_0x2c = 0x0;
    param_1->field_0x30 = 0x0;
    param_1->field_0x34 = 0x0;
    param_1->field_0x38 = 0x0;
    *(uint16_t *)((uint8_t *)param_1 + 0x1c) = 0x4;
    *(uint16_t *)((uint8_t *)param_1 + 0x1e) = 0x3;
    *(uint16_t *)((uint8_t *)param_1 + 0x20) = 0x0;
    uVar2 = collect_exposure_settings();
    param_1->field_0x34 = uVar2;
    iVar1 = extract_bitfield_from_word((int)(param_1->field_0x8),(uint *)(param_1->field_0x18));
    if (iVar1 == 0) {
      param_1->field_0x24 = 0;
      param_1->field_0x28 = 0;
      param_1->field_0x2c = (uintptr_t)((void *)0x0);
      param_1->field_0x30 = 0;
      *(uint16_t *)&param_1->field_0x38 = 0;
      uVar2 = 1;
    }
    else {
      param_1->field_0x24 = *(uint32_t *)param_1->field_0x18;
      param_1->field_0x28 = *(uint32_t *)(param_1->field_0x18 + 4);
      param_1->field_0x2c = (uintptr_t)(*(void **)(param_1->field_0x18 + 8));
      param_1->field_0x30 = *(uint32_t *)(param_1->field_0x18 + 0xc);
      *(uint16_t *)&param_1->field_0x38 = 0;
      write_struct_fields_to_target_104e2e9a((int)param_1);
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d write_struct_fields_to_target_104e2e9a @ 0x104e2e9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void write_struct_fields_to_target_104e2e9a(int param_1)

{
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x1c),2,0xc);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x1e),2,0xe);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x20),2,0x10);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x28),4,0x12);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x24),4,0x16);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x30),4,0x1a);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x2c),4,0x1e);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x34),4,0x22);
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),(char *)(param_1 + 0x38),2,0x26);
  return;
}

/* @k10d collect_exposure_settings @ 0x104e2f5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads multiple exposure-related settings from the working copy and passes them to a
 *   helper function.
 * summary:
 *   Refreshes the settings working copy, then retrieves several setting values (IDs
 *   0x51/0x161, 0x54, 0x53/0x163, 0x52/0x162, 0xc2, 0x5b/0x16b) based on a mode flag. These
 *   values are packed into a local buffer and passed to call_helper_and_notify_result along
 *   with the other retrieved settings. The function returns the result of
 *   call_helper_and_notify_result.
 * @end */

__attribute__((noinline, noipa)) uint32_t collect_exposure_settings(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  void *pvVar9;
  uint8_t *puVar10;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_34[12];
    uint8_t pad_0_[31];
    uint8_t uStack_9;
  } frame_;
  puVar10 = frame_.auStack_34;
  iVar1 = camera_settings_mgr_get_instance();
  pvVar9 = *(void **)(iVar1 + 0x18);
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar9));
  iVar1 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  uVar2 = check_object_property_43(*(int *)(iVar1 + 0x74));
  if (uVar2 == 0) {
    iVar1 = 0x51;
  }
  else {
    iVar1 = 0x161;
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar9),iVar1);
  iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar9),0x54);
  if (uVar2 == 0) {
    iVar8 = 0x53;
  }
  else {
    iVar8 = 0x163;
  }
  uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar9),iVar8);
  if (uVar2 == 0) {
    iVar8 = 0x52;
  }
  else {
    iVar8 = 0x162;
  }
  uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar9),iVar8);
  uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar9),0xc2);
  if (uVar2 == 0) {
    iVar8 = 0x5b;
  }
  else {
    iVar8 = 0x16b;
  }
  uVar7 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar9),iVar8);
  puVar10[3] = (char)uVar5;
  puVar10[7] = (char)uVar6;
  puVar10[0xb] = (char)uVar7;
  return call_helper_and_notify_result(&frame_.uStack_9,iVar1,iVar3,uVar4,puVar10[3],puVar10[7],puVar10[0xb]);
}

/* @k10d cls_105bf838_new @ 0x104e3034
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105bf838; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bf838 (vtable 0x105bf838, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105bf838; returns param_1
 * @end */

int cls_105bf838_new(cls_105bf838 *param_1)

{
  void *pvVar1;
  
  if ((param_1 != (cls_105bf838 *)0x0) ||
     (param_1 = (cls_105bf838 *)heap_alloc((void *)0x1c), param_1 != (cls_105bf838 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    param_1->field_0x14 = (uintptr_t)((void *)0x105bf838/*ROM*/);
    param_1->field_0x18 = (uintptr_t)((void *)0x0);
    pvVar1 = (void *)heap_alloc((void *)0x2f4);
    if (pvVar1 == 0) {
      pvVar1 = (void *)0x0;
    }
    else {
      init_0x2f4_byte_object(pvVar1);
    }
    param_1->field_0x18 = (uintptr_t)(pvVar1);
  }
  return (int)param_1;
}

/* @k10d cls_105bf838_delete @ 0x104e3096
 * name: verified (structural evidence: stores vtable 0x105bf838 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bf838 (vtable 0x105bf838): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bf838 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bf838_delete(cls_105bf838 *param_1,uint param_2)

{
  if (param_1 != (cls_105bf838 *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105bf838/*ROM*/);
    if (param_1->field_0x18 != 0) {
      heap_free((void *)param_1->field_0x18);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_object_operation @ 0x104e30de
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Performs a conditional operation on an object, returning a status code (1, 9, or a
 *   computed value).
 * summary:
 *   Calls an initialization or setup routine (release_object_members) and checks a
 *   condition via validate_sequence_counter. If the condition is false, it returns 9.
 *   Otherwise, it computes a value from the object's first field, calls
 *   dispatch_param_by_index_104e4d00 with fields from the object, and handles
 *   success/failure by calling different helper functions (initialize_linked_struct_fields
 *   or dispatch_virtual_slot_two_104df936) and updating fields in a sub-object at
 *   param_1[4].
 * @end */

uint32_t dispatch_object_operation(cls_105bf838 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar1 == 0) {
    uVar2 = 9;
  }
  else {
    uVar2 = get_object_field_at_offset_0x14(param_1->field_0x0);
    iVar1 = dispatch_param_by_index_104e4d00(param_1->field_0x8,uVar2,param_1->field_0x18);
    if (iVar1 == 0) {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
      uVar2 = 9;
    }
    else {
      dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x100a,*(int *)((int)param_1->field_0x18 + 0x2c8) + 0xc);
      *(uint32_t *)(param_1->field_0x10 + 0x28) = uVar2;
      *(uint32_t *)(param_1->field_0x10 + 0x48) = 1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d alloc_and_zero_struct_104e3164 @ 0x104e3164
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

uint32_t * alloc_and_zero_struct_104e3164(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)200), param_1 != (uint32_t *)0x0)) {
    param_1[0x30] = 0;
    param_1[0x31] = 0;
    fill_byte_array(param_1 + 0x10,0,0x80);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
  }
  return param_1;
}

/* @k10d lookup_table_entry_by_index_104e31de @ 0x104e31de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void lookup_table_entry_by_index_104e31de(int param_1,uint param_2,int *param_3,uint32_t *param_4)

{
  int iVar1;
  
  if (((int)param_2 < 0x1001) || (0x101d < (int)param_2)) {
    *param_3 = *(int *)(param_1 + 0xb4);
    *param_4 = 0;
  }
  else {
    switch(param_2) {
    case 0x1001:
    case 0x1004:
    case 0x1005:
    case 0x1007:
    case 0x1008:
    case 0x1009:
    case 0x100a:
    case 0x101b:
      *param_3 = *(int *)((param_2 & 0x1f) * 4 + param_1 + 0x40);
      *param_4 = *(uint32_t *)(param_1 + 0xc4);
      iVar1 = *param_3;
      break;
    default:
      *param_3 = *(int *)(param_1 + 0x40 + (param_2 & 0x1f) * 4);
      *param_4 = 0;
      iVar1 = *param_3;
      break;
    case 0x100c:
    case 0x100d:
      *param_3 = *(int *)((param_2 & 0x1f) * 4 + param_1 + 0x40);
      *param_4 = *(uint32_t *)(param_1 + 0xc0);
      iVar1 = *param_3;
    }
    if (iVar1 == 0) {
      *param_3 = *(int *)(param_1 + 0x40);
    }
  }
  return;
}

/* @k10d FUN_104e3268 @ 0x104e3268
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e3268(int param_1,uint param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((0x4000 < (int)param_2) && ((int)param_2 < 0x400f)) {
    uVar1 = *(uint32_t *)(param_1 + (param_2 & 0xf) * 4);
  }
  return uVar1;
}

/* @k10d FUN_104e3288 @ 0x104e3288
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e3288(int param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((0xfff < (int)param_2) && ((int)param_2 < 0x101e)) && (param_3 != 0)) {
    *(int *)(param_1 + 0x40 + (param_2 & 0x1f) * 4) = param_3;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_104e32b0 @ 0x104e32b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e32b0(int param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  
  if ((((int)param_2 < 0x4001) || (0x400e < (int)param_2)) || (param_3 == 0)) {
    uVar1 = 0;
  }
  else {
    *(int *)(param_1 + (param_2 & 0xf) * 4) = param_3;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_104e32d6 @ 0x104e32d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104e32d6(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 0xc4) = param_2;
  }
  return param_2 != 0;
}

/* @k10d FUN_104e32e6 @ 0x104e32e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104e32e6(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 0xc0) = param_2;
  }
  return param_2 != 0;
}

