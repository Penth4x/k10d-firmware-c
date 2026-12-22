/* Target #145 Phase A: CaptureStateMgr276 (276_settings_manager) verbatim consolidation (54 -> 1).
 * 0x1051c77e..0x1051d2c4 consolidated from cpu/src/276_settings_manager/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "capture_state_mgr_276.h"
#include "settings_mgr_275.h"
#include "ae_settings_mgr_277.h"
#include "mode_state_ctrl_107.h"
#include "exif_tag_entry.h"
#include "calendar_date.h"
#include "exif_datetime_codec.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "exif_ifd_tag_filler_base.h"
#include "exif_image_slot_table.h"
#include "usb_desc_base.h"
#include "object_base.h"

/* @k10d copy_struct_field_at_offset @ 0x1051c77e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void copy_struct_field_at_offset(int param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(char *)(param_1 + 0x18),0x14);
  return;
}

/* @k10d copy_struct_field_to_offset @ 0x1051c796
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void copy_struct_field_to_offset(int param_1,void *param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)((int)param_2),(char *)(param_1 + 0x2c),0x14);
  return;
}

/* @k10d query_and_map_state_code @ 0x1051c7ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a state via a virtual call and maps the result to a small set of codes before
 *   passing it to a handler.
 * summary:
 *   The function first calls settings_getter with a field from param_1 and constant 0xd0.
 *   If that returns zero, it performs a virtual call (slot 2) on an object pointer found at
 *   param_1+0x10, passing 0x2c. The return value of this virtual call is mapped to one of
 *   four values (1, 3, 6, or 8) based on whether it is 0, 1, 2, or 3. Finally, it calls
 *   write_word_to_dynamic_array with param_2, 0, and the mapped value. The specific camera
 *   subsystem is not identifiable from the provided pseudocode and unknown callees.
 * @end */

void query_and_map_state_code(int param_1,void *param_2)

{
  char cVar1;
  uint16_t uVar2;
  int iVar3;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x14),0xd0);
  uVar2 = 1;
  if (cVar1 == '\0') {
    iVar3 = **(int **)(param_1 + 0x10);
    iVar3 = (((vtbl_entry*)(iVar3))[2].fn)
                      ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[2].adj,0x2c);
    if (iVar3 == 0) {
      uVar2 = 1;
    }
    else if (iVar3 == 1) {
      uVar2 = 3;
    }
    else if (iVar3 == 2) {
      uVar2 = 6;
    }
    else {
      uVar2 = 1;
      if (iVar3 == 3) {
        uVar2 = 8;
      }
    }
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,uVar2);
  return;
}

/* @k10d write_two_values_to_param2_1051c818 @ 0x1051c818
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes two values to param_2 via a helper with offset and length arguments.
 * summary:
 *   Calls write_to_dynamic_array twice with param_2 as the first argument. The first call
 *   uses offset 0 and length 0x48; the second uses offset 1 and value 1. param_1 is unused.
 *   The helper's role is unknown, so the operation is described mechanically as two
 *   writes/updates to param_2.
 * @end */

void write_two_values_to_param2_1051c818(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,0x48);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,1);
  return;
}

/* @k10d init_two_field_struct @ 0x1051c840
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes two values into a memory block at param_2 via a helper function.
 * summary:
 *   The function calls write_to_dynamic_array twice with param_2 as the first argument. The
 *   first call passes 0 and 0x48 as the second and third arguments, while the second call
 *   passes 1 and 1. The role of write_to_dynamic_array is unknown, but the pattern suggests
 *   initializing or setting fields in a structure or memory region pointed to by param_2.
 *   No camera-specific subsystem is identifiable from the available information.
 * @end */

void init_two_field_struct(uint32_t param_1,void *param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,0x48);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),1,1);
  return;
}

/* @k10d call_helper_with_zero_and_two_1051c868 @ 0x1051c868
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with param_2, 0, and 2 as arguments.
 * summary:
 *   This function is a thin wrapper that forwards its second argument to
 *   write_word_to_dynamic_array along with the constants 0 and 2. It does not perform any
 *   other operations or access any memory directly. The role of the callee is unknown, so
 *   the specific subsystem cannot be determined.
 * @end */

void call_helper_with_zero_and_two_1051c868(uint32_t param_1,void *param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,2);
  return;
}

/* @k10d copy_block_at_offset_0x40 @ 0x1051c87c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 0x18 bytes from param_1+0x40 into param_2 via a single callee call.
 * summary:
 *   The function makes one call to copy_bytes_to_struct_field with param_2 as the first
 *   argument, a pointer offset by 0x40 from param_1 as the second, and a length of 0x18
 *   (24) as the third. The specific role of copy_bytes_to_struct_field is unknown, so the
 *   exact data being copied cannot be determined. No other side effects or flags are
 *   touched in this function.
 * @end */

void copy_block_at_offset_0x40(int param_1,void *param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)((int)param_2),(char *)(param_1 + 0x40),0x18);
  return;
}

