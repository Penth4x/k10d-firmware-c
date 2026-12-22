#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_config_mgr.h"
#include "state_struct_utils_229.h"
#include "ae_settings_calc_driver.h"
#include "settings_pair_mgr.h"
#include "capture_session_mgr.h"
#include "playback_image_catalog.h"
#include "calendar_date.h"
#include "config_mgr_ops.h"
#include "exif_photo_info.h"
#include "fat_dev_ctx.h"

/* @k10d apply_param_state_to_object @ 0x104c0dfe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Compares param_3 against an object field and updates the object's state fields, then
 *   calls helpers to process the change.
 * summary:
 *   The function checks if a pointer at offset 0xfd94 matches specific fields in param_3.
 *   If it matches, it calls copy_struct_fields_to_offset_104c22d4. Otherwise, it calls
 *   several helpers (playback_catalog_clear_cached_entries, store_value_at_two_offsets,
 *   write_two_words_to_struct_104c1ff4) and updates multiple fields in the object (param_1)
 *   with values from param_3 and other object fields. It then calls
 *   invoke_object_method_and_check_flag_104bf71e and
 *   invoke_virtual_callback_on_object_104bfe9e, and conditionally calls
 *   invoke_object_method_and_check_flag_104bf9c0 and copy_four_channel_params. The function
 *   returns a boolean indicating success.
 * @end */

bool apply_param_state_to_object(int param_1,uint32_t param_2,uint32_t *param_3)

{
  bool bVar1;
  uint32_t uVar2;
  char *pcVar3;
  int iVar4;
  void *pvVar5;
  bool bVar6;
  int *piVar7;
  int iStack_14;
  
  bVar1 = false;
  pcVar3 = *(char **)(param_1 + 0xfd94);
  if ((((*pcVar3 != '\0') && (*(short *)(pcVar3 + 8) == *(short *)(param_3 + 1))) &&
      (*(short *)(pcVar3 + 10) == *(short *)((int)param_3 + 6))) &&
     (*(int *)(pcVar3 + 0xc) == (int)param_3[2])) {
    bVar1 = true;
  }
  iStack_14 = 0;
  if (bVar1) {
    iStack_14 = copy_struct_fields_to_offset_104c22d4(pcVar3);
  }
  else {
    playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
    store_value_at_two_offsets(param_1,*param_3);
    write_two_words_to_struct_104c1ff4(param_1,*(uint16_t *)(param_3 + 1),*(uint16_t *)((int)param_3 + 6));
    *(uint32_t *)(param_1 + 0x3c) = param_3[2];
    *(uint32_t *)(param_1 + 0x23c) = *(uint32_t *)(param_1 + 0x34);
    if ((uint16_t *)(param_1 + 0x238) != (uint16_t *)(param_1 + 0x44)) {
      *(uint16_t *)(param_1 + 0x238) = *(uint16_t *)(param_1 + 0x44);
      *(uint16_t *)(param_1 + 0x23a) = *(uint16_t *)(param_1 + 0x46);
    }
    *(uint32_t *)(param_1 + 0x234) = *(uint32_t *)(param_1 + 0x3c);
    iVar4 = invoke_object_method_and_check_flag_104bf71e(param_1,param_1 + 0x230);
    if (iVar4 != 0) {
      iStack_14 = param_1 + 0x230;
    }
  }
  bVar6 = false;
  if (iStack_14 != 0) {
    *(int *)(param_1 + 0x4b0) = iStack_14;
    *(uint32_t *)(param_1 + 0x4d8) = param_2;
    *(uint32_t *)(param_1 + 0x4b8) = *(uint32_t *)(param_1 + 0x8c4);
    *(uint32_t *)(param_1 + 0x4bc) = *(uint32_t *)(param_1 + 0x8c8);
    iVar4 = invoke_virtual_callback_on_object_104bfe9e(param_1, (uint32_t)(param_1 + 0x4ac));
    bVar6 = false;
    if (iVar4 != 0) {
      if (bVar1) {
        iVar4 = *(int *)(param_1 + 0xfd94);
        uVar2 = *(uint32_t *)(param_1 + 0x8c8);
        *(uint32_t *)(iVar4 + 0x2f0) = *(uint32_t *)(param_1 + 0x8c4);
        *(uint32_t *)(iVar4 + 0x2f4) = uVar2;
        *(uint32_t *)(param_1 + 0x40) = 0xffffffff;
        *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0x10) = 0xffffffff;
        pvVar5 = (void *)copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94));
        *(uint32_t *)((int)pvVar5 + 0x1b0) = 0;
        bVar6 = invoke_object_method_and_check_flag_104bf9c0(param_1,pvVar5);
        if (bVar6) {
          copy_four_channel_params(param_1,param_3,pvVar5);
        }
      }
      else {
        *(uint32_t *)(param_1 + 0x40) = 0xffffffff;
        piVar7 = (int *)(param_1 + 0x74);
        *piVar7 = param_1 + 0x230;
        *(uint32_t *)(param_1 + 0x78) = *(uint32_t *)(param_1 + 0x40);
        *(uint32_t *)(param_1 + 0x80) = *(uint32_t *)(param_1 + 0x8c4);
        *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x8c8);
        *(uint32_t *)(param_1 + 0x224) = 0;
        bVar6 = invoke_object_method_and_check_flag_104bf9c0(param_1,piVar7);
        if (bVar6) {
          copy_four_channel_params(param_1,param_3,piVar7);
        }
      }
    }
    if (!bVar1) {
      invoke_virtual_method_on_object_104bf7ee(param_1,param_1 + 0x230);
    }
  }
  return bVar6;
}

/* @k10d call_single_helper_104c0fe8 @ 0x104c0fe8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void call_single_helper_104c0fe8(uint32_t param_x0, uint32_t param_x1)
{
  invoke_virtual_method_and_check_flag((uint32_t)param_x0, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_104c0ff6 @ 0x104c0ff6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void call_single_helper_104c0ff6(uint32_t param_x0, uint32_t param_x1)
{
  invoke_virtual_method_on_object_104bf634((uint32_t)param_x0, (uint32_t)param_x1);
  return;
}

/* @k10d store_value_at_two_offsets @ 0x104c1004
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void store_value_at_two_offsets(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x8cc) = param_2;
  *(uint32_t *)(param_1 + 0x34) = param_2;
  return;
}

/* @k10d poll_until_flag_set @ 0x104c1016
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status field in a struct until a specific bit in a result value matches a mask,
 *   with a timeout.
 * summary:
 *   The function enters a loop that repeatedly calls invoke_object_callback_and_release and
 *   copy_object_state_to_buffer on the object at param_1. It checks if the value returned
 *   by scan_short_array_for_nonzero has any bits set that match the mask in param_4. The
 *   loop continues until this condition is met, the object's status byte at offset 0x1d
 *   becomes non-zero, or a timeout (param_2) is reached. If param_4 is 0xffffffff, it
 *   performs a single non-blocking check.
 * @end */

int poll_until_flag_set(int param_1,int param_2,void *param_3,uint param_4)

