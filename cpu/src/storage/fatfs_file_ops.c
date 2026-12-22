/* FatfsFileOps (12 flat C FATFS file operation helpers) */
#include "frv_intrinsics.h"
#include "fatfs_chunk_ops.h"
#include "fatfs_transfer_ops.h"
#include "fatfs_table_ops.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_file_ops.h"
#include "fatfs_node_ops.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"

/* @k10d process_lens_update_entry @ 0x1053f278
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 252 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after append_dot_to_buffer 0x1053f24a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "path_str_utils.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"
int __attribute__((noinline)) fatfs_sync_handle(char *param_1)

{
  int iVar1;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_28[12];
    char* pcStack_1c;
    int iStack_18;
    int iStack_14;
    int* piStack_10;
    uint8_t tail_[4];
  } frame_;
  iVar1 = parse_and_validate_short_token(param_1,frame_.acStack_28,(int *)&frame_.pcStack_1c);
  if ((iVar1 == 0) && (iVar1 = allocate_lens_update_slot(&frame_.iStack_14), iVar1 == 0)) {
    if (frame_.acStack_28[0] == '\0') {
      frame_.iStack_18 = *(int *)(frame_.iStack_14 + 8);
    }
    else {
      iVar1 = lookup_table_entry_by_match(frame_.acStack_28,&frame_.iStack_18);
      if (iVar1 != 0) {
        return iVar1;
      }
    }
    if (*(short *)(*(int *)(frame_.iStack_18 + 100) + 0xe) == 0) {
      iVar1 = 0;
      if (*frame_.pcStack_1c == '\0') {
        if (frame_.acStack_28[0] != '\0') {
          *(int *)(frame_.iStack_14 + 8) = frame_.iStack_18;
        }
      }
      else {
        iVar1 = *(int *)((uint)*(ushort *)(frame_.iStack_18 + 10) * 8 + frame_.iStack_14 + 0xc);
        if (iVar1 == 0) {
          frame_.piStack_10 = (int *)0x0;
        }
        else {
          iVar1 = FUN_105385ea((int)(frame_.iStack_18), (int)(0x16), (int *)(iVar1), (int *)(&frame_.piStack_10));
          if (iVar1 != 0) {
            return iVar1;
          }
        }
        iVar1 = insert_list_node_by_name((int)(frame_.iStack_18), (int)(frame_.iStack_14), (char *)(frame_.pcStack_1c));
        if ((iVar1 == 0) && (frame_.piStack_10 != (int *)0x0)) {
          iVar1 = decrement_lens_update_step(0x16,frame_.piStack_10);
        }
      }
    }
    else {
      iVar1 = -6;
    }
  }
  return iVar1;
}

/* @k10d validate_and_copy_lens_object_fields @ 0x1053f374
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 208 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_lens_update_entry 0x1053f27a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_node_pool.h"
int fatfs_stat_handle(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x2bc..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2bc[672];
    int* piStack_1c;
    uint uStack_18;
  } frame_;
  if (param_2 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&frame_.piStack_1c));
    if (iVar1 == 0) {
      iVar2 = *frame_.piStack_1c;
      if (*(int *)(iVar2 + 8) == 2) {
        if (*(short *)(*(int *)(*(int *)(iVar2 + 0xc) + 100) + 0xe) == 0) {
          iVar1 = dispatch_param2_command(*(int *)(iVar2 + 0xc),(int *)(iVar2 + 0x10),frame_.auStack_2bc);
          if (iVar1 == 0) {
            iVar1 = validate_block_sequence(frame_.auStack_2bc,*(uint *)(iVar2 + 0x18),&frame_.uStack_18);
            if (iVar1 == 0) {
              extract_lens_fw_header_fields((int)(frame_.auStack_2bc), (int)(*(uint32_t *)(iVar2 + 0x18)), (void *)(param_2));
              *(uint16_t *)(param_2 + 0x20e) = *(uint16_t *)(frame_.piStack_1c + 3);
              *(uint16_t *)(param_2 + 0x210) = *(uint16_t *)((int)frame_.piStack_1c + 0xe);
              *(int *)(param_2 + 0x214) = frame_.piStack_1c[4];
              iVar1 = 0;
            }
            else {
              iVar1 = -0x38f;
            }
          }
        }
        else {
          iVar1 = -6;
        }
      }
      else {
        iVar1 = -9;
      }
    }
  }
  return iVar1;
}

/* @k10d read_byte_via_helper @ 0x1053f444
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Calls a helper to fill a local buffer and returns the last byte of that buffer through
 *   an output pointer.
 * summary:
 *   Returns error code -0x16 if the output pointer is null. Otherwise, calls
 *   fatfs_process_buffer_with_status_check with the input parameter and a local stack buffer. If
 *   the callee returns 0, it copies the byte at uStack_17 (the last byte of the buffer) to
 *   the output pointer and returns 0. The specific subsystem or data type is not
 *   determinable from the pseudocode alone.
 * @end */
