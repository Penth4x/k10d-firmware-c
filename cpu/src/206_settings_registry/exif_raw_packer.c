#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_packer_base.h"
#include "exif_image_slot_table.h"
#include "exif_raw_packer.h"

/* @k10d cls_105b6858_new @ 0x104a728c
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b6858; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6858 (vtable 0x105b6858, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b6858; returns param_1
 * @end */
cls_105b6358 * exif_raw_packer_new(cls_105b6858 *param_1)

{
  if ((param_1 != (cls_105b6858 *)0x0) ||
     (param_1 = (cls_105b6858 *)heap_alloc((void *)0x20), param_1 != (cls_105b6858 *)0x0)) {
    exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)param_1));
    ((cls_105b6358 *)param_1)->field_0x1c = 0x105b6858/*ROM*/;
  }
  return (cls_105b6358 *)param_1;
}

/* @k10d cls_105b6858_delete @ 0x104a72c2
 * name: verified (structural evidence: stores vtable 0x105b6858 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6858 (vtable 0x105b6858): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6858 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_raw_packer_delete(cls_105b6858 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6858 *)0x0) {
    param_1->field_0x1c = 0x105b6858/*ROM*/;
    exif_packer_base_delete((ExifPackerBase *)(uintptr_t)((int)(param_1)),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_1_stub_104a72fa @ 0x104a72fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b6858_delete 0x104a72c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_raw_packer_is_ready(void)

{
  return 1;
}

/* @k10d return_1_stub_104a72fe @ 0x104a72fe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b6858_delete 0x104a72c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_raw_packer_is_valid(void)

{
  return 1;
}

/* @k10d empty_stub_104a7302 @ 0x104a7302
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 206_settings_registry (address-natural: after return_1_stub_104a72fe 0x104a72fe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_raw_packer_reset(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_virtual_call_with_four_args @ 0x104a7304
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method pointer from an object and invokes it with four arguments
 *   derived from the object and a helper result.
 * summary:
 *   The function reads an object pointer from param_2, extracts a sub-object at offset
 *   0x10, and calls exif_image_slot_table_get_slot with param_2 and the constant 2. It
 *   then performs a Cfront-style virtual call using the vtable at offset 0x2c of the sub-
 *   object, passing the adjusted this pointer, the original object, and two fields from the
 *   helper's return value. The specific subsystem is not identifiable from the available
 *   information.
 * @end */
void exif_raw_packer_pack(uint32_t param_1,uint32_t *param_2)

{
  int iVar1;
  int *piVar2;
  uint32_t *puVar3;
  int iVar4;
  
  puVar3 = (uint32_t *)*param_2;
  piVar2 = (int *)puVar3[4];
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),2);
  iVar4 = *piVar2;
  (((vtbl_entry*)(iVar4))[5].fn)
            ((int)piVar2 + (int)((vtbl_entry*)(iVar4))[5].adj,*puVar3,*(uint32_t *)(iVar1 + 0x2c),
             *(uint32_t *)(iVar1 + 0x18));
  return;
}
