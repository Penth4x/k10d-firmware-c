/* @k10d body_eeprom_editor_new @ 0x10489cd4
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor controller constructor, vtable 0x105b3998, 0x88 bytes)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Constructor of class cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Heap-allocates the object when this is NULL, initializes all fields to 0, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int body_eeprom_editor_new(cls_105b3998 *param_1)

{
  if ((param_1 != (cls_105b3998 *)0x0) ||
     (param_1 = (cls_105b3998 *)heap_alloc((void *)0x88), param_1 != (cls_105b3998 *)0x0)) {
    cls_105b2e98_new((cls_105b2e98 *)param_1);
    param_1->field_0x48 = (uintptr_t)((void *)0x105b3998/*ROM*/);
    param_1->field_0x4c = 0;
    param_1->field_0x50 = 0;
    param_1->field_0x54 = 0;
    param_1->field_0x58 = 0;
    param_1->field_0x5c = 0;
    param_1->field_0x60 = 0;
    param_1->field_0x64 = 0;
    param_1->field_0x74 = 0;
    param_1->field_0x68 = 0;
    param_1->field_0x78 = 0;
    param_1->field_0x6c = 0;
    *(uint32_t *)&param_1->field_0x7c = 0;
    param_1->field_0x70 = 0;
    param_1->field_0x80 = 0;
    param_1->field_0x84 = 0;
    param_1->field_0x85 = 0;
  }
  return (int)param_1;
}
