/*
 * SettingsCoreOpsC (72 core settings helpers from 167_, VA 0x10475f86..0x10476ee6)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x10475f86..0x10476ee6.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_c.h"
#include "rom_product_info.h"
#include "dcf_ext_registry.h"
#include "object_base.h"
#include "calendar_date.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "cluster_map.h"
#include "settings_core_ops_a.h"
#include "settings_core_ops_b.h"
#include "settings_core_ops_d.h"
#include "settings_core_ops_e.h"

/* @k10d copy_four_bytes_from_source @ 0x10475f86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void copy_four_bytes_from_source(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if ((param_3 == 1) || (param_4 == 0)) {
    iVar1 = rom_info_get_adobergb_prefix((uint32_t)(*(uint32_t *)(param_1 + 4)));
    iVar2 = 4;
  }
  else {
    iVar1 = rom_info_get_srgb_prefix();
    iVar2 = 4;
  }
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + param_2) = *(uint8_t *)(iVar2 + iVar1);
  } while (iVar2 != 0);
  return;
}

/* @k10d write_integer_as_four_ascii_digits @ 0x10475fcc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Formats a 32-bit integer into four ASCII digit characters at a given buffer offset.
 * summary:
 *   The function takes an integer value (param_3) and writes its decimal representation as
 *   four ASCII characters into the buffer pointed to by param_2, starting at offset 4. It
 *   performs standard integer-to-ASCII conversion by dividing by powers of 10 and adding
 *   the '0' character constant. The first parameter (param_1) is unused in the visible
 *   code. No callees are invoked, and no MMIO or camera-specific registers are touched.
 * @end */

void write_integer_as_four_ascii_digits(uint32_t param_1,int param_2,int param_3)

{
  char cVar1;
  
  *(char *)(param_2 + 4) = (char)(param_3 / 1000) + '0';
  *(char *)(param_2 + 5) = (char)(param_3 / 100) + (char)((param_3 / 100) / 10) * -10 + '0';
  cVar1 = (char)(param_3 / 10);
  *(char *)(param_2 + 6) = cVar1 + (char)((param_3 / 10) / 10) * -10 + '0';
  *(char *)(param_2 + 7) = (char)param_3 + '0' + cVar1 * -10;
  return;
}

/* @k10d allocate_and_init_buffer_10476180 @ 0x10476180
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer via helper, writes a 0x2e marker at offset 8, and copies data to
 *   offset 9.
 * summary:
 *   Normalizes param_3 to 0 if it is 1. Calls dcf_ext_registry_get_instance to get a
 *   context, then dcf_ext_registry_find_by_type to allocate a pointer. If successful, writes
 *   0x2e to *(param_2 + 8) and calls copy_null_terminated_string to copy data from the
 *   allocated pointer to param_2 + 9. Returns true if allocation succeeded.
 * @end */

bool allocate_and_init_buffer_10476180(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  void *pvVar2;
  
  if (param_3 == 1) {
    param_3 = 0;
  }
  uVar1 = dcf_ext_registry_get_instance();
  pvVar2 = (void *)dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar1,param_3);
  if (pvVar2 != 0) {
    *(uint8_t *)(param_2 + 8) = 0x2e;
    copy_null_terminated_string((char *)(param_2 + 9),pvVar2);
  }
  return pvVar2 != 0;
}

/* @k10d cls_105aa470_new @ 0x104761c6
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa470; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa470 (vtable 0x105aa470, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa470; returns param_1
 * @end */

uint32_t * cls_105aa470_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa470/*ROM*/;
    param_1[1] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa470_delete @ 0x10476200
 * name: verified (structural evidence: stores vtable 0x105aa470 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa470 (vtable 0x105aa470): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa470 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa470_delete(cls_105aa470 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa470 *)0x0) {
    param_1->field_0x0 = 0x105aa470/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105aa498_new @ 0x10476236
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105aa498; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa498 (vtable 0x105aa498, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105aa498; returns param_1
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t * cls_105aa498_new(uint32_t *param_1)

{
  uint8_t *puVar1;
  uint8_t *puVar2;
  uint8_t auStack_18 [16];
  
  puVar1 = auStack_18;
  puVar2 = auStack_18;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), puVar2 = puVar1, param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa498/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    *(uint16_t *)(param_1 + 5) = 9999;
    puVar2[3] = 0;
    puVar2[7] = 0;
    puVar2[0xb] = 0;
    puVar2[0xf] = 0;
    calendar_date_new((uint16_t *)((int)param_1 + 0x16),(uint)_DAT_105a5c18/*ROM*/,1,1,puVar2[3],puVar2[7],
                 puVar2[0xb],puVar2[0xf]);
  }
  return param_1;
}

