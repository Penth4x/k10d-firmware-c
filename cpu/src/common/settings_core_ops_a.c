/*
 * SettingsCoreOpsA (73 core settings helpers from 166_/167_, VA 0x104732da..0x10474de6)
 * Consolidated from 166_settings_manager, 167_settings_manager (73 functions).
 * VA range: 0x104732da..0x10474de6.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_a.h"
#include "object_base.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "dcf_settings_proxy.h"
#include "capture_state_mgr_276.h"
#include "calendar_date.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "cluster_map.h"
#include "cluster_map2.h"
#include "dcf_ext_registry.h"
#include "settings_core_ops_b.h"
#include "settings_core_ops_c.h"
#include "settings_core_ops_d.h"
#include "settings_core_ops_e.h"

/* @k10d FUN_104732da @ 0x104732da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 166_settings_manager (address-natural: after factory_test_host_mgr_delete 0x104732a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) int FUN_104732da(int param_1,int param_2)

{
  if (param_1 <= param_2) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d return_max_of_two_104732e2 @ 0x104732e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the larger of two integer parameters.
 * summary:
 *   The function compares param_1 and param_2. If param_1 is less than or equal to param_2,
 *   it sets param_1 to param_2. It returns param_1, effectively returning the maximum of
 *   the two inputs. No side effects or memory accesses are observed.
 * @end */

__attribute__((noinline, noipa)) int return_max_of_two_104732e2(int param_1,int param_2)

{
  if (param_1 <= param_2) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d clamp_lower_bound @ 0x104732ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int clamp_lower_bound(int param_1,int param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d cls_105aa324_new @ 0x104732f2
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105aa324; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa324 (vtable 0x105aa324, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105aa324; returns param_1
 * @end */

uint32_t * cls_105aa324_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x54), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa324/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    alloc_and_init_0x3c_object(param_1 + 5);
    param_1[0x14] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa324_delete @ 0x10473348
 * name: verified (structural evidence: stores vtable 0x105aa324 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa324 (vtable 0x105aa324): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa324 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa324_delete(cls_105aa324 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa324 *)0x0) {
    param_1->field_0x0 = 0x105aa324/*ROM*/;
    free_heap_if_flag_set_1047740c(((char *)param_1 + 0x14),2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_source_1047338c @ 0x1047338c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies fields from a source structure into an object and initializes derived members
 *   via helper calls.
 * summary:
 *   The function writes the first two words of param_2 into offsets 4 and 8 of param_1. It
 *   calls two unknown functions (get_or_create_ram_object,
 *   get_or_create_singleton_10475f06) to populate offsets 0xc and 0x10. It stores a pointer
 *   from param_2[2] at offset 0x50 and calls copy_if_flag_set to initialize the region
 *   starting at offset 0x14 using that pointer. Returns 1.
 * @end */

uint32_t initialize_object_from_source_1047338c(void *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  *(uint32_t *)((int)param_1 + 8) = param_2[1];
  uVar1 = get_or_create_ram_object();
  *(uint32_t *)((int)param_1 + 0xc) = uVar1;
  uVar1 = get_or_create_singleton_10475f06();
  *(uint32_t *)((int)param_1 + 0x10) = uVar1;
  puVar2 = (uint8_t *)param_2[2];
  *(uint8_t **)((int)param_1 + 0x50) = puVar2;
  copy_if_flag_set((uint8_t *)((int)param_1 + 0x14),puVar2);
  return 1;
}

/* @k10d return_true_stub_104733d4 @ 0x104733d4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105aa324 that simply returns 1.
 *   It has no arguments, no side effects, and no callees. The specific camera subsystem
 *   role cannot be determined from the code alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_104733d4(void)

{
  return 1;
}

/* @k10d empty_stub_104733d8 @ 0x104733d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after return_true_stub_104733d4 0x104733d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104733d8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_two_condition_flags_104733da @ 0x104733da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if either of two condition checks on the object succeeds, else 0.
 * summary:
 *   Reads a pointer at offset 4 and a value at offset 0x14 from the object in param_1.
 *   Calls sdfs_locked_mkdir with those two values; if it returns non-zero,
 *   the function returns 1. If it returns 0, it calls sdfs_locked_get_last_error on the pointer
 *   at offset 4 and returns 1 only if that call returns 8, otherwise 0. The function acts
 *   as a boolean gate combining two helper checks.
 * @end */

uint32_t check_two_condition_flags_104733da(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = *(uint32_t *)(param_1 + 4);
  uVar1 = (uint32_t)FUN_1047796e((int)(param_1 + 0x14));
  iVar2 = sdfs_locked_mkdir((SdFsLocked *)(uintptr_t)(uVar3), uVar1);
  if (iVar2 == 0) {
    iVar2 = sdfs_locked_get_last_error((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 4)));
    uVar1 = 1;
    if (iVar2 != 8) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d process_event_and_update_state_10473420 @ 0x10473420
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event by calling a chain of handlers and updates the output structure with
 *   results and pointers.
 * summary:
 *   The function takes an object pointer, an output structure, and a data buffer. It calls
 *   update_short_value_if_changed to validate or process the input, then
 *   invoke_virtual_slot_two_and_store_result and update_object_state_field for further
 *   processing. If successful, it prepares a local buffer, calls call_three_param_helpers,
 *   and then copy_12_bytes_if_length_12. It performs a virtual call on an object retrieved
 *   from the main object's vtable-like structure, and if that succeeds, it writes the
 *   result to the output structure, updates a pointer field, and copies data using
 *   copy_null_terminated_string. Returns 1 on success, 0 on failure.
 * @end */

uint32_t process_event_and_update_state_10473420(int param_1,uint32_t *param_2,char *param_3)

{
  short sVar1;
  ushort uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  int extraout_r4;
  void *pvVar6;
  uint32_t uVar7;
  short *psVar8;
  int *piVar9;
  uint8_t *puVar10;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_40[4];
    uint8_t pad_0_[24];
    uint32_t uStack_24;
    uint8_t pad_1_[7];
    uint8_t auStack_19[13];
    uint32_t uStack_c;
  } frame_;
  puVar10 = frame_.auStack_40;
  frame_.uStack_24 = 0;
  uVar3 = param_2[1];
  psVar8 = (short *)(param_2 + 2);
  iVar4 = update_short_value_if_changed(param_1,param_3,psVar8);
  if (iVar4 != 0) {
    iVar4 = param_1 + 0x14;
    invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),*psVar8,iVar4);
    iVar5 = update_object_state_field(param_1,(int)param_3,psVar8,uVar3);
    if (iVar5 != 0) {
      uVar3 = *(uint32_t *)(param_1 + 0x10);
      uVar2 = *(ushort *)((int)param_2 + 10);
      uVar7 = param_2[1];
      puVar10[3] = param_3[9];
      extraout_r4 = call_three_param_helpers(uVar3,frame_.auStack_19,(uint)uVar2,uVar7,puVar10[3]);
      if (extraout_r4 != 0) {
        copy_12_bytes_if_length_12(iVar4,frame_.auStack_19);
        frame_.uStack_c = 0;
        piVar9 = *(int **)(param_1 + 4);
        iVar5 = *piVar9;
        sVar1 = *(short *)(iVar5 + 0x28);
        uVar3 = FUN_10477a62((int)(iVar4));
        iVar5 = (((vtbl_entry*)(iVar5))[5].fn)((int)piVar9 + (int)sVar1,uVar3,0,&frame_.uStack_c);
        if (iVar5 != 0) {
          *param_2 = frame_.uStack_c;
          if (*(int *)(param_1 + 4) == 0) {
            iVar5 = 0;
          }
          else {
            iVar5 = *(int *)(param_1 + 4) + 4;
          }
          param_2[4] = iVar5;
          pvVar6 = (void *)FUN_10477a62((int)(iVar4));
          copy_null_terminated_string((char *)((int)param_2 + 0x19),pvVar6);
          frame_.uStack_24 = 1;
        }
      }
    }
  }
  return frame_.uStack_24;
}

/* @k10d invoke_virtual_method_on_object_10473510 @ 0x10473510
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

bool invoke_virtual_method_on_object_10473510(int param_1,uint32_t *param_2)

{
  int iVar1;
  cls_105ab468 cStack_28;
  
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&cStack_28));
  sdfs_locked_fstat((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), *param_2, &cStack_28);
  iVar1 = **(int **)(param_1 + 4);
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                    ((int)*(int **)(param_1 + 4) + (int)((vtbl_entry*)(iVar1))[6].adj,*param_2);
  if (iVar1 != 0) {
    copy_12_bytes_if_length_12(param_1 + 0x14,(void*)(&cStack_28));
    forward_param_to_callee_104766c0(*(uint32_t *)(param_1 + 8),&cStack_28);
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&cStack_28), 2);
  return iVar1 != 0;
}

/* @k10d compute_exposure_compensation_value_10473590 @ 0x10473590
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calculates a scaled exposure compensation value based on a percentage input and current
 *   camera state.
 * summary:
 *   The function reads a value from param_1+8 and validates it against ranges (100-999 and
 *   0x3e6). It uses helper functions to retrieve current settings and performs arithmetic
 *   involving the constant 9999, suggesting a fixed-point or scaled representation of
 *   exposure compensation (EV). The logic branches on specific values (999, 0x3e6) to
 *   adjust the final result based on additional state from param_2 and other globals.
 * @end */

int compute_exposure_compensation_value_10473590(int param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  uint uVar7;
  
  iVar2 = call_helper_with_offset8_param(*(int *)(param_1 + 8));
  get_or_init_sram_buffer_10478858();
  if (((iVar2 < 100) || (999 < iVar2)) || (0x3e6 < iVar2)) {
    iVar2 = increment_file_number_if_needed(param_1,param_2);
    uVar7 = (uint)*(ushort *)(*(int *)(param_1 + 8) + 0x14);
    cVar1 = param_2[8];
    iVar3 = dcf_settings_proxy_get_instance();
    iVar3 = dcf_settings_proxy_get_file_num((DcfSettingsProxy *)(uintptr_t)iVar3);
    get_or_init_sram_buffer_10478858();
    if ((iVar2 < 100) || (999 < iVar2)) {
      iVar2 = 0;
    }
    else if (iVar2 == 999) {
      iVar2 = call_helper_or_fallback(*(uint32_t *)(param_1 + 8), (uint32_t)iVar2);
      iVar4 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
      iVar4 = iVar4 + -1;
      uVar5 = return_max_of_two_104732e2(uVar7 - iVar2,0);
      if (cVar1 != '\0') {
        if (iVar3 == 9999) {
          iVar3 = 0;
        }
        iVar4 = return_max_of_two_104732e2(iVar3,iVar4);
      }
      iVar2 = clamp_lower_bound(9999 - iVar4,uVar5);
    }
    else if (iVar2 == 0x3e6) {
      iVar2 = call_helper_or_fallback(*(uint32_t *)(param_1 + 8), (uint32_t)iVar2);
      iVar4 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
      iVar4 = iVar4 + -1;
      return_max_of_two_104732e2(uVar7 - iVar2,0);
      if (cVar1 == '\0') {
        uVar5 = return_max_of_two_104732e2(9999 - iVar2,0);
        iVar2 = clamp_lower_bound(uVar5,9999 - iVar4);
        iVar2 = iVar2 + uVar7;
      }
      else {
        iVar2 = return_max_of_two_104732e2(9999 - iVar2,0);
        if (iVar3 == 9999) {
          iVar3 = 0;
        }
        iVar6 = return_max_of_two_104732e2(iVar3,iVar4);
        if (9999 - iVar6 < iVar2) {
          iVar2 = (9999 - iVar6) + uVar7;
        }
        else if (iVar2 == 0) {
          iVar2 = clamp_lower_bound(uVar7,9999 - iVar3);
        }
        else {
          iVar3 = return_max_of_two_104732e2(iVar3,iVar4);
          if (iVar3 + iVar2 != 9999) {
            uVar7 = clamp_lower_bound(9999 - (iVar3 + iVar2),uVar7);
          }
          iVar2 = iVar2 + uVar7;
        }
      }
    }
    else {
      iVar2 = (1000 - iVar2) * 9999;
    }
  }
  else {
    iVar2 = (1000 - iVar2) * 9999;
  }
  return iVar2;
}

/* @k10d check_value_in_range_100_999 @ 0x10473736
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a value via a helper, checks if it is between 100 and 999, and returns a
 *   boolean status.
 * summary:
 *   The function initializes local buffers and calls several helpers
 *   (dcf_settings_proxy_get_instance, dcf_settings_proxy_is_file_num_mem_on,
 *   dcf_settings_proxy_is_folder_date_mode) to gather state. It then calls
 *   call_function_at_offset_8_104767f8 with a parameter derived from param_1 to obtain an
 *   integer value. If this value is greater than 0x3e5 (997), it calls
 *   increment_file_number_if_needed to get a second value and checks if it is within the
 *   range [100, 999]. The function returns 1 if the condition is met, 0 otherwise, and
 *   cleans up local resources via free_heap_if_flag_set_1045c56c and
 *   free_if_flag_set_1051d1de.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_value_in_range_100_999(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t *puVar3;
  uint8_t auStack_40 [16];
  struct {   /* stock frame layout: the callee reads past auStack_20 */
    uint8_t auStack_20[4];
    uint16_t * puStack_1c;
    uint8_t uStack_18;
    uint8_t _rest[7];   /* the object is 16 bytes: init_small_struct_or_alloc writes through +0x0D */
  } _cfg_20;
  uint16_t auStack_10 [4];
  
  puVar3 = auStack_40;
  init_small_struct_or_alloc(_cfg_20.auStack_20);
  _cfg_20.auStack_20[0] = dcf_settings_proxy_is_file_num_mem_on((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
  _cfg_20.uStack_18 = dcf_settings_proxy_is_folder_date_mode((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
  puVar3[3] = 0;
  puVar3[7] = 0;
  puVar3[0xb] = 0;
  puVar3[0xf] = 0;
  calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar3[3],puVar3[7],puVar3[0xb],puVar3[0xf]);
  uVar2 = 1;
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), auStack_10);
  _cfg_20.puStack_1c = auStack_10;
  iVar1 = call_function_at_offset_8_104767f8(*(int *)(param_1 + 8));
  if (0x3e5 < iVar1) {
    get_or_init_sram_buffer_10478858();
    iVar1 = increment_file_number_if_needed(param_1,_cfg_20.auStack_20);
    if ((iVar1 < 100) || (uVar2 = 1, 999 < iVar1)) {
      uVar2 = 0;
    }
  }
  calendar_date_delete(auStack_10,2);
  free_if_flag_set_1051d1de(_cfg_20.auStack_20,2);
  return uVar2;
}

/* @k10d update_short_value_if_changed @ 0x10473812
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a new value, compares it against a stored short, and updates the stored value
 *   if the new value is valid and different.
 * summary:
 *   The function branches on whether the short at param_3 is zero. If non-zero, it calls
 *   call_helper_with_field_at_offset_8_10476864 and process_object_event_and_notify. If
 *   zero, it calls increment_file_number_if_needed to get a value (iVar2), checks if it is
 *   in the range (99, 1000), and compares it to the result of
 *   call_function_at_offset_8_104767f8. If the value is valid and different, it calls
 *   process_object_event_and_notify. Finally, it stores the new value into *param_3 and
 *   returns a status flag.
 * @end */

__attribute__((noinline, noipa)) int update_short_value_if_changed(int param_1,char *param_2,short *param_3)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  
  uVar4 = 0;
  if (*param_3 != 0) {
    iVar1 = call_helper_with_field_at_offset_8_10476864(*(int *)(param_1 + 8),(uint32_t)(ushort)*param_3);   /* stock: r5 = lduh @param_3 (0x10473820) */
    if (iVar1 != 0) {
      return 1;
    }
    bVar3 = process_object_event_and_notify(param_1,(uint)(ushort)*param_3,param_2);
    return (uint)bVar3;
  }
  iVar1 = call_function_at_offset_8_104767f8(*(int *)(param_1 + 8));
  iVar2 = increment_file_number_if_needed(param_1,param_2);
  get_or_init_sram_buffer_10478858();
  if ((99 < iVar2) && (iVar2 < 1000)) {
    if (iVar1 == iVar2) {
      uVar4 = 1;
      goto LAB_1047386c;
    }
    bVar3 = process_object_event_and_notify(param_1,iVar2,param_2);
    uVar4 = (uint)bVar3;
  }
  if (uVar4 == 0) {
    return 0;
  }
LAB_1047386c:
  *param_3 = (short)iVar2;
  return uVar4;
}

