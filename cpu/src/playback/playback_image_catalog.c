#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map2.h"
#include "cluster_map.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "dcf_file_info.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "aligned_pool_buf.h"
#include "exif_photo_info.h"
#include "media_root_mgr.h"
#include "fat_dev_ctx.h"
#include "fat_dirent_pos.h"
#include "fat_drive_desc.h"
#include "fat_geom_req.h"
#include "sd_file_info.h"
#include "playback_image_catalog.h"

/* @k10d playback_catalog_instance @ 0x104bcd88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t playback_catalog_instance(void)

{
  if (iRam80059be4 == 0) {
    iRam80059be4 = 1;
    playback_catalog_new((void *)0x80049e48/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800107a0/*SDRAM*/);
  }
  return 0x80049e48/*SDRAM*/;
}

/* @k10d playback_catalog_init @ 0x104bcdc0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling setup routines, starting two timer-like objects with
 *   1s and 10s periods, and storing a flag byte.
 * summary:
 *   Calls playback_catalog_clear_cache_table and playback_catalog_clear_index_table(param_1) for
 *   initial setup. Sets a byte at offset 0xfd99 to 1. If flags at 0x88c and 0x8a8 are set,
 *   calls virtual slot 3 on objects at 0x874 and 0x890 respectively. Then calls virtual
 *   slot 2 on those same objects with arguments 0 and 1000/10000, storing the result (0 or
 *   1) back into the flags. Finally stores param_2 into the object at offset 0x1e.
 * @end */

void playback_catalog_init(int param_1,uint8_t param_2)

{
  int iVar1;
  
  playback_catalog_clear_cache_table((uint32_t)param_1);
  playback_catalog_clear_index_table(param_1);
  *(uint8_t *)(param_1 + 0xfd99) = 1;
  if (*(char *)(param_1 + 0x88c) != '\0') {
    cluster_map2_release((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x874)));
  }
  iVar1 = cluster_map2_alloc((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x874)), 0, 1000);
  if (iVar1 == 0) {
    *(uint8_t *)(param_1 + 0x88c) = 0;
  }
  else {
    *(uint8_t *)(param_1 + 0x88c) = 1;
  }
  if (*(char *)(param_1 + 0x8a8) != '\0') {
    cluster_map2_release((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x890)));
  }
  iVar1 = cluster_map2_alloc((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x890)), 0, 10000);
  if (iVar1 == 0) {
    *(uint8_t *)(param_1 + 0x8a8) = 0;
  }
  else {
    *(uint8_t *)(param_1 + 0x8a8) = 1;
  }
  *(uint8_t *)(param_1 + 0x1e) = param_2;
  return;
}

/* @k10d playback_catalog_reset @ 0x104bce64
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets a large object by calling an init helper, clearing two virtual member pointers,
 *   and setting a flag byte.
 * summary:
 *   Calls playback_catalog_clear_cached_entries on the object, then zeroes the byte at
 *   offset 0xfd99. If the bytes at offsets 0x88c and 0x8a8 are non-zero, it calls virtual
 *   slot 3 (cluster_map2_release) on the objects at offsets 0x874 and 0x890
 *   respectively, then zeroes the flag bytes. Finally sets the byte at offset 0x1e to 1.
 *   This pattern is consistent with a destructor or reset routine for a class with two
 *   virtual sub-objects.
 * @end */

void playback_catalog_reset(int param_1)

{
  playback_catalog_clear_cached_entries(param_1);
  *(uint8_t *)(param_1 + 0xfd99) = 0;
  if (*(char *)(param_1 + 0x88c) != '\0') {
    cluster_map2_release((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x874)));
    *(uint8_t *)(param_1 + 0x88c) = 0;
  }
  if (*(char *)(param_1 + 0x8a8) != '\0') {
    cluster_map2_release((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x890)));
    *(uint8_t *)(param_1 + 0x8a8) = 0;
  }
  *(uint8_t *)(param_1 + 0x1e) = 1;
  return;
}

/* @k10d playback_catalog_get_status_word @ 0x104bcebc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t playback_catalog_get_status_word(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2c);
}

/* @k10d playback_catalog_get_ready_flag @ 0x104bcec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after playback_catalog_get_status_word 0x104bcebc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t playback_catalog_get_ready_flag(int param_1)

{
  return *(uint8_t *)(param_1 + 0x30);
}

/* @k10d playback_catalog_dispatch_event @ 0x104bcec8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

/* Map an event code to its flag pattern and deliver it per the request's mode (*param_3): mode 0/2 set
 * the pattern on the flag at param_1+0x20 (the task waiting on it wakes), mode 1 records param_3[1]
 * first; a "deferred" event (its object byte +0x1c set) goes to the listener instead; mode 3 calls the
 * object's slot 2 with the event. Stock 0x104bcec8..0x104bd0f3 (one function; 0x104bd048 is its shared
 * tail, not a separate entry). */
uint32_t playback_catalog_dispatch_event(int param_1,int param_2,int *param_3)

{
  uint32_t pattern;
  int deferred;
  int mode;
  int *obj;

  *(int **)(param_1 + 0x28) = param_3;
  deferred = 0;
  switch (param_2) {
  case 0x10000: pattern = 1; break;
  case 0x10001: pattern = 2; break;
  case 0x10002: pattern = 4; break;
  case 0x10003: pattern = 8; break;
  case 0x10032: pattern = 0x10; break;
  case 0x10033: pattern = 0x20; break;
  case 0x10004: pattern = 0x40; break;
  case 0x10005: pattern = 0x80; break;
  case 0x10006: pattern = 0x100; break;
  case 0x41000: pattern = 0x200; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x10036: pattern = 0x400; break;
  case 0x10008: pattern = 0x800; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x10009: pattern = 0x1000; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x1000a: pattern = 0x2000; break;
  case 0x1000b: pattern = 0x4000; break;
  case 0x10007: pattern = 0x8000; break;
  case 0x1000c: pattern = 0x10000; break;
  case 0x1000d: pattern = 0x20000; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x43000: pattern = 0x40000; break;
  case 0x1000f: pattern = 0x80000; break;
  default: return 0;
  }
  mode = *param_3;
  if (mode == 3) {
    if (!deferred) {
      return 0;
    }
    if (*(uint8_t *)(param_1 + 0x1d) != 0) {
      *(uint8_t *)((int)param_3 + 0x10) = 1;
    }
    obj = *(int **)(param_1 + 4);
    (((vtbl_entry*)(*obj))[2].fn)((int)obj + (int)((vtbl_entry*)(*obj))[2].adj,param_2,param_3);
    return 0;
  }
  if ((mode == 0) || (mode == 2)) {
    *(uint32_t *)(param_1 + 0x2c) = 0;
    if (deferred) goto listener;
    *(uint32_t *)(param_1 + 0x28) = 1;
  }
  else if (mode == 1) {
    *(int *)(param_1 + 0x2c) = param_3[1];
    if (deferred) goto listener;
    *(uint32_t *)(param_1 + 0x28) = 0;
  }
  else {
    return 0;
  }
  set_flg_obj((uint32_t *)(param_1 + 0x20),pattern);
  return 0;
listener:
  invoke_listener_slot_two((int *)(param_1 + 4),param_2,(uint32_t)param_3);
  return 0;
}

/* @k10d playback_catalog_set_cur_slot @ 0x104bd0f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_catalog_set_cur_slot(int param_1,int param_2)

{
  if ((param_2 == -1) || (0 < param_2)) {
    param_2 = 0;
  }
  *(int *)(param_1 + 0x8d0) = param_2;
  return;
}

/* @k10d playback_catalog_check_media_status @ 0x104bd10e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status field and byte flags to return a specific error or status code (0-6).
 * summary:
 *   The function first checks if the integer at offset 0x8d0 is -1, calling
 *   playback_catalog_set_cur_slot if so. It then calls store_value_at_two_offsets
 *   with the value at 0x8d0 and invoke_virtual_method_on_object_104bfa5a with a pointer to
 *   offset 0x6c. Based on the return value of invoke_virtual_method_on_object_104bfa5a and
 *   the state of several byte flags at offsets 0x6d-0x71, it returns one of the codes 0, 1,
 *   2, 3, 4, 5, or 6. If a specific condition is met (offset 0x6f non-zero), it writes 0 to
 *   offset 0x38 and calls invoke_object_callback_and_release before determining the final
 *   code.
 * @end */

uint32_t playback_catalog_check_media_status(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if (*(int *)(param_1 + 0x8d0) == -1) {
    playback_catalog_set_cur_slot(param_1,0xffffffff);
  }
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  iVar1 = invoke_virtual_method_on_object_104bfa5a(param_1,param_1 + 0x6c);
  uVar2 = 0;
  if ((iVar1 != 0) && (*(char *)(param_1 + 0x6d) == '\0')) {
    uVar2 = 2;
  }
  else if ((iVar1 != 0) && (*(char *)(param_1 + 0x6e) == '\0')) {
    if (*(char *)(param_1 + 0x71) == '\0') {
      if (*(char *)(param_1 + 0x6f) == '\0') {
        uVar2 = 3;
      }
      else {
        *(uint32_t *)(param_1 + 0x38) = 0;
        iVar1 = invoke_object_callback_and_release(param_1);
        if (iVar1 == 0) {
          uVar2 = 6;
        }
        else if (*(char *)(param_1 + 0x70) != '\0') {
          uVar2 = 1;
        }
      }
    }
    else {
      uVar2 = 4;
    }
  }
  else {
    uVar2 = 5;
  }
  return uVar2;
}

/* @k10d playback_catalog_scan_media_entries @ 0x104bd1ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104bd234) overlaps instruction at (ram,0x104bd232)
    */