/* @k10d cls_105aa498_delete @ 0x104762b2
 * name: verified (structural evidence: stores vtable 0x105aa498 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa498 (vtable 0x105aa498): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa498 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa498_delete(cls_105aa498 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa498 *)0x0) {
    param_1->field_0x0 = 0x105aa498/*ROM*/;
    calendar_date_delete(((char *)param_1 + 0x16),2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_struct_and_init_buffer @ 0x104762f6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies three 32-bit fields from a source struct to an offset in a destination object
 *   and initializes a new buffer.
 * summary:
 *   The function writes param_2[1], param_2[2], and param_2[3] to offsets 4, 8, and 0xc of
 *   param_1. It then calls alloc_and_init_0x3c_object with a NULL argument, likely
 *   allocating a buffer, and stores the result at offset 0x10 of param_1. Finally, it calls
 *   copy_if_flag_set to initialize or copy data into the new buffer using the first pointer
 *   from param_2. The specific camera subsystem role is not determinable from the provided
 *   pseudocode and unknown callees.
 * @end */

uint32_t copy_struct_and_init_buffer(void *param_1,uint32_t *param_2)

{
  uint8_t *puVar1;
  uint8_t *puVar2;
  
  puVar2 = (uint8_t *)*param_2;
  *(uint32_t *)((int)param_1 + 4) = param_2[1];
  *(uint32_t *)((int)param_1 + 8) = param_2[2];
  *(uint32_t *)((int)param_1 + 0xc) = param_2[3];
  puVar1 = (uint8_t *)alloc_and_init_0x3c_object((void *)0x0);
  *(uint8_t **)((int)param_1 + 0x10) = puVar1;
  copy_if_flag_set(puVar1,puVar2);
  return 1;
}

/* @k10d return_true_stub_10476330 @ 0x10476330
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105aa498 that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role
 *   cannot be determined from the code alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_10476330(void)

{
  return 1;
}

/* @k10d call_subobject_method_with_arg_3_10476334 @ 0x10476334
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the object pointer stored at offset 0x10 with argument 3.
 * summary:
 *   This is virtual slot 4 of cls_105aa498. It dereferences the pointer at param_1+0x10 and
 *   calls free_heap_if_flag_set_1047740c with that pointer and the constant 3. No other
 *   side effects are visible.
 * @end */

void call_subobject_method_with_arg_3_10476334(int param_1)

{
  free_heap_if_flag_set_1047740c(*(void **)(param_1 + 0x10),3);
  return;
}

/* @k10d call_helper_on_field_at_offset_8_10476348 @ 0x10476348
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at param_1+8 to process_event_with_retry_10475438 and returns.
 * summary:
 *   A one-line wrapper that dereferences the fourth word of the object pointed to by
 *   param_1 and forwards it as the sole argument to process_event_with_retry_10475438. No
 *   other side effects are visible in this function. The role of
 *   process_event_with_retry_10475438 is unknown, so the camera subsystem cannot be
 *   inferred.
 * @end */

uint32_t call_helper_on_field_at_offset_8_10476348(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = process_event_with_retry_10475438(*(uint32_t *)(param_1 + 8));
  return uVar1;
}

/* @k10d invoke_virtual_slot_two_and_store_result @ 0x1047635a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object pointer, calls its virtual slot 2, and passes the result to a
 *   helper.
 * summary:
 *   The function retrieves a pointer from param_1+8 via
 *   call_helper_with_offset_pointer_104752e2. If non-null, it performs a virtual call to
 *   slot 2 (offset 0x14) with a this-adjustment from offset 0x10. The return value is
 *   passed to copy_8_byte_block_if_valid along with param_3, and the final return value
 *   comes from update_state_on_mismatch.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_slot_two_and_store_result(int param_1,uint32_t param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = (int *)call_helper_with_offset_pointer_104752e2(*(int *)(param_1 + 8),(uint32_t)param_2);
  uVar2 = 0;
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    copy_8_byte_block_if_valid(param_3,(void*)(uVar2));
    uVar2 = update_state_on_mismatch(*(uint32_t *)(param_1 + 0xc),param_3);
  }
  return uVar2;
}

/* @k10d call_helper_with_offset8_value_104763ac @ 0x104763ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at param_1+8 to iterate_and_invoke_object_list and returns.
 * summary:
 *   Single-instruction wrapper that dereferences the field at offset 8 of the object
 *   pointed to by param_1 and forwards it as the sole argument to
 *   iterate_and_invoke_object_list. No other side effects are visible in this function. The
 *   caller is call_two_helpers_on_field_c.
 * @end */

void call_helper_with_offset8_value_104763ac(int param_1)

{
  iterate_and_invoke_object_list(*(uint32_t *)(param_1 + 8));
  return;
}

/* @k10d call_subroutine_with_offset_c_104763be @ 0x104763be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at param_1+0xc to iterate_and_invoke_slot_two and returns.
 * summary:
 *   One-line trampoline that dereferences the field at offset 0xc of the object pointed to
 *   by param_1 and forwards it as the sole argument to iterate_and_invoke_slot_two. No
 *   other side effects, no globals touched, no camera subsystem indicated by the code or
 *   the single unnamed callee.
 * @end */

void call_subroutine_with_offset_c_104763be(int param_1)

{
  iterate_and_invoke_slot_two(*(uint32_t *)(param_1 + 0xc));
  return;
}

/* @k10d execute_three_step_operation @ 0x104763d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Performs a sequential three-stage operation on an object, returning success only if all
 *   stages complete.
 * summary:
 *   The function calls call_helper_with_offset_pointer_104752e2 with a field from param_1
 *   (offset 8) as a precondition check. If successful, it calls
 *   invoke_virtual_slot_two_and_store_result with param_1, a value from param_2, and a
 *   field from param_1 (offset 0x10). Finally, it calls read_field_at_offset_c with a field
 *   from param_1 (offset 0xc), stores the result in param_3, and returns 1 on success or 0
 *   on any failure.
 * @end */

uint32_t execute_three_step_operation(int param_1,uint16_t *param_2,int *param_3)

{
  uint16_t uVar1;
  uint32_t uVar2;
  int iVar3;
  
  uint16_t uVar4;

  uVar1 = param_2[0];   /* stock lduh @r5: the key, passed on in the call's delay slot (mov r9,r5) */
  uVar4 = param_2[1];   /* stock lduh @(2,r5): the field read_field_at_offset_c takes */
  iVar3 = call_helper_with_offset_pointer_104752e2(*(int *)(param_1 + 8),(uint32_t)uVar1);
  if (iVar3 == 0) {
    uVar2 = 0;
  }
  else {
    iVar3 = invoke_virtual_slot_two_and_store_result(param_1,uVar1,*(uint32_t *)(param_1 + 0x10));
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      iVar3 = read_field_at_offset_c(*(int *)(param_1 + 0xc),(uint)uVar4);
      *param_3 = iVar3;
      uVar2 = 1;
      if (iVar3 == 0) {
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

/* @k10d process_event_with_callback_10476426 @ 0x10476426
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event, invokes a virtual handler, and dispatches the result to a listener.
 * summary:
 *   The function first calls invoke_virtual_slot_two_and_store_result to validate the input
 *   object and event ID. If valid, it retrieves a handler object via read_field_at_offset_c
 *   and calls its virtual method at offset 0x1c. Upon success, it constructs a temporary
 *   object (auStack_44), initializes it with alloc_and_init_0x3c_object and
 *   copy_string_to_offset_10477b94, and sets a parameter from param_2. It then calls
 *   sdfs_locked_find_first to dispatch the event data and finally cleans up the
 *   temporary objects. Returns 1 on success, 0 on failure.
 * @end */

uint32_t process_event_with_callback_10476426(int param_1,uint16_t *param_2,uint32_t param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  void *pvVar4;
  uint32_t *puVar5;
  uint32_t auStack_a0[1];
  uint32_t uStack_8c;
  struct {   /* stock SP-0x7c .. SP-0x8 (0x74 bytes): 0x18-byte find header + cls_105ab468 + 0x3c obj */
    uint32_t auStack_7c[2];
    uint8_t uStack_74;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_64;  /* +0x18 */
    uint8_t auStack_44[60];  /* +0x38 */
  } _cfg_7c;
  
  puVar5 = (uint32_t *)auStack_a0;
  uStack_8c = 0;
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,*param_2,*(uint32_t *)(param_1 + 0x10));
  if (((iVar1 != 0) && (piVar2 = (int *)read_field_at_offset_c(*(int *)(param_1 + 0xc),(uint)(ushort)param_2[1]), piVar2 != (int *)0x0)
      ) && (iVar1 = (((vtbl_entry*)(*piVar2))[3].fn)
                              ((int)((vtbl_entry*)(*piVar2))[3].adj + (int)piVar2,param_3), iVar1 != 0))
  {
    alloc_and_init_0x3c_object(_cfg_7c.auStack_44);
    copy_string_to_offset_10477b94(_cfg_7c.auStack_44);
    format_integer_as_four_digits_10477702(_cfg_7c.auStack_44,(uint)(ushort)param_2[1]);
    uVar3 = dcf_ext_registry_get_instance();
    uVar3 = (uint32_t)(dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar3,param_3));
    FUN_104778ee((int)(_cfg_7c.auStack_44), (int)(uVar3), (int)(3));
    _cfg_7c.auStack_7c[0] = 0;
    _cfg_7c.auStack_7c[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_7c.cStack_64));
    _cfg_7c.uStack_74 = 0;
    iVar1 = *(int *)(param_1 + 4);
    pvVar4 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
    uVar3 = FUN_10477aaa((int)(_cfg_7c.auStack_44));
    *puVar5 = (uint32_t)(&_cfg_7c.auStack_7c[0]);
    sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar1), pvVar4, (void*)(uVar3), 0, *puVar5);
    sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_7c.auStack_7c[0]);
    sd_file_info_assign((SdFileInfo *)(uintptr_t)(param_4), (SdFileInfo *)(uintptr_t)(&_cfg_7c.cStack_64));
    uStack_8c = 1;
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_7c.cStack_64), 2);
    free_heap_if_flag_set_1047740c(_cfg_7c.auStack_44,2);
  }
  return uStack_8c;
}

