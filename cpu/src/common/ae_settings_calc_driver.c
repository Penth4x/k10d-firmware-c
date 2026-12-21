#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "config_mgr_ops.h"
#include "exif_tag_entry.h"
#include "exif_datetime_codec.h"
#include "camera_model_info.h"
#include "rom_product_info.h"

/* @k10d cls_105d6dc8_new @ 0x1051dc12
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d6dc8; returns param_1)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6dc8 (vtable 0x105d6dc8, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d6dc8; returns param_1
 * @end */

void cls_105d6dc8_new(cls_105d6dc8 *param_1)

{
  if ((param_1 != (cls_105d6dc8 *)0x0) ||
     (param_1 = (cls_105d6dc8 *)heap_alloc((void *)4), param_1 != (cls_105d6dc8 *)0x0)) {
    param_1->field_0x0 = 0x105d6dc8/*ROM*/;
  }
  return;
}

/* @k10d cls_105d6dc8_delete @ 0x1051dc32
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for cls_105d6dc8: resets the vtable pointer and frees the object
 *   when the flag bit is set.
 * summary:
 *   Sets the object's vtable pointer to 0x105d6dc8 (its own vtable) to mark it as
 *   destroyed. If param_2 has bit 0 set, calls heap_free to release the object. This is
 *   virtual slot 1 of cls_105d6dc8, a 4-byte object, and follows the standard Cfront
 *   deleting-destructor pattern seen in the verified callers.
 * @end */

void cls_105d6dc8_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d6dc8/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d query_mode_state_if_type_three @ 0x1051dc52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t query_mode_state_if_type_three(uint32_t param_1,int *param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint16_t uVar3;
  
  uVar2 = 0;
  if (*(short *)(param_3 + 2) == 3) {
    uVar3 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),0);
    switch(uVar3) {
    case 1:
      iVar1 = 1;
      break;
    case 2:
      iVar1 = 2;
      break;
    case 3:
      iVar1 = 3;
      break;
    case 4:
      iVar1 = 4;
      break;
    case 5:
      iVar1 = 5;
      break;
    case 6:
      iVar1 = 6;
      break;
    case 7:
      iVar1 = 7;
      break;
    case 8:
      iVar1 = 8;
      break;
    default:
      iVar1 = 0;
    }
    *param_2 = iVar1;
    uVar2 = 1;
    if (iVar1 == 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d process_type2_event_and_store_result @ 0x1051dcb2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a type field in a struct, calls a handler if type is 2, and stores a status code
 *   in an output buffer.
 * summary:
 *   The function reads a 16-bit field at offset 2 of the struct pointed to by param_3. If
 *   the value is 2, it calls an unknown function at 0x104a8c94 with param_3, then calls
 *   check_string_fits_buffer with param_1, the result of the first call, and a 32-bit field
 *   at offset 4 of param_3. It stores a status value (1 or 2) at offset 0xa0 of the buffer
 *   pointed to by param_2. Returns 1 if the type was 2, otherwise 0.
 * @end */

uint32_t process_type2_event_and_store_result(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 2) {
    uVar1 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_3)));
    iVar2 = check_string_fits_buffer((uint32_t)(param_1),(void *)(uVar1),(int)(*(uint32_t *)(param_3 + 4)));
    uVar1 = 1;
    if (iVar2 == 0) {
      uVar1 = 2;
    }
    *(uint32_t *)(param_2 + 0xa0) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d dispatch_param3_handler @ 0x1051dcee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a type field in param_3 and conditionally calls a handler to set a status code
 *   in param_2.
 * summary:
 *   The function inspects the short value at offset 2 of param_3. If it equals 2, it calls
 *   an unknown function at 0x104a8c94 with param_3, then calls
 *   check_string_has_trailing_space with param_1, the result, and the value at param_3+4.
 *   It writes a status code (1 or 2) to param_2+0xa4 based on the return value of
 *   check_string_has_trailing_space. Returns 1 if the condition was met, 0 otherwise.
 * @end */

uint32_t dispatch_param3_handler(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 2) {
    uVar1 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_3)));
    iVar2 = check_string_has_trailing_space(param_1,(void *)uVar1,*(uint32_t *)(param_3 + 4));
    uVar1 = 1;
    if (iVar2 == 0) {
      uVar1 = 2;
    }
    *(uint32_t *)(param_2 + 0xa4) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d accumulate_array_values_by_type @ 0x1051dd2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool accumulate_array_values_by_type(uint32_t param_1,int param_2,void *param_3)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar3 = 0;
    if (*(int *)((int)param_3 + 4) != 0) {
      do {
        iVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),uVar3);
        iVar4 = iVar1 + iVar4;
        uVar3 = uVar3 + 1;
      } while (uVar3 < *(uint *)((int)param_3 + 4));
    }
  }
  else if ((*(short *)((int)param_3 + 2) == 3) && (uVar3 = 0, *(int *)((int)param_3 + 4) != 0)) {
    do {
      uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),uVar3);
      iVar4 = (uint)uVar2 + iVar4;
      uVar3 = uVar3 + 1;
    } while (uVar3 < *(uint *)((int)param_3 + 4));
  }
  *(int *)(param_2 + 0x18) = iVar4;
  return iVar4 != 0;
}

/* @k10d compute_offset_by_type @ 0x1051dda2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool compute_offset_by_type(uint32_t param_1,int param_2,void *param_3,int param_4)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
  }
  else if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    uVar1 = (uint)uVar2;
  }
  *(uint *)(param_2 + 0x30) = param_4 + uVar1;
  return uVar1 != 0;
}

/* @k10d dispatch_by_type_field_1051ddee @ 0x1051ddee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit type field at offset 2 of param_3 and calls a type-specific helper to
 *   fill param_2.
 * summary:
 *   Checks the short at param_3+2. If it is 4, calls read_table_entry_by_index(param_3,0)
 *   and stores the result in *param_2. If it is 3, calls
 *   read_u16_from_struct_array(param_3,0), stores the 16-bit result in *param_2, and
 *   returns true if non-zero. Otherwise sets *param_2 to 0 and returns false. The return
 *   value indicates whether a non-zero value was produced.
 * @end */

bool dispatch_by_type_field_1051ddee(uint32_t param_1,uint *param_2,void *param_3)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
    *param_2 = uVar1;
  }
  else if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    *param_2 = (uint)uVar2;
    uVar1 = (uint)uVar2;
  }
  else {
    *param_2 = 0;
  }
  return uVar1 != 0;
}

/* @k10d read_value_by_type_1051de34 @ 0x1051de34
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool read_value_by_type_1051de34(uint32_t param_1,int param_2,void *param_3)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
  }
  else if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    uVar1 = (uint)uVar2;
  }
  *(uint *)(param_2 + 4) = uVar1;
  return uVar1 != 0;
}

/* @k10d compute_offset_if_type_four @ 0x1051de7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a boolean indicating if a helper offset was computed and stores the sum of
 *   param_4 and that offset at param_2+0x30.
 * summary:
 *   Checks if the short at param_3+2 equals 4. If so, calls
 *   read_table_entry_by_index(param_3, 0) to get an offset; otherwise uses 0. Stores
 *   param_4 plus this offset into the integer at param_2+0x30. Returns true if the offset
 *   was non-zero.
 * @end */

bool compute_offset_if_type_four(uint32_t param_1,int param_2,void *param_3,int param_4)

{
  int iVar1;
  
  if (*(short *)((int)param_3 + 2) == 4) {
    iVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
  }
  else {
    iVar1 = 0;
  }
  *(int *)(param_2 + 0x30) = param_4 + iVar1;
  return iVar1 != 0;
}