int playback_catalog_scan_media_entries(int param_1,int param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  
  playback_catalog_clear_cached_entries(param_1);
  if (*(int *)(param_1 + 0x8d0) == -1) {
    playback_catalog_set_cur_slot(param_1,0xffffffff);
  }
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  if (param_2 == 0) {
    iVar3 = param_1 + 0x15e4;
    psVar7 = (short *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar3);
    if ((*psVar7 == 0) && (psVar7[1] == 0)) {
      pvVar4 = (void *)(param_1 + 0x8d4);
      iVar5 = poll_until_flag_set(param_1,0,pvVar4,param_3);
      if (iVar5 == 0) {
        return 0;
      }
      copy_three_bytes_to_list_entries(param_1,pvVar4);
      process_three_item_groups(param_1,pvVar4);
      deep_copy_struct_with_subblocks((uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118),(uint16_t *)(pvVar4));
      iVar6 = *(int *)(param_1 + 0x8d0) * 0xb34;
      psVar7 = (short *)(param_1 + 0x2118 + iVar6);
      iVar3 = iVar3 + iVar6;
    }
    else {
      pvVar4 = (void *)(param_1 + 0x8d4);
      iVar5 = poll_until_flag_set(param_1,0,pvVar4,param_3);
      if (iVar5 == 0) {
        return 0;
      }
      copy_three_bytes_to_list_entries(param_1,pvVar4);
      process_three_item_groups(param_1,pvVar4);
      iVar6 = compare_two_short_arrays((int)(param_1),(short *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar3),(short *)(pvVar4));
      if (iVar6 != 0) {
        iVar3 = compare_two_short_arrays((int)(param_1),(short *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34),(short *)(pvVar4));
        if (iVar3 == 0) {
          playback_catalog_clear_cached_entries(param_1);
        }
        return 1;
      }
      deep_copy_struct_with_subblocks((uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118),(uint16_t *)(pvVar4));
      iVar6 = *(int *)(param_1 + 0x8d0) * 0xb34;
      psVar7 = (short *)(param_1 + 0x2118 + iVar6);
      iVar3 = iVar3 + iVar6;
    }
  }
  else {
    psVar7 = (short *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118);
    sVar1 = *psVar7;
    sVar2 = psVar7[1];
    write_two_words_to_struct_104c1ff4(param_1,sVar1,sVar2);
    psVar7 = (short *)(param_1 + 0x8d4);
    iVar5 = poll_until_flag_set(param_1,param_2,psVar7,param_3);
    if (iVar5 == 0) {
      return 0;
    }
    if ((sVar1 == *psVar7) && (sVar2 == *(short *)(param_1 + 0x8d6))) {
      return 0;
    }
    copy_three_bytes_to_list_entries(param_1,psVar7);
    process_three_item_groups(param_1,psVar7);
    iVar3 = *(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118;
  }
  deep_copy_struct_with_subblocks((uint16_t *)(iVar3),(uint16_t *)(psVar7));
  return iVar5;
}

/* @k10d playback_catalog_clear_cached_entries @ 0x104bd3d6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a table of entries and, for each, processes up to three non-null string
 *   pointers at fixed offsets.
 * summary:
 *   The function loops over an outer range (uStack_c from 0 to 0x2fc step 0x2fc) and an
 *   inner range (uStack_10 from 1 down to 0, step 0x8f4). For each combination, it checks
 *   three string pointers at offsets 0x0, 0x2fc, and 0x5f8 relative to param_1 + 0xebac. If
 *   a string is non-null, it calls copy_struct_fields_to_offset_104c22d4 on the string
 *   pointer, passes the result to invoke_virtual_method_on_object_104bf7ee along with
 *   param_1, and then nulls out the string pointer. The exact roles of
 *   copy_struct_fields_to_offset_104c22d4 and invoke_virtual_method_on_object_104bf7ee are
 *   unknown, but the pattern suggests processing and clearing string-based configuration or
 *   event entries.
 * @end */

void playback_catalog_clear_cached_entries(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int uStack_10;
  uint32_t uStack_c;
  
  uStack_c = 0;
  do {
    uStack_10 = 1;
    iVar2 = uStack_c;
    do {
      iVar3 = param_1 + 0xebac;
      pcVar4 = (char *)(iVar3 + iVar2);
      if (*pcVar4 != '\0') {
        iVar1 = copy_struct_fields_to_offset_104c22d4(pcVar4);
        invoke_virtual_method_on_object_104bf7ee(param_1,iVar1);
        *pcVar4 = '\0';
      }
      pcVar4 = (char *)(iVar3 + iVar2 + 0x2fc);
      if (*pcVar4 != '\0') {
        iVar1 = copy_struct_fields_to_offset_104c22d4(pcVar4);
        invoke_virtual_method_on_object_104bf7ee(param_1,iVar1);
        *pcVar4 = '\0';
      }
      pcVar4 = (char *)(iVar3 + iVar2 + 0x5f8);
      if (*pcVar4 != '\0') {
        iVar3 = copy_struct_fields_to_offset_104c22d4(pcVar4);
        invoke_virtual_method_on_object_104bf7ee(param_1,iVar3);
        *pcVar4 = '\0';
      }
      uStack_10 = uStack_10 + -1;
      iVar2 = iVar2 + 0x8f4;
    } while (-1 < uStack_10);
    uStack_c = uStack_c + 0x2fc;
  } while (uStack_c < 0x2fc);
  return;
}

/* @k10d playback_catalog_has_active_entry @ 0x104bd49e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes an offset from param_1 plus a field at 0x8d0 and calls
 *   scan_short_array_for_nonzero with the result.
 * summary:
 *   The function takes param_1, reads an integer at offset 0x8d0, multiplies it by 0xb34,
 *   adds 0x2118, and passes both the original pointer and the computed value as arguments
 *   to scan_short_array_for_nonzero. It returns the result of that call directly. The
 *   specific role of the offset calculation and the callee is not determinable from the
 *   provided information.
 * @end */

uint32_t playback_catalog_has_active_entry(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = scan_short_array_for_nonzero(param_1, (short *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34));
  return uVar1;
}

/* @k10d playback_catalog_is_slot_valid @ 0x104bd4c2
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Indexes a table of 0xb34-byte records and calls a handler on the first record whose
 *   first two shorts are non-zero.
 * summary:
 *   Computes a pointer into an array of 0xb34-byte records using a base object, a fixed
 *   offset 0x2118, and a count stored at offset 0x8d0. If the first two shorts of the
 *   selected record are both zero it returns 0; otherwise it calls
 *   read_byte_at_offset_1051ed64 with the record pointer and param_2 and returns that
 *   result. The role of the records and the callee is unknown, so no camera-subsystem label
 *   is applied.
 * @end */

uint8_t playback_catalog_is_slot_valid(int param_1,int param_2)

{
  short *psVar1;
  uint8_t uVar2;
  
  uVar2 = 0;
  psVar1 = (short *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34);
  if ((*psVar1 != 0) || (psVar1[1] != 0)) {
    uVar2 = read_byte_at_offset_1051ed64(psVar1,param_2);
  }
  return uVar2;
}

/* @k10d playback_catalog_select_entry @ 0x104bd4fa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects an entry from a table (by index or by searching up to 6 entries) and activates
 *   it via a helper.
 * summary:
 *   The function operates on an object at param_1, using a table located at param_1+0x2118
 *   with entry size 0xb34 and a count at param_1+0x8d0. If param_2 is -1, it searches the
 *   first 6 entries using read_byte_at_offset_1051ed64 to find a match, then calls
 *   find_first_active_entry with the found index. If param_2 is a valid index, it validates
 *   it with playback_catalog_is_slot_valid and calls find_first_active_entry directly. If the
 *   result of find_first_active_entry equals the default value (param_1+0x1408), it calls
 *   initialize_large_struct. The specific subsystem (e.g., lens, mode, setting) is not
 *   identifiable from the provided callees or code structure.
 * @end */

int playback_catalog_select_entry(int param_1,int param_2)

{
  short *psVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iStack_18;
  
  iStack_18 = param_1 + 0x1408;
  if (param_2 == -1) {
    psVar1 = (short *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118);
    if ((*psVar1 != 0) || (psVar1[1] != 0)) {
      iVar3 = 0;
      iVar4 = 5;
      do {
        iVar5 = iVar4;
        if (*(char *)(param_1 + 0x1e) != '\0') {
          iVar5 = iVar3;
        }
        cVar2 = read_byte_at_offset_1051ed64((char *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34),iVar5);
        if (cVar2 != '\0') {
          iStack_18 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118,iVar5);
          break;
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar3 < 6);
    }
  }
  else {
    iVar3 = playback_catalog_is_slot_valid(param_1,param_2);
    if (iVar3 != 0) {
      iStack_18 = find_first_active_entry(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34,param_2);
    }
  }
  if (iStack_18 == param_1 + 0x1408) {
    initialize_large_struct((uint32_t *)(param_1 + 0x1408));
  }
  return iStack_18;
}

/* @k10d playback_catalog_bind_slot @ 0x104bd5e6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object, binds a sub-object, and conditionally configures a computed
 *   slot.
 * summary:
 *   Calls playback_catalog_clear_cached_entries to initialize param_1, then
 *   store_value_at_two_offsets and write_two_words_to_struct_104c1ff4 with param_1 and the
 *   other arguments. It computes an address based on a value at param_1+0x8d0 multiplied by
 *   0xb34 plus an offset, calls copy_object_state_to_buffer with that address, and if the
 *   result is non-zero, calls copy_three_bytes_to_list_entries and
 *   process_three_item_groups with the same address. Returns the result of
 *   copy_object_state_to_buffer.
 * @end */

int playback_catalog_bind_slot(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  
  playback_catalog_clear_cached_entries(param_1);
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  write_two_words_to_struct_104c1ff4(param_1,param_2,param_3);
  iVar2 = param_1 + 0x2118;
  iVar1 = copy_object_state_to_buffer((int)(param_1),(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2));
  if (iVar1 != 0) {
    copy_three_bytes_to_list_entries((int)(param_1),(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2));
    process_three_item_groups(param_1,(char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2));
  }
  return iVar1;
}

/* @k10d playback_catalog_open_and_alloc @ 0x104bd66a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling setup helpers and conditionally allocating a buffer
 *   based on a size field.
 * summary:
 *   The function calls playback_catalog_clear_cached_entries and store_value_at_two_offsets
 *   to initialize the object pointed to by param_1. It then calls
 *   write_two_words_to_struct_104c1ff4 with additional parameters. It calculates a buffer
 *   address using a size field at offset 0x8d0 multiplied by 0xb34, and calls
 *   copy_object_state_to_buffer; if that returns non-zero, it calls
 *   poll_and_update_entry_state on the same buffer address. The return value is the result
 *   of copy_object_state_to_buffer.
 * @end */

int playback_catalog_open_and_alloc(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  playback_catalog_clear_cached_entries(param_1);
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  write_two_words_to_struct_104c1ff4(param_1,param_2,param_3);
  iVar1 = copy_object_state_to_buffer((int)(param_1),(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118));
  if (iVar1 != 0) {
    poll_and_update_entry_state((int)(param_1),(char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118));
  }
  return iVar1;
}

/* @k10d playback_catalog_refresh_active_entry @ 0x104bd6d8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a 32-bit event pair at a computed offset and dispatches it if non-zero.
 * summary:
 *   Reads two 16-bit values from an array indexed by a count at param_1+0x8d0. If the pair
 *   is non-zero and the count is non-zero, it calls store_value_at_two_offsets, then
 *   call_helper_then_two_followups and compare_two_short_pairs_104c2112 with the event data
 *   and a pointer to param_1+0x8d4. If both processing calls succeed, it calls
 *   deep_copy_struct_with_subblocks. The function also calls initialize_three_block_struct
 *   at the start.
 * @end */

void playback_catalog_refresh_active_entry(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint16_t *puVar4;
  ushort *puVar5;
  
  initialize_three_block_struct((uint16_t *)(param_1 + 0xe04c));
  puVar5 = (ushort *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118);
  uVar3 = (uint)*puVar5;
  uVar2 = (uint)puVar5[1];
  if (((uVar3 != 0) || (uVar2 != 0)) && (*(int *)(param_1 + 0x8d0) != 0)) {
    store_value_at_two_offsets(param_1,0);
    puVar4 = (uint16_t *)(param_1 + 0x8d4);
    iVar1 = call_helper_then_two_followups(param_1,uVar3,uVar2,puVar4);
    if ((iVar1 != 0) &&
       (iVar1 = compare_two_short_pairs_104c2112((int)(param_1),(short *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118),(short *)(puVar4)),
       iVar1 != 0)) {
      deep_copy_struct_with_subblocks((uint16_t *)(param_1 + 0xe04c),puVar4);
    }
  }
  return;
}

/* @k10d playback_catalog_get_entry_by_index @ 0x104bd778
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint playback_catalog_get_entry_by_index(int param_1,int param_2,int param_3)

{
  int iVar1;
  byte bVar2;
  void *pvVar3;
  uint uVar4;
  
  uVar4 = 0;
  if (param_2 == *(int *)(param_1 + 0x8d0)) {
    uVar4 = playback_catalog_is_slot_valid(param_1,param_3);
  }
  else {
    pvVar3 = (void *)(param_1 + 0xe04c + param_2 * 0xb34);
    iVar1 = compare_two_short_pairs_104c2112(param_1, (short *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34), (short *)pvVar3);
    if (iVar1 != 0) {
      bVar2 = read_byte_at_offset_1051ed64(pvVar3,param_3);
      uVar4 = (uint)bVar2;
    }
  }
  return uVar4;
}

/* @k10d playback_catalog_get_entry_ptr @ 0x104bd7d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Routes execution to one of two handlers based on a state comparison, then conditionally
 *   calls a third function.
 * summary:
 *   Compares param_2 against a value at offset 0x8d0 in the object pointed to by param_1.
 *   If equal, calls playback_catalog_select_entry; otherwise calls playback_catalog_get_entry_by_index and,
 *   if that returns non-zero, calls find_first_active_entry with a computed offset. If the
 *   result equals param_1 + 0x1408, calls initialize_large_struct. Returns the result of
 *   the handler call.
 * @end */

int playback_catalog_get_entry_ptr(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 + 0x1408;
  if (param_2 == *(int *)(param_1 + 0x8d0)) {
    iVar2 = playback_catalog_select_entry(param_1,param_3);
  }
  else {
    iVar1 = playback_catalog_get_entry_by_index(param_1,param_2,param_3);
    if (iVar1 != 0) {
      iVar2 = find_first_active_entry(param_1 + 0xe04c + param_2 * 0xb34,param_3);
    }
  }
  if (iVar2 == param_1 + 0x1408) {
    initialize_large_struct((uint32_t *)(param_1 + 0x1408));
  }
  return iVar2;
}

/* @k10d playback_catalog_sync_and_query_info @ 0x104bd840
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper with a field from param_1, then calls a second helper with all three
 *   arguments and returns its result.
 * summary:
 *   The function first calls store_value_at_two_offsets passing param_1 and the value
 *   stored at offset 0x8d0 within the object pointed to by param_1. It then calls
 *   invoke_object_method_with_lock with the original three arguments (param_1, param_2,
 *   param_3) and returns the value from that second call. The specific roles of the callees
 *   and the object field are not determinable from the provided pseudocode.
 * @end */

uint32_t playback_catalog_sync_and_query_info(int param_1,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  uVar1 = invoke_object_method_with_lock(param_1,param_2,param_3);
  return uVar1;
}

/* @k10d playback_catalog_sync_and_notify @ 0x104bd86c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on param_1, passing a field at offset 0x8d0 to the first
 *   and param_2 to the second, returning the second's result.
 * summary:
 *   The function reads the 4-byte value at param_1 + 0x8d0 and passes it along with param_1
 *   to store_value_at_two_offsets. It then calls invoke_virtual_method_on_object_104bfc92
 *   with param_1 and param_2, returning that function's return value. No other side effects
 *   or global accesses are visible in the pseudocode.
 * @end */

uint32_t playback_catalog_sync_and_notify(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  uVar1 = invoke_virtual_method_on_object_104bfc92(param_1,param_2);
  return uVar1;
}

/* @k10d playback_catalog_advance_cursor @ 0x104bd894
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates a 2D grid cursor position and fills adjacent grid entries based on direction
 *   and boundary conditions.
 * summary:
 *   The function manages a state machine for a cursor moving on a grid of size stored at
 *   param_1+0xeb88. It handles three cases: initial placement (param_2==0), forward
 *   movement (param_2==1), and backward movement (param_2==2). It uses helper functions
 *   cluster_map_find_next and cluster_map_find_prev to generate values for grid
 *   cells (stride 0xb34) and updates row/column indices at offsets 0xeb8a/0xeb8c. It also
 *   calls invoke_object_method_with_lock to validate or initialize the current position.
 * @end */

/* WARNING: Instruction at (ram,0x104bd9a4) overlaps instruction at (ram,0x104bd9a2)
    */

int playback_catalog_advance_cursor(int param_1,int param_2)

{
  short sVar1;
  short *psVar2;
  uint uVar3;
  uint16_t uVar5;
  ushort uVar6;
  int iVar4;
  cls_105aae94 *pcVar7;
  int iVar8;
  uint16_t *puVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  int iVar13;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_1c;
  int iStack_14;
  
  if (*(char *)(param_1 + 0x8a8) == '\0') {
LAB_104bd932:
    playback_catalog_clear_cache_table(param_1);
    iStack_1c = 0;
  }
  else {
    store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
    sVar1 = 0;
    uVar11 = 0;
    iVar13 = param_2;
    if (param_2 == 0) {
      psVar2 = (short *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34);
      sVar1 = *psVar2;
      uVar11 = (uint)(ushort)psVar2[1];
    }
    else if (((param_2 == 2) && (*(short *)(param_1 + 0xeb8c) == 0)) || ((param_2 == 1) && (*(short *)(param_1 + 0xeb8c) == *(short *)(param_1 + 0xeb8a)))) {
      sVar1 = *(short *)(param_1 + 0xeb94);
      uVar11 = (uint)*(ushort *)(param_1 + 0xeb96);
      if ((sVar1 == 0) && (uVar11 == 0)) goto LAB_104bd932;
      iVar13 = 0;
    }
    iStack_1c = 0;
    if (iVar13 == 0) {
      pcVar7 = (cls_105aae94 *)(param_1 + 0x890);
      *(short *)(param_1 + 0xeb92) = sVar1;
      cluster_map2_clear((ClusterMap2 *)(uintptr_t)(pcVar7));
      iStack_1c = invoke_object_method_with_lock((int)(param_1),(uint32_t)(sVar1),(uint32_t)(pcVar7));
      if (iStack_1c != 0) {
        uVar5 = cluster_map_count_set((ClusterMap *)(uintptr_t)((int *)(pcVar7)));
        *(uint16_t *)(param_1 + 0xeb82) = uVar5;
        uVar6 = cluster_map_rank_of((ClusterMap *)(uintptr_t)((int *)(pcVar7)), (int)uVar11);
        *(ushort *)(param_1 + 0xeb86) = uVar6;
        uVar3 = (uint)*(byte *)(param_1 + 0xeb88);
        iVar13 = (int)(uVar6 - 1) % (int)uVar3;
        *(short *)(param_1 + 0xeb8c) = (short)((int)(uVar6 - 1) / (int)uVar3);
        *(short *)(param_1 + 0xeb8a) =
             (short)((int)(*(ushort *)(param_1 + 0xeb82) - 1) / (int)uVar3);
        psVar2 = (short *)(param_1 + 0x2c4c + iVar13 * 0xb34);
        *psVar2 = sVar1;
        psVar2[1] = (short)uVar11;
        if (0 < iVar13) {
          iVar8 = (iVar13 + -1) * 0xb34;
          iStack_2c = iVar13 + -3;
          uVar3 = uVar11;
          if (2 < iStack_2c) {
            do {
              piVar12 = (int *)(param_1 + 0x890);
              iVar4 = cluster_map_find_prev((ClusterMap *)(uintptr_t)(piVar12), uVar3);
              iVar10 = param_1 + 0x2c4c;
              *(short *)(iVar10 + iVar8) = sVar1;
              ((short *)(iVar10 + iVar8))[1] = (short)iVar4;
              iVar4 = cluster_map_find_prev((ClusterMap *)(uintptr_t)(piVar12), iVar4);
              psVar2 = (short *)(iVar10 + iVar8 + -0xb34);
              *psVar2 = sVar1;
              psVar2[1] = (short)iVar4;
              uVar3 = cluster_map_find_prev((ClusterMap *)(uintptr_t)(piVar12), iVar4);
              psVar2 = (short *)(iVar10 + iVar8 + -0x1668);
              *psVar2 = sVar1;
              psVar2[1] = (short)uVar3;
              iVar8 = iVar8 + -0x219c;
              iStack_2c = iStack_2c + -3;
            } while (-1 < iStack_2c);
          }
          for (iStack_2c = iStack_2c + 2; -1 < iStack_2c; iStack_2c = iStack_2c + -1) {
            uVar3 = cluster_map_find_prev((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x890)), uVar3);
            psVar2 = (short *)(param_1 + 0x2c4c + iVar8);
            *psVar2 = sVar1;
            psVar2[1] = (short)uVar3;
            iVar8 = iVar8 + -0xb34;
          }
        }
        if ((uint)*(ushort *)(param_1 + 0xeb8c) == (uint)*(ushort *)(param_1 + 0xeb8a)) {
          iStack_14 = (*(ushort *)(param_1 + 0xeb82) - 1) -
                      ((uint)*(ushort *)(param_1 + 0xeb8c) * (uint)*(byte *)(param_1 + 0xeb88) +
                      iVar13);
        }
        else {
          iStack_14 = (uint)*(byte *)(param_1 + 0xeb88) - (iVar13 + 1);
        }
        if (0 < iStack_14) {
          iVar8 = (iVar13 + 1) * 0xb34;
          iStack_34 = iStack_14 + -3;
          if (2 < iStack_34) {
            do {
              piVar12 = (int *)(param_1 + 0x890);
              iVar4 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar12), uVar11);
              iVar10 = param_1 + 0x2c4c;
              *(short *)(iVar10 + iVar8) = sVar1;
              ((short *)(iVar10 + iVar8))[1] = (short)iVar4;
              iVar4 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar12), iVar4);
              psVar2 = (short *)(iVar10 + iVar8 + 0xb34);
              *psVar2 = sVar1;
              psVar2[1] = (short)iVar4;
              uVar11 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar12), iVar4);
              psVar2 = (short *)(iVar10 + iVar8 + 0x1668);
              *psVar2 = sVar1;
              psVar2[1] = (short)uVar11;
              iVar8 = iVar8 + 0x219c;
              iStack_34 = iStack_34 + -3;
            } while (-1 < iStack_34);
          }
          for (iStack_34 = iStack_34 + 2; -1 < iStack_34; iStack_34 = iStack_34 + -1) {
            uVar11 = cluster_map_find_next((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x890)), uVar11);
            psVar2 = (short *)(param_1 + 0x2c4c + iVar8);
            *psVar2 = sVar1;
            psVar2[1] = (short)uVar11;
            iVar8 = iVar8 + 0xb34;
          }
        }
        *(char *)(param_1 + 0xeb8e) = (char)iStack_14 + (char)iVar13 + '\x01';
        *(char *)(param_1 + 0xeb8f) = (char)iVar13;
        if (param_2 == 0) {
          *(uint8_t *)(param_1 + 0xeb90) = 1;
          if ((ushort)*(byte *)(param_1 + 0xeb88) < *(ushort *)(param_1 + 0xeb82)) {
            *(uint8_t *)(param_1 + 0xeb91) = 1;
          }
          else {
            *(uint8_t *)(param_1 + 0xeb90) = 0;
            *(uint8_t *)(param_1 + 0xeb91) = 0;
          }
        }
      }
    }
    else if (iVar13 == 1) {
      iStack_1c = 1;
      if (*(ushort *)(param_1 + 0xeb8c) + 1 == (int)*(ushort *)(param_1 + 0xeb8a)) {
        uVar11 = (uint)*(ushort *)(param_1 + 0xeb82) % (uint)*(byte *)(param_1 + 0xeb88);
        if (uVar11 == 0) {
          *(byte *)(param_1 + 0xeb8e) = *(byte *)(param_1 + 0xeb88);
        }
        else {
          *(char *)(param_1 + 0xeb8e) = (char)uVar11;
        }
      }
      else {
        *(uint8_t *)(param_1 + 0xeb8e) = *(uint8_t *)(param_1 + 0xeb88);
      }
      puVar9 = (uint16_t *)(param_1 + 0x2c4c);
      deep_copy_struct_with_subblocks(puVar9,puVar9 + (*(byte *)(param_1 + 0xeb88) - 1) * 0x59a);
      uVar5 = *puVar9;
      uVar11 = (uint)*(ushort *)(param_1 + 0x2c4e);
      iVar13 = 0;
      if (*(char *)(param_1 + 0xeb8e) != '\0') {
        iVar8 = 0;
        do {
          uVar11 = cluster_map_find_next((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x890)), uVar11);
          puVar9 = (uint16_t *)(param_1 + 0x2c4c + iVar8);
          *puVar9 = uVar5;
          puVar9[1] = (short)uVar11;
          iVar8 = iVar8 + 0xb34;
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(byte *)(param_1 + 0xeb8e));
      }
      *(short *)(param_1 + 0xeb8c) = *(short *)(param_1 + 0xeb8c) + 1;
    }
    else if (iVar13 == 2) {
      iStack_1c = 1;
      uVar5 = *(uint16_t *)(param_1 + 0x2c4c);
      uVar11 = (uint)*(ushort *)(param_1 + 0x2c4e);
      uVar3 = (uint)*(byte *)(param_1 + 0xeb88);
      if (uVar3 != 0) {
        iVar13 = (uVar3 - 1) * 0xb34;
        iStack_30 = uVar3 - 3;
        if (2 < iStack_30) {
          do {
            piVar12 = (int *)(param_1 + 0x890);
            iVar8 = cluster_map_find_prev((ClusterMap *)(uintptr_t)(piVar12), uVar11);
            iVar4 = param_1 + 0x2c4c;
            *(uint16_t *)(iVar4 + iVar13) = uVar5;
            ((uint16_t *)(iVar4 + iVar13))[1] = (short)iVar8;
            iVar8 = cluster_map_find_prev((ClusterMap *)(uintptr_t)(piVar12), iVar8);
            puVar9 = (uint16_t *)(iVar4 + iVar13 + -0xb34);
            *puVar9 = uVar5;
            puVar9[1] = (short)iVar8;
            uVar11 = cluster_map_find_prev((ClusterMap *)(uintptr_t)(piVar12), iVar8);
            puVar9 = (uint16_t *)(iVar4 + iVar13 + -0x1668);
            *puVar9 = uVar5;
            puVar9[1] = (short)uVar11;
            iVar13 = iVar13 + -0x219c;
            iStack_30 = iStack_30 + -3;
          } while (-1 < iStack_30);
        }
        for (iStack_30 = iStack_30 + 2; -1 < iStack_30; iStack_30 = iStack_30 + -1) {
          uVar11 = cluster_map_find_prev((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x890)), uVar11);
          puVar9 = (uint16_t *)(param_1 + 0x2c4c + iVar13);
          *puVar9 = uVar5;
          puVar9[1] = (short)uVar11;
          iVar13 = iVar13 + -0xb34;
        }
      }
      *(uint8_t *)(param_1 + 0xeb8e) = *(uint8_t *)(param_1 + 0xeb88);
      *(short *)(param_1 + 0xeb8c) = *(short *)(param_1 + 0xeb8c) + -1;
    }
    if (iStack_1c == 0) {
      playback_catalog_clear_cache_table(param_1);
    }
  }
  return iStack_1c;
}

