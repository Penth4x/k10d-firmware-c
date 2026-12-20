#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_ifd_vec_alloc.h"
#include "tiff_byte_order_util.h"
#include "exif_tag_entry.h"

/* @k10d construct_object_with_vtable @ 0x104a8b50
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates or reuses a 0x14-byte object, sets its vtable and fields, and conditionally
 *   initializes it via two helper calls.
 * summary:
 *   The function acts as a constructor for class cls_105b6a30. It either uses the provided
 *   pointer or allocates a new 0x14-byte block via get_pool2_block. It sets the vtable
 *   pointer to &DAT_105b6a30 and stores the input parameters into the object's fields. If
 *   check_product_exceeds_threshold returns true, it calls compute_weighted_value and
 *   allocate_and_init_buffer_104a906e to perform further initialization.
 * @end */
uint16_t *
exif_tag_entry_new(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4,
            uint32_t param_5)

{
  bool bVar2;
  int iVar1;
  
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)exif_tag_entry_pool_alloc((void *)0x14), param_1 != (uint16_t *)0x0)) {
    *(void **)(param_1 + 8) = &DAT_105b6a30/*ROM*/;
    *param_1 = param_2;
    param_1[1] = param_3;
    *(uint32_t *)(param_1 + 2) = param_4;
    *(uint32_t *)(param_1 + 6) = 0;
    *(uint32_t *)(param_1 + 4) = param_5;
    bVar2 = exif_tag_entry_is_external(param_1);
    if (bVar2) {
      iVar1 = exif_tag_entry_get_byte_size((int)param_1);
      exif_tag_entry_alloc_ext_buf((void *)(param_1),(void *)(iVar1));
    }
  }
  return param_1;
}

/* @k10d release_object_and_free_payload @ 0x104a8ba8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Nulls a vtable pointer, frees a heap block stored at offset 0xc, and optionally calls a
 *   cleanup routine.
 * summary:
 *   This function acts as a destructor or release routine for an object. It sets the vtable
 *   pointer at offset 0x10 to &DAT_105b6a30 (likely a null or base vtable) and calls
 *   mempool_release_block on the pointer stored at offset 0xc. If the second argument's
 *   least significant bit is set, it calls release_mempool_block_104a8e60, which likely
 *   performs additional cleanup or deallocation of internal resources.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_delete(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    *(void **)((int)param_1 + 0x10) = &DAT_105b6a30/*ROM*/;
    mempool_release_block((void *)(_DAT_8004907c/*SDRAM*/),(char *)(*(void **)((int)param_1 + 0xc)));
    if ((param_2 & 1) != 0) {
      exif_tag_entry_pool_free(param_1);
    }
  }
  return;
}

/* @k10d write_byte_to_struct_offset_104a8be2 @ 0x104a8be2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_tag_entry_set_u8(int param_1,int param_2,uint8_t param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    iVar1 = param_1 + 8;
  }
  *(uint8_t *)(iVar1 + param_2) = param_3;
  return;
}

/* @k10d write_word_to_dynamic_array @ 0x104a8bf4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_tag_entry_set_u16(int param_1,int param_2,uint16_t param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    iVar1 = param_1 + 8;
  }
  *(uint16_t *)(iVar1 + param_2 * 2) = param_3;
  return;
}

/* @k10d write_to_dynamic_array @ 0x104a8c08
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into an array, using a fallback base address if the primary
 *   pointer is null.
 * summary:
 *   The function reads a pointer from offset 0xc of the object in param_1. If that pointer
 *   is zero, it uses param_1 + 8 as the base address instead. It then writes param_3 to the
 *   memory location calculated as base + (param_2 * 4). This is a generic array element
 *   setter with a fallback buffer mechanism.
 * @end */
void exif_tag_entry_set_u32(int param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    iVar1 = param_1 + 8;
  }
  *(uint32_t *)(iVar1 + param_2 * 4) = param_3;
  return;
}