/* @k10d check_object_type_and_query @ 0x1051deb6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field in param_3 equals 4 and if so calls a helper to get a value, storing
 *   it in param_2.
 * summary:
 *   The function reads a short integer at offset 2 of the object pointed to by param_3. If
 *   this value is 4, it calls read_table_entry_by_index with param_3 and 0 to retrieve an
 *   integer. This result (or 0 if the check failed) is written to offset 0x18 of the memory
 *   location pointed to by param_2. The function returns true if the retrieved value is
 *   non-zero.
 * @end */

bool check_object_type_and_query(uint32_t param_1,int param_2,void *param_3)

{
  int iVar1;
  
  if (*(short *)((int)param_3 + 2) == 4) {
    iVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
  }
  else {
    iVar1 = 0;
  }
  *(int *)(param_2 + 0x18) = iVar1;
  return iVar1 != 0;
}

/* @k10d query_status_code_and_map @ 0x1051deea
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status field in param_3 and maps the return value of
 *   read_u16_from_struct_array to a small integer code stored in param_2.
 * summary:
 *   The function first checks if the short at offset 2 of param_3 equals 3. If so, it calls
 *   read_u16_from_struct_array with param_3 and 0. The return value is mapped: 7 or 6
 *   becomes 1, 1 becomes 0, 0x8005 becomes 2, 0xffff becomes 3, and other values < 8 become
 *   -1 (0xffffffff). This result is written to offset 0x1c of param_2. The function returns
 *   1 if the initial check passed, otherwise 0. The specific meaning of the status codes
 *   and the role of read_u16_from_struct_array are not determinable from the provided
 *   information.
 * @end */

uint32_t query_status_code_and_map(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),0);
    uVar1 = 0xffffffff;
    if (uVar2 == 7) {
      uVar1 = 1;
    }
    else if (uVar2 < 8) {
      if (uVar2 == 1) {
        uVar1 = 0;
      }
      else if (uVar2 == 6) {
        uVar1 = 1;
      }
    }
    else if (uVar2 == 0x8005) {
      uVar1 = 2;
    }
    else if (uVar2 == 0xffff) {
      uVar1 = 3;
    }
    *(uint32_t *)(param_2 + 0x1c) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_status_and_set_result @ 0x1051df52
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status field in a struct and conditionally sets a result value based on a
 *   helper's return code.
 * summary:
 *   The function checks if the short value at offset 2 of the struct pointed to by param_3
 *   is equal to 3. If so, it calls read_u16_from_struct_array with param_3 and 0. Based on
 *   the return value of that call (2, -0x7fdd, or other), it sets the 4-byte value at
 *   offset 0x20 of the struct pointed to by param_2 to 0, 3, or -1 respectively. It returns
 *   1 if the initial condition was met, otherwise 0. The specific meaning of the status
 *   codes and the helper function is not clear from the provided context.
 * @end */

uint32_t check_status_and_set_result(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  short sVar2;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 3) {
    sVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),0);
    uVar1 = 0xffffffff;
    if (sVar2 == 2) {
      uVar1 = 0;
    }
    else if (sVar2 == -0x7fdd) {
      uVar1 = 3;
    }
    *(uint32_t *)(param_2 + 0x20) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_status_and_set_flag @ 0x1051df96
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status field in a structure and conditionally sets a result flag in another
 *   structure.
 * summary:
 *   The function checks if the short value at offset 2 of the structure pointed to by
 *   param_3 is equal to 3. If so, it calls read_u16_from_struct_array with param_3 and 0.
 *   Based on the return value of that call (1, 2, or other), it sets the 4-byte value at
 *   offset 0x28 of the structure pointed to by param_2 to 1, 0, or -1 respectively. It
 *   returns 1 if the initial condition was met, otherwise 0.
 * @end */

uint32_t check_status_and_set_flag(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  short sVar2;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 3) {
    sVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),0);
    uVar1 = 0xffffffff;
    if (sVar2 == 2) {
      uVar1 = 0;
    }
    else if (sVar2 == 1) {
      uVar1 = 1;
    }
    *(uint32_t *)(param_2 + 0x28) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_uniform_array_values @ 0x1051dfd6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Verifies that all elements in an array are identical and stores the common value in a
 *   struct field.
 * summary:
 *   The function checks if a field at offset 2 of param_3 equals 3. If so, it iterates
 *   through an array pointed to by param_3, using the count at offset 4, calling
 *   read_u16_from_struct_array to retrieve each element. It compares each element to the
 *   first one; if all match, it stores the value at offset 0x24 of param_2 and returns 1.
 *   If a mismatch is found, it stores 0 and returns 1. If the initial check fails, it
 *   returns 0.
 * @end */

uint32_t check_uniform_array_values(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 3) {
    sVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),0);
    uVar4 = 1;
    if (1 < *(uint *)(param_3 + 4)) {
      do {
        sVar3 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),uVar4);
        if (sVar3 != sVar2) {
          sVar2 = 0;
          break;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < *(uint *)(param_3 + 4));
    }
    *(short *)(param_2 + 0x24) = sVar2;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_and_copy_if_type_two @ 0x1051e02a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_and_copy_if_type_two(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  byte *pbVar2;
  bool bVar3;
  
  bVar3 = *(short *)((int)param_3 + 2) == 2;
  if (bVar3) {
    uVar1 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    pbVar2 = (byte *)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_3)));
    exif_datetime_codec_parse((ExifDatetimeCodec *)(uintptr_t)(uVar1),pbVar2,(uint16_t *)(param_2 + 0xb4));
    *(uint32_t *)(param_2 + 0xb0) = 1;
  }
  return bVar3;
}

/* @k10d check_type_and_copy_two_values_1051e070 @ 0x1051e070
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field at offset 2 of param_3 equals 5, and if so, copies two values from
 *   param_3 into param_2.
 * summary:
 *   The function tests if the short value at param_3 + 2 is equal to 5. If the condition is
 *   met, it calls read_table_entry_by_index twice with param_3 and indices 0 and 1, storing
 *   the results at param_2 + 0x2c and param_2 + 0x30 respectively. It returns true if the
 *   type check passed, false otherwise. The specific role of read_table_entry_by_index and
 *   the meaning of the values are not clear from the provided context.
 * @end */

bool check_type_and_copy_two_values_1051e070(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  bool bVar2;
  
  bVar2 = *(short *)((int)param_3 + 2) == 5;
  if (bVar2) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
    *(uint32_t *)(param_2 + 0x2c) = uVar1;
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),1);
    *(uint32_t *)(param_2 + 0x30) = uVar1;
  }
  return bVar2;
}

/* @k10d check_type_and_copy_two_values_1051e0ac @ 0x1051e0ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field at offset 2 of param_3 equals 5, and if so, copies two values from
 *   param_3 into param_2.
 * summary:
 *   The function tests whether the short value at offset 2 of the object pointed to by
 *   param_3 is equal to 5. If the condition is true, it calls read_table_entry_by_index
 *   twice with indices 0 and 1, storing the results at offsets 0x34 and 0x38 of param_2. It
 *   returns true if the type check passed, false otherwise. The specific role of
 *   read_table_entry_by_index and the meaning of the value 5 are not determinable from the
 *   provided context.
 * @end */

bool check_type_and_copy_two_values_1051e0ac(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  bool bVar2;
  
  bVar2 = *(short *)((int)param_3 + 2) == 5;
  if (bVar2) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
    *(uint32_t *)(param_2 + 0x34) = uVar1;
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),1);
    *(uint32_t *)(param_2 + 0x38) = uVar1;
  }
  return bVar2;
}