/* @k10d playback_catalog_update_cursor_state @ 0x104bdeea
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates exposure value fields and flags based on a mode parameter and calls helper
 *   functions to process the value.
 * summary:
 *   The function clears two 16-bit fields at offsets 0xeb94 and 0xeb96. Depending on
 *   param_2 (0, 1, or 2), it reads a value from a specific offset, calls
 *   write_two_words_to_struct_104c1ff4, sets a mode byte at 0x38, and calls
 *   invoke_object_callback_and_release. It then updates fields at 0xeb94/0xeb96 from
 *   0x44/0x46 and sets a flag at 0xeb90 if the input value differs from the value at 0x44.
 *   Finally, it sets a flag at 0xeb91 and returns the flag at 0xeb90.
 * @end */

uint8_t playback_catalog_update_cursor_state(int param_1,int param_2)

{
  short sVar1;
  short *psVar2;
  int iVar3;
  
  *(uint16_t *)(param_1 + 0xeb94) = 0;
  *(uint16_t *)(param_1 + 0xeb96) = 0;
  if (param_2 == 0) {
    *(uint16_t *)(param_1 + 0xeb94) = 0;
    *(uint16_t *)(param_1 + 0xeb96) = 0;
  }
  else if ((param_2 == 2) && (*(short *)(param_1 + 0xeb8c) == 0)) {
    sVar1 = *(short *)(param_1 + 0x2c4c);
    write_two_words_to_struct_104c1ff4(param_1,sVar1,*(uint16_t *)(param_1 + 0x2c4e));
    *(uint32_t *)(param_1 + 0x38) = 2;
    iVar3 = invoke_object_callback_and_release(param_1);
    if (iVar3 == 0) {
      *(uint8_t *)(param_1 + 0xeb90) = 0;
    }
    else {
      *(short *)(param_1 + 0xeb94) = *(short *)(param_1 + 0x44);
      *(uint16_t *)(param_1 + 0xeb96) = *(uint16_t *)(param_1 + 0x46);
      if (sVar1 != *(short *)(param_1 + 0x44)) {
        *(uint8_t *)(param_1 + 0xeb90) = 1;
      }
    }
    *(uint8_t *)(param_1 + 0xeb91) = 1;
  }
  else if ((param_2 == 1) && (*(short *)(param_1 + 0xeb8c) == *(short *)(param_1 + 0xeb8a))) {
    psVar2 = (short *)(param_1 + 0x2c4c + (*(byte *)(param_1 + 0xeb8e) - 1) * 0xb34);
    sVar1 = *psVar2;
    write_two_words_to_struct_104c1ff4(param_1,sVar1,psVar2[1]);
    *(uint32_t *)(param_1 + 0x38) = 1;
    iVar3 = invoke_object_callback_and_release(param_1);
    if (iVar3 == 0) {
      *(uint8_t *)(param_1 + 0xeb90) = 0;
    }
    else {
      *(short *)(param_1 + 0xeb94) = *(short *)(param_1 + 0x44);
      *(uint16_t *)(param_1 + 0xeb96) = *(uint16_t *)(param_1 + 0x46);
      if (sVar1 != *(short *)(param_1 + 0x44)) {
        *(uint8_t *)(param_1 + 0xeb90) = 1;
      }
    }
    *(uint8_t *)(param_1 + 0xeb91) = 1;
  }
  return *(uint8_t *)(param_1 + 0xeb90);
}

