/*
 * CameraModeOpsC (63 camera mode/shooting helpers from 255_, VA 0x104eb5da..0x104ed4f4)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104eb5da..0x104ed4f4.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_mode_ops_c.h"
#include "shooting_param_mgr.h"
#include "sys_buf_state_ops_a.h"
#include "object_base.h"
#include "rtos_heap_pool.h"
#include "sys_buf_state_ops_b.h"
#include "service_registry.h"
#include "prime_b2y_lut_driver.h"
#include "settings_mgr_288.h"
#include "display_settings_init.h"
#include "display_channel_manager.h"
#include "capture_param_mgr.h"
#include "runtime_list_ops.h"
#include "camera_mode_ops_d.h"

/* @k10d initialize_object_subsystem_104eb5da @ 0x104eb5da
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Allocates a sub-object, initializes its fields, and links it into the parent structure.
 * summary:
 *   Calls get_or_create_singleton_object_10521e8e to obtain a pointer, stores it at
 *   param_1+0x90, and invokes a virtual method (slot 2) on it. It then calls two functions
 *   at 0x10522008 and 0x10522002 passing the new pointer, storing results at param_1+0x98
 *   and param_1+0x94. Finally, it propagates these pointers to other fields within the
 *   param_1 structure and related objects pointed to by param_1+0x5c, param_1+0x60, and
 *   param_1+0x3c.
 * @end */

void initialize_object_subsystem_104eb5da(int param_1)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  
  piVar2 = (int *)get_or_create_singleton_object_10521e8e();
  *(int **)(param_1 + 0x90) = piVar2;
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  uVar3 = FUN_10522008((int)(*(uint32_t *)(param_1 + 0x90)));
  *(uint32_t *)(param_1 + 0x98) = uVar3;
  uVar3 = FUN_10522002((int)(*(uint32_t *)(param_1 + 0x90)));
  *(uint32_t *)(param_1 + 0x94) = uVar3;
  FUN_104e0d42((int)(*(uint32_t *)(param_1 + 0x34)), (uint32_t)(*(uint32_t *)(param_1 + 0x98)), (uint32_t)(uVar3));
  if (*(int *)(param_1 + 0xc) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 0xc) + 4;
  }
  *(int *)(*(int *)(param_1 + 0x98) + 0x18) = iVar1;
  *(uint32_t *)(*(int *)(param_1 + 0x5c) + 0x1c) = *(uint32_t *)(param_1 + 0x98);
  *(uint32_t *)(*(int *)(param_1 + 0x60) + 0x1c) = *(uint32_t *)(param_1 + 0x98);
  *(uint32_t *)(*(int *)(param_1 + 0x3c) + 0x4c) = *(uint32_t *)(param_1 + 0x94);
  return;
}

/* @k10d invoke_virtual_slot_4_104eb672 @ 0x104eb672
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_4_104eb672(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x90);
  (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x90) + (int)((vtbl_entry*)(iVar1))[4].adj);
  return;
}

/* @k10d cls_105c26f0_new @ 0x104eb68e
 * name: verified (structural evidence: heap_alloc(0x9c) when NULL; stores vtable 0x105c26f0; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c26f0 (vtable 0x105c26f0, 0x9c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x9c) when NULL; stores vtable 0x105c26f0; returns param_1
 * @end */

cls_1059e380 * cls_105c26f0_new(cls_105c26f0 *param_1)

{
  if ((param_1 != (cls_105c26f0 *)0x0) ||
     (param_1 = (cls_105c26f0 *)heap_alloc((void *)0x9c), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105c26f0/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field5_0x14 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field6_0x18 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field7_0x1c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field8_0x20 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field9_0x24 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field10_0x28 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field11_0x2c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field12_0x30 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field13_0x34 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field14_0x38 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field15_0x3c = (uintptr_t)((void *)0x0);
    *(uint32_t *)&((cls_1059e380 *)param_1)->field16_0x40 = 0;
    ((cls_1059e380 *)param_1)->field20_0x44 = 0;
    ((cls_1059e380 *)param_1)->field21_0x48 = 0;
    ((cls_1059e380 *)param_1)->field22_0x4c = 0;
    ((cls_1059e380 *)param_1)->field23_0x50 = 0;
    ((cls_1059e380 *)param_1)->field24_0x54 = 0;
    ((cls_1059e380 *)param_1)->field25_0x58 = 0;
    ((cls_1059e380 *)param_1)->field26_0x5c = 0;
    ((cls_1059e380 *)param_1)->field27_0x60 = 0;
    ((cls_1059e380 *)param_1)->field28_0x64 = 0;
    ((cls_1059e380 *)param_1)->field29_0x68 = 0;
    ((cls_1059e380 *)param_1)->field30_0x6c = 0;
    ((cls_1059e380 *)param_1)->field31_0x70 = 0;
    ((cls_1059e380 *)param_1)->field32_0x74 = 0;
    ((cls_1059e380 *)param_1)->field33_0x78 = 0;
    ((cls_1059e380 *)param_1)->field34_0x7c = 0;
    ((cls_1059e380 *)param_1)->field35_0x80 = 0;
    ((cls_1059e380 *)param_1)->field36_0x84 = 0;
    ((cls_1059e380 *)param_1)->field37_0x88 = 0;
    ((cls_1059e380 *)param_1)->field38_0x8c = 0;
    ((cls_1059e380 *)param_1)->field39_0x90 = 0;
    ((cls_1059e380 *)param_1)->field40_0x94 = 0;
    ((cls_1059e380 *)param_1)->field41_0x98 = 0;
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105c26f0_delete @ 0x104eb75c
 * name: verified (structural evidence: stores vtable 0x105c26f0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c26f0 (vtable 0x105c26f0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c26f0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c26f0_delete(cls_105c26f0 *param_1,uint param_2)

{
  if (param_1 != (cls_105c26f0 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105c26f0/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d destroy_object_members_104eb792 @ 0x104eb792
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Releases all heap, mempool, and virtual sub-object members of a C++ object.
 * summary:
 *   The function systematically tears down an object by calling a helper on fields at 0x14
 *   and 0x18, releasing their associated mempool blocks, and then freeing or destroying the
 *   remaining member pointers. It invokes virtual methods (slot 1) on several sub-objects
 *   with an argument of 3, likely signaling a destruction or close state, before freeing
 *   the remaining heap allocations and calling heap_free_2 on the last two fields.
 * @end */

void destroy_object_members_104eb792(int param_1)

{
  int iVar1;
  int *piVar2;
  void *pvVar3;
  
  pvVar3 = (void *)get_system_heap();
  copy_field_and_clear_offset(*(uint32_t *)(param_1 + 0x14));
  mempool_release_block(pvVar3,*(void **)(*(int *)(param_1 + 0x14) + 8));
  copy_field_and_clear_offset(*(uint32_t *)(param_1 + 0x18));
  mempool_release_block(pvVar3,*(void **)(*(int *)(param_1 + 0x18) + 8));
  if (*(int *)(param_1 + 4) != 0) {
    heap_free((void *)(*(int *)(param_1 + 4)));
  }
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 8)))[1].fn)(*(short *)(*(int *)(iVar1 + 8) + 8) + iVar1,3);
  }
  piVar2 = *(int **)(param_1 + 0xc);
  if (piVar2 != (int *)0x0) {
    (((vtbl_entry*)(*piVar2))[1].fn)((int)*(short *)(*piVar2 + 8) + (int)piVar2,3);
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    heap_free((void *)(*(int *)(param_1 + 0x14)));
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    heap_free((void *)(*(int *)(param_1 + 0x18)));
  }
  if (*(int *)(param_1 + 0x30) != 0) {
    heap_free((void *)(*(int *)(param_1 + 0x30)));
  }
  iVar1 = *(int *)(param_1 + 0x34);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 8)))[1].fn)(*(short *)(*(int *)(iVar1 + 8) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x38);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x40)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x40) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x3c);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x40)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x40) + 8) + iVar1,3);
  }
  if (*(int *)(param_1 + 0x1c) != 0) {
    heap_free((void *)(*(int *)(param_1 + 0x1c)));
  }
  heap_free_2((cls_105c0074 *)(*(int *)(param_1 + 0x28)));
  heap_free_2((cls_105c0074 *)(*(int *)(param_1 + 0x2c)));
  return;
}