/* @k10d increment_file_number_if_needed @ 0x10473894
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint increment_file_number_if_needed(int param_1,char *param_2)

{
  uint uVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  uint uVar6;
  
  uVar1 = call_function_at_offset_8_104767f8(*(int *)(param_1 + 8));
  if (uVar1 == 0) {
    uVar1 = call_helper_with_offset8_param(*(int *)(param_1 + 8));
    if (*(short *)(param_2 + 10) == 0) {
      return uVar1;
    }
    if (*(short *)(param_2 + 0xc) != 1) {
      return uVar1;
    }
    if (param_2[8] == '\0') {
      return uVar1;
    }
    iVar2 = dcf_settings_proxy_get_instance();
    iVar2 = dcf_settings_proxy_get_file_num((DcfSettingsProxy *)(uintptr_t)iVar2);
    if ((uint)*(ushort *)(param_2 + 10) <= (9999U - iVar2 & 0xffff)) {
      return uVar1;
    }
code_r0x10473a32:
    uVar3 = dcf_settings_proxy_get_instance();
    dcf_settings_proxy_set_file_num((DcfSettingsProxy *)(uintptr_t)uVar3,0);
  }
  else {
    iVar2 = call_helper_with_field_at_offset_8_10476864(*(int *)(param_1 + 8),(uint32_t)uVar1);   /* stock: mov r8,r5 in the delay slot (0x10473926) */
    uVar3 = *(uint32_t *)(param_1 + 0xc);
    uVar4 = call_helper_with_offset_0x16(*(uint32_t *)(param_1 + 8),uVar1);
    iVar2 = dispatch_on_flag_check((uint32_t)(uVar3),(char *)(iVar2 + 7),(uint16_t *)(uVar4),(uint16_t *)(*(uint32_t *)(param_2 + 4)));
    if (iVar2 == 2) {
      if ((*(short *)(param_2 + 10) != 0) && (*(short *)(param_2 + 0xc) != 1)) {
        return uVar1;
      }
    }
    else if (*(short *)(param_2 + 10) == 0) {
      if (((iVar2 != 0) || (*param_2 == '\0')) && ((iVar2 != 1 || (*param_2 != '\0')))) {
        invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),uVar1,param_1 + 0x14);
        iVar2 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
        if ((iVar2 != 0) &&
           (uVar6 = call_helper_or_fallback(*(uint32_t *)(param_1 + 8),uVar1),
           uVar6 < *(ushort *)(*(int *)(param_1 + 8) + 0x14))) {
          return uVar1;
        }
      }
    }
    else {
      if (*(short *)(param_2 + 0xc) != 1) {
        return uVar1;
      }
      invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),uVar1,param_1 + 0x14);
      iVar5 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
      if (iVar5 != 0) {
        uVar6 = call_helper_or_fallback(*(uint32_t *)(param_1 + 8),uVar1);
        if (((uVar6 < *(ushort *)(*(int *)(param_1 + 8) + 0x14)) &&
            ((iVar2 != 0 || (*param_2 == '\0')))) && ((iVar2 != 1 || (*param_2 != '\0')))) {
          iVar2 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
          if ((uint)*(ushort *)(param_2 + 10) <= (10000U - iVar2 & 0xffff)) {
            return uVar1;
          }
          if (uVar1 == 999) {
            return 999;
          }
          uVar1 = uVar1 + 1 & 0xffff;
          get_or_init_sram_buffer_10478858();
          if (uVar1 < 100) {
            return uVar1;
          }
          if (999 < uVar1) {
            return uVar1;
          }
          goto code_r0x10473a32;
        }
      }
    }
    uVar1 = uVar1 + 1 & 0xffff;
  }
  return uVar1;
}