/* @k10d playback_catalog_get_cache_slot @ 0x104be036
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

int playback_catalog_get_cache_slot(int param_1,ushort param_2)

{
  return param_1 + 0x2c4c + (uint)param_2 * 0xb34;
}

/* @k10d playback_catalog_load_cache_slot @ 0x104be04a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Searches a table of 0xb34-byte entries for a non-zero match and returns the entry
 *   address or a default.
 * summary:
 *   Calculates a base address using param_1 and param_2. Iterates up to 6 times, calling
 *   read_byte_at_offset_1051ed64 to check for a match. If a match is found, calls
 *   find_first_active_entry to retrieve the result. If no match is found, calls
 *   initialize_large_struct and returns a default address (param_1 + 0x1408).
 * @end */

int playback_catalog_load_cache_slot(int param_1,uint param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int iStack_1c;
  
  iStack_1c = param_1 + 0x1408;
  iVar1 = (param_2 & 0xffff) * 0xb34;
  psVar6 = (short *)(param_1 + 0x2c4c + iVar1);
  if ((*psVar6 != 0) || (psVar6[1] != 0)) {
    iVar3 = 0;
    iVar4 = 5;
    do {
      iVar5 = iVar4;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar5 = iVar3;
      }
      cVar2 = read_byte_at_offset_1051ed64((char *)(param_1 + 0x2c4c + iVar1),iVar5);
      if (cVar2 != '\0') {
        iStack_1c = find_first_active_entry((param_2 & 0xffff) * 0xb34 + param_1 + 0x2c4c,iVar5);
        break;
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar3 < 6);
  }
  if (iStack_1c == param_1 + 0x1408) {
    initialize_large_struct((uint32_t *)(param_1 + 0x1408));
  }
  return iStack_1c;
}

/* @k10d playback_catalog_is_cache_slot_valid @ 0x104be0f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Indexes a table of short pairs by param_2 and calls a helper if the entry is non-zero.
 * summary:
 *   Computes a pointer into a table located at param_1 + 0x2c4c, where each entry is 0xb34
 *   bytes (2836) and starts with two shorts. If both shorts are zero, returns 0. Otherwise
 *   calls read_byte_at_offset_1051ed64 with the entry pointer and param_3, returning its
 *   result. The caller is playback_catalog_resolve_cache_slot.
 * @end */

uint8_t playback_catalog_is_cache_slot_valid(int param_1,uint param_2,int param_3)

{
  short *psVar1;
  uint8_t uVar2;
  
  uVar2 = 0;
  psVar1 = (short *)(param_1 + 0x2c4c + (param_2 & 0xffff) * 0xb34);
  if ((*psVar1 != 0) || (psVar1[1] != 0)) {
    uVar2 = read_byte_at_offset_1051ed64(psVar1,param_3);
  }
  return uVar2;
}

/* @k10d playback_catalog_resolve_cache_slot @ 0x104be124
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer derived from param_1, optionally replaced by a helper call if a
 *   status check passes.
 * summary:
 *   The function initializes a local pointer to param_1 + 0x1408. It calls
 *   playback_catalog_is_cache_slot_valid; if the result is non-zero, it calls
 *   find_first_active_entry with a computed offset (param_1 + 0x2c4c + (param_2 & 0xffff) *
 *   0xb34) and param_3, storing the result in the local pointer. If the final pointer
 *   equals the initial offset (param_1 + 0x1408), it calls initialize_large_struct. The
 *   function returns the final pointer value.
 * @end */

int playback_catalog_resolve_cache_slot(int param_1,uint param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 + 0x1408;
  iVar1 = playback_catalog_is_cache_slot_valid((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
  if (iVar1 != 0) {
    iVar2 = find_first_active_entry(param_1 + 0x2c4c + (param_2 & 0xffff) * 0xb34,param_3);
  }
  if (iVar2 == param_1 + 0x1408) {
    initialize_large_struct((uint32_t *)(param_1 + 0x1408));
  }
  return iVar2;
}

/* @k10d playback_catalog_clear_cache_table @ 0x104be178
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on 12 offsets within a 3-iteration loop and zeroes a trailing 8-byte
 *   region.
 * summary:
 *   Iterates 3 times, advancing a base pointer by 0x2cd0 each pass, and calls
 *   initialize_three_block_struct on four offsets (0, 0xb34, 0x1668, 0x219c) relative to
 *   param_1+0x2c4c. After the loop it writes zeros to param_1+0xeb8a through
 *   param_1+0xeb91. The callee initialize_three_block_struct is unnamed, so the specific
 *   data being cleared is unknown.
 * @end */

void playback_catalog_clear_cache_table(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar1 = 0;
  do {
    iVar2 = param_1 + 0x2c4c;
    initialize_three_block_struct((uint16_t *)(iVar2 + iVar1));
    initialize_three_block_struct((uint16_t *)(iVar2 + iVar1 + 0xb34));
    initialize_three_block_struct((uint16_t *)(iVar2 + iVar1 + 0x1668));
    initialize_three_block_struct((uint16_t *)(iVar2 + iVar1 + 0x219c));
    iVar1 = iVar1 + 0x2cd0;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  *(uint16_t *)(param_1 + 0xeb8a) = 0;
  *(uint16_t *)(param_1 + 0xeb8c) = 0;
  *(uint8_t *)(param_1 + 0xeb8e) = 0;
  *(uint8_t *)(param_1 + 0xeb8f) = 0;
  *(uint8_t *)(param_1 + 0xeb90) = 0;
  *(uint8_t *)(param_1 + 0xeb91) = 0;
  return;
}

/* @k10d playback_catalog_copy_slot_to_active @ 0x104be1f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_catalog_copy_slot_to_active(int param_1,uint param_2)

{
  deep_copy_struct_with_subblocks((uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34),
               (uint16_t *)(void *)(param_1 + 0x2c4c + (param_2 & 0xffff) * 0xb34));
  *(char *)(param_1 + 0xeb8f) = (char)param_2;
  return;
}

/* @k10d playback_catalog_copy_active_to_slot @ 0x104be234
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a block of data from a source offset to a destination offset within a base
 *   structure.
 * summary:
 *   Calculates a source address by adding a base offset (0x2c4c) and an index scaled by
 *   0xb34 to param_1. Calculates a destination address by adding a base offset (0x2118) and
 *   a value from *(param_1 + 0x8d0) scaled by 0xb34. Calls deep_copy_struct_with_subblocks
 *   with these two computed addresses, likely performing a memory copy or transfer
 *   operation.
 * @end */

void playback_catalog_copy_active_to_slot(int param_1,uint param_2)

{
  deep_copy_struct_with_subblocks((uint16_t *)(void *)(param_1 + 0x2c4c + (param_2 & 0xffff) * 0xb34),
               (uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34));
  return;
}

/* @k10d playback_catalog_step_index @ 0x104be266
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Adjusts a focus position index by a direction and updates associated state fields.
 * summary:
 *   The function takes a direction parameter (0, 1, or 2) to modify a short value at offset
 *   0xeb9c, which appears to be a current position index. It calculates new values for
 *   offsets 0xeb9a, 0xeb9c, and 0xeb9f based on a divisor at 0xeb98. It then iterates
 *   through a buffer, calling invoke_object_callback_with_lock and a virtual method to
 *   process each step, likely updating a focus position or similar mechanical state.
 * @end */

/* WARNING: Instruction at (ram,0x104be310) overlaps instruction at (ram,0x104be30e)
    */

int playback_catalog_step_index(int param_1,int param_2)

{
  uint16_t uVar1;
  short sVar2;
  uint uVar3;
  uint16_t uVar6;
  ushort uVar7;
  int iVar4;
  char *pcVar5;
  int iVar8;
  int *piVar9;
  uint16_t *puVar10;
  uint uVar11;
  int iStack_10;
  int iVar12;
  
  if (*(char *)(param_1 + 0x88c) == '\0') {
    playback_catalog_clear_index_table(param_1);
    return 0;
  }
  iVar12 = 1;
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  if (((param_2 != 1) || (*(short *)(param_1 + 0xeb9a) != 0)) &&
     ((param_2 != 2 || (*(short *)(param_1 + 0xeb9a) != 0)))) {
    if (param_2 == 0) {
      playback_catalog_clear_index_table(param_1);
      iVar8 = param_1 + 0x874;
      iVar12 = invoke_virtual_method_on_object_104bfc92(param_1,iVar8);
      if (iVar12 == 0) {
        return 0;
      }
      uVar1 = *(uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34);
      uVar6 = cluster_map_count_set((ClusterMap *)(uintptr_t)((int *)(iVar8)));
      *(uint16_t *)(param_1 + 0xeb80) = uVar6;
      uVar7 = cluster_map_rank_of((ClusterMap *)(uintptr_t)((int *)(iVar8)), (int)(uVar1));
      *(ushort *)(param_1 + 0xeb84) = uVar7;
      uVar3 = (uint)*(byte *)(param_1 + 0xeb98);
      uVar11 = (int)(*(ushort *)(param_1 + 0xeb80) - 1) / (int)uVar3;
      *(short *)(param_1 + 0xeb9a) = (short)uVar11;
      *(short *)(param_1 + 0xeb9c) = (short)((int)(uVar7 - 1) / (int)uVar3);
      *(char *)(param_1 + 0xeb9f) = (char)((int)(uVar7 - 1) % (int)uVar3);
      *(bool *)(param_1 + 0xeba0) = (uVar11 & 0xffff) != 0;
    }
    else {
      if (param_2 == 1) {
        if (*(ushort *)(param_1 + 0xeb9c) < *(ushort *)(param_1 + 0xeb9a)) {
          sVar2 = *(ushort *)(param_1 + 0xeb9c) + 1;
        }
        else {
          sVar2 = 0;
        }
      }
      else {
        if (param_2 != 2) goto LAB_104be494;
        if (*(short *)(param_1 + 0xeb9c) == 0) {
          *(uint16_t *)(param_1 + 0xeb9c) = *(uint16_t *)(param_1 + 0xeb9a);
          goto LAB_104be494;
        }
        sVar2 = *(short *)(param_1 + 0xeb9c) + -1;
      }
      *(short *)(param_1 + 0xeb9c) = sVar2;
    }
  }
LAB_104be494:
  if (iVar12 != 0) {
    iVar8 = (uint)*(ushort *)(param_1 + 0xeb9c) * (uint)*(byte *)(param_1 + 0xeb98);
    uVar3 = cluster_map_find_first((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x874)));
    if (iVar8 != 0) {
      iVar8 = iVar8 + -3;
      if (2 < iVar8) {
        do {
          piVar9 = (int *)(param_1 + 0x874);
          iVar4 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar9), uVar3);
          iVar4 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar9), iVar4);
          uVar3 = cluster_map_find_next((ClusterMap *)(uintptr_t)(piVar9), iVar4);
          iVar8 = iVar8 + -3;
        } while (-1 < iVar8);
      }
      for (iVar8 = iVar8 + 2; -1 < iVar8; iVar8 = iVar8 + -1) {
        uVar3 = cluster_map_find_next((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x874)), uVar3);
      }
    }
    iVar8 = 0;
    if (*(char *)(param_1 + 0xeb98) != '\0') {
      iStack_10 = 0;
      do {
        puVar10 = (uint16_t *)(param_1 + 0xdf8c + iStack_10);
        *puVar10 = (short)uVar3;
        iVar4 = invoke_object_callback_with_lock(param_1,uVar3 & 0xffff,param_1 + 0x4a4);
        if (iVar4 != 0) {
          iVar4 = **(int **)(param_1 + 0x4a4);
          pcVar5 = (char *)(((vtbl_entry*)(iVar4))[2].fn)
                                     ((int)*(int **)(param_1 + 0x4a4) +
                                      (int)((vtbl_entry*)(iVar4))[2].adj);
          copy_bytes_with_offset(puVar10,pcVar5);
        }
        iVar8 = iVar8 + 1;
        iStack_10 = iStack_10 + 0xc;
      } while ((((int)uVar3 < 999) &&
               (uVar3 = cluster_map_find_next((ClusterMap *)(uintptr_t)((int *)(param_1 + 0x874)), uVar3), 0 < (int)uVar3)) &&
              (iVar8 < (int)(uint)*(byte *)(param_1 + 0xeb98)));
    }
    *(char *)(param_1 + 0xeb9e) = (char)iVar8;
  }
  return iVar12;
}

