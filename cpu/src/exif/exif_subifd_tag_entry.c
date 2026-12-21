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
ExifSubIfdTagEntry * exif_subifd_tag_entry_new(ExifSubIfdTagEntry *self,uint32_t param_2,uint32_t param_3,int param_4,uint32_t param_5)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  uint32_t *puVar3;
  uint8_t auStack_1c [4];
  
  puVar2 = auStack_1c;
  puVar3 = (uint32_t *)auStack_1c;
  if ((self != (ExifSubIfdTagEntry *)0x0) ||
     (self = (ExifSubIfdTagEntry *)exif_tag_entry_pool_alloc((void *)0x18), puVar3 = (uint32_t *)puVar2,
     self != (ExifSubIfdTagEntry *)0x0)) {
    *puVar3 = param_5;
    exif_tag_entry_new(&self->base,((uint16_t)param_2),((uint16_t)param_3),param_4,*puVar3);
    self->base.vtable = 0x105b6d0c/*ROM*/;
    self->sub_ifds = (void **)0x0;
    if (param_4 != 0) {
      uVar1 = heap_alloc_2(param_4 << 2);
      self->sub_ifds = (void **)(uintptr_t)uVar1;
    }
  }
  return self;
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
void exif_subifd_tag_entry_delete(ExifSubIfdTagEntry *self,uint param_2)

{
  if (self != (ExifSubIfdTagEntry *)0x0) {
    self->base.vtable = 0x105b6d0c/*ROM*/;
    heap_free_2((void *)self->sub_ifds);
    exif_tag_entry_delete(&self->base,0);
    if ((param_2 & 1) != 0) {
      exif_tag_entry_pool_free((void *)self);
    }
  }
  return;
}

/* @k10d alloc_and_zero_array_field @ 0x104a9c20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_subifd_tag_entry_read(ExifSubIfdTagEntry *self,int *param_2,int param_3)

{
  uint uVar1;
  void **piVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((exif_tag_entry_read(&self->base,param_2,param_3) != 0) && (self->base.count != 0)) {
    piVar2 = (void **)(uintptr_t)heap_alloc_2((int)self->base.count << 2);
    self->sub_ifds = piVar2;
    if (piVar2 != (void **)0x0) {
      uVar1 = 0;
      if (self->base.count != 0) {
        do {
          self->sub_ifds[uVar1] = (void *)0x0;
          uVar1 = uVar1 + 1;
        } while (uVar1 < self->base.count);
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
void exif_subifd_tag_entry_set_subifd(ExifSubIfdTagEntry *self,void *param_2,uint32_t param_3,int param_4)

{
  self->sub_ifds[param_4] = param_2;
  exif_tag_entry_set_u32(&self->base,param_4,param_3);
  return;
}

/* @k10d read_array_element_by_index @ 0x104a9c94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_subifd_tag_entry_get_subifd(ExifSubIfdTagEntry *self,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < self->base.count) {
    uVar1 = (uint32_t)(uintptr_t)self->sub_ifds[param_2];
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
uint32_t exif_subifd_tag_entry_get_offset(ExifSubIfdTagEntry *self,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < self->base.count) {
    uVar1 = exif_tag_entry_get_u32(&self->base,param_2);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
