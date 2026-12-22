/*
 * SettingsCoreOpsB (72 core settings helpers from 167_, VA 0x10474dfa..0x10475f5a)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x10474dfa..0x10475f5a.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_b.h"
#include "object_base.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "calendar_date.h"
#include "event_node_ops_b.h"
#include "rtos_heap_pool.h"
#include "ptr_vec.h"
#include "runtime_list_ops.h"
#include "camera_model_info.h"
#include "rom_product_info.h"
#include "settings_pair_mgr.h"
#include "dcf_settings_proxy.h"
#include "settings_core_ops_c.h"
#include "settings_core_ops_d.h"
#include "settings_core_ops_e.h"

/* @k10d dispatch_three_way_on_param2 @ 0x10474dfa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of three handlers based on the value of param_2, returning the
 *   handler's result.
 * summary:
 *   The function acts as a simple switch on the integer parameter param_2. If param_2 is 0,
 *   1, or 2, it calls query_and_store_pair, validate_and_update_pair, or
 *   update_pair_if_changed respectively, passing param_1 and param_3 as arguments. For any
 *   other value, it returns 0. The specific roles of the callees are unknown, so the
 *   dispatch target's subsystem cannot be determined.
 * @end */

uint32_t dispatch_three_way_on_param2(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = query_and_store_pair(param_1,param_3);
  }
  else if (param_2 == 1) {
    uVar1 = validate_and_update_pair(param_1,param_3);
  }
  else if (param_2 == 2) {
    uVar1 = update_pair_if_changed(param_1,param_3);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d query_and_store_pair @ 0x10474e28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a state value from an object, performs conditional updates, and stores two
 *   16-bit results into a pointer.
 * summary:
 *   The function initializes a local variable to zero and passes it to
 *   read_field_at_offset_eight_104766f6 using a field at offset 8 of the first argument. If
 *   the result is non-zero, it retrieves a value via
 *   call_helper_with_field_at_offset_8_104767e6, calls
 *   invoke_virtual_slot_two_and_store_result and check_and_fetch_value_10476550 with that
 *   value, and potentially calls iterate_until_condition_met. It then retrieves another
 *   value via call_helper_with_offset_c_10476666 and writes both values as 16-bit shorts to
 *   the memory location pointed to by param_2. Returns 1 on success (non-zero initial
 *   state) or 0 otherwise.
 * @end */

__attribute__((noinline, noipa)) uint32_t query_and_store_pair(int param_1,uint16_t *param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int auStack_10[2];
  
  auStack_10[0] = 0;
  auStack_10[1] = 0;
  read_field_at_offset_eight_104766f6(*(uint32_t *)(param_1 + 8),&auStack_10[0]);
  uVar3 = 0;
  if (auStack_10[0] != 0) {
    iVar1 = call_helper_with_field_at_offset_8_104767e6(*(int *)(param_1 + 8));
    invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),iVar1,*(uint32_t *)(param_1 + 0xc));
    check_and_fetch_value_10476550(*(uint32_t *)(param_1 + 8),iVar1,&auStack_10[1]);
    if (auStack_10[1] == 0) {
      iVar1 = iterate_until_condition_met(param_1,iVar1);
      iVar2 = call_helper_with_field_at_offset_8_104767e6(*(int *)(param_1 + 8));
      if (iVar1 == iVar2) {
        return 0;
      }
    }
    uVar3 = call_helper_with_offset_c_10476666(*(int *)(param_1 + 8));
    *param_2 = (short)iVar1;
    param_2[1] = (short)uVar3;
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d validate_and_update_pair @ 0x10474ebe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t validate_and_update_pair(int param_1,ushort *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uStack_c;
  
  uVar3 = (uint)*param_2;
  uVar4 = (uint)param_2[1];
  if (((uVar3 != 0) && (uVar4 != 0)) &&
     (iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),uVar3,*(uint32_t *)(param_1 + 0xc)),
     iVar1 != 0)) {
    uVar2 = call_helper_with_offset_c_10476666(*(int *)(param_1 + 8));
    if (uVar4 == uVar2) {
      uStack_c = poll_until_target_value(param_1,uVar3);
      uVar2 = call_vtable_slot_at_offset_c(*(int *)(param_1 + 8));
    }
    else {
      uVar2 = call_with_offset_c_field_1047668a(*(int *)(param_1 + 8),uVar4);
      uStack_c = uVar3;
    }
    if ((uVar3 != uStack_c) || (uVar4 != uVar2)) {
      *param_2 = (ushort)uStack_c;
      param_2[1] = (ushort)uVar2;
      return 1;
    }
  }
  return 0;
}

/* @k10d update_pair_if_changed @ 0x10474f44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t update_pair_if_changed(int param_1,ushort *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uStack_c;
  
  uVar3 = (uint)*param_2;
  uVar4 = (uint)param_2[1];
  if (((uVar3 != 0) && (uVar4 != 0)) &&
     (iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),uVar3,*(uint32_t *)(param_1 + 0xc)),
     iVar1 != 0)) {
    uVar2 = call_vtable_slot_at_offset_c(*(int *)(param_1 + 8));
    if (uVar4 == uVar2) {
      uStack_c = iterate_until_condition_met(param_1,uVar3);
      uVar2 = call_helper_with_offset_c_10476666(*(int *)(param_1 + 8));
    }
    else {
      uVar2 = call_subroutine_with_offset_c_1047669c(*(int *)(param_1 + 8),uVar4);
      uStack_c = uVar3;
    }
    if ((uVar3 != uStack_c) || (uVar4 != uVar2)) {
      *param_2 = (ushort)uStack_c;
      param_2[1] = (ushort)uVar2;
      return 1;
    }
  }
  return 0;
}

/* @k10d iterate_until_condition_met @ 0x10474fca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops calling helper functions on an object until a check returns zero or a limit is
 *   reached.
 * summary:
 *   The function takes an object pointer (param_1) and a limit (param_2). It first calls
 *   read_field_at_offset_eight_104766f6 to check a state; if the state is not 1, it enters
 *   a loop. In each iteration, it calls call_subroutine_with_offset8 to get a value,
 *   invoke_virtual_slot_two_and_store_result to perform an operation, and
 *   check_and_fetch_value_10476550 to check a condition. The loop continues until the
 *   condition is met (returns 0) or the value equals the limit. The specific subsystem is
 *   not identifiable from the provided callees.
 * @end */

__attribute__((noinline, noipa)) int iterate_until_condition_met(int param_1,int param_2)

