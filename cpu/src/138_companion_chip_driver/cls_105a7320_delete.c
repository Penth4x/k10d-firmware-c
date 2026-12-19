/* @k10d cls_105a7320_delete @ 0x10461ddc
 * name: verified (structural evidence: stores vtable 0x105a7320 to *this; heap_free(this) under (param_2 & 1))
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Deleting destructor of class cls_105a7320 (vtable 0x105a7320): resets the vtable,
 *   destroys members/base, and frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105a7320_delete(cls_105a7320 *param_1, uint param_2)

{
  if (param_1 != (cls_105a7320 *)0x0) {
    /* Reset vtable pointers: 0x105a7320 (vtable), 0x105a73b0 (secondary vtable) */
    param_1->field_0x0 = 0x105a7320/*ROM*/;
    param_1->field_0x4 = 0x105a73b0/*ROM*/;
    /* Destroy base class (cls_105a7bf0) */
    cls_105a7bf0_delete(&param_1->base_105a7bf0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
