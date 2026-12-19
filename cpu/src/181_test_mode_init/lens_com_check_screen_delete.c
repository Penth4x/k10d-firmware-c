/* @k10d lens_com_check_screen_delete @ 0x10486f98
 * name: verified (ROM-verified: Lens Communication Check Screen destructor, vtable 0x105b2f68)
 * unit: 181_test_mode_init
 * purpose:
 *   Deleting destructor of class cls_105b2f68 (Lens Communication Check Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void lens_com_check_screen_delete(cls_105b2f68 *raw_self, uint flags)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

  if (raw_self != (cls_105b2f68 *)0x0) {
    self->vtable = ((uintptr_t)&DAT_105b2f68/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b2f98/*ROM*/);
    cls_105a2af8_delete((cls_105a2af8 *)self->wake_flg, 2);
    cls_105a2c1c_delete((cls_105a2c1c *)self->task_base, 0);
    classic_menu_reg((int)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