/* @k10d check_and_fetch_value_10476550 @ 0x10476550
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a validation function with object fields and, if successful, retrieves a value
 *   via a function pointer.
 * summary:
 *   The function passes param_1, param_2, and the field at offset 0x10 to
 *   invoke_virtual_slot_two_and_store_result. If the result is non-zero, it dereferences
 *   the function pointer at offset 0xc of param_1 and calls it, storing the return value in
 *   *param_3. It returns true if the initial check passed.
 * @end */

bool check_and_fetch_value_10476550(int param_1,uint32_t param_2,uint32_t *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,param_2,*(uint32_t *)(param_1 + 0x10));
  if (iVar1 != 0) {
    uVar2 = FUN_10476cca((int)(*(uint32_t *)(param_1 + 0xc)));
    *param_3 = uVar2;
  }
  return iVar1 != 0;
}

/* @k10d call_helper_or_fallback @ 0x1047657c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with three args and, if it returns non-zero, invokes a function pointer
 *   stored in the object.
 * summary:
 *   Invokes invoke_virtual_slot_two_and_store_result with param_1, param_2, and the value
 *   at param_1+0x10. If the result is zero, returns zero. Otherwise, dereferences the
 *   pointer at param_1+0xc and calls it as a function, returning its result. The object
 *   layout suggests a vtable-like or callback dispatch pattern.
 * @end */

uint32_t call_helper_or_fallback(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,param_2,*(uint32_t *)(param_1 + 0x10));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = FUN_10476cca((int)(*(uint32_t *)(param_1 + 0xc)));
  }
  return uVar2;
}

/* @k10d check_and_fetch_value_104765a4 @ 0x104765a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a validation function with three arguments and, if successful, retrieves a value
 *   from a second function using a field from the input structure.
 * summary:
 *   The function first calls invoke_virtual_slot_two_and_store_result with param_1,
 *   param_2, and the value at offset 0x10 of param_1. If this call returns non-zero, it
 *   calls count_matching_entries_in_range with the value at offset 0xc of param_1 and
 *   stores the result in the location pointed to by param_3. It returns true if the initial
 *   check passed, false otherwise. The specific roles of the callees and the structure
 *   fields are unknown.
 * @end */

__attribute__((noinline, noipa)) bool check_and_fetch_value_104765a4(int param_1,uint32_t param_2,uint32_t *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,param_2,*(uint32_t *)(param_1 + 0x10));
  if (iVar1 != 0) {
    uVar2 = count_matching_entries_in_range(*(uint32_t *)(param_1 + 0xc));
    *param_3 = uVar2;
  }
  return iVar1 != 0;
}

/* @k10d call_two_helpers_if_first_succeeds @ 0x104765d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a first helper with three args and, if it returns non-zero, calls a second helper
 *   with three args, returning the second's result.
 * summary:
 *   Invokes invoke_virtual_slot_two_and_store_result with param_1, *param_2, and the dword
 *   at param_1+0x10. If that call returns non-zero, it invokes iterate_and_count_successes
 *   with the dword at param_1+0xc, param_2[1], and param_3, returning that value; otherwise
 *   returns 0. No other side effects are visible in this function.
 * @end */

uint32_t call_two_helpers_if_first_succeeds(int param_1,uint16_t *param_2,int *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,*param_2,*(uint32_t *)(param_1 + 0x10));
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = iterate_and_count_successes(*(uint32_t *)(param_1 + 0xc),param_2[1],param_3);
  }
  return uVar2;
}

/* @k10d dispatch_param_by_type_10476604 @ 0x10476604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_param_by_type_10476604(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,param_2,*(uint32_t *)(param_1 + 0x10));
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = cluster_map_get_cursor((ClusterMap *)(uintptr_t)((int)(param_3)));
    if (iVar1 == 0) {
      uVar2 = iterate_and_write_object_list(param_1,param_3);
    }
    else if (iVar1 == 1) {
      uVar2 = iterate_and_dispatch_list_items(param_1,param_3);
    }
    else if (iVar1 == 2) {
      uVar2 = iterate_list_and_notify(param_1,param_3);
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d call_vtable_slot_at_offset_c @ 0x10476654
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_vtable_slot_at_offset_c(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = FUN_10476d2e((int)(*(uint32_t *)(param_1 + 0xc)));
  return uVar1;
}

/* @k10d call_helper_with_offset_c_10476666 @ 0x10476666
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at param_1+0xc and passes it to read_offset_0x12_field,
 *   returning the result.
 * summary:
 *   This is a thin wrapper that dereferences a pointer field at offset 0xc of the object in
 *   param_1 and forwards it as the sole argument to read_offset_0x12_field. The return
 *   value of the callee is passed directly back to the caller. No other side effects or
 *   globals are touched.
 * @end */

uint32_t call_helper_with_offset_c_10476666(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = read_offset_0x12_field(*(uint32_t *)(param_1 + 0xc));
  return uVar1;
}

/* @k10d call_with_offset_c_field_10476678 @ 0x10476678
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0xc of the object in param_1 and passes it to
 *   clamp_counter_to_range, returning the result.
 * summary:
 *   A one-line wrapper that dereferences param_1 + 0xc and forwards that value as the sole
 *   argument to clamp_counter_to_range, returning whatever that callee returns. No other
 *   side effects or globals are touched. The role of clamp_counter_to_range is unknown, so
 *   the higher-level meaning cannot be determined.
 * @end */