#include "funcs.h"
#include "fatfs_block_io.h"

int __attribute__((noinline)) fatfs_get_attr(char *param_1,uint8_t *param_2)

{
  int iVar1;
  int extraout_r4;
  /* stock frame offsets 0x224..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_224[525];
    uint8_t uStack_17;
    uint8_t tail_[14];
  } frame_;
  if (param_2 == (uint8_t *)0x0) {
    iVar1 = -0x16;
  }
  else {
    extraout_r4 = (int)fatfs_process_buffer_with_status_check(param_1,frame_.auStack_224);
    iVar1 = extraout_r4;
    if (extraout_r4 == 0) {
      iVar1 = 0;
      *param_2 = frame_.uStack_17;
    }
  }
  return iVar1;
}

/* @k10d init_context_and_dispatch_callback @ 0x1053f47e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 130 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after read_byte_via_helper 0x1053f444)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "path_str_utils.h"
int __attribute__((noinline)) fatfs_truncate(void *param_1,uint8_t *param_2,int param_3)

{
  int iVar1;
  /* stock frame offsets 0x1c..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_1c;
    int iStack_18;
  } frame_;
  if ((param_2 == (uint8_t *)0x0) || (param_3 == 0)) {
    iVar1 = -0x16;
  }
  else {
    *param_2 = 0;
    iVar1 = allocate_lens_update_slot(&frame_.iStack_18);
    if (iVar1 == 0) {
      if (param_1 == 0) {
        frame_.iStack_1c = *(int *)(frame_.iStack_18 + 8);
      }
      else {
        iVar1 = lookup_table_entry_by_match(param_1,&frame_.iStack_1c);
        if (iVar1 != 0) {
          return iVar1;
        }
      }
      if (*(short *)(*(int *)(frame_.iStack_1c + 100) + 0xe) == 0) {
        iVar1 = build_backslash_separated_path((int)(frame_.iStack_1c), (int)(frame_.iStack_18), (char *)(param_2), (uint)(param_3));
        if (iVar1 < 0) {
          *param_2 = 0;
        }
      }
      else {
        iVar1 = -6;
      }
    }
  }
  return iVar1;
}

/* @k10d lens_fw_update_step_1053f500 @ 0x1053f500
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 62 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after init_context_and_dispatch_callback 0x1053f480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
int fatfs_unmount_vol(void *param_1)

{
  int iVar1;
  int iStack_10;
  
  if (param_1 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = allocate_lens_update_slot(&iStack_10);
    if (iVar1 == 0) {
      copy_null_terminated_string(param_1,(void *)(*(int *)(iStack_10 + 8) + 1));
      iVar1 = 0;
    }
  }
  return iVar1;
}

/* @k10d init_context_and_dispatch @ 0x1053f53e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates parameters, retrieves a context via a helper, and dispatches to a function
 *   pointer if the context is null.
 * summary:
 *   Returns error code 0xffffffea if param_2, param_3, or param_4 are invalid. Otherwise,
 *   calls lookup_table_entry_by_match to obtain a context pointer. If the context is null,
 *   it checks a status field in a local stack structure; if the status is zero, it writes
 *   values to param_2 and param_3 (adjusting the second by -2) and invokes a function
 *   pointer at 0x1053db52 with the local structure and param_4. Returns a pair of pointers
 *   or error codes.
 * @end */
#include "funcs.h"

int fatfs_get_free_space(void *param_1,uint32_t *param_2,int *param_3,int param_4)

{
  uint32_t *puVar1;
  uint32_t *puVar2;
  int iStack_c;
  
  if (((param_2 == (uint32_t *)0x0) || (param_3 == (int *)0x0)) || (param_4 == 0)) {
    puVar2 = (uint32_t *)0xffffffea;
  }
  else {
    puVar1 = (uint32_t *)lookup_table_entry_by_match(param_1,&iStack_c);
    puVar2 = puVar1;
    if (puVar1 == (uint32_t *)0x0) {
      if (*(short *)(*(int *)(iStack_c + 100) + 0xe) == 0) {
        *param_2 = *(uint32_t *)(iStack_c + 0x10);
        *param_3 = *(int *)(iStack_c + 0x4c) + -2;
        puVar1 = (uint32_t *)FUN_1053db52((int)(iStack_c), (uint32_t *)(param_4));
        puVar2 = puVar1;
      }
      else {
        puVar2 = (uint32_t *)0xfffffffa;
      }
    }
  }
  return (int)puVar2;   /* stock returns 32-bit int status in r4 */
}

/* @k10d get_lens_info_string @ 0x1053f5ae
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Retrieves a string field from a lens context object and copies it to an output buffer.
 * summary:
 *   The function validates the output buffer pointer and calls lookup_table_entry_by_match
 *   to obtain a lens context handle. It checks a status field at offset 0x6e in the
 *   context; if zero, it calls scan_record_array_for_marker to fetch a string into a local
 *   stack buffer. The function trims trailing spaces from the string, copies it to the
 *   caller's buffer via copy_null_terminated_string, and returns the length via
 *   count_string_bytes. Error codes -2 and -0x32a result in an empty string and success
 *   return.
 * @end */
#include "funcs.h"

/* WARNING: Removing unreachable block (ram,0x1053f5f0) */
/* WARNING: Removing unreachable block (ram,0x1053f660) */

int fatfs_format_drive(void *param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x2c..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_2c[12];
    uint32_t auStack_20[3];
    void* pvStack_14;
  } frame_;
  if (param_2 == (char *)0x0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = lookup_table_entry_by_match(param_1, (uint32_t *)&frame_.pvStack_14);
    if (iVar1 == 0) {
      if (*(short *)(*(int *)((int)frame_.pvStack_14 + 100) + 0xe) == 0) {
        iVar1 = scan_record_array_for_marker(frame_.pvStack_14,frame_.auStack_20,frame_.acStack_2c);
        if (iVar1 == 0) {
          iVar1 = 10;
          do {
            if (frame_.acStack_2c[iVar1] != ' ') break;
            iVar2 = iVar1 + -1;
            frame_.acStack_2c[iVar1] = '\0';
            iVar1 = iVar2;
          } while (-1 < iVar2);
          copy_null_terminated_string(param_2,frame_.acStack_2c);
          iVar1 = count_string_bytes(param_2);
        }
        else if ((iVar1 == -2) || (iVar1 == -0x32a)) {
          *param_2 = '\0';
          iVar1 = 0;
        }
      }
      else {
        iVar1 = -6;
      }
    }
  }
  return iVar1;
}