/* @k10d format_and_send_message_1051c894 @ 0x1051c894
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Formats a message into a local buffer based on a flag and sends it to a destination.
 * summary:
 *   Checks a byte at offset 0x50c in a structure pointed to by param_1+8. If zero, it calls
 *   exif_datetime_codec_format to format data from param_1+0xc into a stack buffer. Otherwise,
 *   it initializes a structure via alloc_and_init_small_struct_1045c524, retrieves a
 *   pointer via rtc_clock_mgr_get_instance, copies data via
 *   rtc_clock_get_local_time, formats it via exif_datetime_codec_format, and cleans up
 *   via free_heap_if_flag_set_1045c56c. Finally, it calls copy_bytes_to_struct_field to
 *   send the formatted buffer (length 0x14) to param_2.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void format_and_send_message_1051c894(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_24[20];
    uint16_t auStack_10[4];
  } frame_;
  if (*(char *)(*(int *)(param_1 + 8) + 0x50c) == '\0') {
    uVar2 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar2),*(void **)(param_1 + 0xc),frame_.acStack_24);
  }
  else {
    calendar_date_new(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
    iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), frame_.auStack_10);
    uVar2 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar2),frame_.auStack_10,frame_.acStack_24);
    calendar_date_delete(frame_.auStack_10,2);
  }
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.acStack_24,0x14);
  return;
}

/* @k10d write_parameter_array_to_device @ 0x1051c94e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes an array of 32-bit parameters from a selected table to a device object.
 * summary:
 *   Calls settings_getter with a value from param_1+0x14 and constant 0xc2 to select
 *   between two constant tables at 0x105d6b7c and 0x105d6b8c. Iterates through the count
 *   stored at param_2+4, calling write_to_dynamic_array to write each 32-bit value from the
 *   selected table into param_2. The role of the specific device or parameter set is not
 *   determinable from the provided callees.
 * @end */

void write_parameter_array_to_device(int param_1,void *param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x14),0xc2);
  if (cVar1 == '\0') {
    iVar4 = 0x105d6b7c/*ROM*/;
  }
  else {
    iVar4 = 0x105d6b8c/*ROM*/;
  }
  uVar2 = 0;
  if ((*(uint *)((int)param_2 + 4) & 0x7fffffff) != 0) {
    iVar3 = 0;
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),uVar2,*(uint32_t *)(iVar4 + iVar3));
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar2 < (uint)(*(int *)((int)param_2 + 4) << 1));
  }
  return;
}

/* @k10d write_array_from_table @ 0x1051c9a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects a 4-byte table based on a flag check and writes its entries to a destination
 *   buffer.
 * summary:
 *   Calls settings_getter with a value from param_1+0x14 and constant 0xc2 to determine
 *   which of two static tables (0x105d6b9c or 0x105d6bcc) to use. If the count field at
 *   param_2+4 is non-zero, it loops and calls write_to_dynamic_array to write each 4-byte
 *   entry from the selected table into param_2. The loop runs count*2 times, suggesting it
 *   may be writing 8-byte records or handling paired entries.
 * @end */

void write_array_from_table(int param_1,void *param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x14),0xc2);
  if (cVar1 == '\0') {
    iVar4 = 0x105d6b9c/*ROM*/;
  }
  else {
    iVar4 = 0x105d6bcc/*ROM*/;
  }
  uVar2 = 0;
  if ((*(uint *)((int)param_2 + 4) & 0x7fffffff) != 0) {
    iVar3 = 0;
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),uVar2,*(uint32_t *)(iVar4 + iVar3));
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar2 < (uint)(*(int *)((int)param_2 + 4) << 1));
  }
  return;
}

/* @k10d write_parameter_array_to_object @ 0x1051c9fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void write_parameter_array_to_object(int param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x14),0xc2);
  if (cVar1 == '\0') {
    iVar4 = 0x105d6bfc/*ROM*/;
  }
  else {
    iVar4 = 0x105d6c14/*ROM*/;
  }
  uVar2 = 0;
  if ((*(uint *)(param_2 + 4) & 0x7fffffff) != 0) {
    iVar3 = 0;
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar2,*(uint32_t *)(iVar4 + iVar3));
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar2 < (uint)(*(int *)(param_2 + 4) << 1));
  }
  return;
}

/* @k10d forward_flag_to_helper @ 0x1051ca56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes a boolean derived from param_3 to write_to_dynamic_array along with param_2.
 * summary:
 *   The function converts the third argument into a 0/1 boolean and calls
 *   write_to_dynamic_array with param_2, 0, and that boolean. It performs no other
 *   operations and returns void. The specific role of write_to_dynamic_array is unknown, so
 *   the camera subsystem cannot be determined.
 * @end */

void forward_flag_to_helper(uint32_t param_1,void *param_2,int param_3)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,(uint)(param_3 != 0));
  return;
}