/* @k10d process_object_event_and_notify @ 0x10473ab6
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event for an object, updates its state, and conditionally notifies a
 *   handler.
 * summary:
 *   The function takes an object pointer (param_1) and event data (param_2, param_3). It
 *   calls dispatch_on_first_char to process the event into a local buffer, then
 *   copy_8_byte_block_if_valid to update the object's state at offset 0x14. It retrieves a
 *   value from offset 4 and calls an unknown function at 0x104779aa on the state, passing
 *   the result to sdfs_locked_mkdir. If sdfs_locked_mkdir
 *   returns non-zero, it calls forward_three_args_to_helper_10476840 with the object's
 *   offset 8 value and the event buffer. Returns the result of
 *   sdfs_locked_mkdir.
 * @end */

__attribute__((noinline, noipa)) bool process_object_event_and_notify(int param_1,uint32_t param_2,void *param_3)

{
  uint32_t uVar1;
  int iVar2;
  uint32_t uVar3;
  uint8_t auStack_11 [9];
  
  dispatch_on_first_char((uint32_t)(*(uint32_t *)(param_1 + 0xc)),(uint32_t)(auStack_11),(uint32_t)(param_2),(uint32_t)(param_3));
  copy_8_byte_block_if_valid(param_1 + 0x14,auStack_11);
  uVar3 = *(uint32_t *)(param_1 + 4);
  uVar1 = FUN_104779aa((int)(param_1 + 0x14));
  iVar2 = sdfs_locked_mkdir((SdFsLocked *)(uintptr_t)(uVar3), uVar1);
  if (iVar2 != 0) {
    forward_three_args_to_helper_10476840(*(uint32_t *)(param_1 + 8),auStack_11,0);
  }
  return iVar2 != 0;
}

/* @k10d update_object_state_field @ 0x10473b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t update_object_state_field(int param_1,int param_2,void *param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  uint16_t uVar4;
  int *piVar3;
  
  if (*(short *)((int)param_3 + 2) == 0) {
    uVar1 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
    iVar2 = dcf_settings_proxy_get_instance();
    iVar2 = dcf_settings_proxy_get_file_num((DcfSettingsProxy *)(uintptr_t)iVar2);
    if ((*(char *)(param_2 + 8) == '\0') || (iVar2 == 9999)) {
      *(short *)((int)param_3 + 2) = (short)uVar1;
    }
    else {
      uVar4 = FUN_104732da((int)(uVar1), (int)(iVar2 + 1U & 0xffff));
      *(uint16_t *)((int)param_3 + 2) = uVar4;
    }
    uVar1 = 1;
    if (*(short *)((int)param_3 + 2) == 0) {
      uVar1 = 0;
    }
  }
  else {
    piVar3 = (int *)call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)*(uint16_t *)((int)param_3 + 2));
    if (piVar3 == (int *)0x0) {
      uVar1 = 1;
    }
    else {
      iVar2 = (((vtbl_entry*)(*piVar3))[3].fn)((int)((vtbl_entry*)(*piVar3))[3].adj + (int)piVar3,param_4);
      uVar1 = 1;
      if (iVar2 != 0) {
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}

/* @k10d alloc_and_zero_small_struct_10473bc6 @ 0x10473bc6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_small_struct_10473bc6(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_10473bea @ 0x10473bea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_if_flag_set_10473bea(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105aa34c_new @ 0x10473c02
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105aa34c; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa34c (vtable 0x105aa34c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105aa34c; returns param_1
 * @end */

uint32_t * cls_105aa34c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa34c/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    *(uint16_t *)(param_1 + 8) = 0;
    *(uint16_t *)((int)param_1 + 0x22) = 0;
  }
  return param_1;
}

/* @k10d cls_105aa34c_delete @ 0x10473c60
 * name: verified (structural evidence: stores vtable 0x105aa34c to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa34c (vtable 0x105aa34c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa34c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa34c_delete(cls_105aa34c *param_1, uint param_2)

{
  if (param_1 != (cls_105aa34c *)0x0) {
    param_1->field_0x0 = 0x105aa34c/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_source_10473c96 @ 0x10473c96
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies fields from a source struct into the object and initializes two sub-objects.
 * summary:
 *   The function copies the first two words of param_2 into offsets 4 and 8 of param_1. It
 *   calls get_or_init_sram_buffer_10478858 and stores the result at offset 0xc. It calls
 *   alloc_and_init_0x3c_object twice with NULL to obtain pointers, stores them at offsets
 *   0x10 and 0x14, and passes the third field of param_2 to copy_if_flag_set for both.
 *   Finally, it calls copy_string_to_offset_10477b94 and write_field_at_offset_0x1a on the
 *   pointer at offset 0x14. The specific roles of the callees and the object type are not
 *   determinable from the provided information.
 * @end */

uint32_t initialize_object_from_source_10473c96(void *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint8_t *puVar3;
  
  puVar3 = (uint8_t *)param_2[2];
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  *(uint32_t *)((int)param_1 + 8) = param_2[1];
  uVar1 = get_or_init_sram_buffer_10478858();
  *(uint32_t *)((int)param_1 + 0xc) = uVar1;
  iVar2 = alloc_and_init_0x3c_object((void *)0x0);
  *(int *)((int)param_1 + 0x10) = iVar2;
  iVar2 = alloc_and_init_0x3c_object((void *)0x0);
  *(int *)((int)param_1 + 0x14) = iVar2;
  copy_if_flag_set(*(uint8_t **)((int)param_1 + 0x10),puVar3);
  copy_if_flag_set(*(uint8_t **)((int)param_1 + 0x14),puVar3);
  copy_string_to_offset_10477b94(*(void **)((int)param_1 + 0x14));
  write_field_at_offset_0x1a(*(uint32_t *)((int)param_1 + 0x14));
  return 1;
}

/* @k10d return_true_stub_10473d10 @ 0x10473d10
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105aa34c that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role is
 *   not determinable from the code alone.
 * @end */

uint32_t return_true_stub_10473d10(void)

{
  return 1;
}

/* @k10d release_two_pointers_10473d14 @ 0x10473d14
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with argument 3 on the two pointers stored at offsets 0x10 and 0x14 of
 *   the object.
 * summary:
 *   This is virtual slot 4 of cls_105aa34c. It dereferences the object at param_1, loads
 *   the pointers at offsets 0x10 and 0x14, and passes each to
 *   free_heap_if_flag_set_1047740c along with the constant 3. The helper's role is unknown,
 *   but the pattern suggests releasing or invalidating two sub-objects or resources. No
 *   camera-specific subsystem is identifiable from the code alone.
 * @end */

__attribute__((noinline, noipa)) void release_two_pointers_10473d14(int param_1)

{
  free_heap_if_flag_set_1047740c(*(void **)(param_1 + 0x10),3);
  free_heap_if_flag_set_1047740c(*(void **)(param_1 + 0x14),3);
  return;
}