uint32_t call_with_offset_c_field_10476678(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = clamp_counter_to_range(*(uint32_t *)(param_1 + 0xc));
  return uVar1;
}

/* @k10d call_with_offset_c_field_1047668a @ 0x1047668a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0xc of the object in param_1 and passes it to
 *   lookup_value_by_key, returning the result.
 * summary:
 *   A one-line thunk that dereferences param_1 + 0xc and forwards that value as the sole
 *   argument to lookup_value_by_key. The return value of lookup_value_by_key is returned
 *   directly to the caller. No other side effects are visible in this function.
 * @end */

uint32_t call_with_offset_c_field_1047668a(int param_1, uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = lookup_value_by_key(*(uint32_t *)(param_1 + 0xc),param_2);
  return uVar1;
}

/* @k10d call_subroutine_with_offset_c_1047669c @ 0x1047669c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from param_1+0xc and passes it as the sole argument to
 *   get_cached_value_by_key, returning the result.
 * summary:
 *   This is a thin wrapper that dereferences the field at offset 0xc of the object pointed
 *   to by param_1 and forwards it to the callee get_cached_value_by_key. The return value
 *   of the callee is passed directly back to the caller. No other side effects or globals
 *   are touched.
 * @end */

uint32_t call_subroutine_with_offset_c_1047669c(int param_1, uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_cached_value_by_key(*(uint32_t *)(param_1 + 0xc),param_2);
  return uVar1;
}

/* @k10d call_subroutine_with_offset_c_104766ae @ 0x104766ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the integer at offset 0xc of the object pointed to by param_1 and passes it to
 *   read_field_at_offset_c, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences a pointer field at offset 0xc of the input
 *   structure and forwards that value as the sole argument to read_field_at_offset_c. The
 *   return value of read_field_at_offset_c is returned directly to the caller. No other
 *   side effects, globals, or camera-specific operations are visible in the pseudocode.
 * @end */

uint32_t call_subroutine_with_offset_c_104766ae(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = read_field_at_offset_c(*(int *)(param_1 + 0xc),param_2);
  return uVar1;
}

/* @k10d forward_param_to_callee_104766c0 @ 0x104766c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts a field at offset 0xc from param_1 and passes it with param_2 to
 *   allocate_and_link_event_object.
 * summary:
 *   This function is a thin wrapper that reads the 4-byte value at offset 0xc of the object
 *   pointed to by param_1 and forwards it as the first argument to
 *   allocate_and_link_event_object, along with param_2. It performs no other operations or
 *   side effects. The specific role of the field and the callee is not determinable from
 *   the provided information.
 * @end */

void forward_param_to_callee_104766c0(int param_1,void *param_2)

{
  allocate_and_link_event_object(*(int *)(param_1 + 0xc),param_2);
  return;
}

/* @k10d call_subroutine_with_offset_c_104766d2 @ 0x104766d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at param_1+0xc to invoke_object_method_and_update and returns.
 * summary:
 *   Single-instruction wrapper that dereferences the field at offset 0xc of the object
 *   pointed to by param_1 and forwards it as the sole argument to
 *   invoke_object_method_and_update. No other side effects or state changes are visible in
 *   this function. The caller is process_event_with_retry_10473fae.
 * @end */

void call_subroutine_with_offset_c_104766d2(int param_1, uint32_t param_x1)
{
  invoke_object_method_and_update(*(uint32_t *)(param_1 + 0xc), (uint32_t)param_x1);
  return;
}

/* @k10d call_subroutine_with_offset_c_104766e4 @ 0x104766e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 0xc of the object pointed to by param_1 to
 *   process_object_event_10476c66.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0xc and forwards that value as
 *   the sole argument to process_object_event_10476c66. No other operations, side effects,
 *   or state changes are visible in the pseudocode. The caller is
 *   process_event_with_callback_10474134.
 * @end */

void call_subroutine_with_offset_c_104766e4(int param_1, uint32_t param_x1, uint32_t param_x2)
{
  process_object_event_10476c66(*(uint32_t *)(param_1 + 0xc), (uint32_t)param_x1, (uint32_t)param_x2);
  return;
}

/* @k10d read_field_at_offset_eight_104766f6 @ 0x104766f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from the object at offset 8 and returns it via an output pointer.
 * summary:
 *   The function dereferences the pointer at param_1 + 8 and passes it to an unknown
 *   function at 0x104752ec. The result is stored into the memory location pointed to by
 *   param_2. The function always returns 1. No camera-specific subsystem is identifiable
 *   from the code or callees.
 * @end */

uint32_t read_field_at_offset_eight_104766f6(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = FUN_104752ec((int)(*(uint32_t *)(param_1 + 8)));
  *param_2 = uVar1;
  return 1;
}

/* @k10d call_helper_with_offset8_value_10476712 @ 0x10476712
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at param_1+8 to a single helper function.
 * summary:
 *   The function dereferences the field at offset 8 of the object pointed to by param_1 and
 *   passes it as the sole argument to poll_flag_until_timeout. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The role of the callee
 *   and the object field are unknown.
 * @end */

void call_helper_with_offset8_value_10476712(int param_1, uint32_t param_2, uint32_t param_3)
{
  poll_flag_until_timeout(*(uint32_t *)(param_1 + 8),(uint32_t)param_2,(int *)(uint32_t)param_3);
  return;
}

/* @k10d check_flag_at_offset_8 @ 0x10476724
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

bool check_flag_at_offset_8(int param_1,uint32_t param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = call_helper_with_offset_pointer_104752e2(*(int *)(param_1 + 8),(uint32_t)param_2);
  *param_3 = iVar1;
  return iVar1 != 0;
}

/* @k10d iterate_and_process_list_entries @ 0x10476748
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t iterate_and_process_list_entries(int param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  
  iVar2 = (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].fn)
                    (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].adj + param_2,param_2);
  uVar5 = 0;
  if (iVar2 != 0) {
    bVar1 = true;
    iVar3 = FUN_10475326((int)(*(uint32_t *)(param_1 + 8)));
    iVar2 = iVar3;
    do {
      iVar4 = invoke_virtual_slot_two_and_store_result(param_1,iVar2,*(uint32_t *)(param_1 + 0x10));
      if (iVar4 == 0) {
        bVar1 = false;
      }
      else {
        iVar4 = FUN_10476cca((int)(*(uint32_t *)(param_1 + 0xc)));
        if (iVar4 != 0) {
          cluster_map_set((ClusterMap *)(uintptr_t)((int *)(param_2)), (int)(iVar2), (uint8_t)(1));
        }
        iVar2 = get_value_from_struct_field(*(uint32_t *)(param_1 + 8),iVar2);
      }
    } while ((iVar2 != iVar3) && (bVar1));
    uVar5 = 1;
  }
  return uVar5;
}

/* @k10d call_function_at_offset_8_104767d4 @ 0x104767d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_function_at_offset_8_104767d4(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = FUN_10475326((int)(*(uint32_t *)(param_1 + 8)));
  return uVar1;
}

/* @k10d call_helper_with_field_at_offset_8_104767e6 @ 0x104767e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from offset 8 of the object pointed to by param_1 and passes it to
 *   add_offset_to_struct_field, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 8 and forwards that value as the
 *   sole argument to add_offset_to_struct_field. The return value of
 *   add_offset_to_struct_field is returned directly to the caller. No other side effects or
 *   globals are touched. The role of add_offset_to_struct_field is unknown, so the camera
 *   subsystem cannot be inferred.
 * @end */

