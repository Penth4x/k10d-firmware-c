/* @k10d fw_ver_screen_delete @ 0x10486d68
 * name: verified (ROM-verified: Firmware Version Splash Screen destructor, vtable 0x105b2f20)
 * unit: 181_test_mode_init
 * purpose:
 *   Deleting destructor of class cls_105b2f20 (Firmware Version Splash Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void fw_ver_screen_delete(cls_105b2f20 *raw_self, uint flags)

{
  FwVerScreen *self = (FwVerScreen *)(void *)raw_self;

  if (raw_self != (cls_105b2f20 *)0x0) {
    self->vtable = ((uintptr_t)&DAT_105b2f20/*ROM*/);
    self->timer_obj[1] = ((uintptr_t)&DAT_105b2f50/*ROM*/);
    cls_105a2a8c_delete((cls_105a2a8c *)self->timer_obj, 0);
    classic_menu_reg((uint)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