{
  short sVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  short sVar6;
  int iStack_18;
  
  if (param_4 == 0xffffffff) {
    *(int *)(param_1 + 0x38) = param_2;
    iVar3 = invoke_object_callback_and_release(param_1);
    iVar4 = 0;
    if (iVar3 != 0) {
      iVar4 = copy_object_state_to_buffer(param_1,param_3);
    }
  }
  else {
    bVar2 = true;
    sVar1 = 0;
    sVar6 = 0;
    iStack_18 = param_2;
    while (*(char *)(param_1 + 0x1d) == '\0') {
      *(int *)(param_1 + 0x38) = iStack_18;
      iVar4 = invoke_object_callback_and_release(param_1);
      if (iVar4 == 0) {
        return 0;
      }
      if (bVar2) {
        sVar1 = *(short *)(param_1 + 0x44);
        sVar6 = *(short *)(param_1 + 0x46);
        bVar2 = false;
      }
      else if ((*(short *)(param_1 + 0x44) == sVar1) && (*(short *)(param_1 + 0x46) == sVar6)) {
        return 0;
      }
      iVar4 = copy_object_state_to_buffer(param_1,param_3);
      if ((iVar4 != 0) && (uVar5 = scan_short_array_for_nonzero(param_1,param_3), (uVar5 & param_4) != 0)) {
        return iVar4;
      }
      if (iStack_18 == 0) {
        iStack_18 = 2;
      }
    }
    iVar4 = 0;
  }
  return iVar4;
}

/* @k10d copy_object_state_to_buffer @ 0x104c10d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Copies object state and iterates a linked list to populate a destination buffer with
 *   entries.
 * summary:
 *   Calls invoke_callback_and_check_flag to check or initialize state at param_1+0x48. If
 *   successful, it copies two 16-bit values from param_1+0x44 to param_2. It then iterates
 *   a linked list starting from a virtual object at param_1+0x48, calling virtual slots to
 *   get the first and next items. For each item, it calls write_byte_at_offset_1051ed5c and
 *   find_first_active_entry to create/allocate an entry in param_2, then fills that entry
 *   with data from param_1 (including a value from param_1+0x8cc and the previously copied
 *   16-bit values).
 * @end */

int copy_object_state_to_buffer(int param_1,uint16_t *param_2)

{
  uint16_t uVar1;
  uint16_t uVar2;
  int iVar3;
  uint8_t uVar5;
  uint32_t *puVar4;
  int iVar6;
  
  iVar3 = invoke_callback_and_check_flag(param_1,param_1 + 0x48);
  if (iVar3 == 0) {
    if ((uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34) != param_2) {
      initialize_three_block_struct(param_2);
    }
  }
  else {
    initialize_three_block_struct(param_2);
    uVar1 = *(uint16_t *)(param_1 + 0x44);
    uVar2 = *(uint16_t *)(param_1 + 0x46);
    *param_2 = uVar1;
    param_2[1] = uVar2;
    iVar6 = **(int **)(param_1 + 0x48);
    uVar5 = (((vtbl_entry*)(iVar6))[2].fn)
                      ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar6))[2].adj);
    *(uint8_t *)(param_2 + 2) = uVar5;
    iVar6 = **(int **)(param_1 + 0x48);
    for (iVar6 = (((vtbl_entry*)(iVar6))[4].fn)
                           ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar6))[4].adj);
        iVar6 != -1;
        iVar6 = (((vtbl_entry*)(iVar6))[5].fn)
                          ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar6))[5].adj)) {
      write_byte_at_offset_1051ed5c(param_2,iVar6,1);
      puVar4 = (uint32_t *)find_first_active_entry((int)param_2,iVar6);
      *puVar4 = *(uint32_t *)(param_1 + 0x8cc);
      *(uint16_t *)(puVar4 + 1) = uVar1;
      *(uint16_t *)((int)puVar4 + 6) = uVar2;
      puVar4[2] = iVar6;
      *(uint8_t *)(puVar4 + 10) = uVar5;
      iVar6 = **(int **)(param_1 + 0x48);
    }
  }
  return iVar3;
}

/* @k10d process_two_entry_pairs @ 0x104c11ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void process_two_entry_pairs(int param_1,uint16_t *param_2)

{
  char cVar3;
  int iVar1;
  int iVar2;
  int iVar4;
  int iStack_28;
  int iStack_24;
  int uStack_1c;
  uint8_t auStack_18 [16];
  
  write_two_words_to_struct_104c1ff4(param_1,*param_2,param_2[1]);
  iStack_24 = 0;
  uStack_1c = 2;
  iStack_28 = 5;
  do {
    iVar1 = iStack_24;
    if (*(char *)(param_1 + 0x1e) == '\0') {
      iVar1 = iStack_28;
    }
    cVar3 = read_byte_at_offset_1051ed64(param_2,iVar1);
    if (cVar3 != '\0') {
      iVar1 = find_first_active_entry((int)param_2,iVar1);
      *(uint32_t *)(param_1 + 0x3c) = *(uint32_t *)(iVar1 + 8);
      iVar2 = invoke_virtual_method_on_object_104bf940(param_1,param_1 + 0x4c);
      if (iVar2 != 0) {
        cm_copy_string_with_offset((int)(iVar1),(char *)(param_1 + 0x4c));
        *(uint8_t *)(iVar1 + 0x19) = *(uint8_t *)(param_1 + 0x59);
        *(uint32_t *)(iVar1 + 0x1c) = *(uint32_t *)(param_1 + 0x5c);
        iVar2 = 8;
        do {
          iVar4 = iVar2 + -1;
          auStack_18[iVar2 + 7] = *(uint8_t *)(iVar4 + param_1 + 0x60);
          iVar2 = iVar4;
        } while (iVar4 != 0);
        iVar2 = 8;
        do {
          iVar4 = iVar2 + -1;
          auStack_18[iVar4] = auStack_18[iVar2 + 7];
          iVar2 = iVar4;
        } while (iVar4 != 0);
        cm_write_field_at_offset_0x20(iVar1, (uint16_t *)auStack_18);
        calendar_date_delete(auStack_18,2);
      }
    }
    iVar1 = iStack_24 + 1;
    if (*(char *)(param_1 + 0x1e) == '\0') {
      iVar1 = iStack_28 + -1;
    }
    cVar3 = read_byte_at_offset_1051ed64(param_2,iVar1);
    if (cVar3 != '\0') {
      iVar1 = find_first_active_entry((int)param_2,iVar1);
      *(uint32_t *)(param_1 + 0x3c) = *(uint32_t *)(iVar1 + 8);
      iVar2 = invoke_virtual_method_on_object_104bf940(param_1,param_1 + 0x4c);
      if (iVar2 != 0) {
        cm_copy_string_with_offset((int)(iVar1),(char *)(param_1 + 0x4c));
        *(uint8_t *)(iVar1 + 0x19) = *(uint8_t *)(param_1 + 0x59);
        *(uint32_t *)(iVar1 + 0x1c) = *(uint32_t *)(param_1 + 0x5c);
        iVar2 = 8;
        do {
          iVar4 = iVar2 + -1;
          auStack_18[iVar2 + 7] = *(uint8_t *)(iVar4 + param_1 + 0x60);
          iVar2 = iVar4;
        } while (iVar4 != 0);
        iVar2 = 8;
        do {
          iVar4 = iVar2 + -1;
          auStack_18[iVar4] = auStack_18[iVar2 + 7];
          iVar2 = iVar4;
        } while (iVar4 != 0);
        cm_write_field_at_offset_0x20(iVar1, (uint16_t *)auStack_18);
        calendar_date_delete(auStack_18,2);
      }
    }
    iStack_24 = iStack_24 + 2;
    iStack_28 = iStack_28 + -2;
    uStack_1c = uStack_1c + -1;
  } while (-1 < uStack_1c);
  return;
}

/* @k10d copy_three_bytes_to_list_entries @ 0x104c1356
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Copies three bytes from param_1 to up to three entries in a list managed by param_2.
 * summary:
 *   Calls write_two_words_to_struct_104c1ff4 and
 *   invoke_virtual_method_on_subobject_104bfd7e first. If the check passes, it iterates
 *   three times, using read_byte_at_offset_1051ed64 to check for entry existence and
 *   find_first_active_entry to get the entry pointer. For each valid entry, it writes bytes
 *   from param_1+0x4a8, 0x4ab, and 0x4aa to offsets 0x1d4, 0x1d6, and 0x1d7 of the entry.
 * @end */

