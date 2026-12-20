/* ---------------------------------------------------------------------------
 * print_im_adobergb_block.c — PrintImAdobeRgbBlock (cls_105b5f18, 0x04 bytes: PrintIM 0300 AdobeRGB 0x15e-byte ROM block @0x105b5db4), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "print_im_block_base.h"
#include "print_im_adobergb_block.h"

/* @k10d print_im_adobergb_block_new @ 0x104a175c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b5f18; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5f18 (vtable 0x105b5f18, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b5f18; returns param_1
 * @end */
cls_105b5d94 * print_im_adobergb_block_new(cls_105b5f18 *param_1)

{
  if ((param_1 != (cls_105b5f18 *)0x0) ||
     (param_1 = (cls_105b5f18 *)heap_alloc((void *)4), param_1 != (cls_105b5f18 *)0x0)) {
    print_im_block_base_new((cls_105b5d94 *)param_1);
    ((cls_105b5d94 *)param_1)->field_0x0 = 0x105b5f18/*ROM*/;
  }
  return (cls_105b5d94 *)param_1;
}

/* @k10d print_im_adobergb_block_delete @ 0x104a1790
 * name: verified (structural evidence: stores vtable 0x105b5f18 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5f18 (vtable 0x105b5f18): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5f18 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void print_im_adobergb_block_delete(cls_105b5f18 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5f18 *)0x0) {
    param_1->field_0x0 = 0x105b5f18/*ROM*/;
    print_im_block_base_delete((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d print_im_adobergb_block_get_size @ 0x104a17c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 205_settings_manager (address-natural: after print_im_adobergb_block_delete 0x104a1790)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t print_im_adobergb_block_get_size(void)

{
  return 0x15e;
}

/* @k10d print_im_adobergb_block_get_data @ 0x104a17cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after print_im_adobergb_block_get_size 0x104a17c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t print_im_adobergb_block_get_data(void)

{
  return 0x105b5db4/*ROM*/;
}
