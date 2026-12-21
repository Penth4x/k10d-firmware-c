/* ---------------------------------------------------------------------------
 * print_im_srgb_block.c — PrintImSrgbBlock (cls_105b609c, 0x04 bytes: PrintIM 0300 sRGB 0x15e-byte ROM block @0x105b5f38), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "print_im_block_base.h"
#include "print_im_srgb_block.h"

/* @k10d print_im_srgb_block_new @ 0x104a17d4
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b609c; returns self)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b609c (vtable 0x105b609c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b609c; returns self
 * @end */
PrintImSrgbBlock *print_im_srgb_block_new(PrintImSrgbBlock *self)

{
  if ((self != (PrintImSrgbBlock *)0x0) ||
     (self = (PrintImSrgbBlock *)heap_alloc((void *)sizeof(PrintImSrgbBlock)), self != (PrintImSrgbBlock *)0x0)) {
    print_im_block_base_new(&self->base);
    self->base.vtable = 0x105b609c/*ROM*/;
  }
  return self;
}

/* @k10d print_im_srgb_block_delete @ 0x104a1808
 * name: verified (structural evidence: stores vtable 0x105b609c to *this; heap_free(this) under (flags & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b609c (vtable 0x105b609c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b609c to *this; heap_free(this) under (flags & 1)
 * @end */
void print_im_srgb_block_delete(PrintImSrgbBlock *self, uint flags)

{
  if (self != (PrintImSrgbBlock *)0x0) {
    self->base.vtable = 0x105b609c/*ROM*/;
    print_im_block_base_delete((void *)self,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d print_im_srgb_block_get_size @ 0x104a183e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 205_settings_manager (address-natural: after print_im_srgb_block_delete 0x104a1808)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t print_im_srgb_block_get_size(void)

{
  return 0x15e;
}

/* @k10d print_im_srgb_block_get_data @ 0x104a1844
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after print_im_srgb_block_get_size 0x104a183e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t print_im_srgb_block_get_data(void)

{
  return 0x105b5f38/*ROM*/;
}