/* WARNING: Instruction at (ram,0x104c14f8) overlaps instruction at (ram,0x104c14f6)
    */

void copy_three_bytes_to_list_entries(int param_1,uint16_t *param_2)

{
  int iVar1;
  char cVar4;
  int iVar2;
  int iVar3;
  int iVar5;
  int iStack_c;
  
  write_two_words_to_struct_104c1ff4(param_1,*param_2,param_2[1]);
  iVar1 = invoke_virtual_method_on_subobject_104bfd7e(param_1,param_1 + 0x4a8);
  if (iVar1 != 0) {
    iVar5 = 0;
    iStack_c = 1;
    iVar1 = 5;
    do {
      iVar3 = iVar1;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar3 = iVar5;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar3);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar3);
        *(uint16_t *)(iVar2 + 0x1d4) = *(uint16_t *)(param_1 + 0x4a8);
        iVar2 = find_first_active_entry((int)param_2,iVar3);
        *(uint8_t *)(iVar2 + 0x1d6) = *(uint8_t *)(param_1 + 0x4ab);
        iVar3 = find_first_active_entry((int)param_2,iVar3);
        *(uint8_t *)(iVar3 + 0x1d7) = *(uint8_t *)(param_1 + 0x4aa);
      }
      iVar3 = iVar5 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar3 = iVar1 + -1;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar3);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar3);
        *(uint16_t *)(iVar2 + 0x1d4) = *(uint16_t *)(param_1 + 0x4a8);
        iVar2 = find_first_active_entry((int)param_2,iVar3);
        *(uint8_t *)(iVar2 + 0x1d6) = *(uint8_t *)(param_1 + 0x4ab);
        iVar3 = find_first_active_entry((int)param_2,iVar3);
        *(uint8_t *)(iVar3 + 0x1d7) = *(uint8_t *)(param_1 + 0x4aa);
      }
      iVar3 = iVar5 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar3 = iVar1 + -2;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar3);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar3);
        *(uint16_t *)(iVar2 + 0x1d4) = *(uint16_t *)(param_1 + 0x4a8);
        iVar2 = find_first_active_entry((int)param_2,iVar3);
        *(uint8_t *)(iVar2 + 0x1d6) = *(uint8_t *)(param_1 + 0x4ab);
        iVar3 = find_first_active_entry((int)param_2,iVar3);
        *(uint8_t *)(iVar3 + 0x1d7) = *(uint8_t *)(param_1 + 0x4aa);
      }
      iVar5 = iVar5 + 3;
      iVar1 = iVar1 + -3;
      iStack_c = iStack_c + -1;
    } while (-1 < iStack_c);
  }
  return;
}

/* @k10d scan_short_array_for_nonzero @ 0x104c1502
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Scans a short array for non-zero entries and returns a bitmask of their indices.
 * summary:
 *   Iterates over the first 5 elements of the short array pointed to by param_2. For each
 *   index, it calls read_byte_at_offset_1051ed64 to check if the value is non-zero. If non-
 *   zero, it sets the corresponding bit in the returned 16-bit mask. The byte at
 *   param_1+0x1e controls whether the scan proceeds in ascending or descending order.
 * @end */

uint scan_short_array_for_nonzero(int param_1,short *param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iStack_c;
  
  uVar5 = 0;
  if ((*param_2 != 0) || (param_2[1] != 0)) {
    iVar3 = 0;
    iStack_c = 1;
    iVar2 = 5;
    do {
      iVar4 = iVar2;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar4 = iVar3;
      }
      cVar1 = read_byte_at_offset_1051ed64(param_2,iVar4);
      if (cVar1 != '\0') {
        uVar5 = 1 << ((byte)iVar4 & 0x1f) | uVar5;
      }
      iVar4 = iVar3 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iVar2 + -1;
      }
      cVar1 = read_byte_at_offset_1051ed64(param_2,iVar4);
      if (cVar1 != '\0') {
        uVar5 = 1 << ((byte)iVar4 & 0x1f) | uVar5;
      }
      iVar4 = iVar3 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iVar2 + -2;
      }
      cVar1 = read_byte_at_offset_1051ed64(param_2,iVar4);
      if (cVar1 != '\0') {
        uVar5 = 1 << ((byte)iVar4 & 0x1f) | uVar5;
      }
      iVar3 = iVar3 + 3;
      iStack_c = iStack_c + -1;
      iVar2 = iVar2 + -3;
    } while (-1 < iStack_c);
  }
  return uVar5;
}

/* @k10d process_three_item_groups @ 0x104c15bc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over three groups of items, checking existence and setting a flag or updating
 *   state based on a condition.
 * summary:
 *   The function first calls init_buffer_with_size_0x10000 to check a condition. If the
 *   condition is false, it loops three times, calling read_byte_at_offset_1051ed64 to check
 *   for an item and find_first_active_entry to get a pointer, then sets byte offset 0x30 to
 *   1. If the condition is true, it loops three times, sets byte offset 0x30 to 0, updates
 *   an integer at offset 0xfd94, calls copy_and_dispatch_param_block, and stores the result
 *   of playback_catalog_get_status_word at offset 0x2c. It finally calls
 *   invoke_virtual_slot_two_104bf5b6 in the true branch and returns a status flag.
 * @end */

/* WARNING: Instruction at (ram,0x104c1864) overlaps instruction at (ram,0x104c1862)
    */

uint32_t process_three_item_groups(int param_1,void *param_2)