/* @k10d map_mode_status_to_code @ 0x1051e0e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t map_mode_status_to_code(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    if (uVar2 == 4) {
      uVar1 = 4;
    }
    else if (uVar2 < 5) {
      if (uVar2 == 1) {
        uVar1 = 1;
      }
      else if (uVar2 == 2) {
        uVar1 = 2;
      }
      else if (uVar2 == 3) {
        uVar1 = 3;
      }
      else {
        uVar1 = 0;
      }
    }
    else if (uVar2 == 5) {
      uVar1 = 5;
    }
    else if (uVar2 == 6) {
      uVar1 = 6;
    }
    else if (uVar2 == 0xff) {
      uVar1 = 7;
    }
    else {
      uVar1 = 0;
    }
    *(uint32_t *)(param_2 + 0x48) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_type_and_store_result @ 0x1051e158
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_type_and_store_result(uint32_t param_1,int param_2,void *param_3)

{
  ushort uVar1;
  bool bVar2;
  
  bVar2 = *(short *)((int)param_3 + 2) == 3;
  if (bVar2) {
    uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    *(uint *)(param_2 + 0x4c) = (uint)uVar1;
  }
  return bVar2;
}

/* @k10d check_and_extract_pair_values @ 0x1051e182
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field in param_3 equals 10 and if so, extracts two values via a callee into
 *   param_2.
 * summary:
 *   The function tests if the short value at offset 2 of param_3 is 10. If true, it sets a
 *   flag at offset 0x3c of param_2 to 1 and calls read_table_entry_by_index twice with
 *   indices 0 and 1, storing the results at offsets 0x40 and 0x44 of param_2. It returns
 *   the result of the initial check.
 * @end */

bool check_and_extract_pair_values(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  bool bVar2;
  
  bVar2 = *(short *)((int)param_3 + 2) == 10;
  if (bVar2) {
    *(uint32_t *)(param_2 + 0x3c) = 1;
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
    *(uint32_t *)(param_2 + 0x40) = uVar1;
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),1);
    *(uint32_t *)(param_2 + 0x44) = uVar1;
  }
  return bVar2;
}

/* @k10d check_and_copy_two_values @ 0x1051e1c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field at offset 2 of param_3 equals 5, and if so, copies two values from
 *   param_3 to offsets 0x7c and 0x80 of param_2.
 * summary:
 *   The function tests whether the short integer at offset 2 of the object pointed to by
 *   param_3 is equal to 5. If the condition is met, it calls read_table_entry_by_index
 *   twice with indices 0 and 1, storing the results into param_2 at offsets 0x7c and 0x80
 *   respectively. It returns true if the initial check passed, false otherwise. The
 *   specific role of read_table_entry_by_index and the meaning of the value 5 are not
 *   determinable from the provided context.
 * @end */

bool check_and_copy_two_values(uint32_t param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  bool bVar2;
  
  bVar2 = *(short *)((int)param_3 + 2) == 5;
  if (bVar2) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
    *(uint32_t *)(param_2 + 0x7c) = uVar1;
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),1);
    *(uint32_t *)(param_2 + 0x80) = uVar1;
  }
  return bVar2;
}

/* @k10d query_param_by_type @ 0x1051e200
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from a parameter object based on its type field and returns a non-zero
 *   success flag.
 * summary:
 *   Checks the short at offset 2 of param_3. If it is 4, calls read_table_entry_by_index;
 *   if 3, calls read_u16_from_struct_array; otherwise sets the output to 0. Stores the
 *   result in *param_2 and returns whether the result is non-zero. The specific meaning of
 *   the types and the callees is not determinable from the provided context.
 * @end */

bool query_param_by_type(uint32_t param_1,int *param_2,void *param_3)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
    *param_2 = uVar1;
  }
  else if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    *param_2 = (uint)uVar2;
    uVar1 = (uint)uVar2;
  }
  else {
    *param_2 = 0;
  }
  return uVar1 != 0;
}

/* @k10d read_value_by_type_1051e246 @ 0x1051e246
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool read_value_by_type_1051e246(uint32_t param_1,int param_2,void *param_3)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
  }
  else if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    uVar1 = (uint)uVar2;
  }
  *(uint *)(param_2 + 4) = uVar1;
  return uVar1 != 0;
}

/* @k10d parse_two_byte_ascii_values @ 0x1051e28e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool parse_two_byte_ascii_values(uint32_t param_1,int param_2,void *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  
  bVar5 = *(short *)((int)param_3 + 2) == 7;
  if (bVar5) {
    bVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    bVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)((int)param_3),1);
    bVar3 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)((int)param_3),2);
    bVar4 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)((int)param_3),3);
    *(uint *)(param_2 + 0xa8) = (bVar1 - 0x30) * 10 + (bVar2 - 0x30) & 0xffff;
    *(uint *)(param_2 + 0xac) = (bVar3 - 0x30) * 10 + (bVar4 - 0x30) & 0xffff;
  }
  return bVar5;
}

/* @k10d check_string_fits_buffer @ 0x1051e304
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a concatenated string from three sources fits within a given length limit and
 *   copies it if it does.
 * summary:
 *   The function initializes a local buffer via heap_alloc_one_byte_1045926e, retrieves
 *   three string pointers (one from the buffer, one from a fixed address 0x105d6dd8, and
 *   one via a virtual call), and sums their lengths using count_string_bytes. If the total
 *   length is less than param_3, it copies the concatenated result into param_2 using
 *   compare_byte_arrays. It then scans the copied string to determine if it consists
 *   entirely of spaces or null characters, returning 1 if so, or 0 otherwise. The local
 *   buffer is cleaned up via heap_free_if_flagged before returning.
 * @end */

uint32_t check_string_fits_buffer(uint32_t param_1,void *param_2,int param_3)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  void *pvVar5;
  uint32_t uStack_10;
  uint8_t uStack_9;
  
  uStack_10 = 0;
  camera_model_info_new((int)&uStack_9);
  pcVar1 = (char *)camera_model_info_get_maker_short((uint32_t)(&uStack_9));
  iVar2 = count_string_bytes(pcVar1);
  iVar3 = count_string_bytes((char *)0x105d6dd8/*ROM*/);
  pcVar1 = (char *)rom_info_get_model_name(&uStack_9);
  iVar4 = count_string_bytes(pcVar1);
  iVar4 = iVar2 + iVar3 + iVar4;
  if (iVar4 < param_3) {
    pvVar5 = (void *)camera_model_info_get_model_name((uint32_t)(&uStack_9));
    iVar2 = compare_byte_arrays(param_2,pvVar5,iVar4);
    if (iVar2 == 0) {
      uStack_10 = 1;
      do {
        iVar4 = iVar4 + 1;
        if (param_3 <= iVar4) goto LAB_1051e39c;
      } while ((*(char *)((int)param_2 + iVar4) == ' ') || (*(char *)((int)param_2 + iVar4) == '\0')
              );
      uStack_10 = 0;
    }
  }
LAB_1051e39c:
  camera_model_info_delete(&uStack_9,2);
  return uStack_10;
}

/* @k10d check_string_has_trailing_space @ 0x1051e3b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a string's content, up to a given length, ends with a space character.
 * summary:
 *   The function initializes a local buffer via heap_alloc_one_byte_1045926e, retrieves a
 *   string pointer, and gets its length via count_string_bytes. If the length is less than
 *   param_3, it copies data into the buffer using compare_byte_arrays and checks if the
 *   character at the copied length is a space. It returns 1 if a trailing space is found,
 *   otherwise 0, and cleans up the buffer with heap_free_if_flagged.
 * @end */

uint32_t check_string_has_trailing_space(uint32_t param_1,void *param_2,int param_3)