/* @k10d playback_catalog_clear_index_table @ 0x104be5b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on 12 fields of a struct and then zeroes several trailing bytes.
 * summary:
 *   Iterates three times, advancing by 0x30 each time, and calls zero_out_16_byte_buffer on
 *   four offsets (0, 0xc, 0x18, 0x24) within each 0x30 block starting at param_1+0xdf8c.
 *   After the loop it writes zero to a 4-byte region at param_1+0xeb8a and a single byte at
 *   param_1+0xeba0. The role of zero_out_16_byte_buffer is unknown, so the specific
 *   subsystem is not determinable.
 * @end */

void playback_catalog_clear_index_table(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 3;
  iVar1 = 0;
  do {
    iVar3 = param_1 + 0xdf8c;
    zero_out_16_byte_buffer((uint16_t *)(iVar3 + iVar1));
    zero_out_16_byte_buffer((uint16_t *)(iVar3 + iVar1 + 0xc));
    zero_out_16_byte_buffer((uint16_t *)(iVar3 + iVar1 + 0x18));
    zero_out_16_byte_buffer((uint16_t *)(iVar3 + iVar1 + 0x24));
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x30;
  } while (-1 < iVar2);
  *(uint16_t *)(param_1 + 0xeb8a) = 0;
  *(uint16_t *)(param_1 + 0xeb8c) = 0;
  *(uint8_t *)(param_1 + 0xeb8e) = 0;
  *(uint8_t *)(param_1 + 0xeb8f) = 0;
  *(uint8_t *)(param_1 + 0xeba0) = 0;
  return;
}

/* @k10d playback_catalog_queue_op_0 @ 0x104be61e
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag, computes a buffer address, and calls a dispatch function with the computed
 *   address and parameters.
 * summary:
 *   The function sets a byte at offset 0xfd98 in the object pointed to by param_1 to 1. It
 *   calls playback_catalog_select_entry to get a pointer, then calculates an address based on
 *   that pointer's contents and another field in the object, storing it at offset 0xfd94.
 *   Finally, it calls update_active_object_state with the object, a zero, the pointer from
 *   the first call, and the remaining parameters.
 * @end */

uint32_t playback_catalog_queue_op_0(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  uint32_t *puVar1;
  uint32_t *puVar2;
  uint32_t auStack_20[2];
  
  puVar2 = (uint32_t *)auStack_20;
  *(uint8_t *)(param_1 + 0xfd98) = 1;
  puVar1 = (uint32_t *)playback_catalog_select_entry(param_1,param_5);
  *(int *)(param_1 + 0xfd94) = param_1 + 0xebac + (puVar1[2] + *(int *)(param_1 + 0x8d0)) * 0x2fc;
  *puVar2 = param_3;
  puVar2[1] = param_4;
  /* stock returns this call's result (it is the last call; r4 untouched after it) */
  return update_active_object_state(param_1,0,puVar1,param_2,*puVar2);
}

/* @k10d playback_catalog_start_op_null @ 0x104be680
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a byte at offset 0xfd98 in a struct and calls a helper with the same arguments.
 * summary:
 *   The function writes zero to the byte at param_1 + 0xfd98, then calls
 *   configure_and_start_capture_session passing param_1, 0, param_2, param_3, and param_4.
 *   The role of the cleared flag and the helper's behavior are not determinable from the
 *   provided information.
 * @end */

void playback_catalog_start_op_null(int param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  *(uint8_t *)(param_1 + 0xfd98) = 0;
  configure_and_start_capture_session(param_1,0,param_2,param_3,param_4);
  return;
}

/* @k10d playback_catalog_queue_op_param @ 0x104be6aa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag, computes a buffer offset, and dispatches parameters to a handler.
 * summary:
 *   The function sets the byte at offset 0xfd98 in the object pointed to by param_1 to 1.
 *   It calls playback_catalog_select_entry to obtain a pointer, then calculates an integer
 *   value stored at offset 0xfd94 based on that pointer's third element and a value at
 *   offset 0x8d0. Finally, it calls update_active_object_state with the object, param_2,
 *   the pointer from the first call, param_3, and param_4.
 * @end */

uint32_t playback_catalog_queue_op_param(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5,
                 uint32_t param_6)

{
  uint32_t *puVar1;
  uint32_t *puVar2;
  uint32_t auStack_20[2];
  
  puVar2 = (uint32_t *)auStack_20;
  *(uint8_t *)(param_1 + 0xfd98) = 1;
  puVar1 = (uint32_t *)playback_catalog_select_entry(param_1,param_6);
  *(int *)(param_1 + 0xfd94) = param_1 + 0xebac + (puVar1[2] + *(int *)(param_1 + 0x8d0)) * 0x2fc;
  *puVar2 = param_4;
  puVar2[1] = param_5;
  /* stock returns this call's result (it is the last call; r4 untouched after it) */
  return update_active_object_state(param_1,param_2,puVar1,param_3,*puVar2);
}

/* @k10d playback_catalog_start_op_param @ 0x104be70e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a byte at offset 0xfd98 in a struct and calls a helper with the same five
 *   arguments.
 * summary:
 *   Writes zero to the byte at param_1 + 0xfd98, then invokes
 *   configure_and_start_capture_session passing param_1 through param_5 unchanged. The role
 *   of the cleared byte and the helper is not determinable from the available information.
 * @end */

void playback_catalog_start_op_param(int param_1,int param_2,uint32_t *param_3,uint32_t param_4,uint32_t param_5,uint32_t param_6)

{
  *(uint8_t *)(param_1 + 0xfd98) = 0;
  configure_and_start_capture_session(param_1,param_2,param_3,param_4,param_5);
  return;
}

/* @k10d playback_catalog_finish_op @ 0x104be730
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a byte at offset 0xfd98 in the object and calls one of two helpers based on
 *   whether it is zero.
 * summary:
 *   Reads the byte at param_1 + 0xfd98. If it is 0, calls
 *   init_object_with_two_helpers_104c0426; otherwise calls release_and_finalize_object. No
 *   other side effects are visible in this function. The callees are unnamed, so the
 *   specific subsystem role cannot be determined from this code alone.
 * @end */

void playback_catalog_finish_op(int param_1)
{
  if (*(char *)(param_1 + 0xfd98) == '\0') {
    init_object_with_two_helpers_104c0426((uint32_t)param_1);
  }
  else {
    release_and_finalize_object((uint32_t)param_1);
  }
  return;
}

/* @k10d playback_catalog_dispatch_mode_null @ 0x104be754
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes two arguments to configure_mode_state_and_dispatch with two zero arguments and
 *   returns its result.
 * summary:
 *   This is a thin wrapper that calls configure_mode_state_and_dispatch with param_1, 0, 0,
 *   and param_2, then returns the callee's return value unchanged. No other side effects or
 *   state modifications are visible in this function. The caller is
 *   poll_status_and_dispatch_event_104cbf40.
 * @end */

uint32_t playback_catalog_dispatch_mode_null(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = configure_mode_state_and_dispatch(param_1,(void *)0x0,0,param_2);
  return uVar1;
}

/* @k10d playback_catalog_dispatch_mode_param @ 0x104be768
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls configure_mode_state_and_dispatch with param_1, param_2, 1, and 0xffffffff,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   configure_mode_state_and_dispatch, appending the constant arguments 1 and 0xffffffff.
 *   It returns the callee's return value directly. No other side effects or globals are
 *   touched.
 * @end */

uint32_t playback_catalog_dispatch_mode_param(int param_1,void *param_2)

{
  uint32_t uVar1;
  
  uVar1 = configure_mode_state_and_dispatch(param_1,param_2,1,-1);
  return uVar1;
}

/* @k10d playback_catalog_process_entry_pair @ 0x104be77c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes its single integer argument to process_entry_pair_and_dispatch and returns the
 *   result unchanged.
 * summary:
 *   A one-line trampoline that forwards param_1 to process_entry_pair_and_dispatch and
 *   returns the callee's value in r4. No local state, no side effects beyond the callee.
 *   The caller is poll_status_and_dispatch_event_104cbf40.
 * @end */

uint32_t playback_catalog_process_entry_pair(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = process_entry_pair_and_dispatch(param_1);
  return uVar1;
}

/* @k10d playback_catalog_dispatch_state_null @ 0x104be78a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Wraps a call to configure_state_block_and_dispatch by passing param_1 and param_2 with
 *   two zero arguments in between.
 * summary:
 *   The function takes two parameters and forwards them to
 *   configure_state_block_and_dispatch, inserting 0 as the second and fourth arguments. It
 *   returns the result of that call directly. No other operations or side effects are
 *   visible.
 * @end */