/* @k10d dispatch_by_two_byte_field @ 0x1051ca72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of two helpers based on the value of a 16-bit field at offset 2 of
 *   param_2.
 * summary:
 *   Reads the short at param_2+2. If it equals 4, calls write_to_dynamic_array with
 *   param_2, 0, and the full uint at *param_3. If it equals 3, calls
 *   write_word_to_dynamic_array with param_2, 0, and the low 16 bits of *param_3. Returns
 *   without action for other values. The specific subsystem is not identifiable from the
 *   pseudocode or unnamed callees.
 * @end */

void dispatch_by_two_byte_field(uint32_t param_1,void *param_2,uint *param_3)

{
  if (*(short *)((int)param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*param_3);
  }
  else if (*(short *)((int)param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,(short)*param_3);
  }
  return;
}

/* @k10d dispatch_param_by_type_1051caaa @ 0x1051caaa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a value from param_3 to one of two callees based on a type field in param_2.
 * summary:
 *   Checks the short at offset 2 of param_2. If it is 4, calls write_to_dynamic_array with
 *   the full 32-bit value at param_3+4. If it is 3, calls write_word_to_dynamic_array with
 *   the 16-bit value at param_3+4. The callees are unnamed, so the specific subsystem
 *   (e.g., exposure, AF) cannot be determined.
 * @end */

void dispatch_param_by_type_1051caaa(uint32_t param_1,void *param_2,int param_3)

{
  if (*(short *)((int)param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 4));
  }
  else if (*(short *)((int)param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,(short)*(uint32_t *)(param_3 + 4));
  }
  return;
}

/* @k10d loop_call_helper_with_index @ 0x1051cae6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates from 0 to a count stored in param_2, calling a helper with the index and a
 *   value from param_3.
 * summary:
 *   The function reads a 32-bit count from offset 4 of the param_2 structure. If non-zero,
 *   it executes a loop calling write_word_to_dynamic_array with param_2, the current loop
 *   index, and a 16-bit value read from offset 0x24 of param_3. The loop increments the
 *   index until it reaches the count.
 * @end */

void loop_call_helper_with_index(uint32_t param_1,void *param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = 0;
  if (*(int *)((int)param_2 + 4) != 0) {
    do {
      exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),uVar1,*(uint16_t *)(param_3 + 0x24));
      uVar1 = uVar1 + 1;
    } while (uVar1 < *(uint *)((int)param_2 + 4));
  }
  return;
}

/* @k10d map_mode_value_to_state @ 0x1051cb18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void map_mode_value_to_state(uint32_t param_1,void *param_2,int param_3)

{
  uint16_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_3 + 0x20);
  uVar1 = 0;
  if (iVar2 == 3) {
    uVar1 = 1;
  }
  else if (((iVar2 == 0) || (iVar2 == 1)) || (iVar2 == 2)) {
    uVar1 = 3;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,uVar1);
  return;
}

/* @k10d map_mode_value_to_command @ 0x1051cb4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void map_mode_value_to_command(uint32_t param_1,void *param_2,int param_3)

{
  int iVar1;
  uint16_t uVar2;
  
  iVar1 = *(int *)(param_3 + 0x20);
  uVar2 = 0;
  if ((iVar1 == 2) || (iVar1 == 1)) {
    uVar2 = 6;
  }
  else if (iVar1 == 3) {
    uVar2 = 0x8023;
  }
  else if (iVar1 == 0) {
    uVar2 = 2;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,uVar2);
  return;
}

/* @k10d map_state_to_three_way_flag @ 0x1051cb8c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads an integer at offset 0x28 of param_3 and maps values 1, 0, or other to 1, 2, or 0
 *   respectively.
 * summary:
 *   The function inspects the 4-byte value at param_3 + 0x28. If it equals 1, it sets a
 *   local 16-bit variable to 1; if it equals 0, it sets it to 2; otherwise it remains 0. It
 *   then calls write_word_to_dynamic_array with param_2, 0, and this mapped value. The
 *   caller is dispatch_command_by_id_1051c540. The role of the data at param_3+0x28 and the
 *   effect of write_word_to_dynamic_array are not determinable from the provided
 *   information.
 * @end */

void map_state_to_three_way_flag(uint32_t param_1,void *param_2,int param_3)

{
  uint16_t uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_3 + 0x28) == 1) {
    uVar1 = 1;
  }
  else if (*(int *)(param_3 + 0x28) == 0) {
    uVar1 = 2;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,uVar1);
  return;
}

/* @k10d map_mode_value_to_index @ 0x1051cbb8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps an integer at offset 0x20 of param_3 to a 0/1/2 index and passes it to
 *   write_word_to_dynamic_array.
 * summary:
 *   Reads the 32-bit value at param_3 + 0x20. If it equals 2, sets local uVar1 to 1; if it
 *   equals 1, sets uVar1 to 2; otherwise uVar1 remains 0. Calls write_word_to_dynamic_array
 *   with param_2, 0, and uVar1. The specific camera subsystem is not determinable from the
 *   pseudocode or the unnamed callee.
 * @end */