{
  char *pcVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  uint32_t uVar5;
  uint8_t uStack_9;
  
  camera_model_info_new((int)&uStack_9);
  pcVar1 = (char *)rom_info_get_model_name(&uStack_9);
  iVar2 = count_string_bytes(pcVar1);
  uVar5 = 0;
  if (iVar2 < param_3) {
    pvVar3 = (void *)rom_info_get_model_name(&uStack_9);
    iVar4 = compare_byte_arrays(pvVar3,param_2,iVar2);
    if ((iVar4 == 0) && (*(char *)((int)param_2 + iVar2) == ' ')) {
      uVar5 = 1;
    }
  }
  camera_model_info_delete(&uStack_9,2);
  return uVar5;
}

/* @k10d init_0x50_byte_object_1051e422 @ 0x1051e422
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void init_0x50_byte_object_1051e422(uint8_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x50), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 9;
    param_1[2] = 3;
    param_1[3] = 3;
    param_1[4] = 0;
    param_1[5] = 0;
    iVar1 = 0;
    *(uint16_t *)(param_1 + 6) = 0;
    *(uint16_t *)(param_1 + 8) = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0x4c] = 0;
    iVar2 = 3;
    do {
      *(uint32_t *)(param_1 + iVar1 + 0xc) = 0;
      *(uint32_t *)(param_1 + iVar1 + 0x10) = 0;
      *(uint32_t *)(param_1 + iVar1 + 0x14) = 0;
      *(uint32_t *)(param_1 + iVar1 + 0x18) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x10;
    } while (-1 < iVar2);
  }
  return;
}

/* @k10d free_heap_if_flagged_1051e492 @ 0x1051e492
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_1051e492(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d store_byte_to_pointer_1051e4aa @ 0x1051e4aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void store_byte_to_pointer_1051e4aa(uint8_t *param_1,uint8_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d write_byte_at_offset_one @ 0x1051e4ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_at_offset_one(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 1) = param_2;
  return;
}

/* @k10d write_two_bytes_at_offset @ 0x1051e4b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_two_bytes_at_offset(int param_1,uint8_t param_2,uint8_t param_3)

{
  *(uint8_t *)(param_1 + 2) = param_2;
  *(uint8_t *)(param_1 + 3) = param_3;
  return;
}

/* @k10d write_byte_at_offset_four @ 0x1051e4be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_at_offset_four(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d set_byte_at_offset_five @ 0x1051e4c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void set_byte_at_offset_five(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 5) = param_2;
  return;
}

/* @k10d write_two_bytes_to_offset_six_1051e4ca @ 0x1051e4ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_two_bytes_to_offset_six_1051e4ca(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 6) = param_2;
  return;
}

/* @k10d write_two_bytes_at_offset_eight_1051e4d0 @ 0x1051e4d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_two_bytes_at_offset_eight_1051e4d0(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d store_byte_at_offset_10 @ 0x1051e4d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void store_byte_at_offset_10(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 10) = param_2;
  return;
}

/* @k10d set_byte_at_offset_11 @ 0x1051e4dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void set_byte_at_offset_11(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0xb) = param_2;
  return;
}

/* @k10d write_array_element_1051e4e2 @ 0x1051e4e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into an array at a computed offset.
 * summary:
 *   The function stores param_3 into the memory location param_1 + 0xc + param_2 * 4. This
 *   is a simple array element write where param_1 is the base pointer, param_2 is the
 *   index, and 0xc is a fixed offset (likely a struct header or base offset). No callees
 *   are involved.
 * @end */

void write_array_element_1051e4e2(int param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0xc + param_2 * 4) = param_3;
  return;
}

/* @k10d store_byte_at_offset_0x4c @ 0x1051e4ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void store_byte_at_offset_0x4c(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x4c) = param_2;
  return;
}

/* @k10d read_byte_at_offset_one_1051e4f6 @ 0x1051e4f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the byte located at offset 1 from the given pointer.
 * summary:
 *   The function takes a single pointer argument and dereferences the memory location at
 *   offset 1. It has no callees and performs no side effects. The specific data structure
 *   or subsystem context is not determinable from the pseudocode alone.
 * @end */

uint8_t read_byte_at_offset_one_1051e4f6(int param_1)

{
  return *(uint8_t *)(param_1 + 1);
}

/* @k10d read_byte_at_offset_four_1051e508 @ 0x1051e508
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_four_1051e508(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}

/* @k10d read_byte_at_offset_five_1051e50e @ 0x1051e50e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_five_1051e50e(int param_1)

{
  return *(uint8_t *)(param_1 + 5);
}

/* @k10d read_offset_six_word_1051e514 @ 0x1051e514
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 6 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 16-bit memory read from the address param_1 + 6 and
 *   returns it. It has no callees and no side effects. The specific role of the object at
 *   offset 6 cannot be determined from this code alone.
 * @end */

uint16_t read_offset_six_word_1051e514(int param_1)

{
  return *(uint16_t *)(param_1 + 6);
}

/* @k10d read_offset_8_word @ 0x1051e51a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 8 of the object pointed to by param_1.
 * summary:
 *   The function performs a single memory read of an undefined2 (16-bit) value from the
 *   address param_1 + 8. It has no callees and no side effects. The specific role of the
 *   object or the meaning of the field at offset 8 cannot be determined from the provided
 *   pseudocode and caller addresses alone.
 * @end */

uint16_t read_offset_8_word(int param_1)

{
  return *(uint16_t *)(param_1 + 8);
}

/* @k10d read_byte_at_offset_10_1051e520 @ 0x1051e520
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_10_1051e520(int param_1)

{
  return *(uint8_t *)(param_1 + 10);
}

/* @k10d read_byte_at_offset_11 @ 0x1051e526
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_11(int param_1)

{
  return *(uint8_t *)(param_1 + 0xb);
}

/* @k10d read_array_element_at_offset @ 0x1051e52c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value at a computed offset within a memory block.
 * summary:
 *   The function calculates an address by adding 0xc to param_1 and adding param_2
 *   multiplied by 4. It then dereferences this address and returns the 32-bit value stored
 *   there. This is a simple array access helper with a fixed header offset of 12 bytes.
 * @end */

uint32_t read_array_element_at_offset(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + 0xc + param_2 * 4);
}

/* @k10d read_table_entry_at_offset @ 0x1051e536
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at a computed offset within a table pointed to by
 *   param_1.
 * summary:
 *   The function calculates an address by adding param_1, 0xc, and param_2 multiplied by 4.
 *   It then dereferences the pointer at that address and returns the 16-bit value it points
 *   to. This pattern is typical for accessing elements in a table of pointers or a
 *   structure with a header followed by an array of pointers.
 * @end */

uint16_t read_table_entry_at_offset(int param_1,int param_2)

{
  return **(uint16_t **)(param_1 + 0xc + param_2 * 4);
}

/* @k10d read_second_word_from_pointer_array @ 0x1051e542
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint16_t read_second_word_from_pointer_array(int param_1,int param_2)

{
  return *(uint16_t *)(*(int *)(param_1 + 0xc + param_2 * 4) + 2);
}

/* @k10d call_via_indexed_pointer @ 0x1051e550
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void call_via_indexed_pointer(int param_1,int param_2,int param_3)

{
  read_byte_at_offset_1051ed64(*(void **)(param_1 + 0xc + param_2 * 4),param_3);
  return;
}

/* @k10d write_entry_via_offset @ 0x1051e568
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from an array at a computed offset and passes it with a value to a
 *   callee.
 * summary:
 *   The function computes an index into an array of pointers using param_2, dereferences
 *   the entry at offset 0xc + param_2*4 within the object pointed to by param_1, and passes
 *   that pointer along with param_3 to find_first_active_entry. It acts as a thin wrapper
 *   that indirections through a table before calling the helper. No camera-specific
 *   behavior is evident from the code alone.
 * @end */

void write_entry_via_offset(int param_1,int param_2,int param_3)

{
  find_first_active_entry(*(int *)(param_1 + 0xc + param_2 * 4),param_3);
  return;
}

