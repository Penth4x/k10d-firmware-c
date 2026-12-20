/* ---------------------------------------------------------------------------
 * exif_tag_filler_base.c — ExifTagFillerBase (cls_105b6320, 0x08 bytes: abstract EXIF tag filler base), 9 functions
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_filler_base.h"

/* @k10d exif_tag_filler_base_new @ 0x104a295a
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b6320; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6320 (vtable 0x105b6320, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b6320; returns param_1
 * @end */
void exif_tag_filler_base_new(cls_105b6320 *param_1)

{
  if ((param_1 != (cls_105b6320 *)0x0) ||
     (param_1 = (cls_105b6320 *)heap_alloc((void *)8), param_1 != (cls_105b6320 *)0x0)) {
    param_1->field_0x4 = 0x105b6320/*ROM*/;
    param_1->field_0x0 = 0;
  }
  return;
}

/* @k10d exif_tag_filler_base_delete @ 0x104a2980
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b6320: resets the vtable pointer and frees the
 *   object if the heap flag is set.
 * summary:
 *   Sets the object's vtable pointer (offset 4) to 0x105b6320 to mark it as deleted. If
 *   param_1 is non-null and the low bit of param_2 is set, it calls heap_free to release
 *   the object. It is the virtual slot 1 (deleting destructor) of class cls_105b6320 and is
 *   called by the deleting destructors of derived classes cls_105b6174, cls_105b6554, and
 *   cls_105d6c2c.
 * @end */
void exif_tag_filler_base_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 4) = 0x105b6320/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d exif_tag_filler_base_init @ 0x104a29a2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_delete 0x104a2980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_tag_filler_base_init(void)

{
  return 1;
}

/* @k10d exif_tag_filler_base_prepare @ 0x104a29a6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_delete 0x104a2980)
 * purpose:
 *   Reached from the candidate only through 9 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_tag_filler_base_prepare(void)

{
  return 1;
}

/* @k10d exif_tag_filler_base_reset @ 0x104a29aa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_delete 0x104a2980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_tag_filler_base_reset(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_tag_filler_base_bind @ 0x104a29ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_delete 0x104a2980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_tag_filler_base_bind(void)

{
  return 1;
}

/* @k10d exif_tag_filler_base_set_source @ 0x104a29b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_tag_filler_base_set_source(uint32_t *param_1,void *param_2)

{
  *param_1 = (uintptr_t)(param_2);
  (((vtbl_entry*)(param_1[1]))[6].fn)((int)((vtbl_entry*)(param_1[1]))[6].adj + (int)param_1,param_2);
  return;
}

/* @k10d exif_tag_filler_base_get_source @ 0x104a29cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_set_source 0x104a29b0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_tag_filler_base_get_source(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d exif_tag_filler_base_has_source @ 0x104a29d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_set_source 0x104a29b0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool exif_tag_filler_base_has_source(int *param_1)

{
  return *param_1 != 0;
}