/* @k10d dispatch_by_type_field_10473d3c @ 0x10473d3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

int dispatch_by_type_field_10473d3c(int param_1,int param_2)

{
  int iVar1;
  
  *(int *)(param_1 + 0x18) = param_2;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  dispatch_state_handler_and_notify((uint32_t)param_1);
  iVar1 = *(int *)(param_2 + 4);
  if (iVar1 == 0) {
    iVar1 = execute_two_step_operation(param_1,*(uint16_t *)(param_2 + 8),*(uint16_t *)(param_2 + 10),
                         *(uint32_t *)(param_2 + 0xc));
  }
  else if (iVar1 == 1) {
    iVar1 = attempt_two_step_operation(param_1,*(uint16_t *)(param_2 + 8),*(uint16_t *)(param_2 + 10));
  }
  else if (iVar1 == 3) {
    iVar1 = iterate_until_match_or_done(param_1);
  }
  else if (iVar1 == 2) {
    iVar1 = iterate_and_apply_list_entries(param_1,(uint)*(ushort *)(param_2 + 8),*(int **)(param_2 + 0x10));
  }
  else if (iVar1 == 4) {
    iVar1 = iterate_until_match_or_stop(param_1,*(uint16_t *)(param_2 + 8));
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d execute_two_step_operation @ 0x10473dbc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Performs a two-step operation on an object, returning success only if both steps
 *   complete without error.
 * summary:
 *   The function first calls invoke_virtual_slot_two_and_store_result with fields from the
 *   object at param_1 (offsets 8 and 0x10) and param_2. If this initial check passes (non-
 *   zero), it calls process_event_with_callback_10474134 with the object and params 3/4. If
 *   that also succeeds (zero), it calls process_event_with_callback_104742be and returns 1.
 *   Otherwise, it returns 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t execute_two_step_operation(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x10));
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar1 = process_event_with_callback_10474134(param_1,param_3,param_4), iVar1 == 0)) {
    process_event_with_callback_104742be(param_1,param_2);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d attempt_two_step_operation @ 0x10473dfe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a validation helper, then a setup helper, and finally an execution helper if both
 *   succeed.
 * summary:
 *   The function takes an object pointer (param_1) and two additional parameters. It first
 *   calls invoke_virtual_slot_two_and_store_result with fields from the object (offsets 8
 *   and 0x10) and param_2. If that returns non-zero, it calls
 *   process_event_with_retry_10473fae with the object and param_3. If
 *   process_event_with_retry_10473fae returns zero, it calls
 *   process_event_with_callback_104742be with the object and param_2, and returns 1.
 *   Otherwise, it returns 0. The specific subsystem is not identifiable from the available
 *   information.
 * @end */

__attribute__((noinline, noipa)) uint32_t attempt_two_step_operation(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x10));
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar1 = process_event_with_retry_10473fae(param_1,param_3), iVar1 == 0)) {
    process_event_with_callback_104742be(param_1,param_2);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d iterate_until_match_or_done @ 0x10473e38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int iterate_until_match_or_done(int param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = call_helper_with_field_at_offset_8_104767e6(*(int *)(param_1 + 8));
  uVar3 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 8));
  bVar1 = false;
  do {
    if (uVar3 == (uint)iVar2) {
      bVar1 = true;
    }
    iVar4 = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),uVar3);
    iVar5 = iterate_until_match_or_stop(param_1,uVar3);
  } while ((!bVar1) && (uVar3 = iVar4, iVar5 == 1));
  return iVar5;
}

/* @k10d iterate_until_match_or_stop @ 0x10473e8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a setup function, then loops calling a step function until a match is found or a
 *   stop code is returned.
 * summary:
 *   First calls invoke_virtual_slot_two_and_store_result with fields from param_1 and
 *   param_2. If that returns non-zero, it retrieves two values via
 *   call_helper_with_offset_c_10476666 and call_vtable_slot_at_offset_c. It then enters a
 *   loop calling call_with_offset_c_field_1047668a to get the next value and
 *   process_event_with_retry_10473fae to process the current value, continuing until the
 *   current value matches the target or process_event_with_retry_10473fae returns 2.
 *   Finally calls process_event_with_callback_104742be and returns 1 if the loop did not
 *   stop with code 2, else 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_until_match_or_stop(int param_1,uint32_t param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  
  iVar2 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x10));
  uVar5 = 1;
  if (iVar2 != 0) {
    iVar3 = call_helper_with_offset_c_10476666(*(int *)(param_1 + 8));
    iVar2 = call_vtable_slot_at_offset_c(*(int *)(param_1 + 8));
    iVar6 = 0;
    if (iVar3 != 0) {
      bVar1 = false;
      do {
        if (iVar2 == iVar3) {
          bVar1 = true;
        }
        iVar4 = call_with_offset_c_field_1047668a(*(int *)(param_1 + 8),iVar2);
        iVar6 = process_event_with_retry_10473fae(param_1,iVar2);
      } while ((!bVar1) && (iVar2 = iVar4, iVar6 != 2));
    }
    process_event_with_callback_104742be(param_1,param_2);
    uVar5 = 1;
    if (iVar6 != 0) {
      uVar5 = 0;
    }
  }
  return uVar5;
}

/* @k10d iterate_and_apply_list_entries @ 0x10473f1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int iterate_and_apply_list_entries(int param_1,uint32_t param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x10));
  iVar4 = 0;
  if (iVar1 != 0) {
    iVar4 = 1;
    uVar2 = cluster_map_find_first((ClusterMap *)(uintptr_t)(param_3));
    iVar1 = 0;
    if (0 < (int)uVar2) {
      do {
        iVar3 = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)(param_3), uVar2);
        if (iVar3 == 1) {
          iVar1 = iVar1 + 1;
          iVar3 = process_event_with_retry_10473fae(param_1,uVar2 & 0xffff);
          iVar4 = 1;
          if (iVar3 != 0) {
            iVar4 = 0;
          }
        }
        uVar2 = cluster_map_find_next((ClusterMap *)(uintptr_t)(param_3), uVar2);
      } while ((0 < (int)uVar2) && (iVar4 == 1));
    }
    iVar3 = cluster_map_count_set((ClusterMap *)(uintptr_t)((int *)(param_3)));
    if (iVar1 == iVar3) {
      process_event_with_callback_104742be(param_1,param_2);
    }
  }
  return iVar4;
}

/* @k10d process_event_with_retry_10473fae @ 0x10473fae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event object, retrying a core operation in a loop until it succeeds or a
 *   failure handler is invoked.
 * summary:
 *   The function retrieves an object via call_subroutine_with_offset_c_104766ae and checks
 *   a virtual method (slot 2). If the check passes, it initializes a local object
 *   (cls_105ab468) and enters a loop calling sdfs_locked_find_first and
 *   sdfs_locked_find_next. If the operation fails (iVar2 != 0), it attempts recovery
 *   via validate_iso_code_string and sdfs_locked_remove. On persistent failure,
 *   it calls invoke_virtual_method_0x61001 and returns a status code (0, 1, or 2). It
 *   cleans up local resources before returning.
 * @end */

/* WARNING: Instruction at (ram,0x10473fd4) overlaps instruction at (ram,0x10473fd2)
    */

__attribute__((noinline, noipa)) uint32_t process_event_with_retry_10473fae(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  uint32_t uVar4;
  int iVar5;
  uint32_t uVar6;
  void *pvVar7;
  uint32_t *puVar8;
  uint32_t auStack_64[1];
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar8 = (uint32_t *)auStack_64;
  piVar1 = (int *)call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)param_2);
  if (piVar1 == (int *)0x0) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0;
    iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    if (iVar2 == 0) {
      format_integer_as_four_digits_10477702(*(void **)(param_1 + 0x14),param_2);
      copy_string_to_offset_10477b94(*(void **)(param_1 + 0x14));
      write_field_at_offset_0x1a(*(uint32_t *)(param_1 + 0x14));
      _cfg_40.auStack_40[0] = 0;
      _cfg_40.auStack_40[1] = 0;
      sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
      _cfg_40.uStack_38 = 0;
      iVar2 = *(int *)(param_1 + 4);
      pvVar3 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
      uVar4 = FUN_10477aaa((int)(*(uint32_t *)(param_1 + 0x14)));
      *puVar8 = (uint32_t)(&_cfg_40.auStack_40[0]);
      iVar2 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar2), pvVar3, (void*)(uVar4), 0, *puVar8);
      if (iVar2 != 0) {
        iVar2 = 1;
        do {
          iVar5 = validate_iso_code_string(*(uint32_t *)(param_1 + 0xc),&_cfg_40.cStack_28,(ushort *)0x0);
          if (iVar5 != 0) {
            copy_12_bytes_if_length_12(*(uint32_t *)(param_1 + 0x10),(void*)(&_cfg_40.cStack_28));
            pvVar7 = *(void **)(param_1 + 4);
            pvVar3 = (void *)FUN_10477a62((int)(*(uint32_t *)(param_1 + 0x10)));
            iVar2 = sdfs_locked_remove((SdFsLocked *)(uintptr_t)(pvVar7), pvVar3);
          }
          iVar5 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
        } while ((iVar5 != 0) && (iVar2 == 1));
        if (iVar2 == 0) {
          uVar6 = 1;
        }
        else {
          call_subroutine_with_offset_c_104766d2(*(uint32_t *)(param_1 + 8),param_2);
          uVar6 = FUN_10477a34((int)(*(uint32_t *)(param_1 + 0x10)));
          iVar2 = invoke_virtual_method_0x61001(param_1,uVar6,param_2);
          if (iVar2 == 0) {
            uVar6 = 2;
          }
          else {
            uVar6 = 0;
          }
        }
      }
      sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
    }
  }
  return uVar6;
}

