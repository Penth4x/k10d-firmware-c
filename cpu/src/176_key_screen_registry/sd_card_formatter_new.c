/* @k10d sd_card_formatter_new @ 0x104824cc
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105ab6c0; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab6c0 (vtable 0x105ab6c0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105ab6c0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_formatter.h"

int sd_card_formatter_new(cls_105ab6c0 *param_1)

{
  if ((param_1 != (cls_105ab6c0 *)0x0) ||
     (param_1 = (cls_105ab6c0 *)heap_alloc((void *)0x34), param_1 != (cls_105ab6c0 *)0x0)) {
    fat_formatter_new((FatFormatter *)(uintptr_t)((cls_105aaf18 *)param_1));
    ((cls_105aaf18 *)param_1)->field_0x30 = 0x105ab6c0/*ROM*/;
  }
  return (int)(cls_105aaf18 *)param_1;
}
