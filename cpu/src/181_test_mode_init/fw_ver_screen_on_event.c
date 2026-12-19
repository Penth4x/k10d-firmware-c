/* @k10d fw_ver_screen_on_event @ 0x10486dea
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 2 — event handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 2) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   When param_2 is 2, invokes virtual slot 2 on the Konami-code recognizer sub-object at +0x54.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

cls_105b2f20 * fw_ver_screen_on_event(cls_105b2f20 *raw_self, int event_type, uint32_t event_data)

{
  FwVerScreen *self = (FwVerScreen *)(void *)raw_self;
  int *konami_result;
  int *singleton_a;
  cls_105b2f20 *next_screen;
  uint32_t konami_obj;

  next_screen = raw_self;
  if (event_type == 2) {
    konami_obj = self->konami_seq;
    konami_result = fw_ver_screen_konami_seq_handle_event(konami_obj, event_data, event_data);
    self->konami_seq = (uint32_t)(konami_result);
    singleton_a = (int *)get_or_create_singleton_object_10489a38();
    if (konami_result == singleton_a) {
      next_screen = (cls_105b2f20 *)get_or_create_singleton_object_104882d0();
      ((FwVerScreen *)(void *)next_screen)->menu_cursor = 2;
    }
    else {
      singleton_a = (void*)self->konami_seq;
      konami_result = (int *)get_or_create_sram_object_104899a6();
      if (singleton_a == konami_result) {
        next_screen = (cls_105b2f20 *)0x0;
      }
    }
  }
  else if (event_type == 1) {
    next_screen = (cls_105b2f20 *)0x0;
  }
  if (self->timeout_flag != '\0') {
    next_screen = (cls_105b2f20 *)0x0;
  }
  return next_screen;
}