/* @k10d empty_stub_10474128 @ 0x10474128
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 167_settings_manager (address-natural: after process_event_with_retry_10473fae 0x10473fae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void empty_stub_10474128(void)

{
  return;
}

/* @k10d process_event_with_callback_10474134 @ 0x10474134
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object, invokes a virtual check, and executes a multi-step processing
 *   sequence if valid.
 * summary:
 *   The function fetches a pointer via call_subroutine_with_offset_c_104766ae and calls
 *   virtual slot 2 on the resulting object. If the check passes, it initializes a local
 *   object (cls_105ab468), calls sdfs_locked_find_first with parameters derived from the
 *   input struct, and conditionally calls validate_iso_code_string and
 *   copy_12_bytes_if_length_12. It returns a status code (0, 1, or 2) based on the success
 *   of these operations.
 * @end */

/* WARNING: Instruction at (ram,0x1047415a) overlaps instruction at (ram,0x10474158)
    */

__attribute__((noinline, noipa)) uint32_t process_event_with_callback_10474134(int param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  void *pvVar6;
  uint32_t *puVar7;
  uint32_t auStack_64[1];
  int iStack_4c;
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar7 = (uint32_t *)auStack_64;
  piVar1 = (int *)call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)param_2);
  if (piVar1 == (int *)0x0) {
    uVar4 = 1;
  }
  else {
    uVar4 = 1;
    iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    if (iVar2 == 0) {
      format_integer_as_four_digits_10477702(*(void **)(param_1 + 0x14),param_2);
      copy_string_to_offset_10477b94(*(void **)(param_1 + 0x14));
      uVar5 = *(uint32_t *)(param_1 + 0x14);
      uVar4 = dcf_ext_registry_get_instance();
      uVar4 = (uint32_t)(dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar4,param_3));
      FUN_104778ee((int)(uVar5), (int)(uVar4), (int)(3));
      _cfg_40.auStack_40[0] = 0;
      _cfg_40.auStack_40[1] = 0;
      sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
      _cfg_40.uStack_38 = 0;
      iStack_4c = 0;
      iVar2 = *(int *)(param_1 + 4);
      pvVar3 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
      uVar4 = FUN_10477aaa((int)(*(uint32_t *)(param_1 + 0x14)));
      *puVar7 = (uint32_t)(&_cfg_40.auStack_40[0]);
      iVar2 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar2), pvVar3, (void*)(uVar4), 0, *puVar7);
      if (iVar2 != 0) {
        iVar2 = validate_iso_code_string(*(uint32_t *)(param_1 + 0xc),&_cfg_40.cStack_28,(ushort *)0x0);
        if (iVar2 != 0) {
          copy_12_bytes_if_length_12(*(uint32_t *)(param_1 + 0x10),(void*)(&_cfg_40.cStack_28));
          pvVar6 = *(void **)(param_1 + 4);
          pvVar3 = (void *)FUN_10477a62((int)(*(uint32_t *)(param_1 + 0x10)));
          iStack_4c = sdfs_locked_remove((SdFsLocked *)(uintptr_t)(pvVar6), pvVar3);
        }
      }
      sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      if (iStack_4c == 0) {
        uVar4 = 1;
      }
      else {
        call_subroutine_with_offset_c_104766e4(*(uint32_t *)(param_1 + 8),param_2,param_3);
        uVar4 = FUN_10477a34((int)(*(uint32_t *)(param_1 + 0x10)));
        iVar2 = invoke_virtual_method_0x61001(param_1,uVar4,param_2);
        if (iVar2 == 0) {
          uVar4 = 2;
        }
        else {
          uVar4 = 0;
        }
      }
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
    }
  }
  return uVar4;
}

/* @k10d empty_stub_104742b2 @ 0x104742b2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 167_settings_manager (address-natural: after process_event_with_callback_10474134 0x10474134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void empty_stub_104742b2(void)

{
  return;
}

/* @k10d process_event_with_callback_104742be @ 0x104742be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event, invokes a virtual method on an associated object, and dispatches
 *   the result to two handlers.
 * summary:
 *   The function first calls check_and_fetch_value_10476550 to check a condition using
 *   param_1 and param_2. If valid, it retrieves an object pointer via
 *   call_helper_with_field_at_offset_8_10476864 and calls virtual slot 2 (offset 0x14) on
 *   it. The result is passed to copy_8_byte_block_if_valid along with a field from param_1.
 *   It then calls a function at 0x104779aa and passes the result to
 *   sdfs_locked_rmdir. If the final check succeeds, it calls
 *   call_helper_with_field_at_offset_8_10476852 and returns 1, otherwise 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t process_event_with_callback_104742be(int param_1,uint32_t param_2)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iStack_c;
  
  iStack_c = 0;
  iVar1 = check_and_fetch_value_10476550(*(uint32_t *)(param_1 + 8),param_2,&iStack_c);
  uVar5 = 0;
  if (((iVar1 != 0) && (iStack_c == 0)) &&
     (piVar2 = (int *)call_helper_with_field_at_offset_8_10476864(*(int *)(param_1 + 8),param_2), piVar2 != (int *)0x0)) {
    uVar4 = *(uint32_t *)(param_1 + 0x10);
    uVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2);
    copy_8_byte_block_if_valid(uVar4,(void*)(uVar3));
    uVar4 = *(uint32_t *)(param_1 + 4);
    uVar3 = FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
    iVar1 = sdfs_locked_rmdir((SdFsLocked *)(uintptr_t)(uVar4), uVar3);
    if (iVar1 != 0) {
      call_helper_with_field_at_offset_8_10476852(*(uint32_t *)(param_1 + 8),param_2);
      uVar5 = 1;
    }
  }
  return uVar5;
}

/* @k10d dispatch_state_handler_and_notify @ 0x10474358
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool dispatch_state_handler_and_notify(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int *piVar3;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x18) + 4);
  if (iVar1 == 1) {
    *(uint32_t *)(param_1 + 0x1c) = 1;
  }
  else {
    if (iVar1 == 3) {
      uVar2 = accumulate_loop_values(param_1);
    }
    else if (iVar1 == 2) {
      uVar2 = count_entries_with_value_one(param_1);
    }
    else {
      if (iVar1 != 4) {
        *(uint32_t *)(param_1 + 0x1c) = 0;
        goto LAB_104743a4;
      }
      uVar2 = compute_difference_of_two_values(param_1,*(uint16_t *)(*(int *)(param_1 + 0x18) + 8));
    }
    *(uint32_t *)(param_1 + 0x1c) = uVar2;
  }
LAB_104743a4:
  piVar3 = *(int **)(*(int *)(param_1 + 0x18) + 0x14);
  iVar1 = *piVar3;
  iVar1 = (((vtbl_entry*)(iVar1))[2].fn)
                    ((int)piVar3 + (int)((vtbl_entry*)(iVar1))[2].adj,0x61000,
                     *(uint32_t *)(param_1 + 0x1c));
  return iVar1 == 0;
}

/* @k10d invoke_virtual_method_0x61001 @ 0x104743d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores two 16-bit values into an object and invokes virtual slot 2 with command
 *   0x61001.
 * summary:
 *   The function writes param_2 and param_3 to offsets 0x20 and 0x22 of the object pointed
 *   to by param_1. It then dereferences a pointer at offset 0x18, accesses a sub-object at
 *   offset 0x14, and performs a virtual call to slot 2 (offset 0x14 in the vtable) with
 *   command code 0x61001 and a pointer to the stored values. It returns true if the virtual
 *   call returns 0. No specific camera subsystem is identifiable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) bool invoke_virtual_method_0x61001(int param_1,uint16_t param_2,uint16_t param_3)

{
  int *piVar1;
  int iVar2;
  
  *(uint16_t *)(param_1 + 0x20) = param_2;
  *(uint16_t *)(param_1 + 0x22) = param_3;
  piVar1 = *(int **)(*(int *)(param_1 + 0x18) + 0x14);
  iVar2 = *piVar1;
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)piVar1 + (int)((vtbl_entry*)(iVar2))[2].adj,0x61001,
                     (uint16_t *)(param_1 + 0x20));
  return iVar2 == 0;
}

/* @k10d accumulate_loop_values @ 0x10474410
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a sequence of values from a linked structure, accumulating their sum via
 *   a helper.
 * summary:
 *   Reads an initial value from param_1+8 via call_function_at_offset_8_104767d4. In a do-
 *   while loop, it calls compute_difference_of_two_values to process the current value,
 *   adds the result to a running total, and calls call_helper_on_field_at_offset_8_1047681c
 *   to get the next value. The loop terminates when the next value equals the initial
 *   value, returning the accumulated sum.
 * @end */

__attribute__((noinline, noipa)) int accumulate_loop_values(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int cur;
  
  iVar3 = 0;
  iVar1 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 8));
  cur = iVar1;
  do {
    iVar2 = compute_difference_of_two_values(param_1,cur);
    iVar3 = iVar2 + iVar3;
    cur = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),cur);
  } while (cur != iVar1);
  return iVar3;
}