{
  int iVar1;
  char cVar4;
  int iVar2;
  uint32_t uVar3;
  int iVar5;
  int iStack_1c;
  int iStack_18;
  uint32_t uStack_14;
  int iStack_10;
  int iStack_c;
  
  uStack_14 = 1;
  iVar1 = init_buffer_with_size_0x10000(param_1);
  iVar5 = 5;
  if (iVar1 == 0) {
    iStack_18 = 0;
    iStack_10 = 1;
    do {
      iVar1 = iStack_18;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar1 + 0x30) = 1;
      }
      iVar1 = iStack_18 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -1;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar1 + 0x30) = 1;
      }
      iVar1 = iStack_18 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -2;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar1 + 0x30) = 1;
      }
      iVar5 = iVar5 + -3;
      iStack_18 = iStack_18 + 3;
      iStack_10 = iStack_10 + -1;
    } while (-1 < iStack_10);
    uStack_14 = 0;
  }
  else {
    iStack_1c = 0;
    iStack_c = 1;
    do {
      iVar1 = iStack_1c;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar2 + 0x30) = 0;
        *(int *)(param_1 + 0xfd94) =
             param_1 + 0xebac + *(int *)(param_1 + 0x8d0) * 0x2fc + iVar1 * 0x2fc;
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        iVar2 = copy_and_dispatch_param_block((int)(param_1),(uint32_t *)(iVar2));
        if (iVar2 == 0) {
          uStack_14 = 0;
        }
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        uVar3 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
        *(uint32_t *)(iVar1 + 0x2c) = uVar3;
      }
      iVar1 = iStack_1c + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -1;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar2 + 0x30) = 0;
        *(int *)(param_1 + 0xfd94) =
             param_1 + 0xebac + *(int *)(param_1 + 0x8d0) * 0x2fc + iVar1 * 0x2fc;
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        iVar2 = copy_and_dispatch_param_block((int)(param_1),(uint32_t *)(iVar2));
        if (iVar2 == 0) {
          uStack_14 = 0;
        }
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        uVar3 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
        *(uint32_t *)(iVar1 + 0x2c) = uVar3;
      }
      iVar1 = iStack_1c + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -2;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar2 + 0x30) = 0;
        *(int *)(param_1 + 0xfd94) =
             param_1 + 0xebac + *(int *)(param_1 + 0x8d0) * 0x2fc + iVar1 * 0x2fc;
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        iVar2 = copy_and_dispatch_param_block((int)(param_1),(uint32_t *)(iVar2));
        if (iVar2 == 0) {
          uStack_14 = 0;
        }
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        uVar3 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
        *(uint32_t *)(iVar1 + 0x2c) = uVar3;
      }
      iVar5 = iVar5 + -3;
      iStack_1c = iStack_1c + 3;
      iStack_c = iStack_c + -1;
    } while (-1 < iStack_c);
    invoke_virtual_slot_two_104bf5b6(param_1);
  }
  return uStack_14;
}

/* @k10d toggle_three_entry_flags @ 0x104c187a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over three entries in a list, setting or clearing a flag at offset 0x30 based
 *   on a state check.
 * summary:
 *   The function checks a state via init_buffer_with_size_0x10000. If the state is zero, it
 *   iterates three times, looking up entries via read_byte_at_offset_1051ed64 and setting
 *   byte 0x30 to 1. If the state is non-zero, it iterates three times, clearing byte 0x30
 *   to 0, calling process_event_with_callback_104c1bae, and writing the result of
 *   playback_catalog_get_status_word to offset 0x2c. It returns 1 on success or 0 if an error occurs
 *   in the non-zero branch.
 * @end */

/* WARNING: Instruction at (ram,0x104c1aa6) overlaps instruction at (ram,0x104c1aa4)
    */

uint32_t toggle_three_entry_flags(int param_1,void *param_2)

{
  int iVar1;
  char cVar4;
  int iVar2;
  uint32_t uVar3;
  int iVar5;
  int iVar6;
  uint32_t uStack_14;
  int iStack_10;
  int iStack_c;
  
  uStack_14 = 1;
  iVar1 = init_buffer_with_size_0x10000(param_1);
  iVar6 = 0;
  iVar5 = 5;
  if (iVar1 == 0) {
    iStack_10 = 1;
    do {
      iVar1 = iVar5;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar1 = iVar6;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar1 + 0x30) = 1;
      }
      iVar1 = iVar6 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -1;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar1 + 0x30) = 1;
      }
      iVar1 = iVar6 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -2;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar1 + 0x30) = 1;
      }
      iVar6 = iVar6 + 3;
      iVar5 = iVar5 + -3;
      iStack_10 = iStack_10 + -1;
    } while (-1 < iStack_10);
    uStack_14 = 0;
  }
  else {
    iStack_c = 1;
    do {
      iVar1 = iVar5;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar1 = iVar6;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar2 + 0x30) = 0;
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        iVar2 = process_event_with_callback_104c1bae((int)(param_1),(uint32_t *)(iVar2));
        if (iVar2 == 0) {
          uStack_14 = 0;
        }
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        uVar3 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
        *(uint32_t *)(iVar1 + 0x2c) = uVar3;
      }
      iVar1 = iVar6 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -1;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar2 + 0x30) = 0;
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        iVar2 = process_event_with_callback_104c1bae((int)(param_1),(uint32_t *)(iVar2));
        if (iVar2 == 0) {
          uStack_14 = 0;
        }
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        uVar3 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
        *(uint32_t *)(iVar1 + 0x2c) = uVar3;
      }
      iVar1 = iVar6 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar1 = iVar5 + -2;
      }
      cVar4 = read_byte_at_offset_1051ed64(param_2,iVar1);
      if (cVar4 != '\0') {
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        *(uint8_t *)(iVar2 + 0x30) = 0;
        iVar2 = find_first_active_entry((int)param_2,iVar1);
        iVar2 = process_event_with_callback_104c1bae((int)(param_1),(uint32_t *)(iVar2));
        if (iVar2 == 0) {
          uStack_14 = 0;
        }
        iVar1 = find_first_active_entry((int)param_2,iVar1);
        uVar3 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
        *(uint32_t *)(iVar1 + 0x2c) = uVar3;
      }
      iVar6 = iVar6 + 3;
      iVar5 = iVar5 + -3;
      iStack_c = iStack_c + -1;
    } while (-1 < iStack_c);
    invoke_virtual_slot_two_104bf5b6(param_1);
  }
  return uStack_14;
}