{
  uint uVar1;
  int auStack_10[2];
  
  auStack_10[0] = 0;
  read_field_at_offset_eight_104766f6(*(uint32_t *)(param_1 + 8),&auStack_10[0]);
  uVar1 = param_2;
  if (auStack_10[0] != 1) {
    do {
      uVar1 = call_subroutine_with_offset8(*(int *)(param_1 + 8),uVar1);
      invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),uVar1,*(uint32_t *)(param_1 + 0xc));
      auStack_10[1] = 0;
      check_and_fetch_value_10476550(*(uint32_t *)(param_1 + 8),uVar1,&auStack_10[1]);
      if (auStack_10[1] != 0) {
        return uVar1;
      }
    } while (uVar1 != (uint)param_2);
  }
  return uVar1;
}

/* @k10d poll_until_target_value @ 0x10475042
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int poll_until_target_value(int param_1,int param_2)

{
  uint uVar1;
  int auStack_10[2];
  
  auStack_10[0] = 0;
  read_field_at_offset_eight_104766f6(*(uint32_t *)(param_1 + 8),&auStack_10[0]);
  uVar1 = param_2;
  if (auStack_10[0] != 1) {
    do {
      uVar1 = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),uVar1);
      invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),uVar1,*(uint32_t *)(param_1 + 0xc));
      auStack_10[1] = 0;
      check_and_fetch_value_10476550(*(uint32_t *)(param_1 + 8),uVar1,&auStack_10[1]);
      if (auStack_10[1] != 0) {
        return uVar1;
      }
    } while (uVar1 != (uint)param_2);
  }
  return uVar1;
}

/* @k10d alloc_and_zero_struct_104750ba @ 0x104750ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_104750ba(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104750de @ 0x104750de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104750de(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_max_of_two_104750f6 @ 0x104750f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int return_max_of_two_104750f6(int param_1,int param_2)

{
  if (param_1 <= param_2) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d cls_105aa40c_new @ 0x104750fe
 * name: verified (structural evidence: heap_alloc(0x6c) when NULL; stores vtable 0x105aa40c; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa40c (vtable 0x105aa40c, 0x6c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x6c) when NULL; stores vtable 0x105aa40c; returns param_1
 * @end */

uint32_t * cls_105aa40c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x6c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa40c/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    alloc_and_init_0x20_object(param_1 + 3);
    alloc_and_init_0x3c_object(param_1 + 0xb);
    *(uint16_t *)(param_1 + 0x1a) = 0;
  }
  return param_1;
}

/* @k10d cls_105aa40c_delete @ 0x10475154
 * name: verified (structural evidence: stores vtable 0x105aa40c to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa40c (vtable 0x105aa40c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa40c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa40c_delete(cls_105aa40c *param_1, uint param_2)

{
  if (param_1 != (cls_105aa40c *)0x0) {
    param_1->field_0x0 = 0x105aa40c/*ROM*/;
    free_heap_if_flag_set_1047740c(((char *)param_1 + 0x2c),2);
    delete_object_if_owned(((char *)param_1 + 0xc),2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_source_104751a0 @ 0x104751a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a pointer and a timestamp into an object and initializes a sub-structure.
 * summary:
 *   The function writes the first word of param_2 to offset 4 of param_1 and the second
 *   word to offset 0x2c via a callee. It calls get_or_init_sram_buffer_10478858 to obtain a
 *   value stored at offset 8, likely a timestamp or ID. It returns 1 to indicate success.
 * @end */

uint32_t initialize_object_from_source_104751a0(void *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  
  puVar2 = (uint8_t *)param_2[1];
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  uVar1 = get_or_init_sram_buffer_10478858();
  *(uint32_t *)((int)param_1 + 8) = uVar1;
  copy_if_flag_set((uint8_t *)((int)param_1 + 0x2c),puVar2);
  return 1;
}

/* @k10d return_true_stub_104751d0 @ 0x104751d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105aa40c, which derives from cls_1059e4e0. No callees are present and no
 *   memory accesses occur.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_104751d0(void)

{
  return 1;
}

/* @k10d call_single_helper_104751d4 @ 0x104751d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 4) of class cls_105aa40c. It contains no local
 *   logic other than calling iterate_and_invoke_object_list. The specific behavior is
 *   entirely dependent on the unannotated callee.
 * @end */

void call_single_helper_104751d4(uint32_t param_x0)
{
  iterate_and_invoke_object_list((uint32_t)param_x0);
  return;
}

/* @k10d allocate_and_bind_object_104751dc @ 0x104751dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a new object instance and associates it with a parent structure after a
 *   validation check.
 * summary:
 *   The function first calls parse_three_digit_ascii_value with a field from param_1 and
 *   param_2, passing a local stack variable as an output parameter. If this check succeeds,
 *   it queries a state via get_bounded_array_element. If the state is zero, it constructs a
 *   new object using construct_cls_105aa3ec (constructor for cls_105aa3ec), initializes it
 *   with write_bytes_and_clear_flag and set_flag_and_call_on_zero, and links it to the
 *   parent via record_sample_index_in_buffer. If the state is non-zero and param_3 is set,
 *   it performs a different initialization path using set_flag_and_call_on_zero and
 *   update_max_value_if_larger. Returns 1 on successful allocation/linking, 0 otherwise.
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_and_bind_object_104751dc(int param_1,void *param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint16_t uStack_a;
  
  uStack_a = 0;
  iVar1 = parse_three_digit_ascii_value(*(uint32_t *)(param_1 + 8),param_2,&uStack_a);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = get_bounded_array_element((int *)(param_1 + 0xc),(uint)uStack_a);
    if (iVar1 == 0) {
      iVar1 = (uintptr_t)(construct_cls_105aa3ec(0));
      write_bytes_and_clear_flag(iVar1,param_2);
      set_flag_and_call_on_zero(iVar1,1);
      record_sample_index_in_buffer((int *)(param_1 + 0xc),uStack_a,iVar1);
      uVar2 = 1;
    }
    else if (param_3 != 0) {
      set_flag_and_call_on_zero(iVar1,0);
      update_max_value_if_larger(param_1,uStack_a);
    }
  }
  return uVar2;
}

/* @k10d invoke_virtual_slot_two_and_update @ 0x10475246
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object pointer from a struct field, calls its virtual slot 2 with argument
 *   3, and updates the field with a second parameter.
 * summary:
 *   The function calls get_bounded_array_element with the address of the field at offset
 *   0xc in param_1 to obtain an object pointer. If the pointer is non-null, it performs a
 *   virtual call to slot 2 (offset 0xc in the vtable) with the this-adjusted object and the
 *   integer 3. It then calls decrement_timer_and_rearm with the original field address and
 *   param_2. The function returns true if the object pointer was non-null.
 * @end */

bool invoke_virtual_slot_two_and_update(int param_1,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = (int *)get_bounded_array_element((int *)(param_1 + 0xc),param_2);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    decrement_timer_and_rearm((int *)(param_1 + 0xc),param_2);
  }
  return piVar1 != (int *)0x0;
}