/* @k10d process_buffer_state_transition_1053f676 @ 0x1053f676
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates input, processes a data buffer, and transitions its state from 0x11 to 0x01
 *   on success.
 * summary:
 *   The function checks for null pointer or zero length, then calls
 *   validate_alphanumeric_string to validate the first parameter. It invokes
 *   initialize_0x80_byte_record to process the buffer, and if the resulting state is 0x11,
 *   it calls process_block_range to finalize the operation. On success, it updates the
 *   state to 0x01; on failure, it calls init_lens_update_context_10537c34 to clean up.
 * @end */
#include "funcs.h"
#include "path_str_utils.h"

int __attribute__((noinline)) fatfs_mount_drive_slot(char *name_str, void *payload_src, int record_word)

{
  int result;
  char *record_ptr;

  if ((payload_src == 0) || (record_word == 0)) {
    result = -0x16;
  }
  else {
    result = validate_alphanumeric_string(name_str);
    if ((result == 0) &&
        (result = initialize_0x80_byte_record(name_str, payload_src, record_word, (int *)&record_ptr),
         result == 0)) {
      if (*record_ptr == '\x11') {
        result = process_block_range(record_ptr);
        if (result == 0) {
          *record_ptr = '\x01';
        }
        else if (result == -0x390) {
          result = -0x38e;
        }
      }
      if (result != 0) {
        init_lens_update_context_10537c34(record_ptr, 0);
      }
    }
  }
  return result;
}