/* @k10d copy_and_dispatch_param_block @ 0x104c1abc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

bool copy_and_dispatch_param_block(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  void *pvVar3;
  bool bVar4;
  
  if (param_2[2] == 0xffffffffu) {
    bVar4 = false;
  }
  else {
    *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 4) = *param_2;
    *(uint16_t *)(*(int *)(param_1 + 0xfd94) + 8) = *(uint16_t *)(param_2 + 1);
    *(uint16_t *)(*(int *)(param_1 + 0xfd94) + 10) = *(uint16_t *)((int)param_2 + 6);
    *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0xc) = param_2[2];
    iVar2 = copy_struct_fields_to_offset_104c22d4(*(void **)(param_1 + 0xfd94));
    iVar2 = invoke_object_method_and_check_flag_104bf71e(param_1,iVar2);
    bVar4 = false;
    if (iVar2 != 0) {
      **(uint8_t **)(param_1 + 0xfd94) = 1;
      iVar2 = *(int *)(param_1 + 0xfd94);
      uVar1 = *(uint32_t *)(param_1 + 0x8c8);
      *(uint32_t *)(iVar2 + 0x2f0) = *(uint32_t *)(param_1 + 0x8c4);
      *(uint32_t *)(iVar2 + 0x2f4) = uVar1;
      *(uint32_t *)(param_1 + 0x40) = 0xffffffff;
      *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0x10) = 0xffffffff;
      pvVar3 = (void *)copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94));
      *(uint32_t *)((int)pvVar3 + 0x1b0) = 0;
      bVar4 = invoke_object_method_and_check_flag_104bf9c0(param_1,pvVar3);
      if (bVar4) {
        copy_four_channel_params(param_1,param_2,pvVar3);
      }
      if (*(char *)(param_1 + 0xfd99) == '\0') {
        iVar2 = copy_struct_fields_to_offset_104c22d4(*(void **)(param_1 + 0xfd94));
        invoke_virtual_method_on_object_104bf7ee(param_1,iVar2);
        **(uint8_t **)(param_1 + 0xfd94) = 0;
      }
    }
  }
  return bVar4;
}

/* @k10d process_event_with_callback_104c1bae @ 0x104c1bae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event descriptor by copying state fields and invoking a handler if a
 *   resource check passes.
 * summary:
 *   Checks if the second parameter's third field is -1; if not, it copies several fields
 *   from the object at param_1 to a sub-structure at offset 0x230, calls
 *   write_two_words_to_struct_104c1ff4 with two 16-bit values from param_2, and then calls
 *   invoke_object_method_and_check_flag_104bf71e. If that returns non-zero, it sets up a
 *   pointer at offset 0x74, calls invoke_object_method_and_check_flag_104bf9c0, and if that
 *   succeeds, calls copy_four_channel_params. Finally, it calls
 *   invoke_virtual_method_on_object_104bf7ee. The function returns the result of
 *   invoke_object_method_and_check_flag_104bf9c0 or false.
 * @end */

bool process_event_with_callback_104c1bae(int param_1,uint32_t *param_2)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  uint32_t uVar5;
  
  if (param_2[2] == 0xffffffffu) {
    bVar2 = false;
  }
  else {
    store_value_at_two_offsets(param_1,*param_2);
    iVar4 = param_1 + 0x230;
    *(uint32_t *)(param_1 + 0x23c) = *(uint32_t *)(param_1 + 0x34);
    write_two_words_to_struct_104c1ff4(param_1,*(uint16_t *)(param_2 + 1),*(uint16_t *)((int)param_2 + 6));
    if ((uint16_t *)(param_1 + 0x238) != (uint16_t *)(param_1 + 0x44)) {
      *(uint16_t *)(param_1 + 0x238) = *(uint16_t *)(param_1 + 0x44);
      *(uint16_t *)(param_1 + 0x23a) = *(uint16_t *)(param_1 + 0x46);
    }
    uVar5 = param_2[2];
    *(uint32_t *)(param_1 + 0x3c) = uVar5;
    *(uint32_t *)(param_1 + 0x234) = uVar5;
    iVar1 = invoke_object_method_and_check_flag_104bf71e(param_1,iVar4);
    bVar2 = false;
    if (iVar1 != 0) {
      *(uint32_t *)(param_1 + 0x40) = 0xffffffff;
      piVar3 = (int *)(param_1 + 0x74);
      *piVar3 = iVar4;
      *(uint32_t *)(param_1 + 0x78) = *(uint32_t *)(param_1 + 0x40);
      *(uint32_t *)(param_1 + 0x80) = *(uint32_t *)(param_1 + 0x8c4);
      *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x8c8);
      *(uint32_t *)(param_1 + 0x224) = 0;
      bVar2 = invoke_object_method_and_check_flag_104bf9c0(param_1,piVar3);
      if (bVar2) {
        copy_four_channel_params(param_1,param_2,piVar3);
      }
      invoke_virtual_method_on_object_104bf7ee(param_1,iVar4);
    }
  }
  return bVar2;
}

/* @k10d copy_four_channel_params @ 0x104c1c7c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Copies four indexed parameter blocks and a 40-byte array from source to destination via
 *   helper calls.
 * summary:
 *   Iterates over indices 0-3, checking a flag via exif_image_rec_is_subimage_valid and copying
 *   a value via exif_image_rec_get_subimage if set. Then loops 8 times to copy 5
 *   consecutive 4-byte values from param_3 (starting at offset 0xf4) to param_2 via
 *   cm_write_field_at_offset_104c281e. Finally calls cm_write_field_at_offset_0x1cc with a
 *   pointer to param_3+0x1a8. The structure suggests copying a configuration or state block
 *   with 4 conditional fields and 40 bytes of additional data.
 * @end */

void copy_four_channel_params(uint32_t param_1,void *param_2,void *param_3)

{
  char cVar2;
  int iVar1;
  int iVar3;
  int iStack_c;
  
  cm_write_byte_to_struct_offset_104c27c8((int)param_2,0,0);
  cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)param_3,0);
  if (cVar2 != '\0') {
    cm_write_byte_to_struct_offset_104c27c8((int)param_2,0,1);
    iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)param_3,0);
    cm_copy_14_word_block((int)param_2,0,iVar1);
  }
  cm_write_byte_to_struct_offset_104c27c8((int)param_2,1,0);
  cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)param_3,1);
  if (cVar2 != '\0') {
    cm_write_byte_to_struct_offset_104c27c8((int)param_2,1,1);
    iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)param_3,1);
    cm_copy_14_word_block((int)param_2,1,iVar1);
  }
  cm_write_byte_to_struct_offset_104c27c8((int)param_2,2,0);
  cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)param_3,2);
  if (cVar2 != '\0') {
    cm_write_byte_to_struct_offset_104c27c8((int)param_2,2,1);
    iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)param_3,2);
    cm_copy_14_word_block((int)param_2,2,iVar1);
  }
  cm_write_byte_to_struct_offset_104c27c8((int)param_2,3,0);
  cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)param_3,3);
  if (cVar2 != '\0') {
    cm_write_byte_to_struct_offset_104c27c8((int)param_2,3,1);
    iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)param_3,3);
    cm_copy_14_word_block((int)param_2,3,iVar1);
  }
  iVar1 = 0;
  iStack_c = 8;
  iVar3 = 0;
  do {
    cm_write_field_at_offset_104c281e((int)param_2,iVar1,*(uint32_t *)((int)param_3 + iVar3 + 0xf4));
    cm_write_field_at_offset_104c281e((int)param_2,iVar1 + 1,*(uint32_t *)((int)param_3 + iVar3 + 0xf8));
    cm_write_field_at_offset_104c281e((int)param_2,iVar1 + 2,*(uint32_t *)((int)param_3 + iVar3 + 0xfc));
    cm_write_field_at_offset_104c281e((int)param_2,iVar1 + 3,*(uint32_t *)((int)param_3 + iVar3 + 0x100));
    cm_write_field_at_offset_104c281e((int)param_2,iVar1 + 4,*(uint32_t *)((int)param_3 + iVar3 + 0x104));
    iVar1 = iVar1 + 5;
    iStack_c = iStack_c + -1;
    iVar3 = iVar3 + 0x14;
  } while (-1 < iStack_c);
  cm_write_field_at_offset_0x1cc((int)param_2,(uint16_t *)((int)param_3 + 0x1a8));
  return;
}