void map_mode_value_to_index(uint32_t param_1,void *param_2,int param_3)

{
  uint16_t uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_3 + 0x20) == 2) {
    uVar1 = 1;
  }
  else if (*(int *)(param_3 + 0x20) == 1) {
    uVar1 = 2;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,uVar1);
  return;
}

/* @k10d set_two_values_from_mode_table @ 0x1051cbe4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void set_two_values_from_mode_table(uint32_t param_1,void *param_2,int param_3)

{
  uint16_t *puVar1;
  
  puVar1 = (uint16_t *)0x0;
  if (*(int *)(param_3 + 0x20) == 2) {
    puVar1 = (uint16_t *)0x105b5ace/*ROM*/;
  }
  else if (*(int *)(param_3 + 0x20) == 1) {
    puVar1 = (uint16_t *)0x105b5ad2/*ROM*/;
  }
  if (puVar1 == (uint16_t *)0x0) {
    return;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,*puVar1);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),1,puVar1[1]);
  return;
}

/* @k10d forward_param_to_helper_1051cc30 @ 0x1051cc30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes param_2 and a value from param_3+0x30 to a helper function.
 * summary:
 *   The function calls write_to_dynamic_array with param_2 as the first argument, 0 as the
 *   second, and the 4-byte value at offset 0x30 of param_3 as the third. It acts as a thin
 *   wrapper or thunk that extracts a specific field from a structure pointed to by param_3
 *   and forwards it along with param_2 to the callee. No other operations or side effects
 *   are visible in the pseudocode.
 * @end */

void forward_param_to_helper_1051cc30(uint32_t param_1,void *param_2,int param_3)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 0x30));
  return;
}

/* @k10d forward_param_to_helper_1051cc46 @ 0x1051cc46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes param_2 and a value from param_3 to a single helper function.
 * summary:
 *   The function extracts a 32-bit value from the memory location at param_3 + 0x18 and
 *   calls write_to_dynamic_array with param_2, 0, and that extracted value. It acts as a
 *   thin wrapper or adapter for the callee. No other operations or side effects are visible
 *   in the pseudocode.
 * @end */

void forward_param_to_helper_1051cc46(uint32_t param_1,void *param_2,int param_3)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 0x18));
  return;
}

/* @k10d dispatch_param_by_type_1051cc5c @ 0x1051cc5c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Routes a value from param_3 to one of two callees based on a type field in param_2.
 * summary:
 *   Checks the short at offset 2 of param_2. If it is 4, calls write_to_dynamic_array with
 *   the full 32-bit value at param_3+0x30. If it is 3, calls write_word_to_dynamic_array
 *   with the lower 16 bits of that value. The specific subsystem is not determinable from
 *   the pseudocode or unnamed callees.
 * @end */

void dispatch_param_by_type_1051cc5c(uint32_t param_1,void *param_2,int param_3)

{
  if (*(short *)((int)param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 0x30));
  }
  else if (*(short *)((int)param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,(short)*(uint32_t *)(param_3 + 0x30));
  }
  return;
}

/* @k10d dispatch_param_by_type_1051cc98 @ 0x1051cc98
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a value from param_3 to one of two callees based on a type field in param_2.
 * summary:
 *   Reads a 16-bit field at offset 2 of the object pointed to by param_2. If the value is
 *   4, it calls write_to_dynamic_array with the full 32-bit value at param_3+4. If the
 *   value is 3, it calls write_word_to_dynamic_array with the lower 16 bits of that value.
 *   The specific subsystem (e.g., exposure, focus) is not determinable from the pseudocode
 *   or unnamed callees.
 * @end */

void dispatch_param_by_type_1051cc98(uint32_t param_1,void *param_2,int param_3)

{
  if (*(short *)((int)param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 4));
  }
  else if (*(short *)((int)param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,(short)*(uint32_t *)(param_3 + 4));
  }
  return;
}

/* @k10d dispatch_by_short_field @ 0x1051ccd4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of two helpers based on the value of a short field at offset 2 of
 *   param_2.
 * summary:
 *   Reads the 16-bit value at param_2+2. If it equals 4, calls write_to_dynamic_array with
 *   param_2, 0, and the 32-bit value at param_3+0x18. If it equals 3, calls
 *   write_word_to_dynamic_array with param_2, 0, and the low 16 bits of the value at
 *   param_3+0x18. Returns without action for other values.
 * @end */

void dispatch_by_short_field(uint32_t param_1,void *param_2,int param_3)

{
  if (*(short *)((int)param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 0x18));
  }
  else if (*(short *)((int)param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,(short)*(uint32_t *)(param_3 + 0x18));
  }
  return;
}