/* @k10d validate_lens_fw_update_offset @ 0x1053f70a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 468 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_buffer_state_transition_1053f676 0x1053f676)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_node_pool.h"
/* WARNING: Removing unreachable block (ram,0x1053f790) */

int __attribute__((noinline)) fatfs_seek(uint32_t param_1,uint param_2,ushort param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int *piStack_28;
  
  if ((2 < param_3) || (param_4 == (int *)0x0)) {
    return -0x16;
  }
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&piStack_28));
  if (iVar2 != 0) {
    return iVar2;
  }
  if (*(int *)(*piStack_28 + 8) != 2) {
    return -9;
  }
  *param_4 = piStack_28[7];
  iVar2 = *(int *)(*piStack_28 + 0xc);
  if (*(short *)(*(int *)(iVar2 + 100) + 0xe) != 0) {
    return -6;
  }
  iVar5 = 0;
  if (param_3 == 0) {
    uVar7 = 0;
  }
  else if (param_3 == 2) {
    uVar7 = piStack_28[4];
  }
  else {
    uVar7 = piStack_28[7];
  }
  uVar1 = uVar7 + param_2;
  if ((int)param_2 < 0) {
    if (uVar7 < uVar1) {
      iVar5 = -0x1d;
      goto LAB_1053f8c8;
    }
  }
  else if (-uVar7 - 1 < param_2) {
    iVar5 = -0x1d;
    goto LAB_1053f8c8;
  }
  if ((uint)piStack_28[4] < uVar1) {
    piStack_28[8] = piStack_28[6];
  }
  else if (*(uint *)(iVar2 + 0x10) < uVar1) {
    uVar7 = unsigned_divide(uVar1 - 1,*(uint *)(iVar2 + 0x10));
    if (piStack_28[0xb] == 0) {
      iVar5 = dispatch_lens_fw_update_step_1053d2bc(iVar2,piStack_28[5],uVar7,(uint *)(piStack_28 + 8));
    }
    else if (uVar7 < (uint)piStack_28[10]) {
      iVar3 = 0;
      iVar6 = piStack_28[0xb];
      iVar4 = 0;
      for (iVar2 = 0; iVar2 < 0x40; iVar2 = iVar2 + 8) {
        if (uVar7 < (uint)(*(int *)(iVar6 + iVar2 + 4) + iVar3)) {
          piStack_28[8] = *(int *)(iVar4 * 8 + iVar6) + (uVar7 - iVar3);
          iVar5 = 0;
          break;
        }
        iVar3 = iVar3 + *(int *)(iVar6 + iVar2 + 4);
        iVar4 = iVar4 + 1;
      }
    }
    else {
      iVar5 = dispatch_lens_fw_update_step_1053d2bc(iVar2,piStack_28[0xc],uVar7 - piStack_28[10],(uint *)(piStack_28 + 8));
    }
    if (iVar5 != 0) goto LAB_1053f8c8;
  }
  else {
    piStack_28[8] = piStack_28[5];
  }
  piStack_28[7] = uVar1;
LAB_1053f8c8:
  *param_4 = piStack_28[7];
  return iVar5;
}