/* @k10d compare_bytes_at_offsets_1051e580 @ 0x1051e580
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if the byte at offset 5 of the given pointer is less than the byte at
 *   offset 3.
 * summary:
 *   The function performs a simple unsigned byte comparison between two fields within a
 *   structure pointed to by param_1. It loads the byte at offset 5 and the byte at offset
 *   3, then returns the result of the less-than comparison. No other side effects or memory
 *   writes occur.
 * @end */

bool compare_bytes_at_offsets_1051e580(int param_1)

{
  return *(byte *)(param_1 + 5) < *(byte *)(param_1 + 3);
}

/* @k10d check_byte_range_condition_1051e592 @ 0x1051e592
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_byte_range_condition_1051e592(int param_1)

{
  return (uint)*(byte *)(param_1 + 4) <= (uint)*(byte *)(param_1 + 5) + (uint)*(byte *)(param_1 + 3)
  ;
}

/* @k10d check_byte_at_offset_five_1051e668 @ 0x1051e668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_byte_at_offset_five_1051e668(int param_1)

{
  return *(char *)(param_1 + 5) == '\0';
}

/* @k10d check_byte_increment_1051e676 @ 0x1051e676
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_byte_increment_1051e676(int param_1)

{
  return (int)*(byte *)(param_1 + 5) == *(byte *)(param_1 + 4) - 1;
}

/* @k10d subtract_byte_from_byte_1051e68a @ 0x1051e68a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void subtract_byte_from_byte_1051e68a(int param_1)

{
  if (*(byte *)(param_1 + 3) <= *(byte *)(param_1 + 5)) {
    *(byte *)(param_1 + 5) = *(byte *)(param_1 + 5) - *(byte *)(param_1 + 3);
  }
  return;
}

/* @k10d adjust_byte_field_with_wrap @ 0x1051e69e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Adds byte at offset 3 to byte at offset 5, storing result if less than limit at offset
 *   4.
 * summary:
 *   The function reads three bytes from a structure pointed to by param_1: a value at
 *   offset 5, an increment at offset 3, and a limit at offset 4. It sums the value and
 *   increment, and if the sum is less than the limit, it writes the sum back to offset 5.
 *   This appears to be a simple bounded increment operation on a small integer field within
 *   a data structure. No callees are involved.
 * @end */

void adjust_byte_field_with_wrap(int param_1)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(param_1 + 5) + (uint)*(byte *)(param_1 + 3);
  if (uVar1 < *(byte *)(param_1 + 4)) {
    *(char *)(param_1 + 5) = (char)uVar1;
  }
  return;
}

/* @k10d decrement_byte_at_offset_5_1051e6b6 @ 0x1051e6b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void decrement_byte_at_offset_5_1051e6b6(int param_1)

{
  if (*(char *)(param_1 + 5) != '\0') {
    *(char *)(param_1 + 5) = *(char *)(param_1 + 5) + -1;
  }
  return;
}

/* @k10d increment_byte_if_below_limit_1051e6c6 @ 0x1051e6c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void increment_byte_if_below_limit_1051e6c6(int param_1)

{
  if (*(byte *)(param_1 + 5) + 1 < (int)*(byte *)(param_1 + 4)) {
    *(byte *)(param_1 + 5) = *(byte *)(param_1 + 5) + 1;
  }
  return;
}

/* @k10d increment_modulo_counter_1051e6de @ 0x1051e6de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void increment_modulo_counter_1051e6de(int param_1)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = (uint)*(byte *)(param_1 + 4);
  if (uVar4 != 0) {
    uVar5 = (uint)*(byte *)(param_1 + 3);
    uVar1 = ((int)(uVar4 - 1) / (int)uVar5) * uVar5 + (uint)*(byte *)(param_1 + 5) % uVar5;
    uVar2 = uVar1 & 0xff;
    cVar3 = (char)uVar1;
    if (uVar4 <= uVar2) {
      if (uVar2 < uVar5) {
        cVar3 = (char)(uVar4 - 1);
      }
      else {
        cVar3 = cVar3 - *(byte *)(param_1 + 3);
      }
    }
    *(char *)(param_1 + 5) = cVar3;
  }
  return;
}

/* @k10d decrement_cyclic_index_1051e7aa @ 0x1051e7aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Decments a byte index at offset 5, wrapping around a modulus stored at offset 3.
 * summary:
 *   The function reads a flag at offset 4 of the structure pointed to by param_1. If the
 *   flag is non-zero, it computes the value at offset 5 modulo the value at offset 3. If
 *   the flag is less than or equal to this modulo result, it decrements the flag by 1 and
 *   stores it back at offset 5. This logic implements a cyclic decrement with a wrap-around
 *   condition based on the modulus.
 * @end */

void decrement_cyclic_index_1051e7aa(int param_1)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  
  bVar1 = *(byte *)(param_1 + 4);
  if (bVar1 != 0) {
    uVar3 = (uint)*(byte *)(param_1 + 5) % (uint)*(byte *)(param_1 + 3);
    cVar2 = (char)uVar3;
    if (bVar1 <= uVar3) {
      cVar2 = bVar1 - 1;
    }
    *(char *)(param_1 + 5) = cVar2;
  }
  return;
}

/* @k10d decrement_byte_at_offset_four @ 0x1051e81a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void decrement_byte_at_offset_four(int param_1)

{
  if (*(char *)(param_1 + 4) != '\0') {
    *(char *)(param_1 + 5) = *(char *)(param_1 + 4) + -1;
  }
  return;
}

/* @k10d clear_byte_at_offset_five_1051e82a @ 0x1051e82a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   If the byte at offset 4 of the object is non-zero, sets the byte at offset 5 to zero.
 * summary:
 *   The function checks the byte at param_1 + 4. If it is not null, it writes 0 to the byte
 *   at param_1 + 5. It has no callees and performs a simple conditional byte clear on a
 *   structure passed in param_1.
 * @end */

void clear_byte_at_offset_five_1051e82a(int param_1)

{
  if (*(char *)(param_1 + 4) != '\0') {
    *(uint8_t *)(param_1 + 5) = 0;
  }
  return;
}

/* @k10d read_byte_at_offset_0x4c_1051e83a @ 0x1051e83a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_0x4c_1051e83a(int param_1)

{
  return *(uint8_t *)(param_1 + 0x4c);
}

/* @k10d init_0x50_byte_object_1051e840 @ 0x1051e840
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x50-byte object if needed and zero-initializes its fields with a few small
 *   constants.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(0x50) to obtain a new object. Sets the first byte
 *   to 0, the next three bytes to 6, 2, and 3, and zero-fills the remainder including a
 *   3-iteration loop over 0x10-byte strides. The caller cls_10557a18_new uses this to
 *   initialize a 0x140-byte class object, but this function only handles the first 0x50
 *   bytes.
 * @end */

void init_0x50_byte_object_1051e840(uint8_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x50), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 6;
    param_1[2] = 2;
    param_1[3] = 3;
    param_1[4] = 0;
    param_1[5] = 0;
    iVar1 = 0;
    *(uint16_t *)(param_1 + 6) = 0;
    *(uint16_t *)(param_1 + 8) = 0;
    param_1[10] = 0;
    param_1[0x4c] = 0;
    iVar2 = 3;
    do {
      *(uint32_t *)(param_1 + iVar1 + 0xc) = 0;
      *(uint32_t *)(param_1 + iVar1 + 0x10) = 0;
      *(uint32_t *)(param_1 + iVar1 + 0x14) = 0;
      *(uint32_t *)(param_1 + iVar1 + 0x18) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x10;
    } while (-1 < iVar2);
  }
  return;
}

