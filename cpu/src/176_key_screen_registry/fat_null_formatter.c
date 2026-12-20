/* ---------------------------------------------------------------------------
 * fat_null_formatter.c — FatNullFormatter (vtable 0x105ab540, 0x34 bytes, derives FatFormatter: no-op fallback formatter), 3 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_formatter.h"
#include "fat_null_formatter.h"

/* @k10d fat_null_formatter_new @ 0x10481d98
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105ab540; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab540 (vtable 0x105ab540, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105ab540; returns param_1
 * @end */
int fat_null_formatter_new(cls_105ab540 *param_1)

{
  if ((param_1 != (cls_105ab540 *)0x0) ||
     (param_1 = (cls_105ab540 *)heap_alloc((void *)0x34), param_1 != (cls_105ab540 *)0x0)) {
    fat_formatter_new((FatFormatter *)(uintptr_t)((cls_105aaf18 *)param_1));
    ((cls_105aaf18 *)param_1)->field_0x30 = 0x105ab540/*ROM*/;
  }
  return (int)(cls_105aaf18 *)param_1;
}

/* @k10d fat_null_formatter_delete @ 0x10481dce
 * name: verified (structural evidence: stores vtable 0x105ab540 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab540 (vtable 0x105ab540): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab540 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fat_null_formatter_delete(cls_105ab540 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab540 *)0x0) {
    param_1->field_0x30 = 0x105ab540/*ROM*/;
    fat_formatter_delete((FatFormatter *)(uintptr_t)((int)param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d fat_null_formatter_prepare @ 0x10481e06
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after fat_null_formatter_delete 0x10481dce)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t fat_null_formatter_prepare(void)

{
  return 0;
}