/* @k10d run_lens_update_sequence_1053f8de @ 0x1053f8de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 470 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_lens_fw_update_offset 0x1053f70e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_driver.h"
int fatfs_mkdir(uint32_t param_1, uint32_t param_x1)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  /* stock frame offsets 0x7c..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_7c[1];
    uint auStack_78[3];
    uint32_t uStack_6c;
    uint32_t uStack_68;
    ushort uStack_64;
    ushort uStack_62;
    ushort uStack_60;
    ushort uStack_5e;
    ushort uStack_5c;
    uint8_t uStack_5a;
    byte bStack_59;
    uint8_t pad_0_[20];
    int iStack_44;
    int iStack_40;
    int iStack_3c;
    uint8_t pad_1_[2];
    ushort uStack_36;
    uint8_t pad_2_[2];
    short sStack_32;
    uint8_t pad_3_[2];
    short sStack_2e;
    uint8_t pad_4_[12];
    char* pcStack_20;
    int* piStack_1c;
    int iStack_18;
    void* pvStack_14;
  } frame_;
  piVar5 = (int *)frame_.auStack_7c;
  iVar2 = dispatch_parsed_string_result((char *)param_1,(uint32_t *)&frame_.pvStack_14,(int *)&frame_.pcStack_20);
  pvVar1 = frame_.pvStack_14;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_14 + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_14 + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_14 + 0x78) = 0;
        *piVar5 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_20,&frame_.iStack_18,(int *)frame_.auStack_78,(int *)*piVar5);
        if (iVar2 == 0) {
          iVar2 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_14), (uint)(frame_.iStack_18), (uint *)(frame_.auStack_78));
          if ((iVar2 == 0) &&
             (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_14,0x13,(int *)&frame_.piStack_1c,frame_.auStack_78), iVar2 == 0))
          {
            frame_.bStack_59 = frame_.bStack_59 | 0x10;
            fatfs_get_rtc_timestamp((uint32_t)&frame_.iStack_44);
            pvVar1 = frame_.pvStack_14;
            frame_.uStack_62 = (ushort)(frame_.iStack_44 / 2) | (ushort)(frame_.iStack_40 << 5) |
                        (ushort)(frame_.iStack_3c << 0xb);
            uVar4 = (uint)frame_.uStack_62;
            frame_.uStack_64 = (frame_.sStack_32 + 1) * 0x20 | frame_.uStack_36 | (frame_.sStack_2e + -0x50) * 0x200;
            frame_.uStack_5a = 0;
            uVar3 = (uint)frame_.uStack_64;
            frame_.uStack_68 = 0;
            frame_.uStack_60 = frame_.uStack_64;
            frame_.uStack_5e = frame_.uStack_62;
            frame_.uStack_5c = frame_.uStack_64;
            *piVar5 = (int)&frame_.uStack_6c;
            iVar2 = fatfs_send_lens_command_block(pvVar1,uVar3,uVar4,frame_.auStack_78[0],(uint *)*piVar5);
            if (iVar2 == 0) {
              iVar2 = process_buffered_data_block(frame_.pvStack_14,frame_.auStack_78);
              if (iVar2 == 0) {
                iVar2 = decrement_lens_update_step(0x13,frame_.piStack_1c);
                if (iVar2 == 0) {
                  iVar2 = try_primary_then_fallback_loader(frame_.pvStack_14);
                }
                else {
                  try_primary_then_fallback_loader(frame_.pvStack_14);
                }
              }
              else {
                dispatch_lens_fw_update_step_1053d138(frame_.pvStack_14,frame_.uStack_6c,*(uint32_t *)((int)frame_.pvStack_14 + 0x54),0);
                decrement_lens_update_step(0x13,frame_.piStack_1c);
                try_primary_then_fallback_loader(frame_.pvStack_14);
              }
            }
            else {
              decrement_lens_update_step(0x13,frame_.piStack_1c);
              try_primary_then_fallback_loader(frame_.pvStack_14);
            }
          }
        }
        else if (iVar2 == -0x191) {
          iVar2 = -0x11;
        }
      }
    }
    else {
      iVar2 = -6;
    }
  }
  return iVar2;
}

/* @k10d send_lens_command_block @ 0x1053fab4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transmits a single command block to the lens controller with retry logic on failure.
 * summary:
 *   The function prepares a command descriptor on the stack using the block ID (param_4)
 *   and a fixed length of 1. It calls allocate_lens_fw_buffer_1053d612 to fetch data and
 *   dispatch_lens_update_step to configure the transfer, then attempts the transmission via
 *   write_buffered_data_block. If the transmission fails with error -5, it executes a
 *   recovery sequence involving merge_lens_fw_block_entry and a reconfiguration call before
 *   retrying. On success, it finalizes the operation with clear_lens_update_entry and
 *   returns the block ID in *param_5. It also writes byte-swapped values to the 0x80014a00
 *   region, likely updating status indicators.
 * @end */
#include "funcs.h"

