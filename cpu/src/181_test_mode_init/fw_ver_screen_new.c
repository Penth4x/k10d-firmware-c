/* @k10d fw_ver_screen_new @ 0x10486cfe
 * name: verified (ROM-verified: Firmware Version Splash Screen constructor, vtable 0x105b2f20, 0x5c bytes)
 * unit: 181_test_mode_init
 * purpose:
 *   Constructor of class cls_105b2f20 (Firmware Version Splash Screen).
 *   Displays K10D FW version/debug banner via svc_menu_display_dispatch.
 *   Heap-allocates the object when this is NULL, initializes base + timer fields, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int fw_ver_screen_new(cls_105b2f20 *raw_self)

{
  int *konami_obj;

  if ((raw_self != (cls_105b2f20 *)0x0) ||
     (raw_self = (cls_105b2f20 *)heap_alloc((void *)0x5c), raw_self != (cls_105b2f20 *)0x0)) {
    FwVerScreen *self = (FwVerScreen *)(void *)raw_self;

    cls_105b2e98_new((cls_105b2e98 *)raw_self);
    cls_105a2a8c_new((cls_105a2a8c *)self->timer_obj);
    self->vtable = ((uintptr_t)&DAT_105b2f20/*ROM*/);
    self->timer_obj[1] = ((uintptr_t)&DAT_105b2f50/*ROM*/);
    self->timeout_flag = '\0';
    konami_obj = (int *)get_or_init_singleton_104895da();
    self->konami_seq = (uint32_t)konami_obj;
    create_kernel_object(self->timer_obj);
  }
  return (int)raw_self;
}