uint32_t call_helper_with_field_at_offset_8_104767e6(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = add_offset_to_struct_field(*(uint32_t *)(param_1 + 8));
  return uVar1;
}

/* @k10d call_function_at_offset_8_104767f8 @ 0x104767f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_function_at_offset_8_104767f8(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = FUN_10475306((int)(*(uint32_t *)(param_1 + 8)));
  return uVar1;
}

/* @k10d call_helper_with_offset8_param @ 0x1047680a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at param_1+8 to clamp_counter_to_100_999 and returns its
 *   result.
 * summary:
 *   A one-line thunk that dereferences the second word of a struct-like object (offset 8)
 *   and forwards it as the sole argument to clamp_counter_to_100_999, returning that
 *   callee's value unchanged. No other side effects are visible in this function.
 * @end */

uint32_t call_helper_with_offset8_param(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = clamp_counter_to_100_999(*(uint32_t *)(param_1 + 8));
  return uVar1;
}

/* @k10d call_helper_on_field_at_offset_8_1047681c @ 0x1047681c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 8 of the object in param_1 and passes it to
 *   get_value_from_struct_field, returning the result.
 * summary:
 *   This is a one-line wrapper: it dereferences *(param_1 + 8) and forwards that value as
 *   the sole argument to get_value_from_struct_field, returning whatever that callee
 *   returns in r4. No other side effects, no globals touched, no camera-specific behavior
 *   visible in this function itself. The role of get_value_from_struct_field is unknown, so
 *   the wrapper's semantic role cannot be determined beyond this mechanical forwarding.
 * @end */

uint32_t call_helper_on_field_at_offset_8_1047681c(int param_1, uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_value_from_struct_field(*(uint32_t *)(param_1 + 8),param_2);
  return uVar1;
}

/* @k10d call_subroutine_with_offset8 @ 0x1047682e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at param_1+8 and passes it as the sole argument to
 *   get_curve_point_value, returning that result.
 * summary:
 *   This is a one-line trampoline. It dereferences the field at offset 8 of the object
 *   pointed to by param_1 and forwards it to the callee get_curve_point_value, whose role
 *   is unknown. The return value of the callee is returned unchanged. No other side effects
 *   are visible.
 * @end */

uint32_t call_subroutine_with_offset8(int param_1, uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_curve_point_value(*(uint32_t *)(param_1 + 8),param_2);
  return uVar1;
}

/* @k10d forward_three_args_to_helper_10476840 @ 0x10476840
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes three arguments to a helper, forwarding the value at offset 8 of the first
 *   parameter.
 * summary:
 *   This function is a thin wrapper that reads an integer from offset 8 of the first
 *   parameter (param_1) and calls allocate_and_bind_object_104751dc with that value,
 *   param_2, and param_3. It performs no other operations and returns void. The specific
 *   role of the helper and the data structure is not determinable from this code alone.
 * @end */

void forward_three_args_to_helper_10476840(int param_1,void *param_2,int param_3)

{
  allocate_and_bind_object_104751dc(*(int *)(param_1 + 8),param_2,param_3);
  return;
}

/* @k10d call_helper_with_field_at_offset_8_10476852 @ 0x10476852
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 8 of the object pointed to by param_1 to
 *   invoke_virtual_slot_two_and_update.
 * summary:
 *   The function dereferences param_1, reads the word at offset 8, and forwards it as the
 *   sole argument to invoke_virtual_slot_two_and_update. It performs no other operations
 *   and returns void. The role of the callee and the object layout are unknown, so no
 *   camera-specific naming is applied.
 * @end */