/* @k10d store_ptr_and_free_if_flagged @ 0x104eb8d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a fixed pointer into the first word of param_1 and frees the block if param_2's
 *   low bit is set.
 * summary:
 *   If param_1 is non-NULL, it stores the constant 0x105c2658 into *param_1. If the low bit
 *   of param_2 is set, it then calls heap_free on param_1. This matches the C++ operator
 *   delete idiom of storing a vtable/flag word before freeing a heap block.
 * @end */

void store_ptr_and_free_if_flagged(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c2658/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d free_object_if_flag_set_104eb8f6 @ 0x104eb8f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a fixed pointer into the first word of an object and frees it if the low bit of
 *   the second argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x105c2670 into *param_1, and if
 *   (param_2 & 1) is true calls heap_free on param_1. The stored constant likely points to
 *   a vtable or shared object, but its role is not determinable from this code alone. No
 *   other side effects are visible.
 * @end */

void free_object_if_flag_set_104eb8f6(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c2670/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105c2720_new @ 0x104eb926
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2720; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2720 (vtable 0x105c2720, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2720; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c2720_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2720/*ROM*/;
    param_1[1] = 0x105c2750/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2720_delete @ 0x104eb976
 * name: verified (structural evidence: stores vtable 0x105c2720 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2720 (vtable 0x105c2720): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2720 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c2720_delete(cls_105c2720 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2720 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2720/*ROM*/);
    param_1->field_0x4 = 0x105c2750/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_104eb9c4 @ 0x104eb9c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Invokes get_or_init_sram_buffer_104277bc to obtain a pointer, then passes that pointer
 *   and constant 0xba to read_table_entry_field. The result of read_table_entry_field is
 *   written to *(param_1 + 8). Returns 1 unconditionally. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as storing a computed value
 *   into the object structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_query_result_at_offset_8_104eb9c4(cls_105c2720 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_one_stub_104eb9e8 @ 0x104eb9e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_one_stub_104eb9e8(uint32_t param_x0)

{
  return 1;
}

/* @k10d empty_stub_104eb9ec @ 0x104eb9ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_one_stub_104eb9e8 0x104eb9e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104eb9ec(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d write_parameter_block_to_target @ 0x104eb9ee
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of clamped and raw values from a parameter structure to a target
 *   object via a series of setter calls.
 * summary:
 *   The function reads four short values from param_3, clamping each to 0, 1, or 2, and
 *   passes them to four distinct setter functions. It then reads four 16-bit values from
 *   arrays pointed to by param_3[8..11] (indexed by param_2*2) and passes them to four more
 *   setters. Finally, it writes a series of constant values (0, 0xfff, and either 0x20 or
 *   0xfff based on a flag) to additional setters. The target address for all setters is
 *   derived from *(int *)(param_1 + 8) + 0x10, indicating param_1 is a structure containing
 *   a base pointer. The specific hardware block or subsystem is not identifiable from the
 *   provided code or brief.
 * @end */

__attribute__((noinline, noipa)) void write_parameter_block_to_target(cls_105c2720 *param_1,int param_2,uint32_t *param_3)

{
  short sVar1;
  uint32_t r1_in = 0;
  uint32_t uVar2;
  uint32_t caller_r10 = 0;
  int iVar3;
  uint32_t uStack_14 = 0;
  uint32_t uStack_10 = 0;
  
  sVar1 = *(short *)*param_3;
  if (sVar1 == 2) {
    r1_in = 2;
  }
  else if (sVar1 == 1) {
    r1_in = 1;
  }
  else if (sVar1 == 0) {
    r1_in = 0;
  }
  sVar1 = *(short *)param_3[1];
  if (sVar1 == 2) {
    uStack_10 = 2;
  }
  else if (sVar1 == 1) {
    uStack_10 = 1;
  }
  else if (sVar1 == 0) {
    uStack_10 = 0;
  }
  sVar1 = *(short *)param_3[2];
  if (sVar1 == 2) {
    uStack_14 = 2;
  }
  else if (sVar1 == 1) {
    uStack_14 = 1;
  }
  else if (sVar1 == 0) {
    uStack_14 = 0;
  }
  sVar1 = *(short *)param_3[3];
  if (sVar1 == 2) {
    caller_r10 = 2;
  }
  else if (sVar1 == 1) {
    caller_r10 = 1;
  }
  else if (sVar1 == 0) {
    caller_r10 = 0;
  }
  prime_b2y_lut_set_reg_0200((uint32_t)(param_1->field_0x8 + 0x10), (short)(r1_in));
  prime_b2y_lut_set_reg_0200_2((uint32_t)(param_1->field_0x8 + 0x10), (short)(uStack_10));
  prime_b2y_lut_set_reg_0200_3((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(uStack_14));
  prime_b2y_lut_set_reg_0200_4((uint32_t)(param_1->field_0x8 + 0x10), (short)(caller_r10));
  iVar3 = param_2 * 2;
  prime_b2y_lut_set_reg_020a((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[8] + iVar3)));
  prime_b2y_lut_set_reg_020e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[9] + iVar3)));
  prime_b2y_lut_set_reg_0210((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[10] + iVar3)));
  prime_b2y_lut_set_reg_020c((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[0xb] + iVar3)));
  prime_b2y_lut_set_reg_0212((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0));
  prime_b2y_lut_set_reg_0214((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  prime_b2y_lut_set_reg_0218((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  prime_b2y_lut_set_reg_021a((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  prime_b2y_lut_set_reg_0216((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  iVar3 = param_1->field_0x8 + 0x10;
  if (*(char *)(param_3 + 0x11) == '\0') {
    prime_b2y_lut_set_reg_0202((uint32_t)(iVar3), (ushort)(0x20));
    prime_b2y_lut_set_reg_0206((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0x20));
    prime_b2y_lut_set_reg_0208((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0x20));
    uVar2 = 0x20;
  }
  else {
    prime_b2y_lut_set_reg_0202((uint32_t)(iVar3), (ushort)(0xfff));
    prime_b2y_lut_set_reg_0206((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
    prime_b2y_lut_set_reg_0208((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
    uVar2 = 0xfff;
  }
  prime_b2y_lut_set_reg_0204((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(uVar2));
  return;
}

/* @k10d cls_105c2968_new @ 0x104ebbf0
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2968; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2968 (vtable 0x105c2968, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2968; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c2968_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2968/*ROM*/;
    param_1[1] = 0x105c2998/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2968_delete @ 0x104ebc40
 * name: verified (structural evidence: stores vtable 0x105c2968 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2968 (vtable 0x105c2968): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2968 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c2968_delete(cls_105c2968 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2968 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2968/*ROM*/);
    param_1->field_0x4 = 0x105c2998/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_result_at_offset_eight_104ebc8e @ 0x104ebc8e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Stores the result of a two-step helper call into the 8th byte of the provided object.
 * summary:
 *   The function calls get_or_init_sram_buffer_104277bc to obtain a pointer, then passes
 *   that pointer and the constant 0xba to read_table_entry_field. The return value of
 *   read_table_entry_field is written to the memory location at offset 8 of the object
 *   pointed to by param_1. It always returns 1.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_result_at_offset_eight_104ebc8e(cls_105c2968 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_one_stub_104ebcb2 @ 0x104ebcb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_one_stub_104ebcb2(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ebcb6 @ 0x104ebcb6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_one_stub_104ebcb2 0x104ebcb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104ebcb6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d write_sensor_config_block @ 0x104ebcb8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of configuration bytes and a 64-byte data block to a peripheral via a
 *   series of register writes.
 * summary:
 *   The function takes a base pointer (param_1), an offset (param_2), and an array of
 *   pointers (param_3). It calls a series of functions at 0x10450a66-0x10450cb6, passing a
 *   derived address (*(int *)(param_1 + 8) + 0x12) and values loaded from the pointers in
 *   param_3 at offset param_2. Finally, it calls a function at 0x10450cee to get a buffer
 *   pointer, then copies 64 bytes (16 iterations of 4 bytes) from the memory location
 *   pointed to by param_3[8] + param_2*4 into that buffer. The specific peripheral and the
 *   meaning of the configuration values are not identifiable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) void write_sensor_config_block(cls_105c2968 *param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  volatile uint8_t *puVar3;
  int iVar4;
  
  prime_b2y_lut_set_reg_0c00((uint32_t)(param_1->field_0x8 + 0x12), (int)(*(uint8_t *)(*param_3 + param_2)));
  prime_b2y_lut_set_reg_0c04((uint32_t)(param_1->field_0x8 + 0x12), (int)(*(uint8_t *)(param_3[1] + param_2)));
  iVar4 = param_2 * 2;
  prime_b2y_lut_set_reg_0c04_2((uint32_t)(param_1->field_0x8 + 0x12), (ushort)(*(uint16_t *)(param_3[2] + iVar4)));
  prime_b2y_lut_set_reg_0c04_3((uint32_t)(param_1->field_0x8 + 0x12), (ushort)(0));
  prime_b2y_lut_set_reg_0c04_4((uint32_t)(param_1->field_0x8 + 0x12), (ushort)(*(uint16_t *)(param_3[3] + iVar4)));
  prime_b2y_lut_set_reg_0c06((uint32_t)(param_1->field_0x8 + 0x12), (int)(*(uint8_t *)(param_3[4] + param_2)));
  prime_b2y_lut_set_reg_0c06_2((uint32_t)(param_1->field_0x8 + 0x12), (int)(*(uint8_t *)(param_3[5] + param_2)));
  prime_b2y_lut_set_reg_0c06_3((uint32_t)(param_1->field_0x8 + 0x12), (ushort)(*(uint16_t *)(param_3[6] + iVar4)));
  prime_b2y_lut_set_reg_0c06_4((uint32_t)(param_1->field_0x8 + 0x12), (ushort)(0));
  prime_b2y_lut_set_reg_0c06_5((uint32_t)(param_1->field_0x8 + 0x12), (ushort)(*(uint16_t *)(param_3[7] + iVar4)));
  puVar3 = (volatile uint8_t *)prime_b2y_lut_set_reg_6000((uint32_t)(param_1->field_0x8 + 0x12));
  iVar1 = *(int *)(param_3[8] + param_2 * 4);
  iVar4 = 0;
  iVar2 = 0x3f;
  do {
    *puVar3 = *(uint8_t *)(iVar4 + iVar1);
    puVar3[1] = *(uint8_t *)(iVar4 + 1 + iVar1);
    puVar3[2] = *(uint8_t *)(iVar4 + 2 + iVar1);
    puVar3[3] = *(uint8_t *)(iVar1 + iVar4 + 3);
    puVar3 = puVar3 + 4;
    iVar2 = iVar2 + -1;
    iVar4 = iVar4 + 4;
  } while (-1 < iVar2);
  return;
}

/* @k10d cls_105c29b0_new @ 0x104ebde2
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c29b0; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c29b0 (vtable 0x105c29b0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c29b0; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c29b0_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c29b0/*ROM*/;
    param_1[1] = 0x105c29e0/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c29b0_delete @ 0x104ebe32
 * name: verified (structural evidence: stores vtable 0x105c29b0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c29b0 (vtable 0x105c29b0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c29b0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c29b0_delete(cls_105c29b0 *param_1,uint param_2)

{
  if (param_1 != (cls_105c29b0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c29b0/*ROM*/);
    param_1->field_0x4 = 0x105c29e0/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_104ebe80 @ 0x104ebe80
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Retrieves a pointer via get_or_init_sram_buffer_104277bc, passes it with constant 0xba
 *   to read_table_entry_field, and writes the resulting value to *(param_1 + 8). Returns 1
 *   unconditionally. The specific roles of the callees are unknown, so the operation is
 *   described mechanically as storing a computed value into the object structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_query_result_at_offset_8_104ebe80(cls_105c29b0 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_one_stub_104ebea4 @ 0x104ebea4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_one_stub_104ebea4(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ebea8 @ 0x104ebea8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_one_stub_104ebea4 0x104ebea4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104ebea8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d write_three_values_to_target_104ebeaa @ 0x104ebeaa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void write_three_values_to_target_104ebeaa(cls_105c29b0 *param_1,int param_2,int *param_3)

{
  prime_b2y_lut_set_reg_0900((uint32_t)(param_1->field_0x8), (int)(*(uint8_t *)(*param_3 + param_2)));
  prime_b2y_lut_set_reg_0900_2((uint32_t)(param_1->field_0x8), (int)(*(uint8_t *)(param_3[1] + param_2)));
  prime_b2y_lut_set_reg_0900_3((uint32_t)(param_1->field_0x8), (ushort *)(*(uint32_t *)(param_3[2] + param_2 * 4)));
  return;
}

/* @k10d cls_105c29f8_new @ 0x104ebef0
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c29f8; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c29f8 (vtable 0x105c29f8, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c29f8; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c29f8_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c29f8/*ROM*/;
    param_1[1] = 0x105c2a28/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c29f8_delete @ 0x104ebf40
 * name: verified (structural evidence: stores vtable 0x105c29f8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c29f8 (vtable 0x105c29f8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c29f8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c29f8_delete(cls_105c29f8 *param_1,uint param_2)

{
  if (param_1 != (cls_105c29f8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c29f8/*ROM*/);
    param_1->field_0x4 = 0x105c2a28/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_104ebf8e @ 0x104ebf8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Invokes get_or_init_sram_buffer_104277bc to obtain a pointer, then passes that pointer
 *   and constant 0xba to read_table_entry_field. The result of read_table_entry_field is
 *   written to *(param_1 + 8). Returns 1 unconditionally. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as storing a computed value
 *   into the object structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_query_result_at_offset_8_104ebf8e(cls_105c29f8 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_one_stub_104ebfb2 @ 0x104ebfb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_one_stub_104ebfb2(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ebfb6 @ 0x104ebfb6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_one_stub_104ebfb2 0x104ebfb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104ebfb6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d apply_wb_gain_matrix @ 0x104ebfb8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes and applies 3x3 white balance gain coefficients to a sensor readout context.
 * summary:
 *   The function reads a 3x3 matrix of short integers from a pointer returned by
 *   get_or_init_sram_buffer_1052c5b8 and multiplies it against a 3-element input vector to
 *   produce 9 output values. It then applies a scaling factor from param_3 and writes the
 *   results to a context object via a series of calls to functions at 0x1044e67c and
 *   0x1044f626-0x1044ff84. The structure of the 3x3 matrix multiplication and the
 *   subsequent gain application strongly suggests white balance correction in the image
 *   pipeline.
 * @end */

__attribute__((noinline, noipa)) void apply_wb_gain_matrix(cls_105c29f8 *param_1,int param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint32_t uVar8;
  int iVar9;
  uint32_t uVar10;
  uint32_t *puVar11;
  /* stock frame offsets 0x50..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_50[2];
    uint8_t pad_0_[28];
    short asStack_2c[9];
    short asStack_1a[9];
  } frame_;
  puVar11 = (uint32_t *)frame_.auStack_50;
  iVar4 = param_2 * 4;
  prime_b2y_lut_set_chroma_matrix((uint32_t)(param_1->field_0x8), (ushort *)(*(uint32_t *)(param_3[1] + iVar4)));
  prime_b2y_lut_set_ccm_ctrl((uint32_t)(param_1->field_0x8), (uint16_t)(0x100));
  iVar7 = *(int *)(*param_3 + iVar4);
  if (*(char *)(param_3 + 4) == '\0') {
    uVar6 = 0;
    do {
      uVar1 = uVar6 + 1 & 0xff;
      frame_.asStack_2c[uVar6] = *(short *)(uVar6 * 2 + iVar7);
      uVar6 = uVar1;
    } while (uVar1 < 9);
  }
  else {
    piVar3 = (int *)get_or_init_sram_buffer_1052c5b8();
    iVar9 = *piVar3;
    uVar6 = 0;
    do {
      uVar1 = uVar6 + 1 & 0xff;
      frame_.asStack_1a[uVar6] = *(short *)(uVar6 * 2 + iVar7);
      uVar6 = uVar1;
    } while (uVar1 < 9);
    uVar1 = 0;
    uVar6 = 0;
    do {
      uVar5 = 0;
      do {
        iVar7 = 0;
        uVar2 = 0;
        do {
          iVar7 = (int)*(short *)(iVar9 + uVar1 * 6 + uVar2 * 2) *
                  (int)frame_.asStack_1a[uVar5 + uVar2 * 3] + iVar7;
          uVar2 = uVar2 + 1 & 0xff;
        } while (uVar2 < 3);
        frame_.asStack_2c[uVar6] =
             (short)((int)(((uint)(iVar7 + -0x1000 >> 0xc) >> 0x13) + iVar7 + -0x1000) >> 0xd);
        uVar5 = uVar5 + 1 & 0xff;
        uVar6 = uVar6 + 1 & 0xff;
      } while (uVar5 < 3);
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 3);
    frame_.asStack_2c[0] = (-frame_.asStack_2c[1] - frame_.asStack_2c[2]) + 0x100;
    frame_.asStack_2c[4] = (-frame_.asStack_2c[3] - frame_.asStack_2c[5]) + 0x100;
    frame_.asStack_2c[8] = 0x100 - (frame_.asStack_2c[7] + frame_.asStack_2c[6]);
    prime_b2y_lut_set_ccm_matrix((uint32_t)(param_1->field_0x8), (ushort *)(frame_.asStack_2c));
  }
  uVar6 = 0;
  do {
    uVar1 = uVar6 + 1 & 0xff;
    frame_.asStack_2c[uVar6] =
         (short)((int)frame_.asStack_2c[uVar6] * (uint)*(ushort *)((int)param_3 + 0x12) >> 0xd);
    uVar6 = uVar1;
  } while (uVar1 < 9);
  prime_b2y_lut_set_ccm_matrix((uint32_t)(param_1->field_0x8), (ushort *)(frame_.asStack_2c));
  prime_b2y_lut_set_reg_0500((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(*(uint32_t *)(iVar4 + param_3[1])));
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0520((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));   /* stack arg: stock stores it at @(r15+2, halfword) */
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0528((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));   /* stack arg: stock stores it at @(r15+2, halfword) */
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0530((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));   /* stack arg: stock stores it at @(r15+2, halfword) */
  iVar7 = param_1->field_0x8;
  prime_b2y_lut_set_reg_0538((uint32_t)(iVar7 + 0x11), (ushort)(0), (ushort)(0), (ushort)(0), (ushort)(0));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_0540((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_0544((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_0548((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  iVar7 = param_1->field_0x8;
  *puVar11 = 0;
  puVar11[1] = 0;
  prime_b2y_lut_set_reg_054c((uint32_t)(iVar7 + 0x11), (int)(0), (int)(0), (int)(0), (uint)(*puVar11), (int)(puVar11[1]));
  uVar10 = *(uint32_t *)(*(int *)param_3[2] + iVar4);
  uVar8 = *(uint32_t *)(iVar4 + *(int *)param_3[3]);
  prime_b2y_lut_set_reg_0560((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0580((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_05a0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_05c0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_05e0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0600((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0620((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0640((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0660((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_0680((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_06a0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  prime_b2y_lut_set_reg_06c0((uint32_t)(param_1->field_0x8 + 0x11), (ushort *)(uVar10), (ushort *)(uVar8));
  return;
}

/* @k10d cls_105c2a40_new @ 0x104ec344
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105c2a40; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2a40 (vtable 0x105c2a40, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105c2a40; returns param_1
 * @end */

__attribute__((noinline, noipa)) void cls_105c2a40_new(cls_105c2a40 *param_1)

{
  if ((param_1 != (cls_105c2a40 *)0x0) ||
     (param_1 = (cls_105c2a40 *)heap_alloc((void *)4), param_1 != (cls_105c2a40 *)0x0)) {
    param_1->field_0x0 = 0x105c2a40/*ROM*/;
  }
  return;
}

/* @k10d reset_vtable_and_free_if_owned_104ec364 @ 0x104ec364
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Overwrites the object's vtable pointer with 0x105c2a40 and frees the heap block when
 *   the ownership flag is set.
 * summary:
 *   This is virtual slot 1 of class cls_105c2a40, invoked by the deleting destructors of
 *   several sibling classes. It writes the class vtable address into the first word of the
 *   object, then calls heap_free on the object pointer if bit 0 of param_2 is set. The
 *   pattern matches a C++ deleting destructor that resets the vtable before releasing the
 *   allocation.
 * @end */

__attribute__((noinline, noipa)) void reset_vtable_and_free_if_owned_104ec364(cls_105c2a40 *param_1, uint param_2)

{
  if ((param_1 != (cls_105c2a40 *)0x0) && (param_1->field_0x0 = 0x105c2a40/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105c2a58_new @ 0x104ec384
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2a58; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2a58 (vtable 0x105c2a58, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2a58; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c2a58_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2a58/*ROM*/;
    param_1[1] = 0x105c2a88/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2a58_delete @ 0x104ec3d4
 * name: verified (structural evidence: stores vtable 0x105c2a58 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2a58 (vtable 0x105c2a58): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2a58 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c2a58_delete(cls_105c2a58 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2a58 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2a58/*ROM*/);
    param_1->field_0x4 = 0x105c2a88/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_104ec422 @ 0x104ec422
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Invokes get_or_init_sram_buffer_104277bc to obtain a pointer, then passes that pointer
 *   and constant 0xba to read_table_entry_field. The result of read_table_entry_field is
 *   written to *(param_1 + 8). Returns 1 unconditionally. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as storing a computed value
 *   into the object structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_query_result_at_offset_8_104ec422(cls_105c2a58 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d virtual_slot3_stub_104ec446 @ 0x104ec446
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 as a virtual method implementation.
 * summary:
 *   This function is a trivial stub that returns 1. It is identified as virtual method slot
 *   3 of class cls_105c2a58. No other logic, memory access, or side effects are present in
 *   the pseudocode.
 * @end */

__attribute__((noinline, noipa)) uint32_t virtual_slot3_stub_104ec446(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ec44a @ 0x104ec44a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after virtual_slot3_stub_104ec446 0x104ec446)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104ec44a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d write_sensor_frame_data @ 0x104ec44c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void write_sensor_frame_data(cls_105c2a58 *param_1,int param_2,int param_3)

{
  struct {
    short sStack_14;
    short sStack_12;
    short sStack_10;
    short sStack_e;
    short sStack_c;
    short sStack_a;
  } _cfg_14;
  int iVar1;
  volatile uint16_t *puVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  prime_b2y_lut_set_reg_0800((uint32_t)(param_1->field_0x8), (int)(1));
  iVar4 = param_2 * 2;
  prime_b2y_lut_set_reg_0800_2((uint32_t)(param_1->field_0x8), (ushort)(*(uint16_t *)(*(int *)(param_3 + 0x20) + iVar4)));
  iVar5 = param_2 * 4;
  psVar6 = *(short **)(*(int *)(param_3 + 0x1c) + iVar5);
  _cfg_14.sStack_14 = *psVar6 << 2;
  _cfg_14.sStack_12 = psVar6[1] << 2;
  _cfg_14.sStack_10 = psVar6[2] << 2;
  _cfg_14.sStack_e = psVar6[3] << 2;
  _cfg_14.sStack_c = psVar6[4] << 2;
  _cfg_14.sStack_a = psVar6[5] << 2;
  prime_b2y_lut_set_reg_0802((uint32_t)(param_1->field_0x8), (ushort *)(&_cfg_14.sStack_14));
  prime_b2y_lut_set_reg_080e((uint32_t)(param_1->field_0x8), (ushort)(*(uint16_t *)(*(int *)(param_3 + 8) + iVar4)));
  prime_b2y_lut_set_reg_080e_2((uint32_t)(param_1->field_0x8), (ushort)(*(uint16_t *)(*(int *)(param_3 + 0x10) + iVar4)));
  puVar2 = (volatile uint16_t *)prime_b2y_lut_set_reg_3000((uint32_t)(param_1->field_0x8));
  iVar1 = 0x1ff;
  iVar4 = *(int *)(*(int *)(param_3 + 4) + iVar5);
  iVar7 = 0;
  do {
    *puVar2 = *(uint16_t *)(iVar7 + iVar4);
    puVar2[1] = *(uint16_t *)(iVar7 + 2 + iVar4);
    puVar2[2] = *(uint16_t *)(iVar7 + 4 + iVar4);
    puVar2[3] = *(uint16_t *)(iVar7 + 6 + iVar4);
    puVar2 = puVar2 + 4;
    iVar1 = iVar1 + -1;
    iVar7 = iVar7 + 8;
  } while (-1 < iVar1);
  puVar2 = (volatile uint16_t *)prime_b2y_lut_set_reg_4000((uint32_t)(param_1->field_0x8));
  iVar1 = 0x1ff;
  iVar4 = *(int *)(*(int *)(param_3 + 0xc) + iVar5);
  iVar5 = 0;
  do {
    *puVar2 = *(uint16_t *)(iVar5 + iVar4);
    puVar2[1] = *(uint16_t *)(iVar5 + 2 + iVar4);
    puVar2[2] = *(uint16_t *)(iVar5 + 4 + iVar4);
    puVar2[3] = *(uint16_t *)(iVar5 + 6 + iVar4);
    puVar2 = puVar2 + 4;
    iVar1 = iVar1 + -1;
    iVar5 = iVar5 + 8;
  } while (-1 < iVar1);
  uVar3 = (uint32_t)prime_b2y_lut_set_reg_5000((uint32_t)(param_1->field_0x8));
  FUN_1052fd72((int)(param_3), (int)(param_2), (int)(uVar3));
  return;
}

/* @k10d free_object_if_flag_set_104ec594 @ 0x104ec594
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104ec594(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x14) = 0x105c2b4c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d deallocate_object_if_flagged_104ec5b6 @ 0x104ec5b6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Restores the vtable pointer and frees the object if the low bit of param_2 is set.
 * summary:
 *   This is virtual slot 1 of cls_105c2b5c, acting as a C++ deleting destructor. It writes
 *   the vtable address 0x105c2b5c back into the object header at offset 0x24, then calls
 *   heap_free on the object if param_2 & 1 is true. The heap_free callee is verified to be
 *   the operator delete used by C++ deleting destructors.
 * @end */

void deallocate_object_if_flagged_104ec5b6(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x24) = 0x105c2b5c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c2b6c_new @ 0x104ec5d8
 * name: verified (structural evidence: heap_alloc(0x3100) when NULL; stores vtable 0x105c2b6c; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2b6c (vtable 0x105c2b6c, 0x3100 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3100) when NULL; stores vtable 0x105c2b6c; returns param_1
 * @end */

uint32_t * cls_105c2b6c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x3100), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105c2b6c/*ROM*/;
    cls_105c2720_new(param_1 + 1);
    cls_105c2968_new(param_1 + 4);
    cls_105c29b0_new(param_1 + 7);
    cls_105c29f8_new(param_1 + 10);
    cls_105c2a58_new(param_1 + 0xd);
    cls_105c2be4_new(param_1 + 0x10);
    cls_105c2c2c_new(param_1 + 0x13);
    cls_105c2c74_new(param_1 + 0x16);
    cls_105c2cdc_new(param_1 + 0x19);
    cls_105d5428_new(param_1 + 0x1c);
    param_1[0x28] = 0x105c2b5c/*ROM*/;
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 0;
    param_1[0x23] = 0;
    param_1[0x24] = 0;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    param_1[0x27] = 0;
    param_1[0x32] = 0x105c2b5c/*ROM*/;
    param_1[0x29] = 0;
    param_1[0x2a] = 0;
    param_1[0x2b] = 0;
    param_1[0x2c] = 0;
    param_1[0x2d] = 0;
    param_1[0x2e] = 0;
    param_1[0x2f] = 0;
    param_1[0x30] = 0;
    param_1[0x31] = 0;
    param_1[0x3c] = 0x105c2b5c/*ROM*/;
    param_1[0x33] = 0;
    param_1[0x34] = 0;
    param_1[0x35] = 0;
    param_1[0x36] = 0;
    param_1[0x37] = 0;
    param_1[0x38] = 0;
    param_1[0x39] = 0;
    param_1[0x3a] = 0;
    param_1[0x3b] = 0;
    param_1[0x3e] = 0x1000;
    param_1[0x3f] = 8;
    fill_byte_array(param_1 + 0x40,0,0x1000);
    fill_byte_array(param_1 + 0x440,0,0x1000);
    fill_byte_array(param_1 + 0x840,0,0x1000);
  }
  return param_1;
}

/* @k10d cls_105c2b6c_delete @ 0x104ec762
 * name: verified (structural evidence: stores vtable 0x105c2b6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2b6c (vtable 0x105c2b6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2b6c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c2b6c_delete(cls_105c2b6c *param_1,uint param_2)

{
  if (param_1 != (cls_105c2b6c *)0x0) {
    param_1->field_0x0 = (uint32_t)((void *)0x105c2b6c/*ROM*/);
    param_1->field_0xf0 = 0x105c2b5c/*ROM*/;
    param_1->field_0xc8 = 0x105c2b5c/*ROM*/;
    param_1->field_0xa0 = 0x105c2b5c/*ROM*/;
    cls_105d5428_delete((cls_105d5428 *)&param_1->field_0x70,2);
    cls_105c2cdc_delete((cls_105c2cdc *)&param_1->field_0x64,2);
    cls_105c2c74_delete((cls_105c2c74 *)&param_1->field_0x58,2);
    cls_105c2c2c_delete((cls_105c2c2c *)&param_1->field_0x4c,2);
    cls_105c2be4_delete((cls_105c2be4 *)&param_1->field_0x40,2);
    cls_105c2a58_delete((cls_105c2a58 *)&param_1->field_0x34, 2);
    cls_105c29f8_delete((cls_105c29f8 *)&param_1->field_0x28, 2);
    cls_105c29b0_delete((cls_105c29b0 *)&param_1->field_0x1c, 2);
    cls_105c2968_delete((cls_105c2968 *)&param_1->field_0x10, 2);
    cls_105c2720_delete((cls_105c2720 *)&param_1->field_0x4, 2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d invoke_subobject_slot_two @ 0x104ec83e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on ten sub-objects at fixed offsets within a large object.
 * summary:
 *   The function takes a base pointer (param_1) and sequentially invokes virtual method
 *   slot 2 on ten distinct sub-objects located at offsets 0x4 through 0x70. All callees are
 *   verified as virtual slot 2 implementations of various small classes. The function
 *   returns 1 unconditionally. The specific behavior of slot 2 for each sub-class is not
 *   provided, so the higher-level camera role cannot be determined.
 * @end */

uint32_t invoke_subobject_slot_two(cls_105c2b6c *param_1,uint32_t param_2)

{
  store_query_result_at_offset_8_104eb9c4((cls_105c2720 *)&param_1->field_0x4);
  store_result_at_offset_eight_104ebc8e((cls_105c2968 *)&param_1->field_0x10);
  store_query_result_at_offset_8_104ebe80((cls_105c29b0 *)&param_1->field_0x1c);
  store_query_result_at_offset_8_104ebf8e((cls_105c29f8 *)&param_1->field_0x28);
  store_query_result_at_offset_8_104ec422((cls_105c2a58 *)&param_1->field_0x34);
  store_query_result_at_offset_8_104ed3ec((cls_105c2be4 *)&param_1->field_0x40);
  store_query_result_at_offset_8_104ed4f4((cls_105c2c2c *)&param_1->field_0x4c);
  store_result_at_offset_eight_104ed5dc((cls_105c2c74 *)&param_1->field_0x58);
  store_result_at_offset_eight_104ed82c((cls_105c2cdc *)&param_1->field_0x64);
  disp_chan_lookup_service_to_0x8((cls_105d5428 *)&param_1->field_0x70);
  return 1;
}

/* @k10d initialize_object_subfields_104ec8d6 @ 0x104ec8d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Initializes ten sub-objects and writes a fixed set of SDRAM pointers into a large
 *   object.
 * summary:
 *   The function calls virtual slot 3 on ten distinct sub-objects located at offsets 0x4
 *   through 0x70 of param_1, passing param_2 to all but the first. It then stores 28
 *   hardcoded pointers in the 0x8001xxxx SDRAM range into fields from offset 0x7c to 0xec.
 *   It returns 1. The specific camera subsystem role of these sub-objects is not
 *   determinable from the provided callee names.
 * @end */

uint32_t initialize_object_subfields_104ec8d6(cls_105c2b6c *param_1,uint32_t param_2)

{
  return_one_stub_104eb9e8((uint32_t)(&param_1->field_0x4));
  return_one_stub_104ebcb2((uint32_t)(&param_1->field_0x10),(uint32_t)(param_2));
  return_one_stub_104ebea4((uint32_t)(&param_1->field_0x1c),(uint32_t)(param_2));
  return_one_stub_104ebfb2((uint32_t)(&param_1->field_0x28),(uint32_t)(param_2));
  virtual_slot3_stub_104ec446((uint32_t)(&param_1->field_0x34),(uint32_t)(param_2));
  return_constant_one_104ed410((uint32_t)(&param_1->field_0x40),(uint32_t)(param_2));
  return_constant_one_104ed518((uint32_t)(&param_1->field_0x4c),(uint32_t)(param_2));
  return_one_stub_104ed600((uint32_t)(&param_1->field_0x58),(uint32_t)(param_2));
  return_one_stub_104ed850((uint32_t)(&param_1->field_0x64),(uint32_t)(param_2));
  disp_chan_vslot_return_one_a((uint32_t)(&param_1->field_0x70),(uint32_t)(param_2));
  param_1->field_0x7c = 0x8001369c/*SDRAM*/;
  param_1->field_0x8c = 0x80013864/*SDRAM*/;
  param_1->field_0x90 = 0x80013960/*SDRAM*/;
  param_1->field_0x9c = 0x80013edc/*SDRAM*/;
  param_1->field_0x80 = 0x80014398/*SDRAM*/;
  param_1->field_0x84 = 0x800147b4/*SDRAM*/;
  param_1->field_0x94 = 0x800144e0/*SDRAM*/;
  param_1->field_0x88 = 0x80014548/*SDRAM*/;
  param_1->field_0x98 = 0x800146cc/*SDRAM*/;
  param_1->field_0xa4 = 0x800136d4/*SDRAM*/;
  param_1->field_0xb4 = 0x80013890/*SDRAM*/;
  param_1->field_0xb8 = 0x8001397c/*SDRAM*/;
  param_1->field_0xc4 = 0x80013ef8/*SDRAM*/;
  param_1->field_0xa8 = 0x800143b4/*SDRAM*/;
  param_1->field_0xac = 0x800147d0/*SDRAM*/;
  param_1->field_0xbc = 0x800144fc/*SDRAM*/;
  param_1->field_0xb0 = 0x80014564/*SDRAM*/;
  param_1->field_0xc0 = 0x800146e8/*SDRAM*/;
  param_1->field_0xcc = 0x80013704/*SDRAM*/;
  param_1->field_0xdc = 0x800138c0/*SDRAM*/;
  param_1->field_0xe0 = 0x80013998/*SDRAM*/;
  param_1->field_0xec = 0x80013f14/*SDRAM*/;
  param_1->field_0xd0 = 0x800143d0/*SDRAM*/;
  param_1->field_0xd4 = 0x800147ec/*SDRAM*/;
  param_1->field_0xe4 = 0x80014518/*SDRAM*/;
  param_1->field_0xd8 = 0x80014594/*SDRAM*/;
  param_1->field_0xe8 = 0x80014704/*SDRAM*/;
  return 1;
}

/* @k10d initialize_ten_subobjects @ 0x104eca82
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls ten functions in sequence, each passing a pointer offset from the base object
 *   pointer.
 * summary:
 *   The function takes a base pointer (param_1) and invokes ten distinct code addresses.
 *   Each call passes a pointer calculated by adding a specific offset (ranging from 4 to
 *   0x70) to the base pointer. This pattern is consistent with initializing or resetting
 *   multiple sub-objects or fields within a larger structure. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */

void initialize_ten_subobjects(cls_105c2b6c *param_1)

{
  empty_stub_104eb9ec((uint32_t)(&param_1->field_0x4));
  empty_stub_104ebcb6((uint32_t)(&param_1->field_0x10));
  empty_stub_104ebea8((uint32_t)(&param_1->field_0x1c));
  empty_stub_104ebfb6((uint32_t)(&param_1->field_0x28));
  empty_stub_104ec44a((uint32_t)(&param_1->field_0x34));
  empty_stub_104ed414((uint32_t)(&param_1->field_0x40));
  empty_stub_104ed51c((uint32_t)(&param_1->field_0x4c));
  empty_stub_104ed604((uint32_t)(&param_1->field_0x58));
  empty_stub_104ed854((uint32_t)(&param_1->field_0x64));
  disp_chan_noop_return_arg0_a((uint32_t)(&param_1->field_0x70));
  return;
}

/* @k10d update_state_dependent_params @ 0x104ecb04
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Updates parameter structures and cached state flags based on changes in input mode and
 *   configuration values.
 * summary:
 *   The function compares fields in param_2 against cached values in
 *   uRam80010c8c-uRam80010c96. If changes are detected, it calls helper functions to update
 *   offsets in param_1 and writes mode-dependent values to param_4. It also performs
 *   additional structure updates and copies if param_2+0x20 is 1 or 2.
 * @end */

/* WARNING: Instruction at (ram,0x104ecc9a) overlaps instruction at (ram,0x104ecc98)
    */

void update_state_dependent_params(int param_1,int param_2,int param_3,int param_4)

{
  struct {
    int iStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    short sStack_24;
    uint16_t uStack_22;
    uint32_t uStack_20;
    uint32_t auStack_1c[5];  /* +0x10 */
  } _cfg_2c;
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint8_t uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  int *piVar15;
  bool bVar16;
  
  uVar13 = *(uint *)(param_2 + 0x14) & 0xffff;
  bVar16 = (uint)uRam80010c8c != (*(uint *)(param_2 + 0x38) & 0xffff);
  uVar2 = (uint)uRam80010c8e;
  uVar3 = *(uint *)(param_2 + 4);
  uVar6 = (uint)uRam80010c90;
  uVar11 = *(uint *)(param_2 + 0xc);
  uVar7 = (uint)uRam80010c92;
  uVar4 = *(uint *)(param_2 + 0x18);
  uVar8 = (uint)uRam80010c96;
  iVar9 = *(int *)(param_2 + 0x10);
  if (iVar9 == 0) {
    uVar5 = 0xfffffff6;
  }
  else if (iVar9 == 1) {
    uVar5 = 0xfffffffb;
  }
  else if (iVar9 == 2) {
    uVar5 = 0;
  }
  else if (iVar9 == 3) {
    uVar5 = 5;
  }
  else {
    if (iVar9 != 4) goto LAB_104ecbe0;
    uVar5 = 10;
  }
  *(uint32_t *)(param_4 + 0x2048) = uVar5;
LAB_104ecbe0:
  iVar12 = *(int *)(param_2 + 0x38);
  if (iVar12 == 0) {
    iVar14 = 0xa4;
  }
  else {
    iVar14 = 0xcc;
  }
  piVar15 = (int *)(iVar14 + param_1);
  if (*(char *)(param_2 + 0x60) != '\0') {
    piVar15 = (int *)(param_1 + 0x7c);
  }
  bVar1 = uVar2 != uVar13 || bVar16;
  if (bVar1) {
    uRam80010c8c = (ushort)iVar12;
  }
  if ((uVar2 != uVar13 || bVar16) || uVar6 != (uVar3 & 0xffff)) {
    call_virtual_with_six_short_args((cls_105c2be4 *)(param_1 + 0x40),*(uint *)(param_2 + 4) & 0xffff,
                 *(int **)(piVar15[6] + (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4));
    write_sensor_frame_data((cls_105c2a58 *)(param_1 + 0x34),*(uint *)(param_2 + 4) & 0xffff,
                 *(int *)(piVar15[1] + (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4));
    invoke_virtual_method_on_pair((cls_105c2c2c *)(param_1 + 0x4c),*(uint *)(param_2 + 4) & 0xffff,
                 *(int **)(piVar15[3] + (uint)*(byte *)(uVar13 + 0x105c2af1/*ROM*/) * 4));
    uRam80010c90 = (ushort)*(uint32_t *)(param_2 + 4);
  }
  if (bVar1 || (uVar7 != (uVar11 & 0xffff) || uVar8 != (uVar4 & 0xffff))) {
    iVar12 = *(int *)((uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4 + piVar15[8]);
    if (*(int *)(param_2 + 0x18) == 1) {
      uVar10 = 1;
    }
    else {
      uVar10 = 0;
    }
    *(uint8_t *)(iVar12 + 0x10) = uVar10;
    *(uint16_t *)(*(int *)(piVar15[8] + (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4) + 0x12) =
         *(uint16_t *)(iVar9 * 2 + 0x105c2b42/*ROM*/);
    write_sensor_config_block((cls_105c2968 *)(param_1 + 0x10),*(uint *)(param_2 + 0xc) & 0xffff,
                 *(int **)(piVar15[4] + (uint)*(byte *)(uVar13 + 0x105c2af1/*ROM*/) * 4));
    write_three_values_to_target_104ebeaa((cls_105c29b0 *)(param_1 + 0x1c),*(uint *)(param_2 + 0xc) & 0xffff,
                 *(int **)(piVar15[5] + (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4));
    apply_wb_gain_matrix((cls_105c29f8 *)(param_1 + 0x28),*(uint *)(param_2 + 0xc) & 0xffff,
                 *(int **)(piVar15[8] + (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4));
    reset_six_config_slots((cls_105d5428 *)(param_1 + 0x70));
    uRam80010c96 = (ushort)*(uint32_t *)(param_2 + 0x18);
    uRam80010c92 = (ushort)*(uint32_t *)(param_2 + 0xc);
  }
  iVar9 = (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4;
  *(int *)(*(int *)(piVar15[2] + iVar9) + 0x10) = param_4;
  read_two_values_via_handle((cls_105c2cdc *)(param_1 + 100),*(uint *)(param_2 + 8) & 0xffff,
               *(int *)(piVar15[2] + iVar9));
  uRam80010c94 = (uint16_t)*(uint32_t *)(param_2 + 8);
  iVar9 = (uint)*(byte *)(uVar13 + 0x105c2af1/*ROM*/) * 4;
  *(char *)(*(int *)(*piVar15 + iVar9) + 0x44) = (char)*(uint32_t *)(param_3 + 0x1c);
  write_parameter_block_to_target((cls_105c2720 *)(param_1 + 4),*(uint *)(param_2 + 4) & 0xffff,
               *(uint32_t **)(*piVar15 + iVar9));
  if ((*(int *)(param_2 + 0x20) == 1) || (*(int *)(param_2 + 0x20) == 2)) {
    iVar9 = (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4;
    *(int *)(*(int *)(*(int *)(param_1 + 0xac) + iVar9) + 0x10) = param_4;
    *(int *)(*(int *)(*(int *)(param_1 + 0xd4) + iVar9) + 0x10) = param_4;
    *(int *)(*(int *)(*(int *)(param_1 + 0x84) + iVar9) + 0x10) = param_4;
    if (*(char *)(param_2 + 0x60) == '\0') {
      _cfg_2c.iStack_2c = param_4 + 0x2c;
      iVar12 = param_4 + 0x102c;
      *(uint32_t *)(param_4 + 0x202c) =
           *(uint32_t *)
            ((*(uint *)(param_2 + 0xc) & 0xffff) * 4 + **(int **)(*(int *)(param_1 + 0xc4) + iVar9))
      ;
      *(uint32_t *)(param_4 + 0x2030) =
           *(uint32_t *)
            ((*(uint *)(param_2 + 0xc) & 0xffff) * 4 + **(int **)(*(int *)(param_1 + 0xec) + iVar9))
      ;
      iVar14 = param_1 + 0x2100;
      FUN_1053072c
                (*(uint32_t *)(*(int *)(param_1 + 0xac) + iVar9),*(uint *)(param_2 + 8) & 0xffff,
                 iVar14);
      xor_encrypt_buffer_block((uint *)(param_1 + 0xf4),(int)(iVar14),(int)(_cfg_2c.iStack_2c),(char *)(*(uint32_t *)(param_2 + 0x5c)));
      FUN_1053072c
                (*(uint32_t *)
                  (*(int *)(param_1 + 0xd4) + (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4),
                 *(uint *)(param_2 + 8) & 0xffff,iVar14);
    }
    else {
      FUN_1053072c
                (*(uint32_t *)(*(int *)(param_1 + 0x84) + iVar9),*(uint *)(param_2 + 8) & 0xffff,
                 param_1 + 0x2100);
      iVar9 = (uint)*(byte *)(uVar13 + 0x105c2aa0/*ROM*/) * 4;
      *(uint32_t *)(param_4 + 0x202c) =
           *(uint32_t *)
            ((*(uint *)(param_2 + 0xc) & 0xffff) * 4 + **(int **)(*(int *)(param_1 + 0x9c) + iVar9))
      ;
      *(uint32_t *)(param_4 + 0x2030) =
           *(uint32_t *)
            (**(int **)(*(int *)(param_1 + 0x9c) + iVar9) + (*(uint *)(param_2 + 0xc) & 0xffff) * 4)
      ;
      xor_encrypt_buffer_block((uint *)(param_1 + 0xf4),(int)(param_1 + 0x2100),(int)(param_1 + 0x100),(char *)(*(uint32_t *)(param_2 + 0x5c)));
      iVar12 = param_1 + 0x1100;
    }
    xor_encrypt_buffer_block((uint *)(param_1 + 0xf4),(int)(param_1 + 0x2100),(int)(iVar12),(char *)(*(uint32_t *)(param_2 + 0x5c)));
    _cfg_2c.uStack_26 = 0x20;
    _cfg_2c.uStack_28 = (short)*(uint32_t *)(param_1 + 0xfc);
    _cfg_2c.sStack_24 = (short)*(uint32_t *)(param_1 + 0xf8);
    _cfg_2c.uStack_22 = 0x400;
    _cfg_2c.uStack_20 = 0x15e6b7;
    _cfg_2c.auStack_1c[0] = *(uint32_t *)(param_1 + 0xf4);
    *(short *)(param_4 + 0x2034) = _cfg_2c.sStack_24 + 0x10;
    iVar9 = 0x10;
    do {
      iVar12 = iVar9 + -4;
      *(uint32_t *)((int)_cfg_2c.auStack_1c + iVar9) = *(uint32_t *)((int)&_cfg_2c.iStack_2c + iVar9);
      iVar9 = iVar12;
    } while (iVar12 != 0);
    iVar9 = 0x10;
    do {
      iVar12 = iVar9 + -4;
      *(uint32_t *)(iVar12 + param_4 + 0x2038) = *(uint32_t *)((int)_cfg_2c.auStack_1c + iVar9);
      iVar9 = iVar12;
    } while (iVar12 != 0);
  }
  return;
}

/* @k10d free_object_if_flag_set_104ed21e @ 0x104ed21e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104ed21e(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x14) = 0x105c2bc4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_104ed240 @ 0x104ed240
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104ed240(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x24) = 0x105c2bd4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105f91c0_delete @ 0x104ed262
 * name: verified (structural evidence: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f91c0 (vtable 0x105f91c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f91c0_delete(int param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != 0) {
    *(void **)(param_1 + 0x208) = &DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_104ed336,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(param_1 + 8,0x10,0x10,(void *)free_heap_if_flag_set_104ed2f6,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d alloc_and_zero_16_bytes_104ed2cc @ 0x104ed2cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_16_bytes_104ed2cc(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ed2f6 @ 0x104ed2f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104ed2f6(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_16_bytes_104ed30e @ 0x104ed30e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_16_bytes_104ed30e(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ed336 @ 0x104ed336
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104ed336(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c2be4_new @ 0x104ed34e
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2be4; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2be4 (vtable 0x105c2be4, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2be4; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c2be4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2be4/*ROM*/;
    param_1[1] = 0x105c2c14/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2be4_delete @ 0x104ed39e
 * name: verified (structural evidence: stores vtable 0x105c2be4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2be4 (vtable 0x105c2be4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2be4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c2be4_delete(cls_105c2be4 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2be4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2be4/*ROM*/);
    param_1->field_0x4 = 0x105c2c14/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_104ed3ec @ 0x104ed3ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Retrieves a pointer via get_or_init_sram_buffer_104277bc, passes it with constant 0xba
 *   to read_table_entry_field, and writes the resulting value to *(param_1 + 8). Returns 1
 *   unconditionally. The specific roles of the callees are unknown, so the operation is
 *   described mechanically as storing a computed value into the object structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_query_result_at_offset_8_104ed3ec(cls_105c2be4 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_constant_one_104ed410 @ 0x104ed410
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_one_104ed410(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ed414 @ 0x104ed414
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_constant_one_104ed410 0x104ed410)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104ed414(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_with_six_short_args @ 0x104ed416
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object, passing six 16-bit values gathered from an array
 *   of pointers.
 * summary:
 *   The function takes an object pointer (param_1), an index (param_2), and an array of six
 *   pointers (param_3). It doubles the index and uses it to read six 16-bit values from the
 *   memory locations pointed to by the array elements. It then calls a virtual function
 *   (slot 0) on the object located at param_1 + 8, passing these six values as arguments.
 *   The specific role of the data or the virtual method is not determinable from the
 *   pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) void call_virtual_with_six_short_args(cls_105c2be4 *param_1,int param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = param_2 * 2;
  prime_b2y_lut_set_reg_0300
            (param_1->field_0x8,*(uint16_t *)(*param_3 + iVar1),
             *(uint16_t *)(param_3[1] + iVar1),*(uint16_t *)(param_3[2] + iVar1),
             *(uint16_t *)(param_3[3] + iVar1),*(uint16_t *)(param_3[4] + iVar1));
  return;
}

/* @k10d cls_105c2c2c_new @ 0x104ed456
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2c2c; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2c2c (vtable 0x105c2c2c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2c2c; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c2c2c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2c2c/*ROM*/;
    param_1[1] = 0x105c2c5c/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2c2c_delete @ 0x104ed4a6
 * name: verified (structural evidence: stores vtable 0x105c2c2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2c2c (vtable 0x105c2c2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2c2c to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c2c2c_delete(cls_105c2c2c *param_1,uint param_2)

{
  if (param_1 != (cls_105c2c2c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2c2c/*ROM*/);
    param_1->field_0x4 = 0x105c2c5c/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_104ed4f4 @ 0x104ed4f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Retrieves a pointer via get_or_init_sram_buffer_104277bc, passes it with constant 0xba
 *   to read_table_entry_field, and writes the resulting value to *(param_1 + 8). Returns 1
 *   unconditionally. The specific roles of the callees are unknown, so the operation is
 *   described mechanically as storing a computed value into the object structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t store_query_result_at_offset_8_104ed4f4(cls_105c2c2c *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}


/* @k10d compute_offset_from_field @ 0x10521ff0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns a pointer offset computed from a field at param_1+0x10, or zero if the field is
 *   null.
 * summary:
 *   Reads the 32-bit value at offset 0x10 of the object pointed to by param_1. If that
 *   value is zero, the function returns 0. Otherwise it returns the value plus 0x20. No
 *   callees are invoked and no memory is written.
 * @end */

__attribute__((noinline, noipa)) int compute_offset_from_field(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x10) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 0x10) + 0x20;
  }
  return iVar1;
}

/* @k10d FUN_10522002 @ 0x10522002
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 999_unassigned (address-natural: after compute_offset_from_field 0x10521ff0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_10522002(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d FUN_10522008 @ 0x10522008
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 999_unassigned (address-natural: after compute_offset_from_field 0x10521ff0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_10522008(int param_1)

{
  return *(uint32_t *)(param_1 + 0x10);
}