/* @k10d iterate_and_invoke_object_list @ 0x1047527c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates a count from an object header, calling a virtual method on each item from a
 *   list, then finalizes the list.
 * summary:
 *   Reads a start and end index from offsets 0x28 and 0x2a of the input object. In a loop,
 *   it calls get_bounded_array_element to retrieve an item pointer from the list at offset
 *   0xc, and if valid, invokes virtual slot 1 (offset 0xc) on that item with an argument of
 *   3. After the loop, it calls zero_initialize_900_word_buffer on the list pointer and
 *   clears a field at offset 0x68. The specific camera subsystem role is not determinable
 *   from the provided pseudocode and unnamed callees.
 * @end */

__attribute__((noinline, noipa)) void iterate_and_invoke_object_list(int param_1)

{
  int *piVar1;
  ushort uVar2;
  
  uVar2 = *(short *)(param_1 + 0x28) + 100;
  if (uVar2 <= (ushort)(*(short *)(param_1 + 0x2a) + 100U)) {
    do {
      piVar1 = (int *)get_bounded_array_element((int *)(param_1 + 0xc),uVar2);
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 <= (ushort)(*(short *)(param_1 + 0x2a) + 100U));
  }
  zero_initialize_900_word_buffer((int *)(param_1 + 0xc));
  *(uint16_t *)(param_1 + 0x68) = 0;
  return;
}

/* @k10d call_helper_with_offset_pointer_104752e2 @ 0x104752e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes a pointer to the field at offset 0xc of param_1 to get_bounded_array_element and
 *   returns its result.
 * summary:
 *   This is a thin wrapper that extracts the pointer at param_1 + 0xc and forwards it as
 *   the sole argument to get_bounded_array_element. It returns the callee's return value
 *   unchanged. No other side effects or globals are touched.
 * @end */

/* Stock (0x104752e2) never writes r5: the caller's r5 is the index passed straight to get_bounded_array_element. */
__attribute__((noinline, noipa)) uint32_t call_helper_with_offset_pointer_104752e2(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_bounded_array_element((int *)(param_1 + 0xc),param_2);
  return uVar1;
}

/* @k10d FUN_104752ec @ 0x104752ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 167_settings_manager (address-natural: after call_helper_with_offset_pointer_104752e2 0x104752e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_104752ec(int param_1)

{
  return *(uint *)(param_1 + 0x24) & 0xffff;
}

/* @k10d add_offset_to_struct_field @ 0x104752f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the value of a short field at offset 0x2a in the given structure plus 100.
 * summary:
 *   The function reads a 16-bit signed value from param_1 + 0x2a and adds the constant 100
 *   to it. No other memory is accessed and no callees are invoked. The meaning of the field
 *   at offset 0x2a is not determinable from the provided pseudocode or caller context.
 * @end */

__attribute__((noinline, noipa)) short add_offset_to_struct_field(int param_1)

{
  return *(short *)(param_1 + 0x2a) + 100;
}

/* @k10d FUN_10475306 @ 0x10475306
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 167_settings_manager (address-natural: after add_offset_to_struct_field 0x104752f6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) ushort FUN_10475306(int param_1)

{
  ushort uVar1;
  
  uVar1 = *(short *)(param_1 + 0x2a) + 100;
  if (uVar1 <= *(ushort *)(param_1 + 0x68)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d FUN_10475326 @ 0x10475326
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_10475306 0x10475306)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
short FUN_10475326(int param_1)

{
  return *(short *)(param_1 + 0x28) + 100;
}

/* @k10d get_value_from_struct_field @ 0x10475336
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 16-bit value from a struct based on a parameter match or a helper lookup.
 * summary:
 *   The function first calls get_bounded_array_element on a pointer offset by 0xc from
 *   param_1. If the result is non-zero, it checks if param_2 matches the value at offset
 *   0x2a (plus 100). If it matches, it returns the value at offset 0x28 (plus 100).
 *   Otherwise, it calls find_first_nonzero_in_table with the offset pointer and param_2,
 *   returning that result. If the initial check fails, it returns 0.
 * @end */

uint get_value_from_struct_field(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = get_bounded_array_element((int *)(param_1 + 0xc),param_2);
  uVar2 = 0;
  if (iVar1 != 0) {
    if (param_2 == ((int)*(short *)(param_1 + 0x2a) + 100U & 0xffff)) {
      uVar2 = (int)*(short *)(param_1 + 0x28) + 100U & 0xffff;
    }
    else {
      uVar2 = find_first_nonzero_in_table((int *)(param_1 + 0xc),param_2);
    }
  }
  return uVar2;
}

/* @k10d get_curve_point_value @ 0x10475376
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a value from a 100-point lookup table based on an index, using a cached value
 *   if the index matches.
 * summary:
 *   The function first calls get_bounded_array_element on a pointer at offset 0xc of the
 *   input structure to check validity. If valid, it compares the input index (param_2)
 *   against a cached index stored at offset 0x28 (adjusted by +100). If they match, it
 *   returns the cached value from offset 0x2a (adjusted by +100). Otherwise, it calls
 *   find_last_nonzero_index to compute the value for the given index. The +100 offset
 *   suggests the table indices or values are stored with a bias, possibly to handle signed
 *   values or a specific range.
 * @end */

uint get_curve_point_value(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = get_bounded_array_element((int *)(param_1 + 0xc),param_2);
  uVar2 = 0;
  if (iVar1 != 0) {
    if (param_2 == ((int)*(short *)(param_1 + 0x28) + 100U & 0xffff)) {
      uVar2 = (int)*(short *)(param_1 + 0x2a) + 100U & 0xffff;
    }
    else {
      uVar2 = find_last_nonzero_index((int *)(param_1 + 0xc),param_2);
    }
  }
  return uVar2;
}