/* @k10d set_two_flags_by_param @ 0x1051cd10
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes two 16-bit values (0 or 2) to a target object via a helper, based on a boolean
 *   parameter.
 * summary:
 *   The function selects a value (0 or 2) based on whether param_3 is zero. It then calls
 *   write_word_to_dynamic_array twice with param_2 as the first argument, using indices 0
 *   and 1 as the second argument, and the selected value as the third argument. The
 *   specific role of the target object and the helper function is unknown.
 * @end */

void set_two_flags_by_param(uint32_t param_1,void *param_2,int param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  
  uVar1 = 0;
  uVar2 = 0;
  if (param_3 == 0) {
    uVar1 = 2;
    uVar2 = 2;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,uVar1);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),1,uVar2);
  return;
}

/* @k10d initialize_four_channel_state @ 0x1051cd44
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a fixed sequence of four values to a target when a flag is zero.
 * summary:
 *   Checks if param_3 is zero. If so, calls write_byte_to_struct_offset_104a8be2 four times
 *   with param_2 and hardcoded index/value pairs (0,0), (1,1), (2,1), (3,2). The callee
 *   write_byte_to_struct_offset_104a8be2 is not named, so the specific subsystem (e.g.,
 *   display channels, GPIO) is not determinable from the provided context.
 * @end */

void initialize_four_channel_state(uint32_t param_1,void *param_2,int param_3)

{
  if (param_3 == 0) {
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),0,0);
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),1,1);
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),2,1);
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),3,2);
  }
  return;
}

/* @k10d cls_105d6c88_new @ 0x1051cd8c
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d6c88; returns param_1)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6c88 (vtable 0x105d6c88, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d6c88; returns param_1
 * @end */

cls_105b6174 * cls_105d6c88_new(cls_105d6c88 *param_1)

{
  if ((param_1 != (cls_105d6c88 *)0x0) ||
     (param_1 = (cls_105d6c88 *)heap_alloc((void *)0x34), (cls_105b6174 *)param_1 != (cls_105b6174 *)0x0)) {
    exif_ifd_tag_filler_base_new((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)param_1));
    ((cls_105b6174 *)param_1)->field_0x4 = 0x105d6c88/*ROM*/;
    ((cls_105b6174 *)param_1)->field12_0x30 = 0;
  }
  return (cls_105b6174 *)param_1;
}

/* @k10d cls_105d6c88_delete @ 0x1051cdc8
 * name: verified (structural evidence: stores vtable 0x105d6c88 to *this; heap_free(this) under (param_2 & 1))
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6c88 (vtable 0x105d6c88): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6c88 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6c88_delete(cls_105d6c88 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6c88 *)0x0) {
    param_1->field_0x4 = 0x105d6c88/*ROM*/;
    exif_ifd_tag_filler_base_delete((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_slot_by_mode_1051ce00 @ 0x1051ce00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_virtual_slot_by_mode_1051ce00(cls_105d6c88 *param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 == 1) {
    uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                      ((uint8_t *)&param_1->field_0x0 + ((vtbl_entry*)(param_1->field_0x4))[9].adj,param_2,param_3);
  }
  else if (param_3 == 2) {
    uVar1 = (((vtbl_entry*)(param_1->field_0x4))[10].fn)
                      ((uint8_t *)&param_1->field_0x0 + ((vtbl_entry*)(param_1->field_0x4))[10].adj,param_2,param_3);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d call_helper_if_check_passes_1051ce40 @ 0x1051ce40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an initialization routine, then conditionally calls a second routine based on the
 *   result of a check function.
 * summary:
 *   The function first calls clear_field_at_offset_0x30 unconditionally. It then calls
 *   exif_ifd_tag_filler_base_bind_photo with the input parameter. If exif_ifd_tag_filler_base_bind_photo
 *   returns 0, the function returns 0. Otherwise, it calls store_second_field_result with
 *   the input parameter and returns its result. The specific roles of the callees are
 *   unknown, so the behavior is described mechanically as a conditional dispatch.
 * @end */

uint32_t call_helper_if_check_passes_1051ce40(cls_105d6c88 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  clear_field_at_offset_0x30(param_1);
  iVar1 = exif_ifd_tag_filler_base_bind_photo((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)param_1));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = store_second_field_result(param_1);
  }
  return uVar2;
}

/* @k10d clear_field_at_offset_0x30 @ 0x1051ce66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void clear_field_at_offset_0x30(cls_105d6c88 *param_1)

{
  param_1->field_0x30 = 0;
  return;
}

/* @k10d store_second_field_result @ 0x1051ce6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

uint32_t store_second_field_result(cls_105d6c88 *param_1)

{
  uint32_t uVar1;
  
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)param_1),2);
  param_1->field_0x30 = uVar1;
  return 1;
}

/* @k10d dispatch_three_short_codes @ 0x1051ce8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_three_short_codes(cls_105d6c88 *param_1,short *param_2)

{
  short sVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 1;
  iVar2 = exif_ifd_tag_filler_base_on_exif_tag((ExifIfdTagFillerBase *)(uintptr_t)((uint32_t)param_1),(ushort *)(uint32_t)param_2);
  if (iVar2 == 0) {
    sVar1 = *param_2;
    if (sVar1 == -0x6eff) {
      write_four_bytes_to_address((int)param_1,param_2);
      uVar3 = 1;
    }
    else if (sVar1 == -0x5ffe) {
      call_helper_with_param2_and_offset_0x30((int)param_1,param_2);
      uVar3 = 1;
    }
    else if (sVar1 == -0x5ffd) {
      forward_param_to_helper_1051cf18((int)param_1,param_2);
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d write_four_bytes_to_address @ 0x1051cee6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void write_four_bytes_to_address(uint32_t param_1,void *param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)((int)param_2),(void *)0x105b5ab4/*ROM*/,4);
  return;
}