/* @k10d count_entries_with_value_one @ 0x1047444e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through a list of entries and counts how many return a value of 1 from a query
 *   function.
 * summary:
 *   The function retrieves a pointer from a nested structure at param_1 + 0x18. It uses
 *   cluster_map_find_first to get the total count of items and
 *   cluster_map_find_next to iterate through them. For each item, it calls
 *   cluster_map2_get_a; if the result is 1, it increments a local counter. The final
 *   count is returned. The specific subsystem is not identifiable from the provided
 *   callees.
 * @end */

__attribute__((noinline, noipa)) int count_entries_with_value_one(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = *(int **)(*(int *)(param_1 + 0x18) + 0x10);
  iVar1 = cluster_map_find_first((ClusterMap *)(uintptr_t)(piVar3));
  iVar4 = 0;
  for (; 0 < iVar1; iVar1 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar3), iVar1)) {
    iVar2 = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)(piVar3), iVar1);
    if (iVar2 == 1) {
      iVar4 = iVar4 + 1;
    }
  }
  return iVar4;
}

/* @k10d compute_difference_of_two_values @ 0x10474498
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves two values via helper calls and returns their difference.
 * summary:
 *   The function calls check_and_fetch_value_10476550 and check_and_fetch_value_104765a4
 *   with the same first two arguments (derived from param_1 and param_2) and pointers to
 *   local stack variables. It then returns the result of subtracting the second retrieved
 *   value from the first. The specific meaning of the values depends on the unverified
 *   callees.
 * @end */

__attribute__((noinline, noipa)) int compute_difference_of_two_values(int param_1,uint32_t param_2)

{
  int auStack_10[2];
  
  auStack_10[0] = 0;
  auStack_10[1] = 0;
  check_and_fetch_value_10476550(*(uint32_t *)(param_1 + 8),param_2,&auStack_10[0]);
  check_and_fetch_value_104765a4(*(uint32_t *)(param_1 + 8),param_2,&auStack_10[1]);
  return auStack_10[0] - auStack_10[1];
}

/* @k10d alloc_and_zero_small_struct_104744d8 @ 0x104744d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_small_struct_104744d8(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_104744fc @ 0x104744fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_if_flag_set_104744fc(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105aa374_new @ 0x10474514
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105aa374; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa374 (vtable 0x105aa374, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105aa374; returns param_1
 * @end */

uint32_t * cls_105aa374_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x4c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa374/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    alloc_and_init_0x3c_object(param_1 + 3);
    param_1[0x12] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa374_delete @ 0x10474562
 * name: verified (structural evidence: stores vtable 0x105aa374 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa374 (vtable 0x105aa374): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa374 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa374_delete(cls_105aa374 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa374 *)0x0) {
    param_1->field_0x0 = 0x105aa374/*ROM*/;
    free_heap_if_flag_set_1047740c(((char *)param_1 + 0xc),2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_three_fields_into_object @ 0x104745a6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies three values from a source array into fixed offsets of a destination object and
 *   returns 1.
 * summary:
 *   Writes param_2[0] to offset +4 and param_2[1] to offset +8 of param_1, stores the
 *   pointer param_2[2] at offset +0x48, then calls copy_if_flag_set on the sub-object at
 *   offset +0xc with that pointer. Returns constant 1. The destination object is 0x4c bytes
 *   per the class layout, and this is virtual slot 2 of cls_105aa374.
 * @end */

uint32_t copy_three_fields_into_object(void *param_1,uint32_t *param_2)

{
  uint8_t *puVar1;
  
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  *(uint32_t *)((int)param_1 + 8) = param_2[1];
  puVar1 = (uint8_t *)param_2[2];
  *(uint8_t **)((int)param_1 + 0x48) = puVar1;
  copy_if_flag_set((uint8_t *)((int)param_1 + 0xc),puVar1);
  return 1;
}

/* @k10d return_true_stub_104745ca @ 0x104745ca
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   The function body consists solely of returning the integer 1. It is virtual slot 3 of
 *   class cls_105aa374. No side effects, memory accesses, or callees are present.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_104745ca(void)

{
  return 1;
}

/* @k10d empty_stub_104745ce @ 0x104745ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after return_true_stub_104745ca 0x104745ca)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104745ce(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d register_event_handler_104745d0 @ 0x104745d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs an event descriptor and registers it with a handler manager, returning
 *   success status.
 * summary:
 *   The function retrieves a handler object via call_helper_with_field_at_offset_8_10476864
 *   and invokes a virtual method (slot 2) to get a context. It initializes a local
 *   structure (auStack_48) using alloc_and_init_0x3c_object and
 *   copy_string_to_offset_10477b94, then sets a parameter (uVar1) via
 *   format_integer_as_four_digits_10477702. It calls sdfs_locked_find_file_info to
 *   perform the registration; if successful, it updates the output structure (param_2) with
 *   the result and a pointer, cleans up temporary objects, and returns 1. If registration
 *   fails or the handler is null, it returns 0.
 * @end */

uint32_t register_event_handler_104745d0(int param_1,uint32_t *param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint32_t uVar5;
  void *pvVar6;
  uint32_t uVar7;
  uint32_t *puVar8;
  /* stock frame offsets 0x90..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {   /* stock SP-0x90 .. SP-0x8 as one region: the 0x20 object at -0x68, the 0x3c object at -0x48 */
    uint8_t auStack_90[4];       /* -0x90: the outgoing stack argument */
    uint8_t pad_0_[0x24];        /* -0x8c */
    cls_105ab468 cStack_68;      /* -0x68 */
    uint8_t auStack_48[0x3c];    /* -0x48 */
    uint32_t uStack_c;           /* -0x0c */
  } frame_;
  puVar8 = (uint32_t *)frame_.auStack_90;
  uVar1 = *(ushort *)((int)param_2 + 10);
  uVar7 = param_2[1];
  piVar4 = (int *)call_helper_with_field_at_offset_8_10476864(*(int *)(param_1 + 8),(uint32_t)*(ushort *)((int)param_2 + 8));   /* stock: lduh @(param_2+8),r5 (0x104745ec) */
  if (piVar4 != (int *)0x0) {
    iVar2 = param_1 + 0xc;
    uVar5 = (((vtbl_entry*)(*piVar4))[2].fn)((int)((vtbl_entry*)(*piVar4))[2].adj + (int)piVar4);
    copy_8_byte_block_if_valid(iVar2,(void*)(uVar5));
    alloc_and_init_0x3c_object(frame_.auStack_48);
    copy_string_to_offset_10477b94(frame_.auStack_48);
    format_integer_as_four_digits_10477702(frame_.auStack_48,(uint)uVar1);
    uVar5 = dcf_ext_registry_get_instance();
    uVar7 = (uint32_t)(dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar5,uVar7));
    FUN_104778ee((int)(frame_.auStack_48), (int)(uVar7), (int)(3));
    frame_.uStack_c = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&frame_.cStack_68));
    iVar3 = *(int *)(param_1 + 4);
    uVar7 = FUN_104779aa((int)(iVar2));
    uVar5 = FUN_10477aaa((int)(frame_.auStack_48));
    *puVar8 = (uint32_t)(&frame_.cStack_68);
    iVar3 = sdfs_locked_find_file_info((SdFsLocked *)(uintptr_t)(iVar3), (void*)(uVar7), (void*)(uVar5), &frame_.uStack_c, *puVar8);
    if (iVar3 != 0) {
      copy_12_bytes_if_length_12(iVar2,(void*)(&frame_.cStack_68));
      *param_2 = frame_.uStack_c;
      if (*(int *)(param_1 + 4) == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(param_1 + 4) + 4;
      }
      param_2[4] = iVar3;
      param_2[5] = frame_.cStack_68.field_0x10;
      pvVar6 = (void *)FUN_10477a62((int)(iVar2));
      copy_null_terminated_string((char *)((int)param_2 + 0x19),pvVar6);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&frame_.cStack_68), 2);
      free_heap_if_flag_set_1047740c(frame_.auStack_48,2);
      return 1;
    }
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&frame_.cStack_68), 2);
    free_heap_if_flag_set_1047740c(frame_.auStack_48,2);
  }
  return 0;
}

/* @k10d invoke_virtual_method_slot_5 @ 0x1047473e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 5 of an object and returns whether the result is non-zero.
 * summary:
 *   The function dereferences a vtable pointer at offset 4 of param_1, then invokes virtual
 *   slot 5 (offset 0x34) with a this-adjustment from offset 0x30 and the value pointed to
 *   by param_2. It returns true if the virtual call's return value is non-zero. No specific
 *   camera subsystem or hardware role can be determined from the pseudocode alone.
 * @end */

bool invoke_virtual_method_slot_5(int param_1,uint32_t *param_2)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 4);
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                    ((int)*(int **)(param_1 + 4) + (int)((vtbl_entry*)(iVar1))[6].adj,*param_2);
  return iVar1 != 0;
}

/* @k10d alloc_and_zero_small_struct_10474764 @ 0x10474764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_small_struct_10474764(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_10474788 @ 0x10474788
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_if_flag_set_10474788(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105aa39c_new @ 0x104747a0
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105aa39c; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa39c (vtable 0x105aa39c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105aa39c; returns param_1
 * @end */