/* @k10d clamp_counter_to_100_999 @ 0x104753b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

ushort clamp_counter_to_100_999(int param_1)

{
  uint32_t uVar1;
  short sVar2;
  ushort uVar3;
  
  uVar1 = add_offset_to_struct_field((uint32_t)param_1);
  sVar2 = return_max_of_two_104750f6(uVar1,*(uint16_t *)(param_1 + 0x68));
  uVar3 = sVar2 + 1;
  if (uVar3 < 100) {
    uVar3 = 100;
  }
  else if (999 < uVar3) {
    uVar3 = 0;
  }
  return uVar3;
}

/* @k10d poll_flag_until_timeout @ 0x104753e2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status flag via a callee until it clears or a 16-bit timeout counter expires.
 * summary:
 *   The function first checks the status returned by get_bounded_array_element on the
 *   object at param_1+0xc. If non-zero, it enters a loop that increments a 16-bit counter
 *   starting from *(short*)(param_1+0x28)+100, re-polling get_bounded_array_element each
 *   iteration until the counter exceeds param_2. It counts how many times the flag was non-
 *   zero and stores that count in *param_3. Returns 1 if the polling loop executed, 0
 *   otherwise. The specific hardware or subsystem being polled is not identifiable from the
 *   pseudocode alone.
 * @end */

uint32_t poll_flag_until_timeout(int param_1,int param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  uVar3 = 0;
  iVar2 = get_bounded_array_element((int *)(param_1 + 0xc),param_2);
  iVar4 = 0;
  if (iVar2 != 0) {
    for (uVar1 = (int)*(short *)(param_1 + 0x28) + 100; (int)(uVar1 & 0xffff) <= param_2;
        uVar1 = (uVar1 & 0xffff) + 1) {
      iVar2 = get_bounded_array_element((int *)(param_1 + 0xc),uVar1);
      iVar4 = iVar4 + (uint)(iVar2 != 0);
    }
    uVar3 = 1;
    *param_3 = iVar4;
  }
  return uVar3;
}

/* @k10d process_event_with_retry_10475438 @ 0x10475438
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t process_event_with_retry_10475438(int param_1)

{
  void *pvVar1;
  int iVar2;
  uint32_t *puVar3;
  uint32_t auStack_5c[1];
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar3 = (uint32_t *)auStack_5c;
  _cfg_40.auStack_40[0] = 0;
  _cfg_40.auStack_40[1] = 0;
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
  _cfg_40.uStack_38 = 0;
  iterate_and_invoke_object_list(param_1);
  iVar2 = *(int *)(param_1 + 4);
  pvVar1 = (void *)FUN_1047796e((int)(param_1 + 0x2c));
  *puVar3 = (uint32_t)&_cfg_40.auStack_40[0];
  iVar2 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar2), pvVar1, (void *)uRam8000ff00, 1, *puVar3);
  if (iVar2 != 0) {
    do {
      allocate_and_bind_object_104751dc(param_1,&_cfg_40.cStack_28,1);
      iVar2 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
    } while (iVar2 != 0);
    iterate_and_invoke_virtual_methods(param_1);
  }
  sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
  return 1;
}

/* @k10d iterate_and_invoke_virtual_methods @ 0x104754ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a range of indices, calling virtual methods on objects retrieved from a
 *   container.
 * summary:
 *   The function iterates from a start value (param_1+0x28 + 100) to an end value
 *   (param_1+0x2a + 100). In each iteration, it calls get_bounded_array_element to get an
 *   object pointer. If the object is valid, it invokes virtual slot 3 (offset 0x1c) and, if
 *   that returns 0, invokes virtual slot 1 (offset 0xc) with argument 3. It then calls
 *   decrement_timer_and_rearm with the current index. The specific subsystem is not
 *   identifiable from the provided context.
 * @end */

__attribute__((noinline, noipa)) void iterate_and_invoke_virtual_methods(int param_1)

{
  int *piVar1;
  int iVar2;
  ushort uVar3;
  
  uVar3 = *(short *)(param_1 + 0x28) + 100;
  if (uVar3 <= (ushort)(*(short *)(param_1 + 0x2a) + 100U)) {
    do {
      piVar1 = (int *)get_bounded_array_element((int *)(param_1 + 0xc),uVar3);
      if ((piVar1 != (int *)0x0) &&
         (iVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),
         iVar2 == 0)) {
        (**(code **)(*piVar1 + 0xc))((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
        decrement_timer_and_rearm((int *)(param_1 + 0xc),uVar3);
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 <= (ushort)(*(short *)(param_1 + 0x2a) + 100U));
  }
  return;
}

/* @k10d process_object_via_virtual_call @ 0x10475560
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t process_object_via_virtual_call(int param_1,uint32_t param_2,uint16_t *param_3)

{
  int *piVar1;
  uint32_t uVar2;
  void *pvVar3;
  int iVar4;
  void *pvVar5;
  uint32_t uVar6;
  int iVar7;
  struct {   /* stock frame layout: SP-0x38 .. SP-0x8 (0x30 bytes) */
    cls_105ab468 cStack_38;  /* +0x00 */
    uint16_t auStack_18[3];  /* +0x20 */
    uint8_t _pad_26[1];  /* +0x26 */
    uint8_t auStack_11[9];  /* +0x27 */
  } _cfg_38;
  
  uVar6 = 0;
  piVar1 = (int *)call_helper_with_offset_pointer_104752e2(param_1,(uint32_t)param_2);
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    copy_8_byte_block_if_valid(param_1 + 0x2c,(void*)(uVar2));
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_38.cStack_38));
    pvVar5 = *(void **)(param_1 + 4);
    pvVar3 = (void *)FUN_104779aa((int)(param_1 + 0x2c));
    iVar4 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(pvVar5), pvVar3, &_cfg_38.cStack_38);
    if (iVar4 != 0) {
      iVar4 = 8;
      do {
        iVar7 = iVar4 + -1;
        *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + 7) =
             *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + -0xd);
        iVar4 = iVar7;
      } while (iVar7 != 0);
      iVar4 = 8;
      do {
        iVar7 = iVar4 + -1;
        *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + -1) = *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + 7)
        ;
        iVar4 = iVar7;
      } while (iVar7 != 0);
      calendar_date_copy(param_3,_cfg_38.auStack_18);
      calendar_date_delete(_cfg_38.auStack_18,2);
      uVar6 = 1;
    }
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_38.cStack_38), 2);
  }
  return uVar6;
}