/* @k10d compare_two_short_arrays @ 0x104c1e2e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Compares two short arrays element-by-element and returns a result from a helper if they
 *   match.
 * summary:
 *   The function first checks if the first two elements of param_2 and param_3 are equal.
 *   If they are, it iterates up to 6 times, using read_byte_at_offset_1051ed64 to check
 *   elements and find_first_active_entry to retrieve values. It copies 8-byte chunks to the
 *   stack and calls compare_two_structs_by_fields with the result.
 *   free_heap_if_flag_set_1045c56c is called on the stack buffers, likely for cleanup or
 *   memory management. The role of the specific data being compared is not determinable
 *   from the pseudocode.
 * @end */

int compare_two_short_arrays(int param_1,short *param_2,short *param_3)

{
  char cVar3;
  int iVar1;
  int iVar2;
  uint8_t *puVar4;
  uint8_t *puVar5;
  int iStack_38;
  int iStack_34;
  int iStack_28;
  uint32_t uStack_24;
  uint8_t auStack_20 [24];
  
  if (*param_2 == *param_3) {
    iStack_28 = 0;
    if (param_2[1] == param_3[1]) {
      iStack_28 = 0;
      iStack_38 = 0;
      iStack_34 = 5;
      puVar4 = auStack_20 + 8;
      uStack_24 = param_1;
      do {
        iVar2 = iStack_38;
        if (*(char *)(uStack_24 + 0x1e) == '\0') {
          iVar2 = iStack_34;
        }
        cVar3 = read_byte_at_offset_1051ed64(param_2,iVar2);
        if ((cVar3 != '\0') && (cVar3 = read_byte_at_offset_1051ed64(param_3,iVar2), cVar3 != '\0')) {
          iVar1 = find_first_active_entry((int)param_2,iVar2);
          FUN_104c289e((int)(puVar4), (int)(iVar1));
          iVar1 = 8;
          do {
            iVar1 = iVar1 + -1;
            auStack_20[iVar1] = puVar4[iVar1];
          } while (iVar1 != 0);
          iVar2 = find_first_active_entry((int)param_3,iVar2);
          FUN_104c289e((int)(puVar4), (int)(iVar2));
          iVar2 = 8;
          do {
            iVar1 = iVar2 + -1;
            auStack_20[iVar2 + 0xf] = puVar4[iVar1];
            iVar2 = iVar1;
          } while (iVar1 != 0);
          puVar5 = auStack_20 + 0x10;
          iStack_28 = compare_two_structs_by_fields(uStack_24,auStack_20,puVar5);
          if (iStack_28 == 0) {
            calendar_date_delete(puVar5,2);
            calendar_date_delete(auStack_20,2);
            return 0;
          }
          calendar_date_delete(puVar5,2);
          calendar_date_delete(auStack_20,2);
        }
        iStack_38 = iStack_38 + 1;
        iStack_34 = iStack_34 + -1;
      } while (iStack_38 < 6);
    }
  }
  else {
    iStack_28 = 0;
  }
  return iStack_28;
}

/* @k10d compare_two_structs_by_fields @ 0x104c1f44
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Compares two objects field-by-field via six accessor functions and returns 1 if all
 *   fields match.
 * summary:
 *   The function calls read_first_word_1045c66c on both param_2 and param_3 to compare an
 *   integer field, then sequentially compares five byte-sized fields using
 *   read_byte_at_offset_two, read_byte_at_offset_three, read_byte_at_offset_5,
 *   read_byte_at_offset_six, and read_byte_at_offset_seven. It returns 1 if all six
 *   comparisons are equal, otherwise 0. param_1 is unused. The specific meaning of the
 *   compared fields is unknown because the callees are unnamed.
 * @end */

uint32_t compare_two_structs_by_fields(uint32_t param_1,void *param_2,void *param_3)

{
  int iVar1;
  int iVar2;
  char cVar3;
  char cVar4;
  uint32_t uVar5;
  
  iVar1 = read_first_word_1045c66c(param_2);
  iVar2 = read_first_word_1045c66c(param_3);
  uVar5 = 0;
  if (iVar1 == iVar2) {
    cVar3 = read_byte_at_offset_two(param_2);
    cVar4 = read_byte_at_offset_two(param_3);
    if (cVar3 == cVar4) {
      cVar3 = read_byte_at_offset_three(param_2);
      cVar4 = read_byte_at_offset_three(param_3);
      if (cVar3 == cVar4) {
        cVar3 = read_byte_at_offset_5(param_2);
        cVar4 = read_byte_at_offset_5(param_3);
        if (cVar3 == cVar4) {
          cVar3 = read_byte_at_offset_six(param_2);
          cVar4 = read_byte_at_offset_six(param_3);
          if (cVar3 == cVar4) {
            cVar3 = read_byte_at_offset_seven(param_2);
            cVar4 = read_byte_at_offset_seven(param_3);
            if (cVar3 == cVar4) {
              uVar5 = 1;
            }
          }
        }
      }
    }
  }
  return uVar5;
}

