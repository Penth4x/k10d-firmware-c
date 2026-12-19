/* @k10d si_all_on_screen_new @ 0x1048a722
 * name: verified (ROM-verified: SI_ALL_ON Superimpose Screen constructor, vtable 0x105b3a84, 0x6c bytes)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Constructor of class cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 *   Heap-allocates the object when this is NULL, initializes sub-objects, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int si_all_on_screen_new(cls_105b3a84 *param_1)

{
  if ((param_1 != (cls_105b3a84 *)0x0) ||
     (param_1 = (cls_105b3a84 *)heap_alloc((void *)0x6c), param_1 != (cls_105b3a84 *)0x0)) {
    cls_105b2e98_new((cls_105b2e98 *)param_1);
    cls_105a2c1c_new((cls_105a2c1c *)&param_1->field_0x4c);
    param_1->field_0x48 = (uintptr_t)(&DAT_105b3a84/*ROM*/);
    param_1->field_0x5c = (uintptr_t)(&DAT_105b3ab4/*ROM*/);
    cls_105a2af8_new((cls_105a2af8 *)&param_1->field_0x60);
    param_1->field_0x68 = 0;
    wait_flg_obj(si_all_on_screen_get_wake_flg((void *)param_1), 0);
    alloc_pool_and_init_task(&param_1->base_105a2c1c, 0x10, 0x1000, 4);
  }
  return (int)param_1;
}