/* @k10d update_max_value_if_larger @ 0x10475620
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates a 16-bit field at offset 0x68 in a structure to param_2 if param_2 is greater
 *   than the current value.
 * summary:
 *   The function reads a 16-bit unsigned value from param_1 + 0x68 and compares it to
 *   param_2. If param_2 is larger, it writes param_2 (truncated to 16 bits) back to that
 *   location. This is a standard 'max' update operation on a structure field, likely
 *   tracking a peak or maximum value for some parameter.
 * @end */

__attribute__((noinline, noipa)) void update_max_value_if_larger(int param_1,int param_2)

{
  if ((int)(uint)*(ushort *)(param_1 + 0x68) < param_2) {
    *(short *)(param_1 + 0x68) = (short)param_2;
  }
  return;
}

/* @k10d alloc_two_word_pair_1047562e @ 0x1047562e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void alloc_two_word_pair_1047562e(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
  }
  return;
}

/* @k10d free_if_heap_flag_set_1047564e @ 0x1047564e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_if_heap_flag_set_1047564e(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d construct_cls_105aa3ec @ 0x10475666
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs an instance of cls_105aa3ec by allocating memory and initializing its vtable
 *   and fields.
 * summary:
 *   Allocates 0x10 bytes via allocate_heap_pool2_block if param_1 is null. Calls
 *   cls_105c12a0_new to initialize the base class. Sets the vtable pointer to 0x105aa3ec
 *   and zeroes two specific fields at offsets 0xd and 0x4. Returns the object pointer.
 * @end */

__attribute__((noinline, noipa)) cls_105c12a0 * construct_cls_105aa3ec(cls_105c12a0 *param_1)

{
  if ((param_1 != (cls_105c12a0 *)0x0) ||
     (param_1 = (cls_105c12a0 *)allocate_heap_pool2_block((void *)0x10), param_1 != (cls_105c12a0 *)0x0)) {
    cls_105c12a0_new(param_1);
    param_1->field_0x0 = 0x105aa3ec/*ROM*/;
    *(uint8_t *)((int)&param_1[3].field_0x0 + 1) = 0;
    *(uint8_t *)&param_1[1].field_0x0 = 0;
  }
  return param_1;
}

/* @k10d init_class_105aa3ec_object @ 0x1047569e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object of class cls_105aa3ec by setting its vtable pointer and calling
 *   the base class constructor.
 * summary:
 *   Checks if the object pointer is non-null. Sets the first word to the vtable address
 *   0x105aa3ec. Calls destructor_cls_105c12a0, which is the virtual method slot 1 of the
 *   base class cls_105c12a0, likely acting as the base class constructor. If the second
 *   parameter's least significant bit is set, calls release_heap_block_10475726 to perform
 *   additional initialization.
 * @end */

void init_class_105aa3ec_object(uint32_t *param_1,uint param_2)

{
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105aa3ec/*ROM*/;
    destructor_cls_105c12a0(param_1,0);
    if ((param_2 & 1) != 0) {
      release_heap_block_10475726(param_1);
    }
  }
  return;
}

/* @k10d write_bytes_and_clear_flag @ 0x104756ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 bytes to a struct offset and clears a byte at offset 0xc.
 * summary:
 *   The function calls an external routine at 0x1054534e to copy 8 bytes from param_2 to
 *   the memory location at param_1 + 4. It then writes 0 to the byte at param_1 + 0xc. No
 *   other operations are performed.
 * @end */

__attribute__((noinline, noipa)) void write_bytes_and_clear_flag(int param_1,void *param_2)

{
  FUN_1054534e((int)(param_1 + 4), (int)(param_2), (int)(8));
  *(uint8_t *)(param_1 + 0xc) = 0;
  return;
}

/* @k10d FUN_104756ec @ 0x104756ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 167_settings_manager (address-natural: after write_bytes_and_clear_flag 0x104756ce)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104756ec(int param_1)

{
  return param_1 + 4;
}

/* @k10d set_flag_and_call_on_zero @ 0x104756f0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_2 to byte offset 0xd of the object in param_1 and calls
 *   clear_struct_field_at_offset_4 when param_2 is zero.
 * summary:
 *   Stores a single byte into the structure pointed to by param_1 at offset 0xd. If the
 *   stored value is 0, it invokes the uncharacterized callee
 *   clear_struct_field_at_offset_4. No other side effects or MMIO accesses are visible in
 *   the pseudocode.
 * @end */

__attribute__((noinline, noipa)) void set_flag_and_call_on_zero(int param_1,int param_2)

{
  *(char *)(param_1 + 0xd) = (char)param_2;
  if (param_2 == 0) {
    clear_struct_field_at_offset_4((uint32_t)param_1);
  }
  return;
}

/* @k10d FUN_10475700 @ 0x10475700
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 167_settings_manager (address-natural: after set_flag_and_call_on_zero 0x104756f0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10475700(int param_1)

{
  return *(uint8_t *)(param_1 + 0xd);
}

/* @k10d allocate_heap_pool2_block @ 0x10475706
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a block from pool 2 of the system heap using the given size parameter.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and passes it to
 *   mempool_get_block with pool index 2 and the provided size parameter. Returns the
 *   allocated block pointer or 0 on failure. The caller is a constructor/destructor body,
 *   suggesting this is used for object initialization.
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_heap_pool2_block(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_1,2);
  return uVar2;
}

/* @k10d release_heap_block_10475726 @ 0x10475726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_10475726(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_1);
  return;
}

/* @k10d allocate_from_heap_pool_two_10475744 @ 0x10475744
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a block from pool 2 of the system heap using the given parameter.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and passes it along with
 *   param_1 to mempool_get_block, specifying pool index 2. The return value of
 *   mempool_get_block is discarded, so the allocated block pointer is not returned to the
 *   caller. No camera-specific subsystem is indicated by the code or callees.
 * @end */

void allocate_from_heap_pool_two_10475744(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,param_1,2);
  return;
}

/* @k10d release_heap_block_10475764 @ 0x10475764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_10475764(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_1);
  return;
}

/* @k10d clear_struct_field_at_offset_4 @ 0x10475782
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void clear_struct_field_at_offset_4(int param_1)

{
  *(uint8_t *)(param_1 + 4) = 0;
  return;
}

/* @k10d alloc_and_init_0x20_object @ 0x1047578a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104757a4) overlaps instruction at (ram,0x104757a2)
    */

__attribute__((noinline, noipa)) int alloc_and_init_0x20_object(void *param_1)