/* @k10d write_two_words_to_struct_104c1ff4 @ 0x104c1ff4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void write_two_words_to_struct_104c1ff4(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x44) = param_2;
  *(uint16_t *)(param_1 + 0x46) = param_3;
  return;
}

/* @k10d poll_and_update_entry_state @ 0x104c2000
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

uint32_t poll_and_update_entry_state(int param_1,void *param_2)

{
  char cVar2;
  uint32_t uVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar4 = 5;
  while( true ) {
    iVar5 = iVar4;
    if (*(char *)(param_1 + 0x1e) != '\0') {
      iVar5 = iVar3;
    }
    cVar2 = read_byte_at_offset_1051ed64(param_2,iVar5);
    if (cVar2 != '\0') break;
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + -1;
    if (5 < iVar3) {
      return 0;
    }
  }
  iVar3 = init_buffer_with_size_0x10000(param_1);
  if (iVar3 == 0) {
    iVar3 = find_first_active_entry((int)param_2,iVar5);
    *(uint8_t *)(iVar3 + 0x30) = 1;
    return 0;
  }
  iVar3 = find_first_active_entry((int)param_2,iVar5);
  *(uint8_t *)(iVar3 + 0x30) = 0;
  *(int *)(param_1 + 0xfd94) = param_1 + 0xebac + *(int *)(param_1 + 0x8d0) * 0x2fc + iVar5 * 0x2fc;
  iVar3 = find_first_active_entry((int)param_2,iVar5);
  copy_and_dispatch_param_block((int)(param_1),(uint32_t *)(iVar3));
  iVar3 = find_first_active_entry((int)param_2,iVar5);
  uVar1 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(param_1));
  *(uint32_t *)(iVar3 + 0x2c) = uVar1;
  invoke_virtual_slot_two_104bf5b6(param_1);
  return 0;
}

/* @k10d call_helper_then_two_followups @ 0x104c20d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper, then conditionally calls two more helpers with the same
 *   arguments if the first returns non-zero.
 * summary:
 *   The function first calls write_two_words_to_struct_104c1ff4 with no arguments. It then
 *   calls copy_object_state_to_buffer with param_1 and param_4, storing the return value in
 *   iVar1. If iVar1 is non-zero, it calls copy_three_bytes_to_list_entries and
 *   toggle_three_entry_flags, both with param_1 and param_4. Finally, it returns the value
 *   from copy_object_state_to_buffer. The specific roles of the callees are unknown, so the
 *   function's behavior is described mechanically as a conditional sequence of helper
 *   calls.
 * @end */

int call_helper_then_two_followups(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint16_t *param_4)

{
  int iVar1;
  
  write_two_words_to_struct_104c1ff4((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
  iVar1 = copy_object_state_to_buffer(param_1,param_4);
  if (iVar1 != 0) {
    copy_three_bytes_to_list_entries(param_1,param_4);
    toggle_three_entry_flags(param_1,param_4);
  }
  return iVar1;
}

/* @k10d compare_two_short_pairs_104c2112 @ 0x104c2112
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Checks if two short pairs differ, then resolves and compares their associated values
 *   via helper functions.
 * summary:
 *   The function first verifies that param_2 and param_3 contain non-zero short pairs that
 *   are not identical. It then iterates up to 6 times for each pair, calling
 *   read_byte_at_offset_1051ed64 to find a valid index (defaulting to 0 or 5 based on a
 *   flag at param_1+0x1e). If valid indices are found for both, it retrieves values using
 *   find_first_active_entry, processes them via a function pointer at 0x104c289e, and calls
 *   compare_two_structs_by_fields with the results. Finally, it cleans up using
 *   free_heap_if_flag_set_1045c56c and returns the result of compare_two_structs_by_fields,
 *   or 0 if the initial checks fail.
 * @end */

uint32_t compare_two_short_pairs_104c2112(int param_1,short *param_2,short *param_3)

{
  char cVar2;
  uint32_t uVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_28;
    int iStack_24;
    uint8_t auStack_20[8];
    uint8_t auStack_18[16];
  } frame_;
  if ((((*param_2 != 0) && (param_2[1] != 0)) && (*param_2 != *param_3)) &&
     (param_2[1] != param_3[1])) {
    frame_.iStack_24 = -1;
    iVar3 = 0;
    iVar5 = 5;
    do {
      iVar4 = iVar5;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar4 = iVar3;
      }
      cVar2 = read_byte_at_offset_1051ed64(param_2,iVar4);
      if (cVar2 != '\0') break;
      iVar3 = iVar3 + 1;
      iVar5 = iVar5 + -1;
      iVar4 = frame_.iStack_24;
    } while (iVar3 < 6);
    frame_.iStack_24 = iVar4;
    frame_.iStack_28 = -1;
    iVar3 = 0;
    iVar5 = 5;
    do {
      iVar4 = iVar5;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar4 = iVar3;
      }
      cVar2 = read_byte_at_offset_1051ed64(param_3,iVar4);
      if (cVar2 != '\0') break;
      iVar3 = iVar3 + 1;
      iVar5 = iVar5 + -1;
      iVar4 = frame_.iStack_28;
    } while (iVar3 < 6);
    frame_.iStack_28 = iVar4;
    if ((frame_.iStack_24 != -1) && (frame_.iStack_28 != -1)) {
      iVar3 = find_first_active_entry((int)param_2,frame_.iStack_24);
      FUN_104c289e((int)(frame_.auStack_20), (int)(iVar3));
      iVar3 = find_first_active_entry((int)param_3,frame_.iStack_28);
      FUN_104c289e((int)(frame_.auStack_18), (int)(iVar3));
      uVar1 = compare_two_structs_by_fields(param_1,frame_.auStack_20,frame_.auStack_18);
      calendar_date_delete(frame_.auStack_18,2);
      calendar_date_delete(frame_.auStack_20,2);
      return uVar1;
    }
  }
  return 0;
}

/* @k10d init_0x2fc_struct_with_two_objects @ 0x104c221e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Allocates or reuses a 0x2fc-byte block, zeroes fields, and constructs two embedded
 *   objects at offsets 0x18 and 0x138.
 * summary:
 *   The function accepts a pointer; if NULL, it calls heap_alloc for 0x2fc bytes. It
 *   initializes the first byte to 0, sets several 16/32-bit fields to 0 or 0xffffffff, and
 *   calls fat_dev_ctx_new and exif_image_rec_new on sub-objects. It returns the pointer to
 *   the initialized structure.
 * @end */

uint8_t * init_0x2fc_struct_with_two_objects(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x2fc), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    *(uint32_t *)(param_1 + 4) = 0xffffffff;
    *(uint16_t *)(param_1 + 8) = 0;
    *(uint16_t *)(param_1 + 10) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x10) = 0xffffffff;
    *(uint16_t *)(param_1 + 0x14) = 0;
    *(uint16_t *)(param_1 + 0x16) = 0;
    fat_dev_ctx_new((FatDevCtx *)(uintptr_t)((cls_105aae7c *)(param_1 + 0x18)));
    exif_image_rec_new((ExifImageRecord *)(uintptr_t)((cls_105b572c *)(param_1 + 0x138)));
    *(uint32_t *)(param_1 + 0x2f0) = 0;
    *(uint32_t *)(param_1 + 0x2f4) = 0;
    *(uint32_t *)(param_1 + 0x2f8) = 0;
  }
  return param_1;
}

/* @k10d delete_object_with_two_members @ 0x104c2294
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Destroys two embedded class members and conditionally frees the object's heap block.
 * summary:
 *   Takes a pointer to an object and a flags word. If the pointer is non-null, it calls the
 *   delete routine on the member at offset 0x138 and the member at offset 0x18. If bit 0 of
 *   the flags word is set, it frees the object itself via heap_free. This follows the
 *   Cfront/C++ pattern for a destructor that cleans up sub-objects before releasing the
 *   parent allocation.
 * @end */

void delete_object_with_two_members(int param_1,uint param_2)