uint32_t playback_catalog_dispatch_state_null(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = configure_state_block_and_dispatch(param_1,(void *)0x0,param_2,0);
  return uVar1;
}

/* @k10d playback_catalog_dispatch_state_param @ 0x104be79e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes configure_state_block_and_dispatch and returns its result unchanged.
 * summary:
 *   This is a one-line wrapper that calls the single callee
 *   configure_state_block_and_dispatch and returns its 32-bit value. No arguments are
 *   passed and no other side effects are visible in the pseudocode. The caller at
 *   0x104cc064 uses this function as an opaque accessor or operation.
 * @end */

uint32_t playback_catalog_dispatch_state_param(int r4_in,void *r5_in,int r6_in)

{
  uint32_t uVar1;
  
  uVar1 = configure_state_block_and_dispatch(r4_in,r5_in,r6_in,1);
  return uVar1;
}

/* @k10d playback_catalog_update_array_flags @ 0x104be7ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls update_array_flags_via_virtual_call and returns its result unchanged.
 * summary:
 *   This function is a one-line wrapper that invokes update_array_flags_via_virtual_call
 *   with no arguments and returns the value in r4. No other operations, side effects, or
 *   state modifications are visible in the pseudocode. The caller at 0x104cc064 uses this
 *   wrapper to obtain the return value of update_array_flags_via_virtual_call.
 * @end */

uint32_t playback_catalog_update_array_flags(uint32_t param_1)

{
  uint32_t uVar1;
  
  uVar1 = update_array_flags_via_virtual_call(param_1);
  return uVar1;
}

/* @k10d playback_catalog_init_evt_ctx_null @ 0x104be7bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its three arguments to init_event_handler_context, forcing the second argument
 *   to zero.
 * summary:
 *   This is a thin wrapper that calls init_event_handler_context with param_1, a constant
 *   0, param_2, and param_3. No other logic, state changes, or side effects are visible in
 *   this function itself. The specific role of the underlying operation is unknown because
 *   the callee is not named.
 * @end */

void playback_catalog_init_evt_ctx_null(int param_1,uint param_2,int *param_3)

{
  init_event_handler_context(param_1,0,param_2,param_3);
  return;
}

/* @k10d playback_catalog_init_evt_ctx @ 0x104be7d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes four incoming register arguments to a single callee and returns its result.
 * summary:
 *   The function is a thin trampoline that forwards in_r4, in_r5, in_r6, and in_r7 to
 *   init_event_handler_context and returns the callee's r4 value. No local computation,
 *   memory access, or branching is performed. The caller at 0x104cc18c invokes this
 *   wrapper, but the callee's role is unknown, so no camera subsystem can be inferred.
 * @end */

uint32_t playback_catalog_init_evt_ctx(int r4_in,int r5_in,uint r6_in,int *r7_in)

{
  return init_event_handler_context(r4_in,r5_in,r6_in,r7_in);
}

/* @k10d playback_catalog_reset_and_check @ 0x104be7e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object via three helper calls and returns a status based on a flag byte.
 * summary:
 *   Calls playback_catalog_clear_cache_table, then initialize_three_block_struct with a pointer
 *   calculated from param_1 and an offset stored at param_1+0x8d0. Calls
 *   playback_catalog_scan_media_entries with param_1, 0, and -1. If the byte at param_1+0xeba2 is
 *   zero, returns 1; otherwise calls playback_catalog_bind_slot with param_1 and two 16-bit
 *   values from param_1+0xeba4 and returns its result.
 * @end */

uint32_t playback_catalog_reset_and_check(int param_1)

{
  uint32_t uVar1;
  
  playback_catalog_clear_cache_table((uint32_t)param_1);
  initialize_three_block_struct((uint16_t *)(param_1 + 0x15e4 + *(int *)(param_1 + 0x8d0) * 0xb34));
  playback_catalog_scan_media_entries(param_1,0,0xffffffff);
  if (*(char *)(param_1 + 0xeba2) == '\0') {
    uVar1 = 1;
  }
  else {
    uVar1 = playback_catalog_bind_slot(param_1,*(uint16_t *)(param_1 + 0xeba4),*(uint16_t *)(param_1 + 0xeba6)
                        );
  }
  return uVar1;
}

/* @k10d playback_catalog_init_params_null @ 0x104be840
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards three parameters to init_object_with_params_104c0a34, forcing the second
 *   argument to zero.
 * summary:
 *   The function is a thin wrapper that calls init_object_with_params_104c0a34 with
 *   param_1, a constant 0, param_2, and param_3. No other operations or side effects are
 *   visible in this function itself.
 * @end */

void playback_catalog_init_params_null(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  init_object_with_params_104c0a34(param_1,0,param_2,param_3);
  return;
}

/* @k10d playback_catalog_init_params @ 0x104be856
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to init_object_with_params_104c0a34 with no
 *   arguments and no local state manipulation. It acts as a thin wrapper or thunk around
 *   the callee. No side effects are visible beyond whatever the callee performs.
 * @end */

void playback_catalog_init_params(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)
{
  init_object_with_params_104c0a34((uint32_t)param_x0,(void *)(uint32_t)param_x1,(uint32_t)param_x2,(uint32_t)param_x3);
  return;
}

/* @k10d playback_catalog_init_entry_array @ 0x104be864
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of entries, calling a virtual method to initialize specific
 *   fields in each entry.
 * summary:
 *   The function loops through a count of entries stored at param_1 + 0xeb8e. For each
 *   entry, it calls write_two_words_to_struct_104c1ff4 and invoke_callback_and_check_flag.
 *   It then iterates over 5 sub-fields (indices 0-4) of the current entry, using
 *   read_byte_at_offset_1051ed64 to check validity and find_first_active_entry to get a
 *   pointer. If valid, it invokes a virtual method (slot 2) on an object at param_1 + 0x48
 *   and stores the result in the sub-field's offset 0x28. Finally, it calls
 *   update_array_flags_via_virtual_call if the loop completed successfully.
 * @end */

/* WARNING: Instruction at (ram,0x104be8c8) overlaps instruction at (ram,0x104be8c6)
    */

int playback_catalog_init_entry_array(int param_1)

{
  char cVar2;
  int iVar1;
  uint8_t uVar3;
  int iVar4;
  int iVar5;
  void *pvVar6;
  uint16_t *puVar7;
  int iVar8;
  int iStack_18;
  uint uStack_10;
  int iStack_c;
  
  iStack_c = 1;
  uStack_10 = 0;
  if (*(char *)(param_1 + 0xeb8e) != '\0') {
    do {
      puVar7 = (uint16_t *)(param_1 + 0x2c4c + uStack_10 * 0xb34);
      write_two_words_to_struct_104c1ff4(param_1,*puVar7,puVar7[1]);
      iStack_c = invoke_callback_and_check_flag(param_1,param_1 + 0x48);
      if (iStack_c == 0) {
        return 0;
      }
      iVar5 = 0;
      iStack_18 = 1;
      iVar4 = 5;
      do {
        iVar1 = iVar4;
        if (*(char *)(param_1 + 0x1e) != '\0') {
          iVar1 = iVar5;
        }
        pvVar6 = (void *)(param_1 + 0x2c4c + uStack_10 * 0xb34);
        cVar2 = read_byte_at_offset_1051ed64(pvVar6,iVar1);
        if (cVar2 != '\0') {
          iVar1 = find_first_active_entry((int)pvVar6,iVar1);
          iVar8 = **(int **)(param_1 + 0x48);
          uVar3 = (((vtbl_entry*)(iVar8))[2].fn)
                            ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar8))[2].adj);
          *(uint8_t *)(iVar1 + 0x28) = uVar3;
        }
        iVar1 = iVar5 + 1;
        if (*(char *)(param_1 + 0x1e) == '\0') {
          iVar1 = iVar4 + -1;
        }
        cVar2 = read_byte_at_offset_1051ed64(pvVar6,iVar1);
        if (cVar2 != '\0') {
          iVar1 = find_first_active_entry((int)pvVar6,iVar1);
          iVar8 = **(int **)(param_1 + 0x48);
          uVar3 = (((vtbl_entry*)(iVar8))[2].fn)
                            ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar8))[2].adj);
          *(uint8_t *)(iVar1 + 0x28) = uVar3;
        }
        iVar1 = iVar5 + 2;
        if (*(char *)(param_1 + 0x1e) == '\0') {
          iVar1 = iVar4 + -2;
        }
        cVar2 = read_byte_at_offset_1051ed64(pvVar6,iVar1);
        if (cVar2 != '\0') {
          iVar1 = find_first_active_entry((int)pvVar6,iVar1);
          iVar8 = **(int **)(param_1 + 0x48);
          uVar3 = (((vtbl_entry*)(iVar8))[2].fn)
                            ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar8))[2].adj);
          *(uint8_t *)(iVar1 + 0x28) = uVar3;
        }
        iVar5 = iVar5 + 3;
        iVar4 = iVar4 + -3;
        iStack_18 = iStack_18 + -1;
      } while (-1 < iStack_18);
      uStack_10 = uStack_10 + 1 & 0xff;
    } while (uStack_10 < *(byte *)(param_1 + 0xeb8e));
  }
  if (iStack_c != 0) {
    iStack_c = update_array_flags_via_virtual_call(param_1);
  }
  return iStack_c;
}

/* @k10d playback_catalog_dispatch_params_null @ 0x104bea0a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Forwards its four arguments to init_object_with_params_and_dispatch with a fixed second
 *   argument of 0 and a trailing null byte.
 * summary:
 *   This is a thin wrapper that calls init_object_with_params_and_dispatch, passing param_1
 *   as the first argument, 0 as the second, the upper two bytes of param_2 as the third,
 *   the lower byte of param_3 as the fourth, param_4 as the fifth, and 0 as the sixth. It
 *   returns the callee's result directly. The specific role of
 *   init_object_with_params_and_dispatch is unknown, so the wrapper's behavior is described
 *   mechanically.
 * @end */

uint32_t playback_catalog_dispatch_params_null(int param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  uint32_t uVar1;
  
  uVar1 = init_object_with_params_and_dispatch(param_1,0,((uint16_t)param_2),(uint8_t)param_3,param_4,'\0');
  return uVar1;
}

/* @k10d playback_catalog_dispatch_params @ 0x104bea30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Forwards its incoming arguments to init_object_with_params_and_dispatch, appending a
 *   constant 0x01 as the final parameter.
 * summary:
 *   This is a thin wrapper that takes the values in r4-r7 and the first stack byte and
 *   passes them to init_object_with_params_and_dispatch, adding a hardcoded 0x01 as the
 *   sixth argument. It returns the callee's result unchanged. The role of
 *   init_object_with_params_and_dispatch is unknown, so the subsystem cannot be determined.
 * @end */

uint32_t playback_catalog_dispatch_params(int r4_in,int r5_in,uint16_t r6_in,uint8_t r7_in,uint8_t param_5)

{
  uint32_t uVar1;
  
  uVar1 = init_object_with_params_and_dispatch(r4_in,r5_in,r6_in,r7_in,param_5,'\x01');
  return uVar1;
}

/* @k10d playback_catalog_copy_three_byte_state @ 0x104bea4e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Calls copy_three_byte_state_to_array and returns its result unchanged.
 * summary:
 *   A one-line wrapper that invokes copy_three_byte_state_to_array with no arguments and
 *   returns the 32-bit value in r4. No local state is modified and no other side effects
 *   are visible in this function.
 * @end */

uint32_t playback_catalog_copy_three_byte_state(uint32_t param_1)

{
  uint32_t uVar1;
  
  uVar1 = copy_three_byte_state_to_array(param_1);
  return uVar1;
}

/* @k10d playback_catalog_clear_busy_flag @ 0x104bea5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * @end */

void playback_catalog_clear_busy_flag(int param_1)

{
  *(uint8_t *)(param_1 + 0x1d) = 0;
  return;
}

/* @k10d playback_catalog_set_busy_flag @ 0x104bea64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 225_ae_settings_init (address-natural: after playback_catalog_clear_busy_flag 0x104bea5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void playback_catalog_set_busy_flag(int param_1)

{
  *(uint8_t *)(param_1 + 0x1d) = 1;
  return;
}

/* @k10d playback_catalog_read_buffered_entries @ 0x104bea6c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Iterates through up to 6 data entries, validating and processing them if a status flag
 *   is set.
 * summary:
 *   Checks a status via init_buffer_with_size_0x10000. If active, it loops up to 6 times,
 *   using read_byte_at_offset_1051ed64 to validate an entry index (defaulting to 5 if a
 *   flag at param_1+0x1e is clear). Valid entries are processed by
 *   apply_param_state_to_object, with a pointer calculated based on the entry index and a
 *   value at param_1+0x8d0. Calls invoke_virtual_slot_two_104bf5b6 upon completion.
 * @end */