void call_helper_with_field_at_offset_8_10476852(int param_1, uint32_t param_x1)
{
  invoke_virtual_slot_two_and_update(*(uint32_t *)(param_1 + 8), (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_field_at_offset_8_10476864 @ 0x10476864
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* Stock (0x10476864) leaves r5 alone: the caller's r5 is the index call_helper_with_offset_pointer_104752e2 uses. */
uint32_t call_helper_with_field_at_offset_8_10476864(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = call_helper_with_offset_pointer_104752e2(*(int *)(param_1 + 8),param_2);
  return uVar1;
}

/* @k10d call_helper_with_offset_0x16 @ 0x10476876
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls process_object_via_virtual_call with a field at offset 8, param_2, and
 *   param_1+0x16, returning 0 on success.
 * summary:
 *   The function extracts a 32-bit value from param_1+8 and passes it, along with param_2
 *   and the address param_1+0x16, to process_object_via_virtual_call. If the callee returns
 *   0, this function returns 0; otherwise it returns the original offset value
 *   (param_1+0x16). The specific role of process_object_via_virtual_call is unknown, so the
 *   subsystem cannot be determined.
 * @end */

int call_helper_with_offset_0x16(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 + 0x16;
  iVar1 = process_object_via_virtual_call(*(uint32_t *)(param_1 + 8),param_2,(void *)iVar2);
  if (iVar1 == 0) {
    iVar2 = 0;
  }
  return iVar2;
}

/* @k10d iterate_and_write_object_list @ 0x1047689c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through a linked list of objects and writes each one to a destination object.
 * summary:
 *   The function retrieves a pointer from param_1+0xc and calls an unknown function at
 *   0x10476d2e to get a starting value. It then performs a virtual call on param_2 (slot 3)
 *   and enters a loop. In each iteration, it calls 0x1047e50c with param_2, the current
 *   value, and 1, then updates the current value by calling lookup_value_by_key with the
 *   pointer from param_1+0xc and the previous value. The loop continues until the value
 *   matches the initial value, suggesting a circular list traversal. Finally, it returns 1.
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_and_write_object_list(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_10476d2e((int)(*(uint32_t *)(param_1 + 0xc)));
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].fn)
            (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].adj + param_2);
  iVar2 = iVar1;
  do {
    cluster_map_set((ClusterMap *)(uintptr_t)((int *)(param_2)), (int)(iVar2), (uint8_t)(1));
    iVar2 = lookup_value_by_key(*(uint32_t *)(param_1 + 0xc),iVar2);
  } while (iVar2 != iVar1);
  return 1;
}

/* @k10d iterate_and_dispatch_list_items @ 0x104768f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_and_dispatch_list_items(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = FUN_10476d2e((int)(*(uint32_t *)(param_1 + 0xc)));
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].fn)
            (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].adj + param_2);
  uVar4 = iVar1;
  do {
    piVar2 = (int *)read_field_at_offset_c(*(int *)(param_1 + 0xc),uVar4);
    iVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj);
    if (iVar3 == 0) {
      cluster_map_set((ClusterMap *)(uintptr_t)((int *)(param_2)), (int)(uVar4), (uint8_t)(1));
    }
    uVar4 = lookup_value_by_key(*(uint32_t *)(param_1 + 0xc),uVar4);
  } while (uVar4 != (uint)iVar1);
  return 1;
}

/* @k10d iterate_list_and_notify @ 0x1047696c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_list_and_notify(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = FUN_10476d2e((int)(*(uint32_t *)(param_1 + 0xc)));
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].fn)
            (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[4].adj + param_2);
  uVar4 = iVar1;
  do {
    piVar2 = (int *)read_field_at_offset_c(*(int *)(param_1 + 0xc),uVar4);
    iVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj);
    if (iVar3 != 0) {
      cluster_map_set((ClusterMap *)(uintptr_t)((int *)(param_2)), (int)(uVar4), (uint8_t)(1));
    }
    uVar4 = lookup_value_by_key(*(uint32_t *)(param_1 + 0xc),uVar4);
  } while (uVar4 != (uint)iVar1);
  return 1;
}

/* @k10d alloc_and_zero_16_bytes_104769e6 @ 0x104769e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void alloc_and_zero_16_bytes_104769e6(uint32_t *param_1)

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

/* @k10d free_if_heap_flag_set_10476a0e @ 0x10476a0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void free_if_heap_flag_set_10476a0e(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d clamp_min_value @ 0x10476a26
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the larger of two integer parameters, enforcing a minimum bound.
 * summary:
 *   The function compares param_1 and param_2. If param_1 is less than or equal to param_2,
 *   it sets param_1 to param_2. It then returns param_1, effectively acting as a 'max' or
 *   'clamp to minimum' operation. No memory writes or external calls are made.
 * @end */

__attribute__((noinline, noipa)) int clamp_min_value(int param_1,int param_2)

{
  if (param_1 <= param_2) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d cls_105aa4f0_new @ 0x10476a2e
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105aa4f0; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa4f0 (vtable 0x105aa4f0, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105aa4f0; returns param_1
 * @end */

uint32_t * cls_105aa4f0_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa4f0/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    alloc_and_init_timer_object(param_1 + 3);
    *(uint16_t *)(param_1 + 0xb) = 0;
    *(uint16_t *)((int)param_1 + 0x2e) = 0;
  }
  return param_1;
}

/* @k10d cls_105aa4f0_delete @ 0x10476a7c
 * name: verified (structural evidence: stores vtable 0x105aa4f0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa4f0 (vtable 0x105aa4f0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa4f0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa4f0_delete(cls_105aa4f0 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa4f0 *)0x0) {
    param_1->field_0x0 = 0x105aa4f0/*ROM*/;
    delete_object_with_flag_10477248(((char *)param_1 + 0xc),2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_value_and_timestamp @ 0x10476aba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t store_value_and_timestamp(void *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  uVar1 = get_or_init_sram_buffer_10478858();
  *(uint32_t *)((int)param_1 + 8) = uVar1;
  return 1;
}

/* @k10d return_constant_one_10476ada @ 0x10476ada
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_one_10476ada(void)

{
  return 1;
}

/* @k10d call_single_helper_10476ade @ 0x10476ade
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 4) of class cls_105aa4f0. It contains no local
 *   logic other than calling iterate_and_invoke_slot_two. The specific behavior is entirely
 *   delegated to the callee, whose role is not described in the provided context.
 * @end */

void call_single_helper_10476ade(uint32_t param_x0)
{
  iterate_and_invoke_slot_two((uint32_t)param_x0);
  return;
}

/* @k10d iterate_and_invoke_slot_two @ 0x10476ae6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a range of indices, fetches an object via a helper, and invokes its virtual
 *   slot 2 with argument 3.
 * summary:
 *   Reads a start index from offset 0x10 and an end index from offset 0x12 of the object in
 *   param_1. For each index, it calls read_bounded_array_element_10477358 with the object's
 *   offset 0xc and the current index; if the returned pointer is non-null, it performs a
 *   virtual call to slot 2 (offset 0xc) with a this-adjustment and argument 3. After the
 *   loop, it calls zero_clear_struct_array with the object's offset 0xc and clears two
 *   16-bit fields at offsets 0x2c and 0x2e.
 * @end */

__attribute__((noinline, noipa)) void iterate_and_invoke_slot_two(int param_1)

{
  int *piVar1;
  uint uVar2;
  
  uVar2 = (uint)*(ushort *)(param_1 + 0x10);
  if (uVar2 <= *(ushort *)(param_1 + 0x12)) {
    do {
      piVar1 = (int *)read_bounded_array_element_10477358(param_1 + 0xc,uVar2 & 0xffff);
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
      }
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 <= (int)(uint)*(ushort *)(param_1 + 0x12));
  }
  zero_clear_struct_array((uint32_t *)(param_1 + 0xc));
  *(uint16_t *)(param_1 + 0x2e) = 0;
  *(uint16_t *)(param_1 + 0x2c) = 0;
  return;
}

/* @k10d allocate_and_link_event_object @ 0x10476b40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a new object, initializes it based on a flag in param_2, and links it into
 *   the structure at param_1.
 * summary:
 *   The function first calls validate_iso_code_string to process data from param_1 and
 *   param_2, storing a result in a local variable. If successful, it calls
 *   allocate_heap_pool_block_10477182 to allocate memory (likely a new object instance). If
 *   allocation succeeds, it calls construct_cls_105aa4c0 (a verified
 *   constructor/destructor) to initialize the new object. It then sets a specific byte in
 *   the new object based on bit 0 of the byte at offset 0xd in param_2. Finally, it calls
 *   toggle_bit_in_two_word_flags to link the new object into the structure at param_1, and
 *   calls update_short_max_value if the linking fails. The function returns 1 on success
 *   and 0 on failure.
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_and_link_event_object(int param_1,void *param_2)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  ushort uStack_a;
  
  uStack_a = 0;
  iVar1 = validate_iso_code_string(*(uint32_t *)(param_1 + 8),param_2,&uStack_a);
  uVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = read_bounded_array_element_10477358(param_1 + 0xc,uStack_a);
    if (iVar1 == 0) {
      iVar1 = allocate_heap_pool_block_10477182((void *)0x10);
      if (iVar1 == 0) {
        iVar1 = 0;
      }
      else {
        construct_cls_105aa4c0((cls_105aae4c *)(iVar1));
      }
      record_sample_index_and_bounds((int *)(param_1 + 0xc),(int)(uStack_a),(uint32_t)(iVar1));
    }
    if ((*(byte *)((int)param_2 + 0xd) & 1) != 0) {
      *(uint8_t *)(iVar1 + 0xc) = 1;
    }
    pvVar2 = (void *)dcf_ext_registry_get_instance();
    uVar3 = dcf_ext_registry_find_by_ext((DcfExtRegistry *)pvVar2,(char *)((int)param_2 + 9));
    iVar1 = toggle_bit_in_two_word_flags((void *)(iVar1),(int)(uVar3));
    if (iVar1 == 0) {
      update_short_max_value(param_1,uStack_a);
    }
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d read_field_at_offset_c @ 0x10476bd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t read_field_at_offset_c(int param_1, uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = read_bounded_array_element_10477358(param_1 + 0xc,param_2);
  return uVar1;
}

/* @k10d iterate_and_process_range_items @ 0x10476bda
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a range of indices, retrieves an item, checks a condition, invokes a virtual
 *   method, and removes the item.
 * summary:
 *   The function reads a start and end index from offsets 0x10 and 0x12 of the object
 *   passed in param_1. It iterates from start to end, calling
 *   read_bounded_array_element_10477358 to get a pointer for each index. If the pointer is
 *   valid and invoke_virtual_slot_4_10477064 returns 0, it calls virtual slot 1 (offset
 *   0xc) on the object with argument 3, then calls decrement_index_and_update_bounds to
 *   remove or update the entry at that index. The specific subsystem is not identifiable
 *   from the provided information.
 * @end */

__attribute__((noinline, noipa)) void iterate_and_process_range_items(int param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = (uint)*(ushort *)(param_1 + 0x10);
  if (uVar3 <= *(ushort *)(param_1 + 0x12)) {
    do {
      piVar1 = (int *)read_bounded_array_element_10477358(param_1 + 0xc,uVar3 & 0xffff);
      if ((piVar1 != (int *)0x0) && (iVar2 = invoke_virtual_slot_4_10477064(piVar1), iVar2 == 0)) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
        decrement_index_and_update_bounds((int *)(param_1 + 0xc),(uint)(uVar3 & 0xffff));
      }
      uVar3 = uVar3 + 1;
    } while ((int)uVar3 <= (int)(uint)*(ushort *)(param_1 + 0x12));
  }
  return;
}

/* @k10d invoke_object_method_and_update @ 0x10476c30
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object, calls its virtual slot 1 with argument 3, and updates a field at
 *   offset 0xc.
 * summary:
 *   Calls read_bounded_array_element_10477358 to obtain a pointer to an object. If the
 *   pointer is non-null, it performs a virtual call to slot 1 (offset 0xc) with the
 *   argument 3. It then calls decrement_index_and_update_bounds with the first parameter
 *   plus 0xc and the second parameter. Returns true if the object was successfully
 *   retrieved.
 * @end */

__attribute__((noinline, noipa)) bool invoke_object_method_and_update(int param_1,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = (int *)read_bounded_array_element_10477358(param_1 + 0xc, (uint32_t)param_2);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    decrement_index_and_update_bounds((int *)(param_1 + 0xc),(uint)(param_2));
  }
  return piVar1 != (int *)0x0;
}

/* @k10d process_object_event_10476c66 @ 0x10476c66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t process_object_event_10476c66(int param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  short sVar3;
  uint32_t uVar4;
  
  uVar4 = 0;
  piVar1 = (int *)read_bounded_array_element_10477358(param_1 + 0xc, (uint32_t)param_2);
  if ((piVar1 != (int *)0x0) && (iVar2 = clear_and_set_flag_bit_1047712a(piVar1,param_3), iVar2 != 0)) {
    iVar2 = invoke_virtual_slot_4_10477064(piVar1);
    if (iVar2 == 0) {
      sVar3 = count_set_bits_in_mask(piVar1);
      if (sVar3 != 0) {
        update_short_max_value(param_1,param_2);
      }
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
      }
      decrement_index_and_update_bounds((int *)(param_1 + 0xc),(uint)(param_2));
    }
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d FUN_10476cca @ 0x10476cca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after process_object_event_10476c66 0x10476c66)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint FUN_10476cca(int param_1)

{
  return *(uint *)(param_1 + 0xc) & 0xffff;
}

/* @k10d count_matching_entries_in_range @ 0x10476cd2
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates an index range and counts how many fetched objects return non-zero from a
 *   virtual call.
 * summary:
 *   Reads a start index at param_1+0x10 and an end index at param_1+0x12. For each index in
 *   the inclusive range, it calls read_bounded_array_element_10477358(param_1+0xc, index)
 *   to obtain an object pointer, then invokes virtual slot 2 on that object (Cfront idiom
 *   via *piVar2+0x14). It increments a counter whenever the virtual call returns non-zero.
 *   The caller is check_and_fetch_value_104765a4; the callee
 *   read_bounded_array_element_10477358 is unnamed, so the specific camera subsystem is not
 *   determinable from the given information.
 * @end */

__attribute__((noinline, noipa)) short count_matching_entries_in_range(int param_1)

{
  short sVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = (uint)*(ushort *)(param_1 + 0x10);
  sVar1 = 0;
  if (uVar4 <= *(ushort *)(param_1 + 0x12)) {
    do {
      piVar2 = (int *)read_bounded_array_element_10477358(param_1 + 0xc,uVar4 & 0xffff);
      if ((piVar2 != (int *)0x0) &&
         (iVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2),
         iVar3 != 0)) {
        sVar1 = sVar1 + 1;
      }
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 <= (int)(uint)*(ushort *)(param_1 + 0x12));
  }
  return sVar1;
}