uint32_t * cls_105aa39c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa39c/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    *(uint16_t *)(param_1 + 8) = 0;
    *(uint16_t *)((int)param_1 + 0x22) = 0;
  }
  return param_1;
}

/* @k10d cls_105aa39c_delete @ 0x104747fe
 * name: verified (structural evidence: stores vtable 0x105aa39c to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa39c (vtable 0x105aa39c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa39c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa39c_delete(cls_105aa39c *param_1, uint param_2)

{
  if (param_1 != (cls_105aa39c *)0x0) {
    param_1->field_0x0 = 0x105aa39c/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_source_10474834 @ 0x10474834
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies fields from a source struct into the object and initializes two sub-objects.
 * summary:
 *   The function copies the first two words of param_2 into offsets 4 and 8 of param_1. It
 *   calls get_or_init_sram_buffer_10478858 and stores the result at offset 0xc. It calls
 *   alloc_and_init_0x3c_object twice with NULL to obtain pointers, stores them at offsets
 *   0x10 and 0x14, and passes the pointer from param_2[3] to copy_if_flag_set for both.
 *   Finally, it calls copy_string_to_offset_10477b94 and write_field_at_offset_0x1a on the
 *   object at offset 0x14 and returns 1.
 * @end */

uint32_t initialize_object_from_source_10474834(void *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint8_t *puVar3;
  
  puVar3 = (uint8_t *)param_2[3];
  *(uint32_t *)((int)param_1 + 4) = *param_2;
  *(uint32_t *)((int)param_1 + 8) = param_2[1];
  uVar1 = get_or_init_sram_buffer_10478858();
  *(uint32_t *)((int)param_1 + 0xc) = uVar1;
  iVar2 = alloc_and_init_0x3c_object((void *)0x0);
  *(int *)((int)param_1 + 0x10) = iVar2;
  iVar2 = alloc_and_init_0x3c_object((void *)0x0);
  *(int *)((int)param_1 + 0x14) = iVar2;
  copy_if_flag_set(*(uint8_t **)((int)param_1 + 0x10),puVar3);
  copy_if_flag_set(*(uint8_t **)((int)param_1 + 0x14),puVar3);
  copy_string_to_offset_10477b94(*(void **)((int)param_1 + 0x14));
  write_field_at_offset_0x1a(*(uint32_t *)((int)param_1 + 0x14));
  return 1;
}

/* @k10d return_true_constant_104748ae @ 0x104748ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t return_true_constant_104748ae(void)

{
  return 1;
}

/* @k10d release_two_object_refs_104748b2 @ 0x104748b2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with argument 3 on the two pointers stored at offsets 0x10 and 0x14 of
 *   the object.
 * summary:
 *   This is virtual slot 4 of cls_105aa39c. It dereferences the object pointer (param_1) to
 *   read two sub-object pointers at offsets 0x10 and 0x14, then calls
 *   free_heap_if_flag_set_1047740c on each with a constant argument of 3. The helper's role
 *   is unknown, but the pattern suggests releasing or resetting two contained resources. No
 *   camera-specific subsystem is identifiable from the code alone.
 * @end */

__attribute__((noinline, noipa)) void release_two_object_refs_104748b2(int param_1)

{
  free_heap_if_flag_set_1047740c(*(void **)(param_1 + 0x10),3);
  free_heap_if_flag_set_1047740c(*(void **)(param_1 + 0x14),3);
  return;
}

/* @k10d dispatch_param_by_type_id @ 0x104748da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_param_by_type_id(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  bool bVar3;
  
  *(int *)(param_1 + 0x18) = param_2;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  dispatch_mode_handler_and_notify((uint32_t)param_1);
  bVar3 = *(int *)(param_2 + 0xc) == 1;
  iVar1 = *(int *)(param_2 + 4);
  if (iVar1 == 1) {
    uVar2 = call_two_helpers_and_return_status(param_1,*(uint16_t *)(param_2 + 8),*(uint16_t *)(param_2 + 10),bVar3);
  }
  else if (iVar1 == 3) {
    uVar2 = retry_operation_until_state_changes(param_1,bVar3);
  }
  else if (iVar1 == 4) {
    uVar2 = iterate_list_until_error(param_1,*(uint16_t *)(param_2 + 8),bVar3);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d call_two_helpers_and_return_status @ 0x10474940
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions in sequence and returns a success/failure flag based on
 *   their results.
 * summary:
 *   The function first calls invoke_virtual_slot_two_and_store_result with three arguments
 *   derived from param_1 and param_2. If that call returns non-zero, it then calls
 *   process_event_with_retry_10474a2e with param_1, param_3, and param_4. The return value
 *   is 1 if the second call succeeds (returns non-zero), otherwise 0. The specific roles of
 *   the callees are unknown, so the function acts as a simple two-step conditional wrapper.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_two_helpers_and_return_status(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x10));
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = process_event_with_retry_10474a2e(param_1,param_3,param_4);
    uVar2 = 1;
    if (iVar1 != 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d retry_operation_until_state_changes @ 0x10474978
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Repeats a sub-operation while it returns 1 and the state at param_1+8 remains
 *   unchanged.
 * summary:
 *   Reads an initial state value from *(param_1 + 8) via
 *   call_function_at_offset_8_104767d4. In a loop, calls iterate_list_until_error(param_1,
 *   state, param_2) and re-reads the state via call_helper_on_field_at_offset_8_1047681c.
 *   Exits and returns the sub-operation result when the state differs from the initial
 *   value or when the sub-operation returns a value other than 1. The specific subsystem is
 *   not identifiable from the available callees.
 * @end */

/* WARNING: Instruction at (ram,0x104749b6) overlaps instruction at (ram,0x104749b4)
    */

__attribute__((noinline, noipa)) int retry_operation_until_state_changes(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 8));
  uVar3 = iVar1;
  do {
    iVar2 = iterate_list_until_error(param_1,uVar3,param_2);
    uVar3 = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),uVar3);
    if (uVar3 == (uint)iVar1) {
      return iVar2;
    }
  } while (iVar2 == 1);
  return iVar2;
}

/* @k10d iterate_list_until_error @ 0x104749c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through a linked list starting from a node, calling a handler on each until
 *   one fails or the list ends.
 * summary:
 *   The function first calls invoke_virtual_slot_two_and_store_result with fields from the
 *   object at param_1. If successful, it retrieves the head of a list via
 *   call_vtable_slot_at_offset_c and iterates through nodes using
 *   call_with_offset_c_field_1047668a. For each node, it calls
 *   process_event_with_retry_10474a2e with the object and param_3. The loop terminates if
 *   process_event_with_retry_10474a2e returns non-zero (error) or if the next node equals
 *   the head (end of list). Returns 1 on success, 0 on failure.
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_list_until_error(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  bool bVar5;
  
  iVar1 = invoke_virtual_slot_two_and_store_result(*(uint32_t *)(param_1 + 8),param_2,*(uint32_t *)(param_1 + 0x10));
  uVar3 = 0;
  if (iVar1 != 0) {
    iVar2 = call_vtable_slot_at_offset_c(*(int *)(param_1 + 8));
    iVar4 = 0;
    iVar1 = iVar2;
    if (iVar2 != 0) {
      do {
        iVar4 = process_event_with_retry_10474a2e(param_1,iVar1,param_3);
        iVar1 = call_with_offset_c_field_1047668a(*(int *)(param_1 + 8),iVar1);
        bVar5 = iVar4 == 0;
        if (iVar1 == iVar2) goto LAB_10474a1a;
      } while (bVar5);
    }
    bVar5 = iVar4 == 0;
LAB_10474a1a:
    uVar3 = 1;
    if (!bVar5) {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d process_event_with_retry_10474a2e @ 0x10474a2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event object with a retry loop, updating state and calling a final handler
 *   on success.
 * summary:
 *   The function validates the input object, initializes a local state structure, and
 *   enters a loop that repeatedly calls validate_iso_code_string and
 *   sdfs_locked_find_next. It updates a flag byte based on param_3 and calls
 *   sdfs_locked_set_attr during the loop. If the loop completes
 *   successfully, it calls invoke_virtual_method_0x62001 and sets the return value to 2,
 *   otherwise 1. It cleans up local resources before returning.
 * @end */

/* WARNING: Instruction at (ram,0x10474a58) overlaps instruction at (ram,0x10474a56)
    */