int playback_catalog_read_buffered_entries(int param_1,uint32_t param_2)

{
  int iVar1;
  char cVar3;
  int iVar2;
  int iStack_18;
  int iStack_10;
  
  iVar1 = init_buffer_with_size_0x10000((uint32_t)param_1);
  if (iVar1 == 0) {
    *(uint8_t *)(param_1 + 0x30) = 1;
    iStack_10 = 0;
  }
  else {
    *(uint8_t *)(param_1 + 0x30) = 0;
    store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
    iStack_10 = 0;
    iVar1 = 0;
    iStack_18 = 5;
    do {
      iVar2 = iVar1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar2 = iStack_18;
      }
      cVar3 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118),iVar2);
      if (cVar3 != '\0') {
        *(int *)(param_1 + 0xfd94) =
             param_1 + 0xebac + *(int *)(param_1 + 0x8d0) * 0x2fc + iVar2 * 0x2fc;
        iVar2 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118,iVar2);
        iStack_10 = apply_param_state_to_object((int)(param_1),(uint32_t)(param_2),(uint32_t *)(iVar2));
        if (iStack_10 == 0) break;
      }
      iVar1 = iVar1 + 1;
      iStack_18 = iStack_18 + -1;
    } while (iVar1 < 6);
    invoke_virtual_slot_two_104bf5b6(param_1);
  }
  return iStack_10;
}

/* @k10d playback_catalog_query_state_and_flag @ 0x104beb46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * @end */

bool playback_catalog_query_state_and_flag(int param_1, uint32_t *param_2, uint8_t *param_3, uint32_t param_x3, uint32_t param_5)

{
  uint8_t uVar1;
  bool bVar3;
  uint32_t uVar2;
  
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  bVar3 = invoke_virtual_callback_on_object_104bff0c(param_1,(char *)(param_1 + 0x4dc));
  if (bVar3) {
    uVar2 = combine_two_helper_results((char *)(param_1 + 0x4dc),param_x3,param_5);
    *param_2 = uVar2;
    if (*(char *)(param_1 + 0x4e8) == '\0') {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    *param_2 = 0;
    uVar1 = 0;
  }
  *param_3 = uVar1;
  return bVar3;
}

/* @k10d playback_catalog_load_image_metadata @ 0x104bebac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Initializes a capture context structure with mode-specific parameters and refreshes
 *   working settings.
 * summary:
 *   The function checks a state flag via init_buffer_with_size_0x10000 and initializes a
 *   large object (param_1) if active. It copies settings from a master block using
 *   settings_refresh_working_copy and populates fields at offsets 0x51c-0x524 based on a
 *   switch statement on param_2 (likely exposure mode or capture type). It sets up pointers
 *   for subsequent processing and calls playback_catalog_bind_slot to finalize the
 *   configuration.
 * @end */

uint32_t
playback_catalog_load_image_metadata(int param_1,uint32_t param_2,int param_3,uint32_t param_4,int param_5,
            uint32_t param_6,uint32_t param_7,uint32_t param_8)

{
  uint16_t uVar1;
  uint16_t uVar2;
  int iVar3;
  int iVar4;
  cls_105aadf4 *pcVar5;
  uint32_t uVar6;
  
  iVar3 = init_buffer_with_size_0x10000(param_1);
  if (iVar3 == 0) {
    *(uint8_t *)(param_1 + 0x30) = 1;
    return 0;
  }
  *(uint8_t *)(param_1 + 0x30) = 0;
  playback_catalog_clear_cached_entries(param_1);
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  *(uint32_t *)(param_1 + 0x23c) = *(uint32_t *)(param_1 + 0x34);
  uVar1 = *(uint16_t *)(param_5 + 4);
  uVar2 = *(uint16_t *)(param_5 + 6);
  write_two_words_to_struct_104c1ff4(param_1,uVar1,uVar2);
  if ((uint16_t *)(param_1 + 0x238) != (uint16_t *)(param_1 + 0x44)) {
    *(uint16_t *)(param_1 + 0x238) = *(uint16_t *)(param_1 + 0x44);
    *(uint16_t *)(param_1 + 0x23a) = *(uint16_t *)(param_1 + 0x46);
  }
  uVar6 = *(uint32_t *)(param_5 + 8);
  *(uint32_t *)(param_1 + 0x3c) = uVar6;
  *(uint32_t *)(param_1 + 0x234) = uVar6;
  iVar3 = invoke_object_method_and_check_flag_104bf71e(param_1,param_1 + 0x230);
  if (iVar3 == 0) {
    iVar3 = 0;
    goto code_r0x104bee14;
  }
  iVar3 = camera_settings_mgr_get_instance();
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(iVar3 + 0x14)));
  iVar3 = camera_settings_mgr_get_instance();
  camera_settings_store_copy_working_copy((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(iVar3 + 0x14)),param_1 + 0x528);
  iVar3 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)), (uint16_t *)(param_1 + 0x86c));
  pcVar5 = (cls_105aadf4 *)(param_1 + 0x350);
  dcf_file_info_reset((DcfFileInfo *)pcVar5);
  *(int *)(param_1 + 0x470) = param_1 + 0x528;
  copy_eight_bytes_1045c584((uint16_t *)(param_1 + 0x474),(uint16_t *)(param_1 + 0x86c));
  *(uint32_t *)(param_1 + 0x35c) = *(uint32_t *)(param_1 + 0x34);
  iVar3 = read_struct_field_at_index_104c2890((void *)param_5,6);
  *(uint *)(param_1 + 0x354) = (uint)(iVar3 != 1);
  iVar4 = invoke_object_method_and_check_flag_104bf6b6((int)(param_1),(uint32_t)(pcVar5));
  *(uint32_t *)(param_1 + 0x51c) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x520) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x524) = 0;
  iVar3 = 0;
  if (iVar4 == 0) goto LAB_104bee08;
  switch(param_2) {
  case 0:
    *(uint32_t *)(param_1 + 0x51c) = 0;
    if (param_3 != 0) {
      if (param_3 == 1) {
        *(uint32_t *)(param_1 + 0x520) = 0;
      }
      else if (param_3 == 2) {
        *(uint32_t *)(param_1 + 0x520) = 2;
      }
      else if (param_3 == 3) {
        *(uint32_t *)(param_1 + 0x520) = 1;
      }
    }
    goto LAB_104bedc2;
  case 1:
    uVar6 = 1;
    break;
  case 2:
    uVar6 = 2;
    *(uint32_t *)(param_1 + 0x51c) = 2;
    switch(param_3) {
    case 0:
      *(uint32_t *)(param_1 + 0x520) = 0;
      goto LAB_104beda6;
    case 1:
      break;
    case 2:
      uVar6 = 1;
      break;
    case 3:
      uVar6 = 3;
      break;
    case 4:
      uVar6 = 4;
      break;
    case 5:
      uVar6 = 5;
      break;
    default:
      goto LAB_104beda6;
    }
    *(uint32_t *)(param_1 + 0x520) = uVar6;
LAB_104beda6:
    *(uint32_t *)(param_1 + 0x524) = param_4;
    goto LAB_104bedc2;
  case 3:
    uVar6 = 4;
    break;
  case 4:
    uVar6 = 3;
    break;
  case 5:
    uVar6 = 5;
    break;
  default:
    goto LAB_104bedc2;
  }
  *(uint32_t *)(param_1 + 0x51c) = uVar6;
  *(int *)(param_1 + 0x524) = param_3;
LAB_104bedc2:
  *(int *)(param_1 + 0x4f4) = param_1 + 0x230;
  *(cls_105aadf4 **)(param_1 + 0x4f8) = pcVar5;
  *(uint32_t *)(param_1 + 0x50c) = param_8;
  *(uint32_t *)(param_1 + 0x508) = param_7;
  *(uint32_t *)(param_1 + 0x504) = param_6;
  *(uint32_t *)(param_1 + 0x4fc) = *(uint32_t *)(param_1 + 0x8c4);
  *(uint32_t *)(param_1 + 0x500) = *(uint32_t *)(param_1 + 0x8c8);
  iVar3 = invoke_object_callback_and_check_flag(param_1,param_1 + 0x4f0);
  invoke_virtual_method_on_object_104bf786((int)(param_1),(uint32_t)(pcVar5));
LAB_104bee08:
  invoke_virtual_method_on_object_104bf7ee(param_1,param_1 + 0x230);
code_r0x104bee14:
  invoke_virtual_slot_two_104bf5b6(param_1);
  uVar6 = 0;
  if (iVar3 != 0) {
    initialize_three_block_struct((uint16_t *)(param_1 + 0x15e4 + *(int *)(param_1 + 0x8d0) * 0xb34));
    playback_catalog_scan_media_entries(param_1,0,0xffffffff);
    uVar6 = playback_catalog_bind_slot(param_1,uVar1,uVar2);
  }
  return uVar6;
}

/* @k10d playback_catalog_query_media_slot5 @ 0x104bee64
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on an object referenced at offset 0x488 of the input
 *   structure.
 * summary:
 *   The function retrieves a pointer from param_1 + 0x488, then uses the Cfront virtual
 *   call idiom to invoke virtual slot 5 (offset 0x34) of that object. It applies the this-
 *   adjustment found at offset 0x30 of the vtable to the object pointer before the call.
 *   The return value of the virtual method is passed back to the caller. No specific camera
 *   subsystem behavior is evident from the pseudocode alone.
 * @end */

uint32_t playback_catalog_query_media_slot5(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x488);
  uVar1 = (((vtbl_entry*)(iVar2))[6].fn)
                    ((int)*(int **)(param_1 + 0x488) + (int)((vtbl_entry*)(iVar2))[6].adj,param_2);
  return uVar1;
}

/* @k10d playback_catalog_read_entry_exif @ 0x104bee82
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Validates a buffer entry, initializes state if new, and dispatches processing via a
 *   helper.
 * summary:
 *   The function first checks a status via init_buffer_with_size_0x10000. If active, it
 *   retrieves a pointer via playback_catalog_select_entry and calculates an offset into a large
 *   array (stride 0x2fc) to find a specific entry. It compares fields at this entry against
 *   the retrieved pointer; if they match, it calls copy_struct_fields_to_offset_104c22d4.
 *   If they do not match, it initializes several fields in the object (param_1) using
 *   values from the pointer and calls invoke_object_method_and_check_flag_104bf71e.
 *   Finally, it calls invoke_object_method_and_check_flag_104bf9c0 with a pointer to either
 *   the matched entry or the initialized state, and cleans up with
 *   invoke_virtual_slot_two_104bf5b6.
 * @end */

bool playback_catalog_read_entry_exif(int param_1,int param_2,uint32_t param_3)