/* @k10d free_heap_if_flagged_1051e8ae @ 0x1051e8ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_1051e8ae(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d store_byte_to_pointer_1051e8c6 @ 0x1051e8c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void store_byte_to_pointer_1051e8c6(uint8_t *param_1,uint8_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d set_second_byte_of_struct @ 0x1051e8ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes the second byte of a memory location pointed to by param_1 with the value of
 *   param_2.
 * summary:
 *   The function performs a single byte write to the address (param_1 + 1). It has no
 *   callees and no other side effects. The role of the data structure is not determinable
 *   from the pseudocode alone.
 * @end */

void set_second_byte_of_struct(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 1) = param_2;
  return;
}

/* @k10d FUN_1051e8d0 @ 0x1051e8d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 277_ae_settings_manager (address-natural: after set_second_byte_of_struct 0x1051e8ca)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1051e8d0(int param_1,uint8_t param_2,uint8_t param_3)

{
  *(uint8_t *)(param_1 + 2) = param_2;
  *(uint8_t *)(param_1 + 3) = param_3;
  return;
}

/* @k10d set_byte_at_offset_four @ 0x1051e8da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void set_byte_at_offset_four(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d write_byte_at_offset_five @ 0x1051e8e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_at_offset_five(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 5) = param_2;
  return;
}

/* @k10d write_two_bytes_at_offset_six @ 0x1051e8e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_two_bytes_at_offset_six(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 6) = param_2;
  return;
}

/* @k10d write_two_bytes_at_offset_eight_1051e8ec @ 0x1051e8ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_two_bytes_at_offset_eight_1051e8ec(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d set_byte_at_offset_10 @ 0x1051e8f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void set_byte_at_offset_10(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 10) = param_2;
  return;
}

/* @k10d write_array_element_1051e8f8 @ 0x1051e8f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into an array at a computed offset.
 * summary:
 *   The function stores param_3 into the memory location param_1 + 0xc + param_2 * 4. It
 *   acts as a simple setter for an element in a structure or array where the first 3 bytes
 *   (0xc offset) are skipped. No other side effects or callees are present.
 * @end */

void write_array_element_1051e8f8(int param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0xc + param_2 * 4) = param_3;
  return;
}

/* @k10d write_byte_to_offset_0x4c @ 0x1051e902
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x4c(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x4c) = param_2;
  return;
}

/* @k10d read_byte_at_offset_one_1051e90c @ 0x1051e90c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_one_1051e90c(int param_1)

{
  return *(uint8_t *)(param_1 + 1);
}

/* @k10d read_byte_at_offset_four_1051e91e @ 0x1051e91e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_four_1051e91e(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}

/* @k10d read_byte_at_offset_five_1051e924 @ 0x1051e924
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_five_1051e924(int param_1)

{
  return *(uint8_t *)(param_1 + 5);
}

/* @k10d read_offset_six_word_1051e92a @ 0x1051e92a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint16_t read_offset_six_word_1051e92a(int param_1)

{
  return *(uint16_t *)(param_1 + 6);
}

/* @k10d read_offset_8_field @ 0x1051e930
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 8 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 16-bit memory read from the address param_1 + 8 and
 *   returns it. It has no callees and no side effects. The caller process_exposure_sequence
 *   uses this to extract a specific field from a data structure, but the structure's
 *   meaning is not determinable from this function alone.
 * @end */

uint16_t read_offset_8_field(int param_1)

{
  return *(uint16_t *)(param_1 + 8);
}

/* @k10d read_byte_at_offset_10_1051e936 @ 0x1051e936
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_10_1051e936(int param_1)

{
  return *(uint8_t *)(param_1 + 10);
}

/* @k10d read_pointer_from_table @ 0x1051e946
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at an offset computed from a base pointer and an index.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2), adds 0xc to the
 *   base, multiplies the index by 4, and dereferences the resulting address to return a
 *   16-bit value. It acts as a simple table lookup or array accessor. No callees are
 *   involved, and the specific data structure or subsystem is not identifiable from the
 *   code alone.
 * @end */

uint16_t read_pointer_from_table(int param_1,int param_2)

{
  return **(uint16_t **)(param_1 + 0xc + param_2 * 4);
}

/* @k10d call_function_from_table @ 0x1051e952
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_function_from_table(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = FUN_1051f00e((int)(*(uint32_t *)(param_1 + 0xc + param_2 * 4)));
  return uVar1;
}

/* @k10d compare_bytes_at_offsets_1051e968 @ 0x1051e968
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if the byte at offset 5 of the given pointer is less than the byte at
 *   offset 3.
 * summary:
 *   The function performs a simple unsigned byte comparison between two fields within a
 *   structure pointed to by param_1. It loads the byte at offset 5 and the byte at offset
 *   3, then returns the result of the less-than comparison. No other side effects or memory
 *   writes occur.
 * @end */

bool compare_bytes_at_offsets_1051e968(int param_1)

{
  return *(byte *)(param_1 + 5) < *(byte *)(param_1 + 3);
}

/* @k10d check_byte_range_condition_1051e97a @ 0x1051e97a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_byte_range_condition_1051e97a(int param_1)

{
  return (uint)*(byte *)(param_1 + 4) <= (uint)*(byte *)(param_1 + 5) + (uint)*(byte *)(param_1 + 3)
  ;
}

/* @k10d check_byte_at_offset_five_1051ea50 @ 0x1051ea50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_byte_at_offset_five_1051ea50(int param_1)

{
  return *(char *)(param_1 + 5) == '\0';
}

/* @k10d check_byte_increment_1051ea5e @ 0x1051ea5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

bool check_byte_increment_1051ea5e(int param_1)

{
  return (int)*(byte *)(param_1 + 5) == *(byte *)(param_1 + 4) - 1;
}

/* @k10d subtract_byte_from_byte_1051ea72 @ 0x1051ea72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void subtract_byte_from_byte_1051ea72(int param_1)

{
  if (*(byte *)(param_1 + 3) <= *(byte *)(param_1 + 5)) {
    *(byte *)(param_1 + 5) = *(byte *)(param_1 + 5) - *(byte *)(param_1 + 3);
  }
  return;
}

/* @k10d adjust_byte_field_by_offset @ 0x1051ea86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Adds the byte at offset 3 to the byte at offset 5 of a structure and stores the result
 *   if it is less than the byte at offset 4.
 * summary:
 *   The function reads three bytes from a memory structure pointed to by param_1. It sums
 *   the bytes at offsets 3 and 5. If the sum is less than the byte at offset 4, it writes
 *   the sum back to offset 5. No callees are present, and the specific role of the
 *   structure fields is not determinable from the code alone.
 * @end */

void adjust_byte_field_by_offset(int param_1)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(param_1 + 5) + (uint)*(byte *)(param_1 + 3);
  if (uVar1 < *(byte *)(param_1 + 4)) {
    *(char *)(param_1 + 5) = (char)uVar1;
  }
  return;
}