/* @k10d read_offset_0x12_field @ 0x10476d26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint16_t read_offset_0x12_field(int param_1)

{
  return *(uint16_t *)(param_1 + 0x12);
}

/* @k10d FUN_10476d2e @ 0x10476d2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after read_offset_0x12_field 0x10476d26)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint16_t FUN_10476d2e(int param_1)

{
  return *(uint16_t *)(param_1 + 0x10);
}

/* @k10d lookup_value_by_key @ 0x10476d36
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 16-bit value from a struct if the key matches, otherwise calls a helper to
 *   compute it.
 * summary:
 *   First checks a global state via read_bounded_array_element_10477358. If non-zero, it
 *   compares param_2 against a 16-bit field at offset 0x12 of the object pointed to by
 *   param_1. If they match, it returns the 16-bit value at offset 0x10. If they do not
 *   match, it calls find_first_nonzero_entry with a pointer to offset 0xc and param_2,
 *   returning the result. Returns 0 if the initial state check fails.
 * @end */

__attribute__((noinline, noipa)) uint lookup_value_by_key(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = read_bounded_array_element_10477358(param_1 + 0xc, (uint32_t)param_2);
  uVar2 = 0;
  if (iVar1 != 0) {
    if (param_2 == *(ushort *)(param_1 + 0x12)) {
      uVar2 = (uint)*(ushort *)(param_1 + 0x10);
    }
    else {
      uVar2 = find_first_nonzero_entry((char *)(param_1 + 0xc),param_2);
    }
  }
  return uVar2;
}