int __attribute__((noinline)) fatfs_send_lens_command_block(void *param_1,int param_2,int param_3,uint param_4,uint *param_5)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  /* stock frame offsets 0x34..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_34[2];
    uint auStack_2c[2];
    uint* puStack_24;
    uint8_t pad_0_[4];
    uint8_t auStack_1c[4];
  } frame_;
  piVar5 = (int *)frame_.auStack_34;
  uRam80014a38 = (ushort)((uint)param_2 >> 8);
  uRam80014a10 = uRam80014a38 | (ushort)(param_2 << 8);
  uRam80014a12 = uRam80014a38 | (ushort)(param_2 << 8);
  uRam80014a18 = uRam80014a38 | (ushort)(param_2 << 8);
  uRam80014a30 = uRam80014a38 | (ushort)(param_2 << 8);
  uRam80014a32 = uRam80014a38 | (ushort)(param_2 << 8);
  uRam80014a38 = uRam80014a38 | (ushort)(param_2 << 8);
  uRam80014a36 = (ushort)((uint)param_3 >> 8);
  uRam80014a0e = uRam80014a36 | (ushort)(param_3 << 8);
  uRam80014a16 = uRam80014a36 | (ushort)(param_3 << 8);
  uRam80014a2e = uRam80014a36 | (ushort)(param_3 << 8);
  uRam80014a36 = uRam80014a36 | (ushort)(param_3 << 8);
  iVar4 = 1;
  if ((*(int *)((int)param_1 + 0x48) == 4) && (param_4 == *(uint *)((int)param_1 + 0x28))) {
    uRam80014a3a = 0;
    uRam80014a34 = 0;
    piVar5 = (int *)frame_.auStack_34;
  }
  else {
    uRam80014a3a = (ushort)(param_4 >> 8) & 0xff | (ushort)((param_4 & 0xffff) << 8);
    uRam80014a34 = (ushort)(byte)(param_4 >> 0x18) | (ushort)((param_4 >> 0x10) << 8);
  }
  do {
    frame_.puStack_24 = frame_.auStack_2c;
    iVar2 = allocate_lens_fw_buffer_1053d612(param_1,1,frame_.puStack_24);
    if (iVar2 != 0) {
      return iVar2;
    }
    iVar2 = dispatch_lens_update_step((int)param_1,frame_.auStack_2c[0],*(int *)((int)param_1 + 0x54));
    if (iVar2 != 0) {
      return iVar2;
    }
    uRam80014a1a = (ushort)((frame_.auStack_2c[0] & 0xffff) << 8) | (ushort)((frame_.auStack_2c[0] & 0xffff) >> 8)
    ;
    uRam80014a14 = (ushort)((frame_.auStack_2c[0] >> 0x10) << 8) | (ushort)(byte)(frame_.auStack_2c[0] >> 0x18);
    *piVar5 = (int)frame_.auStack_1c;
    uVar1 = frame_.auStack_2c[0];
    piVar5[1] = 1;
    iVar2 = write_buffered_data_block((int)param_1,uVar1,-0x7ffeb600,(void *)0x40,(int *)*piVar5,
                         *(char *)((int)piVar5 + 7));
    if (iVar2 != 0) {
      if (iVar2 != -5) {
        return iVar2;
      }
      iVar3 = merge_lens_fw_block_entry(param_1,(int *)frame_.puStack_24);
      if (iVar3 != 0) {
        return iVar3;
      }
      iVar3 = dispatch_lens_update_step((int)param_1,frame_.auStack_2c[0],*(int *)((int)param_1 + 0x50));
      if (iVar3 != 0) {
        return iVar3;
      }
      if (iVar4 == 0) {
        return -0x38a;
      }
      iVar4 = iVar4 + -1;
    }
    if (iVar2 == 0) {
      clear_lens_update_entry(param_1,frame_.auStack_2c[0]);
      *param_5 = frame_.auStack_2c[0];
      return 0;
    }
  } while( true );
}

/* @k10d run_lens_update_sequence_1053fcb4 @ 0x1053fcb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 270 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after send_lens_command_block 0x1053fab4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_node_pool.h"
#include "sdfs_driver.h"
/* WARNING: Instruction at (ram,0x1053fdc0) overlaps instruction at (ram,0x1053fdbe)
    */