__attribute__((noinline, noipa)) uint32_t process_event_with_retry_10474a2e(int param_1,int param_2,int param_3)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  uint32_t *puVar7;
  uint32_t auStack_68[1];
  uint32_t uStack_48;
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar7 = (uint32_t *)auStack_68;
  uStack_48 = 1;
  iVar1 = call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)param_2);
  if (iVar1 != 0) {
    format_integer_as_four_digits_10477702(*(void **)(param_1 + 0x14),param_2);
    _cfg_40.auStack_40[0] = 0;
    _cfg_40.auStack_40[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
    _cfg_40.uStack_38 = 0;
    iVar6 = *(int *)(param_1 + 4);
    pvVar2 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
    uVar3 = FUN_10477aaa((int)(*(uint32_t *)(param_1 + 0x14)));
    *puVar7 = (uintptr_t)(&_cfg_40.auStack_40[0]);
    iVar6 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar6)), (void *)(pvVar2), (char *)(uVar3), (uint32_t)(0), (uint32_t)(*puVar7));
    if (iVar6 != 0) {
      iVar6 = 1;
      do {
        iVar4 = validate_iso_code_string(*(uint32_t *)(param_1 + 0xc),&_cfg_40.cStack_28,(ushort *)0x0);
        if (iVar4 != 0) {
          copy_12_bytes_if_length_12(*(uint32_t *)(param_1 + 0x10), (char *)&_cfg_40.cStack_28);
          if (param_3 == 0) {
            bVar5 = _cfg_40.cStack_28.field_0xd & 0xfe;
          }
          else {
            bVar5 = _cfg_40.cStack_28.field_0xd | 1;
          }
          iVar6 = *(int *)(param_1 + 4);
          pvVar2 = (void *)FUN_10477a62((int)(*(uint32_t *)(param_1 + 0x10)));
          iVar6 = sdfs_locked_set_attr((SdFsLocked *)(uintptr_t)(iVar6), pvVar2, (uint)bVar5);
        }
        iVar4 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      } while ((iVar4 != 0) && (iVar6 == 1));
      if (iVar6 != 0) {
        *(char *)(iVar1 + 0xc) = (char)param_3;
        uVar3 = FUN_10477a34((int)(*(uint32_t *)(param_1 + 0x10)));
        iVar1 = invoke_virtual_method_0x62001(param_1,uVar3,param_2);
        uStack_48 = 0;
        if (iVar1 == 0) {
          uStack_48 = 2;
        }
      }
    }
    sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
  }
  return uStack_48;
}

/* @k10d dispatch_mode_handler_and_notify @ 0x10474b8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool dispatch_mode_handler_and_notify(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int *piVar3;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x18) + 4);
  if (iVar1 == 1) {
    *(uint32_t *)(param_1 + 0x1c) = 1;
  }
  else {
    if (iVar1 == 3) {
      uVar2 = accumulate_values_in_range(param_1);
    }
    else if (iVar1 == 2) {
      uVar2 = count_entries_with_value_two(param_1);
    }
    else {
      if (iVar1 != 4) {
        *(uint32_t *)(param_1 + 0x1c) = 0;
        goto LAB_10474bda;
      }
      uVar2 = call_helper_with_stack_out_param(param_1,*(uint16_t *)(*(int *)(param_1 + 0x18) + 8));
    }
    *(uint32_t *)(param_1 + 0x1c) = uVar2;
  }
LAB_10474bda:
  piVar3 = *(int **)(*(int *)(param_1 + 0x18) + 0x14);
  iVar1 = *piVar3;
  iVar1 = (((vtbl_entry*)(iVar1))[2].fn)
                    ((int)piVar3 + (int)((vtbl_entry*)(iVar1))[2].adj,0x62000,
                     *(uint32_t *)(param_1 + 0x1c));
  return iVar1 == 0;
}

/* @k10d invoke_virtual_method_0x62001 @ 0x10474c0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores two 16-bit values into a struct and invokes virtual slot 2 with command 0x62001.
 * summary:
 *   The function writes param_2 and param_3 to offsets 0x20 and 0x22 of the object pointed
 *   to by param_1. It then dereferences a pointer at offset 0x18, navigates to a vtable
 *   entry, and performs a virtual call (slot 2) with the constant 0x62001 and a pointer to
 *   the modified struct fields. It returns true if the virtual call returns 0. No specific
 *   camera subsystem is identifiable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) bool invoke_virtual_method_0x62001(int param_1,uint16_t param_2,uint16_t param_3)

{
  int *piVar1;
  int iVar2;
  
  *(uint16_t *)(param_1 + 0x20) = param_2;
  *(uint16_t *)(param_1 + 0x22) = param_3;
  piVar1 = *(int **)(*(int *)(param_1 + 0x18) + 0x14);
  iVar2 = *piVar1;
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)piVar1 + (int)((vtbl_entry*)(iVar2))[2].adj,0x62001,
                     (uint16_t *)(param_1 + 0x20));
  return iVar2 == 0;
}

/* @k10d accumulate_values_in_range @ 0x10474c46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a range of values from a pointer in param_1, accumulating results from a
 *   helper function.
 * summary:
 *   The function reads a pointer from offset 8 of param_1. It gets a start value from
 *   call_function_at_offset_8_104767d4 and an end value from
 *   call_helper_on_field_at_offset_8_1047681c. It loops, calling
 *   call_helper_with_stack_out_param with the current value and adding the result to a
 *   running sum, until the value equals the end value. The total sum is returned.
 * @end */

__attribute__((noinline, noipa)) int accumulate_values_in_range(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int cur;
  
  uVar3 = 0;
  iVar1 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 8));
  cur = iVar1;
  do {
    iVar2 = call_helper_with_stack_out_param(param_1,cur);
    uVar3 = iVar2 + uVar3;
    cur = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),cur);
  } while (cur != iVar1);
  return uVar3;
}

/* @k10d count_entries_with_value_two @ 0x10474c84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int count_entries_with_value_two(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = *(int **)(*(int *)(param_1 + 0x18) + 0x10);
  iVar1 = cluster_map_find_first((ClusterMap *)(uintptr_t)(piVar3));
  iVar4 = 0;
  for (; 0 < iVar1; iVar1 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar3), iVar1)) {
    iVar2 = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)(piVar3), iVar1);
    if (iVar2 == 2) {
      iVar4 = iVar4 + 1;
    }
  }
  return iVar4;
}

/* @k10d call_helper_with_stack_out_param @ 0x10474cce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls check_and_fetch_value_10476550 with a field from param_1 and a stack out-
 *   parameter, returning the out value.
 * summary:
 *   Reads the 4-byte field at param_1+8 and passes it, along with param_2, to
 *   check_and_fetch_value_10476550. A local stack variable is initialized to 0 and passed
 *   as a third argument, then returned. If the callee returns 0, the local is reset to 0
 *   before returning. The role of check_and_fetch_value_10476550 is unknown, so the
 *   subsystem is not identifiable.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_helper_with_stack_out_param(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = check_and_fetch_value_10476550(*(uint32_t *)(param_1 + 8),param_2,&uStack_c);
  if (iVar1 == 0) {
    uStack_c = 0;
  }
  return uStack_c;
}

/* @k10d alloc_and_zero_small_block @ 0x10474cf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void alloc_and_zero_small_block(uint32_t *param_1)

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

/* @k10d free_heap_block_if_flagged_10474d1e @ 0x10474d1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_block_if_flagged_10474d1e(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105aa3c4_new @ 0x10474d36
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105aa3c4; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa3c4 (vtable 0x105aa3c4, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105aa3c4; returns param_1
 * @end */

uint32_t * cls_105aa3c4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105aa3c4/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa3c4_delete @ 0x10474d78
 * name: verified (structural evidence: stores vtable 0x105aa3c4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa3c4 (vtable 0x105aa3c4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa3c4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa3c4_delete(cls_105aa3c4 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa3c4 *)0x0) {
    param_1->field_0x0 = 0x105aa3c4/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_two_words_and_init_buffer @ 0x10474dae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies two 32-bit values from param_2 into param_1, allocates a buffer, and initializes
 *   it with a pointer.
 * summary:
 *   The function writes param_2[1] and param_2[2] to offsets 4 and 8 of the object pointed
 *   to by param_1. It calls alloc_and_init_0x3c_object with a NULL argument, likely to
 *   allocate memory, and stores the result at offset 0xc of param_1. Finally, it calls
 *   copy_if_flag_set passing the newly allocated buffer and the value from param_2[0]. The
 *   function returns 1.
 * @end */

uint32_t copy_two_words_and_init_buffer(void *param_1,uint32_t *param_2)

{
  uint8_t *puVar1;
  uint8_t *puVar2;
  
  puVar2 = (uint8_t *)*param_2;
  *(uint32_t *)((int)param_1 + 4) = param_2[1];
  *(uint32_t *)((int)param_1 + 8) = param_2[2];
  puVar1 = (uint8_t *)alloc_and_init_0x3c_object((void *)0x0);
  *(uint8_t **)((int)param_1 + 0xc) = puVar1;
  copy_if_flag_set(puVar1,puVar2);
  return 1;
}

/* @k10d return_constant_one_10474de2 @ 0x10474de2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10474de2(void)

{
  return 1;
}

/* @k10d call_subobject_method_with_arg_3_10474de6 @ 0x10474de6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the object's sub-object pointer at offset 0xc with argument 3.
 * summary:
 *   This is virtual slot 4 of cls_105aa3c4. It dereferences the pointer stored at offset
 *   0xc of the object (param_1) and calls free_heap_if_flag_set_1047740c on that sub-
 *   object, passing the constant 3 as the second argument. No other state is modified.
 * @end */

void call_subobject_method_with_arg_3_10474de6(int param_1)

{
  free_heap_if_flag_set_1047740c(*(void **)(param_1 + 0xc),3);
  return;
}

