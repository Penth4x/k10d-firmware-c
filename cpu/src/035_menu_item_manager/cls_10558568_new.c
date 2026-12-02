/* @k10d cls_10558568_new @ 0x10373c7e
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x10558568; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10558568 (vtable 0x10558568, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x10558568; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10559c4c * cls_10558568_new(cls_10558568 *obj)

{
  int byte_offset;
  int remaining_groups;

  if ((obj != (cls_10558568 *)0x0) ||
      (obj = (cls_10558568 *)heap_alloc((void *)0x70), (cls_10559c4c *)obj != (cls_10559c4c *)0x0)) {
    cls_10559c4c_new((cls_10559c4c *)obj);
    ((cls_10559c4c *)obj)->field_0x0  = (uint32_t)(&DAT_10558568/*ROM*/);
    ((cls_10559c4c *)obj)->field_0x4  = (uint32_t)(&DAT_10558680/*ROM*/);
    ((cls_10559c4c *)obj)->field_0x8  = (uint32_t)(&DAT_105586a8/*ROM*/);
    ((cls_10559c4c *)obj)->field_0x30 = 0;
    byte_offset = 0;
    ((cls_10559c4c *)obj)->field_0x44 = 0;
    ((cls_10559c4c *)obj)->field_0x45 = 0;
    *(uint16_t *)&((cls_10559c4c *)obj)->field_0x46 = 0;
    *(uint32_t *)&((cls_10559c4c *)obj)->field_0x48 = 0;
    ((cls_10559c4c *)obj)->field_0x4c = 0;
    ((cls_10559c4c *)obj)->field_0x50 = 0;
    ((cls_10559c4c *)obj)->field_0x54 = 0;
    *(uint32_t *)&((cls_10559c4c *)obj)->field_0x58 = 0;
    ((cls_10559c4c *)obj)->field_0x5c = 0;
    *(uint32_t *)&((cls_10559c4c *)obj)->field_0x60 = 0;
    ((cls_10559c4c *)obj)->field_0x64 = 0;
    ((cls_10559c4c *)obj)->field_0x68 = 0;
    *(uint8_t *)&((cls_10559c4c *)obj)->field_0x6c = 0;
    remaining_groups = 3;
    do {
      (&((cls_10559c4c *)obj)->field_0x34)[byte_offset] = 0;
      (&((cls_10559c4c *)obj)->field_0x35)[byte_offset] = 0;
      (&((cls_10559c4c *)obj)->field_0x36)[byte_offset] = 0;
      (&((cls_10559c4c *)obj)->field_0x37)[byte_offset] = 0;
      remaining_groups = remaining_groups + -1;
      byte_offset = byte_offset + 4;
    } while (-1 < remaining_groups);
  }
  return (cls_10559c4c *)obj;
}