/* @k10d copy_bytes_to_struct_field @ 0x104a8c1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Copies a variable-length byte buffer from param_2 into a field of the object at
 *   param_1.
 * summary:
 *   Reads a length or offset from param_1+0xc. If zero, it copies exactly 4 bytes from
 *   param_2 to param_1+0x8. Otherwise, it calls compute_weighted_value and
 *   clamp_value_to_max_104a8b40 to determine a length, then copies that many bytes from
 *   param_2 to the address at param_1+0xc. The callees are unnamed, so the specific data
 *   type is unknown.
 * @end */
void exif_tag_entry_set_bytes(int param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0xc);
  if (iVar2 == 0) {
    iVar2 = 4;
    do {
      iVar2 = iVar2 + -1;
      *(uint8_t *)(iVar2 + param_1 + 8) = *(uint8_t *)(iVar2 + (int)param_2);
    } while (iVar2 != 0);
  }
  else {
    iVar1 = exif_tag_entry_get_byte_size(param_1);
    iVar1 = exif_ifd_vec_alloc_min(iVar1,param_3);
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + iVar2) = *(uint8_t *)(iVar1 + (int)param_2);
    }
  }
  return;
}

/* @k10d read_byte_from_struct_offset_104a8c54 @ 0x104a8c54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint8_t exif_tag_entry_get_u8(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    iVar1 = param_1 + 8;
  }
  return *(uint8_t *)(iVar1 + param_2);
}

/* @k10d read_u16_from_struct_array @ 0x104a8c68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint16_t exif_tag_entry_get_u16(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    iVar1 = param_1 + 8;
  }
  return *(uint16_t *)(iVar1 + param_2 * 2);
}

/* @k10d read_table_entry_by_index @ 0x104a8c7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_tag_entry_get_u32(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (*(int *)((int)param_1 + 0xc) == 0) {
    uVar1 = *(uint32_t *)((int)param_1 + 8);
  }
  else {
    uVar1 = *(uint32_t *)(*(int *)((int)param_1 + 0xc) + param_2 * 4);
  }
  return uVar1;
}

/* @k10d FUN_104a8c94 @ 0x104a8c94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after read_table_entry_by_index 0x104a8c7e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int exif_tag_entry_get_data_ptr(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 == 0) {
    iVar1 = param_1 + 8;
  }
  return iVar1;
}

/* @k10d compute_weighted_value @ 0x104a8ca4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int exif_tag_entry_get_byte_size(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  iVar1 = tiff_byte_order_util_type_size((TiffByteOrderUtil *)(uintptr_t)(_DAT_80049078/*SDRAM*/),*(uint16_t *)(param_1 + 2));
  return iVar1 * iVar2;
}

/* @k10d clear_or_reset_object_field @ 0x104a8cca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Resets a field at offset 8 if the pointer at offset 0xc is null, otherwise calls a
 *   helper with that pointer and the value at offset 4.
 * summary:
 *   The function checks if the pointer stored at param_1 + 0xc is NULL. If it is, it writes
 *   0 to the field at param_1 + 8. If not, it calls fill_byte_array with the pointer at
 *   param_1 + 0xc, the constant 0, and the integer value at param_1 + 4. The role of
 *   fill_byte_array is unknown, so the specific subsystem cannot be determined.
 * @end */
void exif_tag_entry_clear_data(int param_1)

{
  if (*(void **)(param_1 + 0xc) == 0) {
    *(uint32_t *)(param_1 + 8) = 0;
  }
  else {
    fill_byte_array(*(void **)(param_1 + 0xc),0,*(int *)(param_1 + 4));
  }
  return;
}