{
  if (param_1 != 0) {
    exif_image_rec_delete((ExifImageRecord *)(uintptr_t)((cls_105b572c *)(param_1 + 0x138)),2);
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)(param_1 + 0x18)), 2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d copy_struct_fields_to_offset_104c22d4 @ 0x104c22d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Copies several 16/32-bit fields from one region of a struct to another region within
 *   the same object.
 * summary:
 *   The function takes a pointer to a structure and performs a series of field copies: it
 *   moves the 16-bit values at offsets 0x08 and 0x0a to offsets 0x14 and 0x16, and the
 *   32-bit value at offset 0x04 to offset 0x24. It conditionally copies the 16-bit values
 *   at 0x14 and 0x16 to 0x20 and 0x22 if the pointer at 0x20 does not already point to the
 *   0x14 location. Finally, it copies the 32-bit value at offset 0x0c to offset 0x1c and
 *   returns a pointer to offset 0x18. No external memory regions or device registers are
 *   accessed.
 * @end */

int copy_struct_fields_to_offset_104c22d4(void *param_1)

{
  uint16_t *puVar1;
  
  puVar1 = (uint16_t *)((int)param_1 + 0x14);
  *puVar1 = *(uint16_t *)((int)param_1 + 8);
  *(uint16_t *)((int)param_1 + 0x16) = *(uint16_t *)((int)param_1 + 10);
  *(uint32_t *)((int)param_1 + 0x24) = *(uint32_t *)((int)param_1 + 4);
  if ((uint16_t *)((int)param_1 + 0x20) != puVar1) {
    *(uint16_t *)((int)param_1 + 0x20) = *puVar1;
    *(uint16_t *)((int)param_1 + 0x22) = *(uint16_t *)((int)param_1 + 0x16);
  }
  *(uint32_t *)((int)param_1 + 0x1c) = *(uint32_t *)((int)param_1 + 0xc);
  return (int)param_1 + 0x18;
}

/* @k10d copy_struct_fields_to_offset_104c2310 @ 0x104c2310
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Copies four 32-bit fields from a source struct to a destination struct at a fixed
 *   offset.
 * summary:
 *   The function takes a pointer to a data structure and writes specific fields from
 *   offsets 0x10, 0x2f0, 0x2f4, and 0x2f8 into a new location at offset 0x138 within the
 *   same structure. It also stores a pointer to offset 0x18 in the first field of the
 *   destination area. The function returns a pointer to the start of the copied data at
 *   offset 0x138. No external callees are used.
 * @end */

int * copy_struct_fields_to_offset_104c2310(int param_1)

{
  *(int *)(param_1 + 0x138) = param_1 + 0x18;
  *(uint32_t *)(param_1 + 0x13c) = *(uint32_t *)(param_1 + 0x10);
  *(uint32_t *)(param_1 + 0x140) = *(uint32_t *)(param_1 + 0x2f8);
  *(uint32_t *)(param_1 + 0x144) = *(uint32_t *)(param_1 + 0x2f0);
  *(uint32_t *)(param_1 + 0x148) = *(uint32_t *)(param_1 + 0x2f4);
  return (int *)(param_1 + 0x138);
}

/* @k10d init_56_byte_struct_104c2344 @ 0x104c2344
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void init_56_byte_struct_104c2344(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x38), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0xffffffff;
    param_1[8] = 0xffffffff;
    *(uint16_t *)(param_1 + 9) = 0;
    param_1[10] = 0xffffffff;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    *(uint8_t *)(param_1 + 0xd) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104c239c @ 0x104c239c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_104c239c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105b9400_new @ 0x104c23b4
 * name: verified (structural evidence: heap_alloc(0x1dc) when NULL; stores vtable 0x105b9400; returns param_1)
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9400 (vtable 0x105b9400, 0x1dc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1dc) when NULL; stores vtable 0x105b9400; returns param_1
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_105b9400 * cls_105b9400_new(cls_105b9400 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint8_t *puVar4;
  uint8_t *puVar5;
  uint8_t auStack_24 [16];
  
  puVar4 = auStack_24;
  puVar5 = auStack_24;
  if ((param_1 != (cls_105b9400 *)0x0) ||
     (param_1 = (cls_105b9400 *)heap_alloc((void *)0x1dc), puVar5 = puVar4, param_1 != (cls_105b9400 *)0x0))
  {
    param_1->field_0x1d8 = (uintptr_t)(&DAT_105b9400/*ROM*/);
    param_1->field_0x0 = 0xffffffff;
    param_1->field_0x4 = 0;
    param_1->field_0x6 = 0;
    param_1->field_0x8 = 0xffffffff;
    param_1->field_0x19 = 0;
    param_1->field_0x1c = 0;
    puVar5[3] = 0;
    puVar5[7] = 0;
    puVar5[0xb] = 0;
    puVar5[0xf] = 0;
    calendar_date_new(&param_1->field_0x20,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],
                 puVar5[0xf]);
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
    param_1->field_0x30 = 0;
    get_lens_fw_update_status((char *)param_1 + 0x38, 4, 0x38, (vec_ctor_fn)init_56_byte_struct_104c2344);
    puVar5[3] = 0;
    puVar5[7] = 0;
    puVar5[0xb] = 0;
    puVar5[0xf] = 0;
    calendar_date_new(&param_1->field_0x1cc,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],
                 puVar5[0xf]);
    param_1->field_0x1d4 = 0;
    param_1->field_0x1d6 = 0;
    param_1->field_0x1d7 = 0;
    iVar3 = 3;
    iVar1 = 0;
    do {
      iVar2 = iVar1;
      ((uint8_t *)((uint8_t *)param_1 + 0xc))[iVar2] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0xd))[iVar2] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0xe))[iVar2] = 0;
      iVar3 = iVar3 + -1;
      iVar1 = iVar2 + 3;
    } while (-1 < iVar3);
    ((uint8_t *)((uint8_t *)param_1 + 0xf))[iVar2] = 0;
    param_1->field_0x31 = 0;
    param_1->field_0x32 = 0;
    param_1->field_0x33 = 0;
    param_1->field_0x34 = 0;
    iVar3 = 8;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)&param_1->field_0x118 + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x11c + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x120 + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x124 + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x128 + iVar1) = 0;
      iVar3 = iVar3 + -1;
      iVar1 = iVar1 + 0x14;
    } while (-1 < iVar3);
  }
  return param_1;
}

/* @k10d cls_105b9400_delete @ 0x104c24f6
 * name: verified (structural evidence: stores vtable 0x105b9400 to *this; heap_free(this) under (param_2 & 1))
 * unit: 227_sensor_config_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9400 (vtable 0x105b9400): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9400 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9400_delete(cls_105b9400 *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint8_t local_14 [8];
  
  puVar1 = (uint32_t *)local_14;
  if (param_1 != (cls_105b9400 *)0x0) {
    param_1->field_0x1d8 = (uintptr_t)(&DAT_105b9400/*ROM*/);
    calendar_date_delete(&param_1->field_0x1cc,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x38 + (uint32_t)param_1,0x4,0x38,(void *)free_heap_if_flag_set_104c239c,0);
    calendar_date_delete(&param_1->field_0x20,2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