int fatfs_open(uint32_t param_1,uint param_2,uint param_3)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  uint32_t *puVar6;
  /* stock frame offsets 0xc4..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_c4[1];
    uint auStack_c0[3];
    uint uStack_b4;
    int iStack_b0;
    ushort uStack_ac;
    ushort uStack_aa;
    ushort uStack_a8;
    ushort uStack_a6;
    ushort uStack_a4;
    uint8_t pad_0_[1];
    uint8_t uStack_a1;
    uint8_t pad_1_[20];
    int* piStack_8c;
    ushort uStack_88;
    uint16_t uStack_86;
    uint32_t uStack_84;
    ushort uStack_80;
    ushort uStack_7e;
    int iStack_7c;
    uint uStack_78;
    uint uStack_74;
    int iStack_70;
    uint uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    void* pvStack_60;
    uint32_t uStack_5c;
    int iStack_58;
    int iStack_54;
    int iStack_50;
    uint8_t pad_2_[2];
    ushort uStack_4a;
    uint8_t pad_3_[2];
    short sStack_46;
    uint8_t pad_4_[2];
    short sStack_42;
    uint8_t pad_5_[12];
    uint uStack_34;
    int iStack_30;
    char* pcStack_2c;
    uint uStack_28;
    void* pvStack_24;
    uint uStack_20;
    uint8_t tail_[4];
  } frame_;
  puVar6 = (uint32_t *)frame_.auStack_c4;
  if ((param_2 & 0xfffffcf4) == 0) {
    if ((((param_2 & 1) == 0) && ((param_2 & 2) == 0)) && (param_2 != 0)) {
      iVar2 = -0x16;
    }
    else {
      frame_.uStack_34 = param_2 & 0x100;
      if ((frame_.uStack_34 == 0) || ((param_3 & 0xffd9) == 0)) {
        iVar2 = dispatch_parsed_string_result((char *)param_1, &frame_.pvStack_24, (int *)&frame_.pcStack_2c);
        pvVar1 = frame_.pvStack_24;
        if (iVar2 == 0) {
          if (*(short *)(*(int *)((int)frame_.pvStack_24 + 100) + 0xe) == 0) {
            if ((param_2 == 0) || (*(int *)((int)frame_.pvStack_24 + 0x7c) != 1)) {
              if (param_2 == 0) {
                uVar5 = 6;
              }
              else {
                uVar5 = 7;
              }
              *puVar6 = 0;
              iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_2c,(int *)&frame_.uStack_28,(int *)frame_.auStack_c0,
                                   (int *)*puVar6);
              if (iVar2 == 0) {
                if (frame_.uStack_34 == 0) {
                  iVar2 = process_0x20_byte_records(frame_.pvStack_24,frame_.uStack_28,frame_.auStack_c0);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  iVar2 = check_lens_update_status(frame_.pvStack_24,frame_.auStack_c0,param_2);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,uVar5,(int *)&frame_.piStack_8c,frame_.auStack_c0);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  if (((param_2 & 0x200) != 0) &&
                     (iVar2 = init_param_struct_and_dispatch_1054019a((int)frame_.pvStack_24,frame_.auStack_c0), iVar2 != 0)) {
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return iVar2;
                  }
                }
                else {
                  iVar2 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_24), (uint)(frame_.uStack_28), (uint *)(frame_.auStack_c0));
                  if (iVar2 == -0x11) {
                    iVar2 = check_lens_update_status(frame_.pvStack_24,frame_.auStack_c0,param_2);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,uVar5,(int *)&frame_.piStack_8c,frame_.auStack_c0);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    if (((param_2 & 0x200) != 0) &&
                       (iVar2 = init_param_struct_and_dispatch_1054019a((int)frame_.pvStack_24,frame_.auStack_c0), iVar2 != 0))
                    {
                      decrement_lens_update_step(uVar5,frame_.piStack_8c);
                      return iVar2;
                    }
                  }
                  else {
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    frame_.uStack_a1 = (uint8_t)param_3;
                    frame_.iStack_b0 = 0;
                    frame_.uStack_b4 = 0;
                    fatfs_get_rtc_timestamp((uint32_t)&frame_.iStack_58);
                    frame_.uStack_aa = (ushort)(frame_.iStack_58 / 2) | (ushort)(frame_.iStack_54 << 5) |
                                (ushort)(frame_.iStack_50 << 0xb);
                    frame_.uStack_ac = (frame_.sStack_46 + 1) * 0x20 | frame_.uStack_4a | (frame_.sStack_42 + -0x50) * 0x200;
                    frame_.uStack_a8 = frame_.uStack_ac;
                    frame_.uStack_a6 = frame_.uStack_aa;
                    frame_.uStack_a4 = frame_.uStack_ac;
                    iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,uVar5,(int *)&frame_.piStack_8c,frame_.auStack_c0);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    *(uint32_t *)((int)frame_.pvStack_24 + 0x78) = 0;
                    iVar2 = process_buffered_data_block(frame_.pvStack_24,frame_.auStack_c0);
                    if (iVar2 != 0) {
                      decrement_lens_update_step(uVar5,frame_.piStack_8c);
                      return iVar2;
                    }
                  }
                }
                frame_.uStack_84 = 1;
                frame_.uStack_80 = frame_.uStack_ac;
                frame_.uStack_86 = (uint16_t)param_2;
                frame_.uStack_7e = frame_.uStack_aa;
                frame_.iStack_7c = frame_.iStack_b0;
                frame_.uStack_78 = frame_.uStack_b4;
                frame_.uStack_74 = 0;
                frame_.uStack_64 = 0;
                frame_.pvStack_60 = (void *)0x0;
                frame_.uStack_5c = 0;
                frame_.uStack_88 = uVar5;
                if (frame_.iStack_b0 != 0) {
                  if (param_2 == 0) {
                    iVar2 = read_data_into_buffer((int)(frame_.pvStack_24), (int)(&frame_.piStack_8c));
                  }
                  else {
                    uVar3 = unsigned_divide(frame_.iStack_b0 - 1,*(uint *)((int)frame_.pvStack_24 + 0x10));
                    iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_24,frame_.uStack_b4,uVar3,&frame_.uStack_74);
                  }
                  if (iVar2 != 0) {
                    if (iVar2 == -0x1f5) {
                      iVar2 = -0x390;
                    }
                    fatfs_pool_free(frame_.pvStack_60);
                    frame_.pvStack_60 = (void *)0x0;
                    try_primary_then_fallback_loader(frame_.pvStack_24);
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return iVar2;
                  }
                  iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_24,frame_.uStack_74,1,&frame_.uStack_20);
                  if (iVar2 != 0) {
                    fatfs_pool_free(frame_.pvStack_60);
                    frame_.pvStack_60 = (void *)0x0;
                    try_primary_then_fallback_loader(frame_.pvStack_24);
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return iVar2;
                  }
                  if (frame_.uStack_20 <= *(uint *)((int)frame_.pvStack_24 + 0x50)) {
                    fatfs_pool_free(frame_.pvStack_60);
                    frame_.pvStack_60 = (void *)0x0;
                    try_primary_then_fallback_loader(frame_.pvStack_24);
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return -0x390;
                  }
                }
                if ((param_2 & 8) == 0) {
                  frame_.iStack_70 = 0;
                  frame_.uStack_6c = frame_.uStack_b4;
                }
                else {
                  frame_.iStack_70 = frame_.iStack_b0;
                  frame_.uStack_6c = frame_.uStack_74;
                }
                frame_.uStack_68 = 0;
                iVar4 = sdfs_node_pool_alloc_and_link((int)(frame_.pvStack_24), (int *)(&frame_.piStack_8c), (uint *)(&frame_.iStack_30));
                if (iVar4 == 0) {
                  if (((param_2 & 0x200) == 0) || (iVar4 = try_primary_then_fallback_loader(frame_.pvStack_24), iVar4 == 0)) {
                    iVar2 = frame_.iStack_30;
                    if (iVar4 < 0) {
                      sdfs_node_pool_remove((uint32_t)(frame_.iStack_30));
                      decrement_lens_update_step(uVar5,frame_.piStack_8c);
                      iVar2 = iVar4;
                    }
                  }
                  else {
                    sdfs_node_pool_remove((uint32_t)(frame_.iStack_30));
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    iVar2 = iVar4;
                  }
                }
                else {
                  fatfs_pool_free(frame_.pvStack_60);
                  frame_.pvStack_60 = (void *)0x0;
                  try_primary_then_fallback_loader(frame_.pvStack_24);
                  decrement_lens_update_step(uVar5,frame_.piStack_8c);
                  iVar2 = iVar4;
                }
              }
              else if (iVar2 == -0x191) {
                iVar2 = -0x15;
              }
            }
            else {
              iVar2 = -0x1e;
            }
          }
          else {
            iVar2 = -6;
          }
        }
      }
      else {
        iVar2 = -0x16;
      }
    }
  }
  else {
    iVar2 = -0x16;
  }
  return iVar2;
}