/* @k10d dispatch_three_virtual_writes @ 0x104a8cf2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 3 and 4 on param_2 with offset arguments, then branches on a
 *   helper result.
 * summary:
 *   The function makes three virtual calls on the object in param_2: two via slot 3 (vtable
 *   offset 0x1c) and one via slot 4 (vtable offset 0x24), passing param_1 and param_3 with
 *   increasing offsets (0, 2, 4). It then calls check_product_exceeds_threshold on param_1;
 *   if true, it makes a fourth virtual call via slot 4 with offset 8, calls
 *   compute_weighted_value and allocate_and_init_buffer_104a906e, and reads two ints from
 *   param_1+8 and param_1+0xc. If false, it uses param_3+8 and param_1+8 directly. Finally
 *   it calls dispatch_virtual_by_type with param_1, param_2, and the two computed values,
 *   returning its result. The callees are unnamed, so the specific subsystem role is not
 *   determinable.
 * @end */
uint32_t exif_tag_entry_read(int param_1,int *param_2,int param_3)

{
  bool bVar3;
  int iVar1;
  uint32_t uVar2;
  int iVar4;
  
  (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1,1,param_3);
  (((vtbl_entry*)(*param_2))[3].fn)
            ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1 + 2,1,param_3 + 2);
  (((vtbl_entry*)(*param_2))[4].fn)
            ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 4,1,param_3 + 4);
  bVar3 = exif_tag_entry_is_external((void *)param_1);
  if (bVar3) {
    (((vtbl_entry*)(*param_2))[4].fn)
              ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 8,1,param_3 + 8);
    iVar1 = exif_tag_entry_get_byte_size(param_1);
    exif_tag_entry_alloc_ext_buf((void *)param_1,(void *)(iVar1));
    iVar1 = *(int *)(param_1 + 8);
    iVar4 = *(int *)(param_1 + 0xc);
  }
  else {
    iVar1 = param_3 + 8;
    iVar4 = param_1 + 8;
  }
  uVar2 = exif_tag_entry_read_payload(param_1,param_2,iVar1,iVar4);
  return uVar2;
}

/* @k10d dispatch_three_virtual_calls_104a8d94 @ 0x104a8d94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes three virtual methods on an object in sequence, passing offset pointers, and
 *   conditionally calls a helper.
 * summary:
 *   The function performs a virtual call to slot 3 (offset 0x1c) of the object in param_2
 *   with arguments param_1, 1, and param_3. If successful, it repeats the call with
 *   arguments offset by 2. It then calls virtual slot 5 (offset 0x24) with arguments offset
 *   by 4. Based on the result and the value at param_1+0xc, it either calls
 *   dispatch_virtual_method_by_type with specific offsets or performs another virtual call
 *   to slot 5 before calling dispatch_virtual_method_by_type. The return value is 0 on
 *   failure or the result of dispatch_virtual_method_by_type.
 * @end */
uint32_t exif_tag_entry_write(int param_1,int *param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = (((vtbl_entry*)(*param_2))[3].fn)
                    ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1,1,param_3);
  uVar2 = 0;
  if (((iVar1 != 0) &&
      (iVar1 = (((vtbl_entry*)(*param_2))[3].fn)
                         ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1 + 2,1,param_3 + 2)
      , uVar2 = 0, iVar1 != 0)) &&
     (iVar1 = (**(code **)(*param_2 + 0x24))
                        ((int)*(short *)(*param_2 + 0x20) + (int)param_2,param_1 + 4,1,param_3 + 4),
     uVar2 = 0, iVar1 != 0)) {
    if (*(int *)(param_1 + 0xc) == 0) {
      uVar2 = exif_tag_entry_write_payload(param_1,param_2,param_3 + 8,param_1 + 8);
    }
    else {
      iVar1 = (((vtbl_entry*)(*param_2))[4].fn)
                        ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 8,1,param_3 + 8);
      if (iVar1 == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = exif_tag_entry_write_payload(param_1,param_2,*(uint32_t *)(param_1 + 8),
                             *(uint32_t *)(param_1 + 0xc));
      }
    }
  }
  return uVar2;
}

