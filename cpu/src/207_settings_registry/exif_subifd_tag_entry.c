#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "exif_subifd_tag_entry.h"

/* @k10d construct_cls_105b6d0c @ 0x104a9b74
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105b6d0c object by calling the base class constructor and initializing
 *   member fields.
 * summary:
 *   Allocates a 0x18-byte object if param_1 is null, then calls the base class constructor
 *   construct_object_with_vtable. It sets the vtable pointer at offset 0x10 to 0x105b6d0c
 *   and initializes a pointer at offset 0x14 to null or a heap-allocated buffer of size
 *   param_4*4. The function returns the object pointer in r4.
 * @end */
int exif_subifd_tag_entry_new(int param_1,uint32_t param_2,uint32_t param_3,int param_4,uint32_t param_5)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  uint32_t *puVar3;
  uint8_t auStack_1c [4];
  
  puVar2 = auStack_1c;
  puVar3 = (uint32_t *)auStack_1c;
  if ((param_1 != 0) ||
     (param_1 = exif_tag_entry_pool_alloc((void *)0x18), puVar3 = (uint32_t *)puVar2,
     (uint16_t *)param_1 != (uint16_t *)0x0)) {
    *puVar3 = param_5;
    exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)param_1),((uint16_t)param_2),((uint16_t)param_3),param_4,*puVar3);
    *(uint32_t *)(param_1 + 0x10) = 0x105b6d0c/*ROM*/;
    *(uint32_t *)(param_1 + 0x14) = 0;
    if (param_4 != 0) {
      uVar1 = heap_alloc_2(param_4 << 2);
      *(uint32_t *)(param_1 + 0x14) = uVar1;
    }
  }
  return (int)(uint16_t *)param_1;
}

/* @k10d destructor_cls_105b6d0c @ 0x104a9bdc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Destroys an object of class cls_105b6d0c by clearing its vtable pointer and invoking
 *   the base class destructor.
 * summary:
 *   The function checks if the object pointer is non-null. It overwrites the vtable pointer
 *   at offset 0x10 with 0x105b6d0c, calls an unknown function with the value at offset
 *   0x14, and calls the base class destructor release_object_and_free_payload. If the
 *   second parameter's bit 0 is set, it calls release_mempool_block_104a8e60. This pattern
 *   is consistent with a C++ destructor for class cls_105b6d0c.
 * @end */
void exif_subifd_tag_entry_delete(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)((int)param_1 + 0x10) = 0x105b6d0c/*ROM*/;
    heap_free_2(*(void **)((int)param_1 + 0x14));
    exif_tag_entry_delete((ExifTagEntry *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      exif_tag_entry_pool_free(param_1);
    }
  }
  return;
}

/* @k10d alloc_and_zero_array_field @ 0x104a9c20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_subifd_tag_entry_read(int param_1,int *param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  iVar2 = exif_tag_entry_read((ExifTagEntry *)(uintptr_t)(param_1),param_2,param_3);
  if ((iVar2 != 0) && (*(int *)(param_1 + 4) != 0)) {
    iVar2 = heap_alloc_2(*(int *)(param_1 + 4) << 2);
    *(int *)(param_1 + 0x14) = iVar2;
    if (iVar2 != 0) {
      uVar1 = 0;
      if (*(int *)(param_1 + 4) != 0) {
        iVar2 = 0;
        do {
          *(uint32_t *)(*(int *)(param_1 + 0x14) + iVar2) = 0;
          uVar1 = uVar1 + 1;
          iVar2 = iVar2 + 4;
        } while (uVar1 < *(uint *)(param_1 + 4));
      }
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d store_pointer_in_array_and_notify @ 0x104a9c78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
void exif_subifd_tag_entry_set_subifd(void *param_1,void *param_2,uint32_t param_3,int param_4)

{
  *(void **)(*(int *)((int)param_1 + 0x14) + param_4 * 4) = param_2;
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_1),param_4,param_3);
  return;
}

/* @k10d read_array_element_by_index @ 0x104a9c94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_subifd_tag_entry_get_subifd(int param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < *(uint *)(param_1 + 4)) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 0x14) + param_2 * 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d get_element_if_index_valid @ 0x104a9caa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the element at param_2 if it is less than the count stored at param_1+4,
 *   otherwise returns 0.
 * summary:
 *   Checks param_2 against a size/count field at offset 4 of the object pointed to by
 *   param_1. If the index is in range, it calls read_table_entry_by_index with the object
 *   and index to retrieve the element; otherwise it returns 0. The callee
 *   read_table_entry_by_index is not named, so the specific data type is unknown.
 * @end */
uint32_t exif_subifd_tag_entry_get_offset(void *param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < *(uint *)((int)param_1 + 4)) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_1),param_2);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