/* @k10d call_helper_with_param2_and_offset_0x30 @ 0x1051cf00
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_to_dynamic_array with param_2, zero, and the value at param_1+0x30.
 * summary:
 *   The function is a thin wrapper that forwards param_2 as the first argument, 0 as the
 *   second, and the 4-byte value stored at offset 0x30 of the param_1 structure as the
 *   third argument to write_to_dynamic_array. No other operations or side effects are
 *   visible in the pseudocode. The role of write_to_dynamic_array is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_param2_and_offset_0x30(int param_1,void *param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,**(uint32_t **)(param_1 + 0x30));
  return;
}

/* @k10d forward_param_to_helper_1051cf18 @ 0x1051cf18
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes a value from an object field to a helper function with a zero argument.
 * summary:
 *   The function reads a 32-bit value from the memory location pointed to by *(param_1 +
 *   0x30) + 4. It then calls write_to_dynamic_array with param_2 as the first argument, 0
 *   as the second, and the read value as the third. The role of the helper and the object
 *   structure is unknown.
 * @end */

void forward_param_to_helper_1051cf18(int param_1,void *param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(*(int *)(param_1 + 0x30) + 4));
  return;
}

/* @k10d cls_105d6ce0_new @ 0x1051cf32
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105d6ce0; returns param_1)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6ce0 (vtable 0x105d6ce0, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105d6ce0; returns param_1
 * @end */

cls_105d6c2c * cls_105d6ce0_new(cls_105d6ce0 *param_1)

{
  if ((param_1 != (cls_105d6ce0 *)0x0) ||
     (param_1 = (cls_105d6ce0 *)heap_alloc((void *)100), (cls_105d6c2c *)param_1 != (cls_105d6c2c *)0x0)) {
    cls_105d6c2c_new((cls_105d6c2c *)param_1);
    ((cls_105d6c2c *)param_1)->field_0x4 = 0x105d6ce0/*ROM*/;
    ((cls_105d6c2c *)param_1)->field_0x58 = 0;
    ((cls_105d6c2c *)param_1)->field_0x5c = 0;
    ((cls_105d6c2c *)param_1)->field_0x60 = 0;
  }
  return (cls_105d6c2c *)param_1;
}

/* @k10d cls_105d6ce0_delete @ 0x1051cf76
 * name: verified (structural evidence: stores vtable 0x105d6ce0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6ce0 (vtable 0x105d6ce0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6ce0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6ce0_delete(cls_105d6ce0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6ce0 *)0x0) {
    param_1->field_0x4 = 0x105d6ce0/*ROM*/;
    cls_105d6c2c_delete((cls_105d6c2c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_slot_9_1051cfae @ 0x1051cfae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 9 of an object based on two integer selector parameters.
 * summary:
 *   Checks if param_3 is 0 and param_4 is 0 or 1. If valid, it performs a virtual call to
 *   slot 9 (offset 0x4c) of the object pointed to by *(param_1 + 4). The call passes the
 *   adjusted object pointer, param_2, a value from offset 0x58 or 0x5c of param_1, and the
 *   selector value (0 or 1). Returns the result of the virtual call or 0 if selectors are
 *   invalid.
 * @end */

uint32_t dispatch_virtual_slot_9_1051cfae(cls_105d6ce0 *param_1,uint32_t param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    if (param_4 == 0) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((uint8_t *)&param_1->field_0x0 + ((vtbl_entry*)(param_1->field_0x4))[9].adj,param_2,
                         param_1->field_0x58,0);
      return uVar1;
    }
    if (param_4 == 1) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((uint8_t *)&param_1->field_0x0 + ((vtbl_entry*)(param_1->field_0x4))[9].adj,param_2,
                         param_1->field_0x5c,1);
      return uVar1;
    }
  }
  return 0;
}

/* @k10d dispatch_param_after_init @ 0x1051d004
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an initialization routine, then conditionally invokes a second routine based on
 *   the result of a check on param_1.
 * summary:
 *   The function first calls clear_two_word_fields_1051d02a unconditionally. It then calls
 *   call_helper_and_branch_on_result with param_1; if the return value is non-zero, it
 *   calls read_two_status_words with param_1 and returns its result, otherwise it returns
 *   0. The specific roles of the callees are unknown, so the behavior is described
 *   mechanically as a conditional dispatch following an initialization step.
 * @end */