/* @k10d get_pool2_block @ 0x104a8e46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a block from pool index 2 of the heap descriptor at 0x8004907c.
 * summary:
 *   Thin wrapper around mempool_get_block that passes the fixed pool index 2 and the
 *   caller-supplied size (param_1). Returns the allocated block pointer or 0. Called from
 *   constructor/destructor bodies of three classes, suggesting it is used to obtain a
 *   fixed-size object from a dedicated memory pool.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t exif_tag_entry_pool_alloc(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = mempool_get_block((void *)_DAT_8004907c/*SDRAM*/,param_1,2);
  return uVar1;
}

/* @k10d release_mempool_block_104a8e60 @ 0x104a8e60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_pool_free(void *param_1)

{
  mempool_release_block((void *)(_DAT_8004907c/*SDRAM*/),(void *)(param_1));
  return;
}

/* @k10d get_block_from_pool_two @ 0x104a8e78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_pool_alloc_v(void *param_1)

{
  mempool_get_block((void *)(_DAT_8004907c/*SDRAM*/),(void *)(param_1),(int)(2));
  return;
}

/* @k10d release_mempool_block_104a8e92 @ 0x104a8e92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_pool_free_v(void *param_1)

{
  mempool_release_block((void *)(_DAT_8004907c/*SDRAM*/),(void *)(param_1));
  return;
}

/* @k10d dispatch_virtual_by_type @ 0x104a8eaa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual call on param_2 based on a type code derived from param_1.
 * summary:
 *   Calls tiff_byte_order_util_type_size with a global and a 16-bit field from param_1 to obtain a
 *   type code. Depending on the code (1, 2, 4, or 8), it invokes a specific virtual method
 *   slot on the object in param_2, passing param_4, a field from param_1, and param_3.
 *   Returns 1 if a dispatch occurred, 0 otherwise.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t exif_tag_entry_read_payload(int param_1,int *param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  uint32_t uStack_c;
  
  iVar1 = tiff_byte_order_util_type_size((TiffByteOrderUtil *)(uintptr_t)(_DAT_80049078/*SDRAM*/),*(uint16_t *)(param_1 + 2));
  if (iVar1 == 1) {
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,param_4,*(uint32_t *)(param_1 + 4),
               param_3);
    uStack_c = 1;
  }
  else if (iVar1 == 2) {
    (((vtbl_entry*)(*param_2))[3].fn)
              ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_4,*(uint32_t *)(param_1 + 4),
               param_3);
    uStack_c = 1;
  }
  else if (iVar1 == 4) {
    (((vtbl_entry*)(*param_2))[4].fn)
              ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_4,*(uint32_t *)(param_1 + 4),
               param_3);
    uStack_c = 1;
  }
  else if ((iVar1 == 8) && (*(short *)(param_1 + 2) != 0xc)) {
    (((vtbl_entry*)(*param_2))[4].fn)
              ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_4,*(int *)(param_1 + 4) << 1,
               param_3);
    uStack_c = 1;
  }
  else {
    uStack_c = 0;
  }
  return uStack_c;
}