/* @k10d get_cached_value_by_key @ 0x10476d66
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a cached 16-bit value associated with a key if the cache is valid and matches,
 *   otherwise computes it via a helper.
 * summary:
 *   Calls read_bounded_array_element_10477358 to check a validity flag. If valid, compares
 *   param_2 against the key stored at param_1+0x10. If they match, returns the cached value
 *   at param_1+0x12. If they differ, calls find_last_nonzero_array_element with a pointer
 *   to param_1+0xc and param_2 to compute the result. Returns 0 if the initial validity
 *   check fails.
 * @end */

__attribute__((noinline, noipa)) uint get_cached_value_by_key(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = read_bounded_array_element_10477358(param_1 + 0xc, (uint32_t)param_2);
  uVar2 = 0;
  if (iVar1 != 0) {
    if (param_2 == *(ushort *)(param_1 + 0x10)) {
      uVar2 = (uint)*(ushort *)(param_1 + 0x12);
    }
    else {
      uVar2 = find_last_nonzero_array_element((char *)(param_1 + 0xc),param_2);
    }
  }
  return uVar2;
}

/* @k10d clamp_counter_to_range @ 0x10476d96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) ushort clamp_counter_to_range(int param_1)

{
  uint32_t uVar1;
  short sVar2;
  ushort uVar3;
  
  uVar1 = read_offset_0x12_field((uint32_t)param_1);
  sVar2 = clamp_min_value(uVar1,*(uint16_t *)(param_1 + 0x2e));
  uVar3 = sVar2 + 1;
  if (uVar3 == 0) {
    uVar3 = 1;
  }
  else if (9999 < uVar3) {
    uVar3 = 0;
  }
  return uVar3;
}

/* @k10d iterate_and_count_successes @ 0x10476dc0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a range of indices, calling a helper for each and counting how many return
 *   non-zero.
 * summary:
 *   Reads a 16-bit count from param_1+0x10 and iterates from 0 to param_2 inclusive. For
 *   each index, it calls read_bounded_array_element_10477358 with param_1+0xc and the
 *   index, accumulating a success count. Stores the final count in *param_3 and returns 1
 *   if the initial check passed, else 0. The specific role of
 *   read_bounded_array_element_10477358 is unknown, so the subsystem is indeterminate.
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_and_count_successes(int param_1,int param_2,int *param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = 0;
  iVar1 = read_bounded_array_element_10477358(param_1 + 0xc, (uint32_t)param_2);
  iVar4 = 0;
  if (iVar1 != 0) {
    for (uVar3 = (uint)*(ushort *)(param_1 + 0x10); (int)uVar3 <= param_2;
        uVar3 = uVar3 + 1 & 0xffff) {
      iVar1 = read_bounded_array_element_10477358(param_1 + 0xc,uVar3);
      iVar4 = iVar4 + (uint)(iVar1 != 0);
    }
    uVar2 = 1;
    *param_3 = iVar4;
  }
  return uVar2;
}

/* @k10d update_state_on_mismatch @ 0x10476e0c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Compares a stored 16-bit field against a computed value and triggers a state transition
 *   sequence if they differ.
 * summary:
 *   The function reads a 16-bit value from offset 0x2c of the object in param_1 and
 *   compares it to the result of a helper call on param_2. If they do not match, it calls
 *   iterate_and_invoke_slot_two, updates the field, initializes a local object, and enters
 *   a loop calling allocate_and_link_event_object and sdfs_locked_find_next until a
 *   success condition is met. It then finalizes with sdfs_locked_find_close and
 *   iterate_and_process_range_items. The specific camera subsystem is not identifiable from
 *   the provided callees.
 * @end */

__attribute__((noinline, noipa)) uint32_t update_state_on_mismatch(int param_1,uint32_t param_2)

{
  ushort uVar1;
  uint uVar2;
  uint16_t uVar5;
  void *pvVar3;
  int iVar4;
  uint32_t *puVar6;
  uint32_t auStack_5c[1];
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar6 = (uint32_t *)auStack_5c;
  uVar1 = *(ushort *)(param_1 + 0x2c);
  uVar2 = FUN_10477a34((int)(param_2));
  if (uVar1 != uVar2) {
    iterate_and_invoke_slot_two(param_1);
    uVar5 = FUN_10477a34((int)(param_2));
    *(uint16_t *)(param_1 + 0x2c) = uVar5;
    _cfg_40.auStack_40[0] = 0;
    _cfg_40.auStack_40[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
    _cfg_40.uStack_38 = 0;
    pvVar3 = (void *)FUN_104779aa((int)(param_2));
    iVar4 = *(int *)(param_1 + 4);
    *puVar6 = (uintptr_t)(&_cfg_40.auStack_40[0]);
    iVar4 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar4)), (void *)(pvVar3), (char *)(uRam8000ff2c), (uint32_t)(0), (uint32_t)(*puVar6));
    if (iVar4 != 0) {
      do {
        allocate_and_link_event_object(param_1,&_cfg_40.cStack_28);
        iVar4 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      } while (iVar4 != 0);
    }
    sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
    iterate_and_process_range_items(param_1);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
  }
  return 1;
}

/* @k10d update_short_max_value @ 0x10476ed8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates a 16-bit field at offset 0x2e in a structure to a new value if it is greater
 *   than the current value.
 * summary:
 *   The function reads a 16-bit unsigned value from param_1 + 0x2e. If this value is less
 *   than param_2, it writes param_2 to that location, effectively maintaining a maximum
 *   value. No other side effects or callees are present.
 * @end */

__attribute__((noinline, noipa)) void update_short_max_value(int param_1,int param_2)

{
  if ((int)(uint)*(ushort *)(param_1 + 0x2e) < param_2) {
    *(short *)(param_1 + 0x2e) = (short)param_2;
  }
  return;
}

/* @k10d alloc_zeroed_word_10476ee6 @ 0x10476ee6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte heap block and zeroes its first word, or uses a provided pointer if
 *   non-NULL.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(4) to obtain a 4-byte block; if the allocation
 *   succeeds (or param_1 was already non-NULL), writes 0 to the first word of the block.
 *   The allocated pointer is not returned to the caller, so the result is only observable
 *   via the side effect of zeroing memory. Called as virtual slot 2 of cls_105aa5b4.
 * @end */

void alloc_zeroed_word_10476ee6(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
  }
  return;
}