{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x20), param_1 != 0)) {
    ptr_vec_new_with_capacity((PtrVec *)param_1,900,NULL);
    *(uint32_t *)((int)param_1 + 0x18) = 0;
    *(uint16_t *)((int)param_1 + 0x1c) = 0xff9c;
    *(uint16_t *)((int)param_1 + 0x1e) = 0xff9c;
  }
  return (int)param_1;
}

/* @k10d delete_object_if_owned @ 0x104757ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys an object via a class delete routine and frees its heap block when the
 *   ownership flag is set.
 * summary:
 *   Takes a pointer and a flags word. If the pointer is non-NULL it calls
 *   ptr_vec_delete with a second argument of 2, then checks bit 0 of param_2 and calls
 *   heap_free on the pointer when set. This mirrors the C++ deleting-destructor idiom where
 *   the heap block is only released when the object was heap-allocated.
 * @end */

__attribute__((noinline, noipa)) void delete_object_if_owned(void *param_1,uint param_2)

{
  if ((param_1 != 0) && (ptr_vec_delete((PtrVec *)param_1,2), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d record_sample_index_in_buffer @ 0x104757fc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a value at an index returned by subtract_100_from_param within a buffer and
 *   updates min/max tracking fields.
 * summary:
 *   Calls subtract_100_from_param to obtain an index iVar1. If the index is valid (0 to
 *   899), writes param_3 to the buffer at offset iVar1*4 and increments the count at
 *   param_1[6]. Updates the minimum index at param_1+7 and maximum index at param_1+0x1e if
 *   the current index is more extreme than the stored values or if the stored value is -100
 *   (initialization sentinel). The caller is allocate_and_bind_object_104751dc.
 * @end */

/* WARNING: Instruction at (ram,0x10475836) overlaps instruction at (ram,0x10475834)
    */

__attribute__((noinline, noipa)) void record_sample_index_in_buffer(int *param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = subtract_100_from_param((uint32_t)param_1, (uint32_t)param_2);
  if ((-1 < iVar1) && (iVar1 < 900)) {
    *(uint32_t *)(*param_1 + iVar1 * 4) = param_3;
    param_1[6] = param_1[6] + 1;
    if ((*(short *)(param_1 + 7) == -100) || (iVar1 < *(short *)(param_1 + 7))) {
      *(short *)(param_1 + 7) = (short)iVar1;
    }
    if ((*(short *)((int)param_1 + 0x1e) == -100) || (*(short *)((int)param_1 + 0x1e) < iVar1)) {
      *(short *)((int)param_1 + 0x1e) = (short)iVar1;
    }
  }
  return;
}

/* @k10d decrement_timer_and_rearm @ 0x10475852
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a timer slot, decrements a count, and re-arms two timeout values if they match
 *   the cleared slot.
 * summary:
 *   Calls subtract_100_from_param to get an index (0-899). If valid, it zeros the entry at
 *   that index in the array pointed to by param_1 and decrements the counter at param_1[6].
 *   It then checks if the index matches the values stored at offsets 0x14 and 0x1e; if so,
 *   it calls find_first_nonzero_in_table or find_last_nonzero_index respectively to compute
 *   a new value, subtracts 100, and stores the result back to the offset. The specific
 *   subsystem (e.g., AF, AE, timer) is not identifiable from the provided callees.
 * @end */

__attribute__((noinline, noipa)) void decrement_timer_and_rearm(int *param_1,uint32_t param_2)

{
  int iVar1;
  short sVar2;
  
  iVar1 = subtract_100_from_param((uint32_t)param_1, (uint32_t)param_2);
  if ((-1 < iVar1) && (iVar1 < 900)) {
    *(uint32_t *)(*param_1 + iVar1 * 4) = 0;
    param_1[6] = param_1[6] + -1;
    if (iVar1 == *(short *)(param_1 + 7)) {
      sVar2 = find_first_nonzero_in_table(param_1,param_2);
      *(short *)(param_1 + 7) = sVar2 + -100;
    }
    if (iVar1 == *(short *)((int)param_1 + 0x1e)) {
      sVar2 = find_last_nonzero_index(param_1,param_2);
      *(short *)((int)param_1 + 0x1e) = sVar2 + -100;
    }
  }
  return;
}

/* @k10d zero_initialize_900_word_buffer @ 0x104758b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a 900-word array and sets two 16-bit fields to 0xff9c.
 * summary:
 *   The function takes a pointer to a structure, zeroes out the first 900 32-bit words
 *   (3600 bytes) in a loop, then sets the 7th word (index 6) to 0. It also writes the
 *   16-bit value 0xff9c to offsets 0x1c and 0x1e within the structure. No callees are
 *   invoked.
 * @end */

__attribute__((noinline, noipa)) void zero_initialize_900_word_buffer(int *param_1)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    *(uint32_t *)(*param_1 + iVar1 * 4) = 0;
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 900);
  param_1[6] = 0;
  *(uint16_t *)(param_1 + 7) = 0xff9c;
  *(uint16_t *)((int)param_1 + 0x1e) = 0xff9c;
  return;
}

/* @k10d get_bounded_array_element @ 0x104758e2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the element at an index from a pointer array, or 0 if the index is outside
 *   0..899.
 * summary:
 *   Calls subtract_100_from_param to obtain an index value. If the index is negative or
 *   greater than 899, returns 0. Otherwise, dereferences param_1 to get a base pointer and
 *   returns the 32-bit value at offset index*4. The callee subtract_100_from_param is
 *   unnamed, so the specific subsystem role cannot be determined.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_bounded_array_element(int *param_1, uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = subtract_100_from_param((uint32_t)(param_1),(short)(param_2));
  if ((iVar1 < 0) || (899 < iVar1)) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint32_t *)(*param_1 + iVar1 * 4);
  }
  return uVar2;
}

/* @k10d find_first_nonzero_in_table @ 0x1047590a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint find_first_nonzero_in_table(int *param_1,short param_2)

{
  int iVar1;
  
  iVar1 = (int)(short)(param_2 + -99);
  if (iVar1 < 900) {
    do {
      if (*(int *)(iVar1 * 4 + *param_1) != 0) {
        return iVar1 + 100U & 0xffff;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 900);
  }
  return 0;
}

/* @k10d find_last_nonzero_index @ 0x10475944
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint find_last_nonzero_index(int *param_1,short param_2)

{
  int iVar1;
  
  iVar1 = (int)(short)(param_2 + -0x65);
  if (-1 < iVar1) {
    do {
      if (*(int *)(iVar1 * 4 + *param_1) != 0) {
        return iVar1 + 100U & 0xffff;
      }
      iVar1 = (int)(short)((short)iVar1 + -1);
    } while (-1 < iVar1);
  }
  return 0;
}

/* @k10d subtract_100_from_param @ 0x10475976
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the second parameter minus 100, truncated to a 16-bit signed value.
 * summary:
 *   The function ignores the first parameter and performs a simple arithmetic operation on
 *   the second. It subtracts the constant 100 from param_2 and returns the result as a
 *   16-bit signed integer. No memory accesses, MMIO operations, or kernel calls are
 *   present.
 * @end */

__attribute__((noinline, noipa)) int subtract_100_from_param(uint32_t param_1,short param_2)

{
  return (int)(short)(param_2 + -100);
}

/* @k10d get_or_create_ram_object @ 0x10475980
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_create_ram_object(void)

{
  if (iRam80048798 == 0) {
    iRam80048798 = 1;
    cls_105aa448_new((uint32_t *)(0x80048790/*SDRAM*/));
    prepend_to_singly_linked_list((uint32_t *)(0x8000ff08/*SDRAM*/));
  }
  return 0x80048790/*SDRAM*/;
}