/* @k10d dispatch_virtual_method_by_type @ 0x104a8f70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual method call on an object based on a type code returned by a helper
 *   function.
 * summary:
 *   The function calls tiff_byte_order_util_type_size with a global pointer and a 16-bit value from
 *   param_1 to obtain a type code. Depending on the code (1, 2, 4, or 8), it performs a
 *   virtual method call on the object pointed to by *param_2 using different vtable offsets
 *   (0x14, 0x1c, or 0x24). For codes 1 and 2, it first calls return_max_of_two_104a8b48 to
 *   prepare an argument. The return value is the result of the virtual call or 0.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t exif_tag_entry_write_payload(int param_1,int *param_2,uint32_t param_3,uint32_t param_4)

{
  short sVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = tiff_byte_order_util_type_size((TiffByteOrderUtil *)(uintptr_t)(_DAT_80049078/*SDRAM*/),*(uint16_t *)(param_1 + 2));
  if (iVar2 == 1) {
    iVar2 = *param_2;
    sVar1 = *(short *)(iVar2 + 0x10);
    uVar3 = exif_ifd_vec_alloc_max(4,*(uint32_t *)(param_1 + 4));
    uVar3 = (((vtbl_entry*)(iVar2))[2].fn)((int)sVar1 + (int)param_2,param_4,uVar3,param_3);
  }
  else if (iVar2 == 2) {
    iVar2 = *param_2;
    sVar1 = *(short *)(iVar2 + 0x18);
    uVar3 = exif_ifd_vec_alloc_max(2,*(uint32_t *)(param_1 + 4));
    uVar3 = (((vtbl_entry*)(iVar2))[3].fn)((int)sVar1 + (int)param_2,param_4,uVar3,param_3);
  }
  else if (iVar2 == 4) {
    uVar3 = (((vtbl_entry*)(*param_2))[4].fn)
                      ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_4,
                       *(uint32_t *)(param_1 + 4),param_3);
  }
  else if (iVar2 == 8) {
    if (*(short *)(param_1 + 2) == 0xc) {
      uVar3 = 0;
    }
    else {
      (((vtbl_entry*)(*param_2))[4].fn)
                ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_4,*(int *)(param_1 + 4) << 1,
                 param_3);
      uVar3 = 1;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

/* @k10d check_product_exceeds_threshold @ 0x104a9040
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns true if the product of a callee result and a struct field exceeds 4.
 * summary:
 *   Reads a 16-bit value at offset 2 and a 32-bit value at offset 4 of the input object.
 *   Calls tiff_byte_order_util_type_size with a global pointer and the 16-bit value, then multiplies
 *   the result by the 32-bit field. Returns true if the product is greater than 4. The
 *   specific role of tiff_byte_order_util_type_size and the struct fields is unknown.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool exif_tag_entry_is_external(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)((int)param_1 + 4);
  iVar1 = tiff_byte_order_util_type_size((TiffByteOrderUtil *)(uintptr_t)(_DAT_80049078/*SDRAM*/),*(uint16_t *)((int)param_1 + 2));
  return 4 < (uint)(iVar1 * iVar2);
}

/* @k10d allocate_and_init_buffer_104a906e @ 0x104a906e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from a pool if the object's buffer pointer is null and
 *   initializes it.
 * summary:
 *   Checks if the pointer at offset 0xc of param_1 is null. If so, it calls
 *   mempool_get_block to allocate a block from pool 2 of the heap descriptor at
 *   _DAT_8004907c, stores the result in the object, and calls fill_byte_array to initialize
 *   the new block with param_2. This appears to be a lazy initialization routine for a
 *   buffer within an object.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_alloc_ext_buf(void *param_1,void *param_2)

{
  void *pvVar1;
  
  if (*(int *)((int)param_1 + 0xc) == 0) {
    pvVar1 = (void *)mempool_get_block((void *)_DAT_8004907c/*SDRAM*/,param_2,2);
    *(void **)((int)param_1 + 0xc) = pvVar1;
    fill_byte_array(pvVar1,0,(int)param_2);
  }
  return;
}

/* @k10d initialize_heap_pointers @ 0x104a90a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Stores the system heap descriptor and a value from tiff_byte_order_util_get_instance
 *   into two adjacent globals.
 * summary:
 *   The function calls get_system_heap to obtain the heap descriptor and writes it to
 *   _DAT_8004907c. It also calls tiff_byte_order_util_get_instance and stores the result in
 *   _DAT_80049078. The role of tiff_byte_order_util_get_instance is unknown, so the specific
 *   subsystem context is not determinable.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_init_statics(void)

{
  void *pv_alloc_;
  _DAT_80049078/*SDRAM*/ = (uint32_t)(uintptr_t)tiff_byte_order_util_get_instance();
  pv_alloc_ = get_system_heap();
  _DAT_8004907c/*SDRAM*/ = (uintptr_t)pv_alloc_;
  return;
}