/* @k10d decrement_byte_at_offset_5_1051ea9e @ 0x1051ea9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void decrement_byte_at_offset_5_1051ea9e(int param_1)

{
  if (*(char *)(param_1 + 5) != '\0') {
    *(char *)(param_1 + 5) = *(char *)(param_1 + 5) + -1;
  }
  return;
}

/* @k10d increment_byte_if_below_limit_1051eaae @ 0x1051eaae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void increment_byte_if_below_limit_1051eaae(int param_1)

{
  if (*(byte *)(param_1 + 5) + 1 < (int)*(byte *)(param_1 + 4)) {
    *(byte *)(param_1 + 5) = *(byte *)(param_1 + 5) + 1;
  }
  return;
}

/* @k10d increment_modulo_counter_1051eac6 @ 0x1051eac6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void increment_modulo_counter_1051eac6(int param_1)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = (uint)*(byte *)(param_1 + 4);
  if (uVar4 != 0) {
    uVar5 = (uint)*(byte *)(param_1 + 3);
    uVar1 = ((int)(uVar4 - 1) / (int)uVar5) * uVar5 + (uint)*(byte *)(param_1 + 5) % uVar5;
    uVar2 = uVar1 & 0xff;
    cVar3 = (char)uVar1;
    if (uVar4 <= uVar2) {
      if (uVar2 < uVar5) {
        cVar3 = (char)(uVar4 - 1);
      }
      else {
        cVar3 = cVar3 - *(byte *)(param_1 + 3);
      }
    }
    *(char *)(param_1 + 5) = cVar3;
  }
  return;
}

/* @k10d decrement_cyclic_index_1051eb92 @ 0x1051eb92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Decments a byte index at offset 5, wrapping around a modulus stored at offset 3.
 * summary:
 *   The function reads a flag at param_1+4. If non-zero, it computes the value at param_1+5
 *   modulo the value at param_1+3. It then decrements the result by 1 if the flag is less
 *   than or equal to the modulo result, effectively performing a cyclic decrement with
 *   wrap-around logic. The updated value is written back to param_1+5. No callees are
 *   invoked.
 * @end */

void decrement_cyclic_index_1051eb92(int param_1)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  
  bVar1 = *(byte *)(param_1 + 4);
  if (bVar1 != 0) {
    uVar3 = (uint)*(byte *)(param_1 + 5) % (uint)*(byte *)(param_1 + 3);
    cVar2 = (char)uVar3;
    if (bVar1 <= uVar3) {
      cVar2 = bVar1 - 1;
    }
    *(char *)(param_1 + 5) = cVar2;
  }
  return;
}

/* @k10d decrement_char_at_offset @ 0x1051ec02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void decrement_char_at_offset(int param_1)

{
  if (*(char *)(param_1 + 4) != '\0') {
    *(char *)(param_1 + 5) = *(char *)(param_1 + 4) + -1;
  }
  return;
}

/* @k10d clear_byte_at_offset_five_1051ec12 @ 0x1051ec12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void clear_byte_at_offset_five_1051ec12(int param_1)

{
  if (*(char *)(param_1 + 4) != '\0') {
    *(uint8_t *)(param_1 + 5) = 0;
  }
  return;
}

/* @k10d read_byte_at_offset_0x4c_1051ec22 @ 0x1051ec22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_0x4c_1051ec22(int param_1)

{
  return *(uint8_t *)(param_1 + 0x4c);
}

/* @k10d alloc_and_zero_struct_1051ec28 @ 0x1051ec28
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xb34-byte heap block (or uses the provided pointer) and zero-initializes
 *   its first fields and a 6-entry array.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc for 0xb34 bytes. It then sets the first two
 *   words and one byte to 0, calls initialize_lens_update_object on a pointer offset by 5
 *   bytes with argument 6, calls get_lens_fw_update_status, and finally zero-initializes a
 *   6-element array of 3-byte structs (or similar) starting at that offset. The function
 *   returns the pointer to the allocated or provided memory.
 * @end */

uint16_t * alloc_and_zero_struct_1051ec28(uint16_t *param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0xb34), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
    pvVar3 = (void *)((int)param_1 + 5);
    initialize_lens_update_object(pvVar3,6);
    get_lens_fw_update_status((char *)param_1 + 0xc, 6, 0x1dc, (vec_ctor_fn)cls_105b9400_new);
    iVar1 = 0;
    iVar2 = 1;
    do {
      *(uint8_t *)(iVar1 + (int)pvVar3) = 0;
      *(uint8_t *)(iVar1 + 1 + (int)pvVar3) = 0;
      *(uint8_t *)((int)pvVar3 + iVar1 + 2) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 3;
    } while (-1 < iVar2);
  }
  return param_1;
}

/* @k10d free_heap_if_flagged_1051ec9e @ 0x1051ec9e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown helper then frees the given heap pointer when bit 0 of param_2 is set.
 * summary:
 *   If param_1 is non-NULL, it invokes lens_fw_update_teardown and, when (param_2 & 1) is
 *   true, calls heap_free on param_1. The role of lens_fw_update_teardown is unknown, so
 *   the overall intent beyond conditional heap deallocation is not determinable.
 * @end */