uint32_t dispatch_param_after_init(cls_105d6ce0 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  clear_two_word_fields_1051d02a(param_1);
  iVar1 = call_helper_and_branch_on_result((cls_105d6c2c *)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = read_two_status_words(param_1);
  }
  return uVar2;
}

/* @k10d clear_two_word_fields_1051d02a @ 0x1051d02a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes two 32-bit fields at offsets 0x58 and 0x5c of a structure passed in param_1.
 * summary:
 *   The function writes 0 to the 4-byte locations at param_1+0x58 and param_1+0x5c. It has
 *   no callees and no other side effects. The caller is dispatch_param_after_init, but the
 *   role of the structure and these specific fields cannot be determined from the provided
 *   pseudocode alone.
 * @end */

void clear_two_word_fields_1051d02a(cls_105d6ce0 *param_1)

{
  param_1->field_0x5c = 0;
  param_1->field_0x58 = 0;
  return;
}

/* @k10d read_two_status_words @ 0x1051d036
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two 32-bit values from an object via a helper and stores them at fixed offsets.
 * summary:
 *   The function calls exif_image_slot_table_get_slot twice with the pointer
 *   dereferenced from param_1 and indices 0 and 2. The results are stored into
 *   param_1[0x17] and param_1[0x16] respectively. It returns 1 unconditionally. The
 *   specific role of exif_image_slot_table_get_slot is unknown, so the exact data
 *   being read cannot be determined.
 * @end */

uint32_t read_two_status_words(cls_105d6ce0 *param_1)

{
  uint32_t uVar1;
  
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)param_1),0);
  param_1->field_0x5c = uVar1;
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)param_1),2);
  param_1->field_0x58 = uVar1;
  return 1;
}

/* @k10d dispatch_two_magic_codes @ 0x1051d064
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks the first ushort of param_2 against two magic values and calls a specific
 *   handler for each, otherwise forwards all arguments to a default handler.
 * summary:
 *   The function acts as a small dispatcher. If *param_2 is 0x103, it calls
 *   call_helper_with_zero_and_six and returns 1. If *param_2 is 0xc4a5, it calls
 *   invoke_two_virtual_methods_1051d0bc and returns 1. For any other value, it calls
 *   dispatch_command_by_id_1051c540 with all four original parameters and returns that
 *   result. The callees are not named, so the specific subsystem is unknown.
 * @end */

uint32_t dispatch_two_magic_codes(cls_105d6ce0 *param_1,ushort *param_2,uint *param_3,uint32_t param_4)

{
  uint32_t uVar1;
  
  if (*param_2 == 0x103) {
    call_helper_with_zero_and_six((uint32_t)param_1, (uint32_t)param_2);
    uVar1 = 1;
  }
  else if (*param_2 == 0xc4a5) {
    invoke_two_virtual_methods_1051d0bc((uint32_t)param_1, (uint32_t)param_2);
    uVar1 = 1;
  }
  else {
    uVar1 = dispatch_command_by_id_1051c540((cls_105d6c2c *)param_1,param_2,param_3,param_4);
  }
  return uVar1;
}

/* @k10d call_helper_with_zero_and_six @ 0x1051d09c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the second argument, zero, and six as parameters.
 * summary:
 *   This function is a thin wrapper that forwards its second parameter to
 *   write_word_to_dynamic_array along with the constants 0 and 6. It does not perform any
 *   other operations or access any memory directly. The specific role of
 *   write_word_to_dynamic_array is unknown, so the camera subsystem context cannot be
 *   determined.
 * @end */

void call_helper_with_zero_and_six(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,6);
  return;
}

/* @k10d invoke_two_virtual_methods_1051d0bc @ 0x1051d0bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slots 2 and 1 of an object stored at param_1+0x60 and passes the results
 *   to copy_bytes_to_struct_field.
 * summary:
 *   The function dereferences a pointer at param_1+0x60 to get an object, then performs two
 *   Cfront-style virtual calls using vtable offsets 0x14 (slot 2) and 0x1c (slot 1). The
 *   return values from these calls are passed as arguments to copy_bytes_to_struct_field
 *   along with param_2. The specific roles of the virtual methods and the callee are
 *   unknown.
 * @end */

void invoke_two_virtual_methods_1051d0bc(int param_1,int param_2)

{
  void *pvVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = **(int **)(param_1 + 0x60);
  pvVar1 = (void *)(((vtbl_entry*)(iVar3))[3].fn)
                             ((int)*(int **)(param_1 + 0x60) + (int)((vtbl_entry*)(iVar3))[3].adj,param_2);
  iVar3 = **(int **)(param_1 + 0x60);
  uVar2 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x60) + (int)((vtbl_entry*)(iVar3))[2].adj);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,uVar2);
  return;
}