/* @k10d store_result_at_offset_four_104759b2 @ 0x104759b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t store_result_at_offset_four_104759b2(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = camera_model_info_new(0);
  *(uint32_t *)((int)param_1 + 4) = uVar1;
  return 1;
}

/* @k10d return_1_stub_104759ce @ 0x104759ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 167_settings_manager (address-natural: after store_result_at_offset_four_104759b2 0x104759b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_104759ce(void)

{
  return 1;
}

/* @k10d empty_stub_104759d2 @ 0x104759d2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after store_result_at_offset_four_104759b2 0x104759b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104759d2(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_on_first_char @ 0x104759d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_on_first_char(uint32_t param_x0,uint32_t param_x1,uint32_t param_x2,uint32_t param_x3)

{
  
  if (*(char *)param_x3 == '\0') {
    call_init_then_dispatch_two_params((uint32_t)param_x0,(uint32_t)param_x1,param_x2);
  }
  else {
    format_two_byte_pair_as_ascii((uint32_t)param_x0, (uint32_t)param_x1, (uint32_t)param_x2, (uint32_t)param_x3);
  }
  return;
}

/* @k10d dispatch_on_flag_check @ 0x104759e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status flag and conditionally calls a handler, returning a 0/1/2 status code.
 * summary:
 *   The function calls check_operation_via_helper to retrieve a status value. If the value
 *   is non-zero, it returns 0. If the value is zero, it calls compare_and_apply_two_fields
 *   with the four input parameters. If compare_and_apply_two_fields returns non-zero, the
 *   function returns 1; otherwise, it returns 2. This pattern suggests a state-machine
 *   dispatch or a conditional operation wrapper.
 * @end */