void free_heap_if_flagged_1051ec9e(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    lens_fw_update_teardown((int)param_1 + 0xc,0x6,0x1dc,(void *)cls_105b9400_delete,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_three_block_struct @ 0x1051ece2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void initialize_three_block_struct(uint16_t *param_1)

{
  int iVar1;
  int iVar2;
  int iStack_c;
  
  *param_1 = 0;
  param_1[1] = 0;
  *(uint8_t *)(param_1 + 2) = 0;
  iVar1 = 0;
  iStack_c = 1;
  iVar2 = 0;
  do {
    *(uint8_t *)((int)param_1 + iVar1 + 5) = 0;
    cm_initialize_large_struct((uint32_t *)((int)param_1 + iVar2 + 0xc));
    *(uint8_t *)((int)param_1 + iVar1 + 6) = 0;
    cm_initialize_large_struct((uint32_t *)((int)param_1 + iVar2 + 0x1e8));
    *(uint8_t *)((int)param_1 + iVar1 + 7) = 0;
    cm_initialize_large_struct((uint32_t *)((int)param_1 + iVar2 + 0x3c4));
    iVar1 = iVar1 + 3;
    iVar2 = iVar2 + 0x594;
    iStack_c = iStack_c + -1;
  } while (-1 < iStack_c);
  return;
}

/* @k10d write_byte_at_offset_1051ed5c @ 0x1051ed5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_at_offset_1051ed5c(void *param_1,int param_2,uint8_t param_3)

{
  *(uint8_t *)((int)param_1 + param_2 + 5) = param_3;
  return;
}

/* @k10d read_byte_at_offset_1051ed64 @ 0x1051ed64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_1051ed64(void *param_1,int param_2)

{
  return *(uint8_t *)((int)param_1 + param_2 + 5);
}

/* @k10d find_first_active_entry @ 0x1051ed6c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to the first non-null entry in a 6-element array, or to a specific
 *   entry by index.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If param_2 is -1,
 *   it iterates through 6 slots (each 0x1dc bytes apart, starting at offset 0xc) and
 *   returns the address of the first slot where the byte at offset 5 is non-zero. If
 *   param_2 is a valid index, it directly returns the address of that slot. No callees are
 *   invoked.
 * @end */

int find_first_active_entry(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == -1) {
    iVar1 = 0;
    do {
      if (*(char *)(param_1 + 5 + iVar1) != '\0') {
        return param_1 + 0xc + iVar1 * 0x1dc;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 6);
    iVar1 = param_1 + 0xc;
  }
  else {
    iVar1 = param_1 + 0xc + param_2 * 0x1dc;
  }
  return iVar1;
}

/* @k10d alloc_and_copy_struct @ 0x1051eda4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xb34-byte object and copies fields from a source struct, including three
 *   large sub-blocks.
 * summary:
 *   If param_1 is NULL, allocates 0xb34 bytes via heap_alloc; otherwise uses param_1.
 *   Copies the first few bytes from param_2, calls initialize_lens_update_object and
 *   get_lens_fw_update_status, then loops once to copy three byte pairs and three
 *   0x594-byte blocks (via copy_large_struct) from param_2 to the destination at offsets
 *   0xc, 0x1e8, and 0x3c4. Returns the destination pointer.
 * @end */

uint16_t * alloc_and_copy_struct(uint16_t *param_1,uint16_t *param_2)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  int iStack_10;
  uint16_t *puStack_c;
  
  puStack_c = param_1;
  if ((param_1 == (uint16_t *)0x0) &&
     (puStack_c = (uint16_t *)heap_alloc((void *)0xb34), puStack_c == (uint16_t *)0x0)) {
    return (uint16_t *)0x0;
  }
  *puStack_c = *param_2;
  iVar2 = 0;
  puStack_c[1] = param_2[1];
  iVar3 = 0;
  *(uint8_t *)(puStack_c + 2) = *(uint8_t *)(param_2 + 2);
  pvVar1 = (void *)((int)puStack_c + 5);
  initialize_lens_update_object(pvVar1,6);
  get_lens_fw_update_status((char *)puStack_c + 0xc, 6, 0x1dc, (vec_ctor_fn)cls_105b9400_new);
  iStack_10 = 1;
  do {
    *(uint8_t *)(iVar2 + (int)pvVar1) = *(uint8_t *)((int)param_2 + iVar2 + 5);
    copy_large_struct((uint32_t *)((int)puStack_c + iVar3 + 0xc),
                 (uint32_t *)((int)param_2 + iVar3 + 0xc));
    *(uint8_t *)(iVar2 + 1 + (int)pvVar1) = *(uint8_t *)((int)param_2 + iVar2 + 6);
    copy_large_struct((uint32_t *)((int)puStack_c + iVar3 + 0x1e8),
                 (uint32_t *)((int)param_2 + iVar3 + 0x1e8));
    *(uint8_t *)(iVar2 + 2 + (int)pvVar1) = *(uint8_t *)((int)param_2 + iVar2 + 7);
    copy_large_struct((uint32_t *)((int)puStack_c + iVar3 + 0x3c4),
                 (uint32_t *)((int)param_2 + iVar3 + 0x3c4));
    iVar2 = iVar2 + 3;
    iVar3 = iVar3 + 0x594;
    iStack_10 = iStack_10 + -1;
  } while (-1 < iStack_10);
  return puStack_c;
}

/* @k10d deep_copy_struct_with_subblocks @ 0x1051ee82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint16_t * deep_copy_struct_with_subblocks(uint16_t *param_1,uint16_t *param_2)

{
  int iVar1;
  int iVar2;
  int iStack_10;
  
  if (param_1 != param_2) {
    *param_1 = *param_2;
    iVar1 = 0;
    param_1[1] = param_2[1];
    iVar2 = 0;
    *(uint8_t *)(param_1 + 2) = *(uint8_t *)(param_2 + 2);
    iStack_10 = 1;
    do {
      *(uint8_t *)((int)param_1 + iVar1 + 5) = *(uint8_t *)((int)param_2 + iVar1 + 5);
      copy_large_struct((uint32_t *)((int)param_1 + iVar2 + 0xc),
                   (uint32_t *)((int)param_2 + iVar2 + 0xc));
      *(uint8_t *)((int)param_1 + iVar1 + 6) = *(uint8_t *)((int)param_2 + iVar1 + 6);
      copy_large_struct((uint32_t *)((int)param_1 + iVar2 + 0x1e8),
                   (uint32_t *)((int)param_2 + iVar2 + 0x1e8));
      *(uint8_t *)((int)param_1 + iVar1 + 7) = *(uint8_t *)((int)param_2 + iVar1 + 7);
      copy_large_struct((uint32_t *)((int)param_1 + iVar2 + 0x3c4),
                   (uint32_t *)((int)param_2 + iVar2 + 0x3c4));
      iVar1 = iVar1 + 3;
      iVar2 = iVar2 + 0x594;
      iStack_10 = iStack_10 + -1;
    } while (-1 < iStack_10);
  }
  return param_1;
}

/* @k10d alloc_and_zero_twelve_bytes_1051ef2e @ 0x1051ef2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void alloc_and_zero_twelve_bytes_1051ef2e(uint16_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0xc), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    iVar1 = 0;
    iVar2 = 2;
    do {
      *(uint8_t *)((int)param_1 + iVar1 + 2) = 0;
      *(uint8_t *)((int)param_1 + iVar1 + 3) = 0;
      *(uint8_t *)((int)param_1 + iVar1 + 4) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 3;
    } while (-1 < iVar2);
  }
  return;
}

/* @k10d free_heap_if_flag_set_1051ef6c @ 0x1051ef6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1051ef6c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d zero_out_16_byte_buffer @ 0x1051ef84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

void zero_out_16_byte_buffer(uint16_t *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  *param_1 = 0;
  iVar2 = 1;
  do {
    *(uint8_t *)((int)param_1 + iVar1 + 2) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 3) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 4) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 5) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar2);
  return;
}

/* @k10d copy_bytes_with_offset @ 0x1051efae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies up to 8 bytes from param_2 to param_1+2, using a 3-byte unrolled loop for the
 *   bulk.
 * summary:
 *   Calls count_string_bytes(param_2) to obtain a length, clamps it to a maximum of 8. It
 *   then copies that many bytes from param_2 into the destination buffer starting at offset
 *   +2 relative to param_1. The copy is optimized with a 3-byte unrolled loop followed by a
 *   tail loop for the remaining bytes. The role of count_string_bytes is unknown, so the
 *   specific data being copied cannot be determined.
 * @end */

void copy_bytes_with_offset(void *param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = count_string_bytes(param_2);
  if (8 < iVar3) {
    iVar3 = 8;
  }
  iVar1 = 0;
  if (0 < iVar3) {
    iVar3 = iVar3 + -3;
    iVar2 = iVar1;
    if (2 < iVar3) {
      do {
        *(char *)((int)param_1 + iVar2 + 2) = param_2[iVar2];
        *(char *)((int)param_1 + iVar2 + 3) = param_2[iVar2 + 1];
        iVar1 = iVar2 + 3;
        iVar3 = iVar3 + -3;
        *(char *)((int)param_1 + iVar2 + 4) = param_2[iVar2 + 2];
        iVar2 = iVar1;
      } while (-1 < iVar3);
    }
    for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
      *(char *)((int)param_1 + iVar1 + 2) = param_2[iVar1];
      iVar1 = iVar1 + 1;
    }
  }
  return;
}

/* @k10d FUN_1051f00e @ 0x1051f00e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 277_ae_settings_manager (address-natural: after copy_bytes_with_offset 0x1051efae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1051f00e(int param_1)

{
  return param_1 + 2;
}

/* @k10d copy_twelve_byte_struct @ 0x1051f012
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 12-byte structure from param_2 into a newly heap-allocated buffer when param_1
 *   is null.
 * summary:
 *   If param_1 is NULL, allocates 0xc (12) bytes via heap_alloc and uses that as the
 *   destination. Copies the first 2 bytes (a word) and then loops to copy the remaining 10
 *   bytes byte-by-byte from param_2 to the destination. The function returns void, so the
 *   allocated pointer is not returned to the caller when param_1 was NULL.
 * @end */

void copy_twelve_byte_struct(uint16_t *param_1,uint16_t *param_2)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0xc), param_1 != (uint16_t *)0x0)) {
    *param_1 = *param_2;
    iVar2 = 1;
    iVar1 = 0;
    do {
      *(uint8_t *)((int)param_1 + iVar1 + 2) = *(uint8_t *)((int)param_2 + iVar1 + 2);
      *(uint8_t *)((int)param_1 + iVar1 + 3) = *(uint8_t *)((int)param_2 + iVar1 + 3);
      *(uint8_t *)((int)param_1 + iVar1 + 4) = *(uint8_t *)((int)param_2 + iVar1 + 4);
      iVar2 = iVar2 + -1;
      *(uint8_t *)((int)param_1 + iVar1 + 5) = *(uint8_t *)((int)param_2 + iVar1 + 5);
      iVar1 = iVar1 + 4;
    } while (-1 < iVar2);
  }
  return;
}