{
  bool bVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t *puVar4;
  char *pcVar5;
  int iVar6;
  int *piVar7;
  bool bVar8;
  
  iVar3 = init_buffer_with_size_0x10000((uint32_t)param_1);
  if (iVar3 == 0) {
    *(uint8_t *)(param_1 + 0x30) = 1;
    bVar8 = false;
  }
  else {
    *(uint8_t *)(param_1 + 0x30) = 0;
    puVar4 = (uint32_t *)playback_catalog_select_entry(param_1,param_3);
    pcVar5 = (char *)(param_1 + 0xebac + (puVar4[2] + *(int *)(param_1 + 0x8d0)) * 0x2fc);
    *(char **)(param_1 + 0xfd94) = pcVar5;
    bVar1 = false;
    if ((((*pcVar5 != '\0') && (*(short *)(pcVar5 + 8) == *(short *)(puVar4 + 1))) &&
        (*(short *)(pcVar5 + 10) == *(short *)((int)puVar4 + 6))) &&
       (*(int *)(pcVar5 + 0xc) == (int)puVar4[2])) {
      bVar1 = true;
    }
    if (bVar1) {
      iVar3 = copy_struct_fields_to_offset_104c22d4(pcVar5);
    }
    else {
      playback_catalog_clear_cached_entries(param_1);
      store_value_at_two_offsets(param_1,*puVar4);
      write_two_words_to_struct_104c1ff4(param_1,*(uint16_t *)(puVar4 + 1),*(uint16_t *)((int)puVar4 + 6));
      *(uint32_t *)(param_1 + 0x3c) = puVar4[2];
      *(uint32_t *)(param_1 + 0x23c) = *(uint32_t *)(param_1 + 0x34);
      if ((uint16_t *)(param_1 + 0x238) != (uint16_t *)(param_1 + 0x44)) {
        *(uint16_t *)(param_1 + 0x238) = *(uint16_t *)(param_1 + 0x44);
        *(uint16_t *)(param_1 + 0x23a) = *(uint16_t *)(param_1 + 0x46);
      }
      *(uint32_t *)(param_1 + 0x234) = *(uint32_t *)(param_1 + 0x3c);
      iVar6 = invoke_object_method_and_check_flag_104bf71e(param_1,param_1 + 0x230);
      iVar3 = 0;
      if (iVar6 != 0) {
        iVar3 = param_1 + 0x230;
      }
    }
    bVar8 = false;
    if (iVar3 != 0) {
      if (bVar1) {
        iVar3 = *(int *)(param_1 + 0xfd94);
        uVar2 = *(uint32_t *)(param_1 + 0x8c8);
        *(uint32_t *)(iVar3 + 0x2f0) = *(uint32_t *)(param_1 + 0x8c4);
        *(uint32_t *)(iVar3 + 0x2f4) = uVar2;
        *(uint32_t *)(param_1 + 0x40) = 0xfffffffe;
        *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0x10) = 0xfffffffe;
        piVar7 = (int *)copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94));
        piVar7[0x6c] = param_2;
      }
      else {
        *(uint32_t *)(param_1 + 0x40) = 0xfffffffe;
        piVar7 = (int *)(param_1 + 0x74);
        *piVar7 = param_1 + 0x230;
        *(uint32_t *)(param_1 + 0x78) = *(uint32_t *)(param_1 + 0x40);
        *(uint32_t *)(param_1 + 0x80) = *(uint32_t *)(param_1 + 0x8c4);
        *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x8c8);
        *(int *)(param_1 + 0x224) = param_2;
      }
      bVar8 = invoke_object_method_and_check_flag_104bf9c0(param_1,piVar7);
      if (!bVar1) {
        invoke_virtual_method_on_object_104bf7ee(param_1,param_1 + 0x230);
      }
    }
    invoke_virtual_slot_two_104bf5b6(param_1);
  }
  return bVar8;
}

/* @k10d playback_catalog_new @ 0x104bf02c
 * name: verified (structural evidence: heap_alloc(0xfd9c) when NULL; stores vtable 0x105b93b8; returns param_1)
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b93b8 (vtable 0x105b93b8, 0xfd9c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xfd9c) when NULL; stores vtable 0x105b93b8; returns param_1
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t * playback_catalog_new(uint32_t *param_1)

{
  int iVar1;
  uint8_t *puVar2;
  uint8_t *puVar3;
  uint8_t auStack_3c [16];
  
  puVar2 = auStack_3c;
  puVar3 = auStack_3c;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xfd9c), puVar3 = puVar2, param_1 != (uint32_t *)0x0)) {
    cls_1059e478_new(param_1);
    *param_1 = 0x105b93b8/*ROM*/;
    cls_1059e288_new((cls_1059e288 *)(param_1 + 1));
    *(uint8_t *)(param_1 + 7) = 0;
    *(uint8_t *)((int)param_1 + 0x1d) = 0;
    *(uint8_t *)((int)param_1 + 0x1e) = 1;
    cls_105a2af8_new((cls_105a2af8 *)(param_1 + 8));
    param_1[10] = 0;
    param_1[0xb] = 0;
    *(uint8_t *)(param_1 + 0xc) = 0;
    param_1[0xd] = 0xffffffff;
    param_1[0xe] = 0;
    param_1[0xf] = 0xffffffff;
    param_1[0x10] = 4;
    *(uint16_t *)(param_1 + 0x11) = 0;
    *(uint16_t *)((int)param_1 + 0x46) = 0;
    param_1[0x12] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)(param_1 + 0x13)));
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(param_1 + 0x1b));
    exif_image_rec_new((ExifImageRecord *)(uintptr_t)((cls_105b572c *)(param_1 + 0x1d)));
    param_1[0x8b] = 0;
    fat_dev_ctx_new((FatDevCtx *)(uintptr_t)((cls_105aae7c *)(param_1 + 0x8c)));
    dcf_file_info_new((DcfFileInfo *)(param_1 + 0xd4));
    param_1[0x120] = 0;
    param_1[0x121] = 0;
    param_1[0x122] = 0;
    fat_geom_req_new((FatGeomReq *)(uintptr_t)(param_1 + 0x123));
    param_1[0x129] = 0;
    fat_dirent_pos_new((FatDirentPos *)(uintptr_t)((uint16_t *)(param_1 + 0x12a)));
    cls_105d67cc_new((cls_105d67cc *)(param_1 + 299));
    alloc_and_init_small_object(param_1 + 0x137);
    cls_105b9a6c_new((cls_105b9a6c *)(param_1 + 0x13c));
    initialize_lens_update_object(param_1 + 0x14a,0x344);
    puVar3[3] = 0;
    puVar3[7] = 0;
    puVar3[0xb] = 0;
    puVar3[0xf] = 0;
    alloc_and_init_small_struct_1045c524((uint16_t *)(param_1 + 0x21b),(uint)_DAT_105a5c18/*ROM*/,1,1,puVar3[3],puVar3[7],
                 puVar3[0xb],puVar3[0xf]);
    cluster_map2_new((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x21d)));
    *(uint8_t *)(param_1 + 0x223) = 0;
    cluster_map2_new((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)(param_1 + 0x224)));
    *(uint8_t *)(param_1 + 0x22a) = 0;
    aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)(param_1 + 0x22b)));
    param_1[0x231] = 0;
    param_1[0x232] = 0;
    param_1[0x233] = 0xffffffff;
    param_1[0x234] = 0xffffffff;
    alloc_and_zero_struct_1051ec28((uint16_t *)(param_1 + 0x235));
    cls_105b9400_new((cls_105b9400 *)(param_1 + 0x502));
    get_lens_fw_update_status((char *)param_1 + 0x15e4, 1, 0xb34, (vec_ctor_fn)alloc_and_zero_struct_1051ec28);
    get_lens_fw_update_status((char *)param_1 + 0x2118, 1, 0xb34, (vec_ctor_fn)alloc_and_zero_struct_1051ec28);
    get_lens_fw_update_status((char *)param_1 + 0x2c4c, 0x10, 0xb34, (vec_ctor_fn)alloc_and_zero_struct_1051ec28);
    get_lens_fw_update_status((char *)param_1 + 0xdf8c, 0x10, 0xc, (vec_ctor_fn)alloc_and_zero_twelve_bytes_1051ef2e);
    get_lens_fw_update_status((char *)param_1 + 0xe04c, 1, 0xb34, (vec_ctor_fn)alloc_and_zero_struct_1051ec28);
    *(uint16_t *)(param_1 + 0x3ae0) = 0;
    *(uint16_t *)((int)param_1 + 0xeb82) = 0;
    *(uint16_t *)(param_1 + 0x3ae1) = 0;
    *(uint16_t *)((int)param_1 + 0xeb86) = 0;
    *(uint8_t *)(param_1 + 0x3ae2) = 0;
    *(uint16_t *)((int)param_1 + 0xeb8a) = 0;
    *(uint16_t *)(param_1 + 0x3ae3) = 0;
    *(uint8_t *)((int)param_1 + 0xeb8e) = 0;
    *(uint8_t *)((int)param_1 + 0xeb8f) = 0;
    *(uint8_t *)(param_1 + 0x3ae4) = 0;
    *(uint8_t *)((int)param_1 + 0xeb91) = 0;
    *(uint16_t *)((int)param_1 + 0xeb92) = 0;
    *(uint16_t *)(param_1 + 0x3ae5) = 0;
    *(uint16_t *)((int)param_1 + 0xeb96) = 0;
    *(uint8_t *)(param_1 + 0x3ae6) = 0;
    *(uint16_t *)((int)param_1 + 0xeb9a) = 0;
    *(uint16_t *)(param_1 + 0x3ae7) = 0;
    *(uint8_t *)((int)param_1 + 0xeb9e) = 0;
    *(uint8_t *)((int)param_1 + 0xeb9f) = 0;
    *(uint8_t *)(param_1 + 0x3ae8) = 1;
    *(uint8_t *)((int)param_1 + 0xeba1) = 0;
    *(uint8_t *)((int)param_1 + 0xeba2) = 0;
    *(uint16_t *)(param_1 + 0x3ae9) = 0;
    *(uint16_t *)((int)param_1 + 0xeba6) = 0;
    param_1[0x3aea] = 0;
    get_lens_fw_update_status((char *)param_1 + 0xebac, 6, 0x2fc, (vec_ctor_fn)init_0x2fc_struct_with_two_objects);
    param_1[0x3f65] = 0;
    *(uint8_t *)(param_1 + 0x3f66) = 0;
    *(uint8_t *)((int)param_1 + 0xfd99) = 0;
    wait_flg_obj(param_1 + 8,0);
    iVar1 = media_root_mgr_get_instance();
    param_1[0x120] = *(uint32_t *)(iVar1 + 4);
    iVar1 = media_root_mgr_get_instance();
    param_1[0x122] = *(uint32_t *)(iVar1 + 8);
    iVar1 = media_root_mgr_get_instance();
    param_1[0x121] = *(uint32_t *)(iVar1 + 0xc);
    forward_three_args_to_helper_10459edc(param_1 + 2,1,1);
  }
  return param_1;
}

/* @k10d playback_catalog_delete @ 0x104bf37c
 * name: verified (structural evidence: stores vtable 0x105b93b8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b93b8 (vtable 0x105b93b8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b93b8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Instruction at (ram,0x104bf390) overlaps instruction at (ram,0x104bf38e)
    */

void playback_catalog_delete(cls_105b93b8 *param_1, uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_1c[2];
  
  puVar1 = &auStack_1c[0];
  if (param_1 != (cls_105b93b8 *)0x0) {
    param_1->field_0x0 = 0x105b93b8/*ROM*/;
    auStack_1c[0] = 0;
    auStack_1c[1] = 0;
    lens_fw_update_teardown(0xebac + (uint32_t)param_1,0x6,0x2fc,(void *)delete_object_with_two_members,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xe04c + (uint32_t)param_1,0x1,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xdf8c + (uint32_t)param_1,0x10,0xc,(void *)free_heap_if_flag_set_1051ef6c,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x2c4c + (uint32_t)param_1,0x10,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x2118 + (uint32_t)param_1,0x1,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x15e4 + (uint32_t)param_1,0x1,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    cls_105b9400_delete((cls_105b9400 *)((char *)param_1 + 0x1408), 2);
    free_heap_if_flagged_1051ec9e(((char *)param_1 + 0x8d4),2);
    aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)((char *)param_1 + 0x8ac)), 2);
    cluster_map2_delete((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)((char *)param_1 + 0x890)), 2);
    cluster_map2_delete((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)((char *)param_1 + 0x874)), 2);
    free_heap_if_flag_set_1045c56c(((char *)param_1 + 0x86c),2);
    cls_105b9a6c_delete((cls_105b9a6c *)((char *)param_1 + 0x4f0), 2);
    destroy_and_maybe_free_object(((char *)param_1 + 0x4dc),2);
    cls_105d67cc_delete((cls_105d67cc *)((char *)param_1 + 0x4ac), 2);
    fat_dirent_pos_delete((FatDirentPos *)(uintptr_t)(((char *)param_1 + 0x4a8)), 2);
    fat_geom_req_delete((FatGeomReq *)(uintptr_t)(((char *)param_1 + 0x48c)), 2);
    dcf_file_info_delete((DcfFileInfo *)((char *)param_1 + 0x350), 2);
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)((char *)param_1 + 0x230)), 2);
    exif_image_rec_delete((ExifImageRecord *)(uintptr_t)((cls_105b572c *)((char *)param_1 + 0x74)), 2);
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(((char *)param_1 + 0x6c)), 2);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)((char *)param_1 + 0x4c)), 2);
    cls_105a2af8_delete(((char *)param_1 + 0x20),2);
    cls_1059e288_delete((cls_1059e288 *)(void *)((char *)param_1 + 0x4),2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
