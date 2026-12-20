/* ---------------------------------------------------------------------------
 * exif_image_slot_table.c — ExifImageSlotTable (0x18 bytes: 4-slot sub-image descriptor table for EXIF writers), 5 functions
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_image_slot_table.h"

/* @k10d exif_image_slot_table_new @ 0x104a29dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t * exif_image_slot_table_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    exif_image_slot_table_clear(param_1);
  }
  return param_1;
}

/* @k10d exif_image_slot_table_delete @ 0x104a2a0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_image_slot_table_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d exif_image_slot_table_clear @ 0x104a2a24
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object pointer stored at offset 0x11c of param_1, then
 *   zeroes param_1 fields 1 through 5.
 * summary:
 *   The function reads an object pointer from param_1[0]. If non-null, it performs a
 *   Cfront-style virtual call to slot 2 (offset 0x14) of the vtable at that object, passing
 *   a this-adjusted pointer. It then unconditionally clears the next five integer fields of
 *   param_1. No other callees or MMIO operations are present.
 * @end */
void exif_image_slot_table_clear(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x11c)))[2].fn)
              (((vtbl_entry*)(*(int *)(iVar1 + 0x11c)))[2].adj + iVar1);
  }
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  return;
}

/* @k10d exif_image_slot_table_set_slot @ 0x104a2a66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Stores a pointer into a 4-element array at a validated index.
 * summary:
 *   Checks that param_2 is between 0 and 3 inclusive. If valid, writes param_3 to the
 *   memory location at param_1 + 8 + param_2 * 4. No callees are invoked. The role of the
 *   specific array or pointer type is not determinable from the pseudocode alone.
 * @end */
void exif_image_slot_table_set_slot(int param_1,int param_2,void *param_3)

{
  if ((-1 < param_2) && (param_2 < 4)) {
    *(void **)(param_1 + 8 + param_2 * 4) = param_3;
  }
  return;
}

/* @k10d exif_image_slot_table_get_slot @ 0x104a2a78
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the 4-byte field at offset 8 + index*4 from a structure, or 0 if index is out
 *   of range 0-3.
 * summary:
 *   Takes a pointer (param_1) and an index (param_2). If the index is between 0 and 3
 *   inclusive, it dereferences the 4-byte value at param_1 + 8 + index*4 and returns it.
 *   Otherwise it returns 0. No callees are invoked. The callers are unnamed, so the
 *   specific data structure being indexed is not determinable from this function alone.
 * @end */
uint32_t exif_image_slot_table_get_slot(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((param_2 < 0) || (3 < param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)((int)param_1 + param_2 * 4 + 8);
  }
  return uVar1;
}
