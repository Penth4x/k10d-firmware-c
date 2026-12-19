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

int si_all_on_screen_new(cls_105b3a84 *raw_self)

{
  if ((raw_self != (cls_105b3a84 *)0x0) ||
     (raw_self = (cls_105b3a84 *)heap_alloc((void *)0x6c), raw_self != (cls_105b3a84 *)0x0)) {
    SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

    cls_105b2e98_new((cls_105b2e98 *)raw_self);
    cls_105a2c1c_new((cls_105a2c1c *)self->task_base);
    self->vtable = ((uintptr_t)&DAT_105b3a84/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b3ab4/*ROM*/);
    cls_105a2af8_new((cls_105a2af8 *)self->wake_flg);
    self->done_flag = 0;
    wait_flg_obj(self->wake_flg, 0);
    alloc_pool_and_init_task((cls_105a2c1c *)self->task_base, 0x10, 0x1000, 4);
  }
  return (int)raw_self;
}
