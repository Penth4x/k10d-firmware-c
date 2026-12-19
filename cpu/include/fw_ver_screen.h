/* fw_ver_screen.h — Firmware Version Splash Screen + 6-button Konami code (Unit 181, cls_105b2f20) */
#ifndef FW_VER_SCREEN_H
#define FW_VER_SCREEN_H

#include "lens_rom_ui.h"

typedef struct FwVerScreen {
  ServiceCtrl *svc_ctx;         /* +0x00 */
  uint8_t      _pad_04[0x40];   /* +0x04..+0x43 */
  uint32_t     menu_cursor;     /* +0x44 */
  uint32_t     vtable;          /* +0x48: &DAT_105b2f20 */
  uint32_t     timer_obj[2];    /* +0x4c..+0x53: [0]=timer base, [1]=timer_vtable (&DAT_105b2f50) */
  uint32_t     konami_seq;      /* +0x54 */
  uint8_t      timeout_flag;    /* +0x58 */
  uint8_t      _pad_59[0x17];   /* +0x59..+0x6f */
} FwVerScreen;

_Static_assert(offsetof(FwVerScreen, svc_ctx) == 0x00, "FwVerScreen.svc_ctx offset");
_Static_assert(offsetof(FwVerScreen, menu_cursor) == 0x44, "FwVerScreen.menu_cursor offset");
_Static_assert(offsetof(FwVerScreen, vtable) == 0x48, "FwVerScreen.vtable offset");
_Static_assert(offsetof(FwVerScreen, timer_obj) == 0x4c, "FwVerScreen.timer_obj offset");
_Static_assert(offsetof(FwVerScreen, konami_seq) == 0x54, "FwVerScreen.konami_seq offset");
_Static_assert(offsetof(FwVerScreen, timeout_flag) == 0x58, "FwVerScreen.timeout_flag offset");

/* Konami-code recognizer vtable[2] handle_event helper (exact 2-arg arity matching stock) */
static inline int * fw_ver_screen_konami_seq_handle_event(uint32_t konami_obj, uint32_t evt1, uint32_t evt2)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)(uintptr_t)konami_obj;
  return (int *)vt[2].fn((int)konami_obj + (int)vt[2].adj, evt1, evt2);
}

/* Methods */
int fw_ver_screen_new(FwVerScreen *self);
void fw_ver_screen_delete(FwVerScreen *self, uint flags);
uint32_t fw_ver_screen_get_instance(void);
FwVerScreen * fw_ver_screen_on_event(FwVerScreen *self, int event_type, uint32_t event_data);
FwVerScreen * fw_ver_screen_on_enter(FwVerScreen *self);
void fw_ver_screen_on_exit(FwVerScreen *self);
void fw_ver_screen_on_timeout(FwVerScreen *self);
bool fw_ver_screen_start_timeout(FwVerScreen *self, int timeout_ms);
void fw_ver_screen_stop_timeout(FwVerScreen *self);

#endif /* FW_VER_SCREEN_H */