uint32_t dispatch_on_flag_check(uint32_t param_1,char *param_2,uint16_t *param_3,uint16_t *param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 2;
  iVar1 = check_operation_via_helper((uint32_t)param_1,(void *)(uint32_t)param_2);
  if (iVar1 == 0) {
    iVar1 = compare_and_apply_two_fields(param_1,param_2,param_3,param_4);
    if (iVar1 != 0) {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d call_init_then_dispatch_two_params @ 0x10475a1c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an init helper, then invokes a function pointer with a field from param_1 and a
 *   result passed to a second helper.
 * summary:
 *   The function first calls format_int_as_three_digit_string with no arguments. It then
 *   dereferences a function pointer at 0x10459360, passing the value at offset 4 of
 *   param_1, and stores the result in a local variable. Finally, it calls
 *   copy_null_terminated_string with the value at offset 3 of param_2 and the result from
 *   the previous call. The specific roles of the callees and the data structures are not
 *   clear from the provided information.
 * @end */

__attribute__((noinline, noipa)) void call_init_then_dispatch_two_params(int param_1,int param_2, uint32_t param_3)

{
  void *pvVar1;
  
  format_int_as_three_digit_string(param_1,(char *)(param_2),param_3);
  pvVar1 = (void *)rom_info_get_dcf_dir_suffix((uint32_t)(*(uint32_t *)(param_1 + 4)));
  copy_null_terminated_string((char *)(param_2 + 3),pvVar1);
  return;
}

/* @k10d format_two_byte_pair_as_ascii @ 0x10475a46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void format_two_byte_pair_as_ascii(uint32_t param_1,int param_2,uint32_t param_3,int param_4)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  
  format_int_as_three_digit_string((uint32_t)param_1,(char *)(uint32_t)param_2,(uint32_t)param_3);
  bVar2 = read_byte_at_offset_two(*(void **)(param_4 + 4));
  bVar3 = read_byte_at_offset_three(*(void **)(param_4 + 4));
  cVar1 = *(char *)(param_4 + 1);
  *(uint8_t *)(param_2 + 3) = 0x5f;
  if (cVar1 == '\0') {
    *(byte *)(param_2 + 4) = bVar3 / 10 + 0x30;
    *(byte *)(param_2 + 5) = bVar3 % 10 + 0x30;
    *(byte *)(param_2 + 6) = bVar2 / 10 + 0x30;
    *(byte *)(param_2 + 7) = bVar2 % 10 + 0x30;
  }
  else {
    *(byte *)(param_2 + 4) = bVar2 / 10 + 0x30;
    *(byte *)(param_2 + 5) = bVar2 % 10 + 0x30;
    *(byte *)(param_2 + 6) = bVar3 / 10 + 0x30;
    *(byte *)(param_2 + 7) = bVar3 % 10 + 0x30;
  }
  *(uint8_t *)(param_2 + 8) = 0;
  return;
}

/* @k10d format_int_as_three_digit_string @ 0x10475c08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void format_int_as_three_digit_string(uint32_t param_1,char *param_2,int param_3)

{
  char cVar1;
  
  *param_2 = (char)(param_3 / 100) + '0';
  cVar1 = (char)(param_3 / 10);
  param_2[1] = cVar1 + (char)((param_3 / 10) / 10) * -10 + '0';
  param_2[2] = (char)param_3 + '0' + cVar1 * -10;
  return;
}

/* @k10d check_operation_via_helper @ 0x10475d12
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a function pointer from an object field and returns whether a helper call
 *   succeeds.
 * summary:
 *   Reads a code pointer from offset 4 of the object in param_1 and calls it to obtain a
 *   context pointer. Passes that context and param_2 to compare_null_terminated_strings,
 *   then returns true if the helper returns 0. The specific subsystem is not identifiable
 *   from the available callees.
 * @end */

__attribute__((noinline, noipa)) bool check_operation_via_helper(int param_1,void *param_2)

{
  void *pvVar1;
  int iVar2;
  
  pvVar1 = (void *)rom_info_get_dcf_dir_suffix((uint32_t)(*(uint32_t *)(param_1 + 4)));
  iVar2 = compare_null_terminated_strings(pvVar1,param_2);
  return iVar2 == 0;
}

/* @k10d compare_and_apply_two_fields @ 0x10475d3e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Compares two field descriptors and, if they match, writes their values into a target
 *   buffer.
 * summary:
 *   The function first checks if param_3 is non-null and calls
 *   dcf_settings_proxy_get_instance and dcf_settings_proxy_is_color_srgb to determine an initial
 *   offset or mode (iVar1). It then checks if the first character of param_2 is an
 *   underscore. If so, it compares three properties of param_3 and param_4 using
 *   read_first_word_1045c66c, read_byte_at_offset_two, and read_byte_at_offset_three. If
 *   all match, it calls compare_two_digit_ascii_value and check_two_digit_ascii_value to
 *   write data from param_4 into the buffer at param_2, using the previously determined
 *   offsets. It returns 1 if both writes succeed, otherwise 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t compare_and_apply_two_fields(uint32_t param_1,char *param_2,uint16_t *param_3,uint16_t *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  char cVar5;
  uint8_t uVar6;
  int iVar7;
  uint32_t uStack_18;
  
  uStack_18 = 0;
  if (param_3 != (uint16_t *)0x0) {
    iVar1 = dcf_settings_proxy_is_color_srgb((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
    iVar7 = 1;
    if (iVar1 == 0) {
      iVar7 = 3;
      iVar1 = 1;
    }
    else {
      iVar1 = 3;
    }
    if (*param_2 == '_') {
      iVar2 = read_first_word_1045c66c(param_3);
      iVar3 = read_first_word_1045c66c(param_4);
      if (iVar2 == iVar3) {
        cVar4 = read_byte_at_offset_two(param_3);
        cVar5 = read_byte_at_offset_two(param_4);
        if (cVar4 == cVar5) {
          cVar4 = read_byte_at_offset_three(param_3);
          cVar5 = read_byte_at_offset_three(param_4);
          if (cVar4 == cVar5) {
            uVar6 = read_byte_at_offset_two(param_4);
            iVar7 = compare_two_digit_ascii_value(param_1,param_2 + iVar7,uVar6);
            if (iVar7 != 0) {
              uVar6 = read_byte_at_offset_three(param_4);
              iVar1 = check_two_digit_ascii_value(param_1,param_2 + iVar1,uVar6);
              if (iVar1 != 0) {
                uStack_18 = 1;
              }
            }
          }
        }
      }
    }
  }
  return uStack_18;
}

/* @k10d compare_two_digit_ascii_value @ 0x10475e12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t compare_two_digit_ascii_value(uint32_t param_1,byte *param_2,uint param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((((DAT_106220f1[*param_2] & 0x20) != 0) && ((DAT_106220f1[param_2[1]] & 0x20) != 0)) &&
     (uVar1 = 1, ((*param_2 - 0x30) * 10 + (param_2[1] - 0x30) & 0xffff) != param_3)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d check_two_digit_ascii_value @ 0x10475e54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t check_two_digit_ascii_value(uint32_t param_1,byte *param_2,uint param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((((DAT_106220f1[*param_2] & 0x20) != 0) && ((DAT_106220f1[param_2[1]] & 0x20) != 0)) &&
     (uVar1 = 1, ((*param_2 - 0x30) * 10 + (param_2[1] - 0x30) & 0xffff) != param_3)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d cls_105aa448_new @ 0x10475e96
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa448; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa448 (vtable 0x105aa448, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa448; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105aa448_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa448/*ROM*/;
    param_1[1] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa448_delete @ 0x10475ed0
 * name: verified (structural evidence: stores vtable 0x105aa448 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa448 (vtable 0x105aa448): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa448 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa448_delete(cls_105aa448 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa448 *)0x0) {
    param_1->field_0x0 = 0x105aa448/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d get_or_create_singleton_10475f06 @ 0x10475f06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_10475f06(void)

{
  if (iRam800487a4 == 0) {
    iRam800487a4 = 1;
    cls_105aa470_new((uint32_t *)(0x8004879c/*SDRAM*/));
    prepend_to_singly_linked_list((uint32_t *)(0x8000ff1c/*SDRAM*/));
  }
  return 0x8004879c/*SDRAM*/;
}

/* @k10d store_result_at_offset_four_10475f38 @ 0x10475f38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t store_result_at_offset_four_10475f38(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = camera_model_info_new(0);
  *(uint32_t *)((int)param_1 + 4) = uVar1;
  return 1;
}

/* @k10d return_1_stub_10475f54 @ 0x10475f54
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 167_settings_manager (address-natural: after store_result_at_offset_four_10475f38 0x10475f38)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_10475f54(void)

{
  return 1;
}

/* @k10d empty_stub_10475f58 @ 0x10475f58
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after store_result_at_offset_four_10475f38 0x10475f38)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_10475f58(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_three_param_helpers @ 0x10475f5a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions with the same first two arguments and varying
 *   third/fourth parameters.
 * summary:
 *   The function is a thin wrapper that forwards its arguments to three callees:
 *   copy_four_bytes_from_source receives param_1, param_2, param_4, and param_5;
 *   write_integer_as_four_ascii_digits receives param_1, param_2, and param_3; and
 *   allocate_and_init_buffer_10476180 receives param_1, param_2, and param_4. No local
 *   state is modified and no return value is produced. The specific subsystem role cannot
 *   be determined because the callees are unnamed.
 * @end */

bool call_three_param_helpers(int param_1,void *param_2,int param_3,int param_4,byte param_5)

{
  copy_four_bytes_from_source(param_1,(int)param_2,param_4,(uint)param_5);
  write_integer_as_four_ascii_digits(param_1,(int)param_2,param_3);
  /* stock returns this call's result (it is the last call; r4 untouched after it) */
  return allocate_and_init_buffer_10476180(param_1,(int)param_2,param_4);
}

