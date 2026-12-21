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
FatNullFormatter *fat_null_formatter_new(FatNullFormatter *self)

{
  if ((self != (FatNullFormatter *)0x0) ||
     (self = (FatNullFormatter *)heap_alloc((void *)sizeof(FatNullFormatter)), self != (FatNullFormatter *)0x0)) {
    fat_formatter_new(&self->base);
    self->base.vtable = 0x105ab540/*ROM*/;
  }
  return self;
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
void fat_null_formatter_delete(FatNullFormatter *self, uint flags)

{
  if (self != (FatNullFormatter *)0x0) {
    self->base.vtable = 0x105ab540/*ROM*/;
    fat_formatter_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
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