/* @k10d cls_105d6d30_new @ 0x1051d106
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105d6d30; returns param_1)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6d30 (vtable 0x105d6d30, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105d6d30; returns param_1
 * @end */

int cls_105d6d30_new(cls_105d6d30 *param_1,uint16_t *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  if ((param_1 != (cls_105d6d30 *)0x0) ||
     (param_1 = (cls_105d6d30 *)heap_alloc((void *)0xc), param_1 != (cls_105d6d30 *)0x0)) {
    uVar2 = param_3 * 2 + 2;
    usb_desc_base_new((UsbDescBase *)(uintptr_t)((cls_105b7e2c *)param_1),uVar2 & 0xff,3);
    ((cls_105b7e2c *)param_1)->field_0x8 = 0x105d6d30/*ROM*/;
    uVar1 = 2;
    if (2 < (int)uVar2) {
      do {
        usb_desc_base_set_u16((UsbDescBase *)(uintptr_t)(&param_1->base_105b7e2c),*param_2,uVar1,0);
        uVar1 = uVar1 + 2 & 0xff;
        param_2 = param_2 + 1;
      } while ((int)uVar1 < (int)uVar2);
    }
  }
  return (int)(cls_105b7e2c *)param_1;
}

/* @k10d cls_105d6d30_delete @ 0x1051d16c
 * name: verified (structural evidence: stores vtable 0x105d6d30 to *this; heap_free(this) under (param_2 & 1))
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6d30 (vtable 0x105d6d30): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6d30 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6d30_delete(cls_105d6d30 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6d30 *)0x0) {
    param_1->field_0x8 = 0x105d6d30/*ROM*/;
    usb_desc_base_delete((UsbDescBase *)(uintptr_t)((cls_105b7e2c *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_small_struct_or_alloc @ 0x1051d1a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void init_small_struct_or_alloc(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x10), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 1;
    *(uint32_t *)(param_1 + 4) = 0;
    param_1[8] = 1;
    param_1[9] = 1;
    *(uint16_t *)(param_1 + 10) = 0;
    *(uint16_t *)(param_1 + 0xc) = 0;
  }
  return;
}

/* @k10d free_if_flag_set_1051d1de @ 0x1051d1de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */

void free_if_flag_set_1051d1de(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d6d48_new @ 0x1051d1f6
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105d6d48; returns param_1)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6d48 (vtable 0x105d6d48, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105d6d48; returns param_1
 * @end */

cls_1059e458 * cls_105d6d48_new(cls_105d6d48 *param_1)

{
  cls_105d6d68 *pcVar1;
  
  if ((param_1 != (cls_105d6d48 *)0x0) ||
     (param_1 = (cls_105d6d48 *)heap_alloc((void *)0xc), param_1 != (cls_105d6d48 *)0x0)) {
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458));
    param_1->field_0x0 = (uintptr_t)((void *)0x105d6d48/*ROM*/);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
    pcVar1 = (cls_105d6d68 *)heap_alloc((void *)0x10);
    param_1->field_0x4 = (uintptr_t)((void *)pcVar1);
    if (pcVar1 != (cls_105d6d68 *)0x0) {
      cls_105d6d68_new(pcVar1);
      pcVar1->field_0xc = (uintptr_t)((void *)param_1);
    }
  }
  return (param_1 != (cls_105d6d48 *)0x0) ? &param_1->base_1059e458 : (cls_1059e458 *)0x0;
}

/* @k10d cls_105d6d48_delete @ 0x1051d25c
 * name: verified (structural evidence: stores vtable 0x105d6d48 to *this; heap_free(this) under (param_2 & 1))
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6d48 (vtable 0x105d6d48): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6d48 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6d48_delete(cls_105d6d48 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6d48 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105d6d48/*ROM*/;
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_message_0x118001 @ 0x1051d292
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object if a specific message ID matches and the object
 *   pointer is valid.
 * summary:
 *   Checks if param_2 equals 0x118001. If so, dereferences a pointer at offset 8 of param_1
 *   to get an object pointer. If the object is non-null, it performs a virtual call to slot
 *   3 (offset 0x1c) of the object's vtable, passing the adjusted object pointer and the
 *   constant 0x118001. Returns 1 unconditionally.
 * @end */

uint32_t dispatch_virtual_message_0x118001(cls_105d6d48 *param_1,int param_2)

{
  int *piVar1;
  
  if ((param_2 == 0x118001) && (piVar1 = (int *)param_1->field_0x8, piVar1 != (int *)0x0)) {
    (((vtbl_entry*)(*piVar1))[3].fn)
              ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0x118001);
  }
  return 1;
}

/* @k10d return_1_stub_1051d2c4 @ 0x1051d2c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 276_settings_manager (address-natural: after dispatch_virtual_message_0x118001 0x1051d292)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1051d2c4(void)

{
  return 1;
}
