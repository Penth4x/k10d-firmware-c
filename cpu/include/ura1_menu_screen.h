/* ---------------------------------------------------------------------------
 * ura1_menu_screen.h — Ura1MenuScreen (vtable 0x105b3370, 0x54 bytes, 17 methods)
 *
 * K10D URA-1 Service/Debug Menu Screen (singleton at 0x80048b14, guard
 * _DAT_80048b68, atexit 0x8001034c): DEBUG_MODE, CF_DOOR_OPEN, WRITE_CF_VNDR,
 * SCRIPT_EN_MODE toggles & status readout (Unit 184).
 * --------------------------------------------------------------------------- */
#ifndef URA1_MENU_SCREEN_H
#define URA1_MENU_SCREEN_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "svc_screen_base.h"

typedef struct Ura1MenuScreen {
  SvcScreenBase base;        /* +0x00..+0x4b (vtable @ +0x48 = &DAT_105b3370) */
  uint8_t       ok_pressed;  /* +0x4c */
  uint8_t       lr_pressed;  /* +0x4d */
  uint8_t       debug_mode;  /* +0x4e */
  uint8_t       cfdoor_open; /* +0x4f */
  uint8_t       cf_vndr;     /* +0x50 */
  uint8_t       script_en;   /* +0x51 */
  uint8_t       dirty_flag;  /* +0x52 */
  uint8_t       locked_flag; /* +0x53 */
} Ura1MenuScreen;

_Static_assert(offsetof(Ura1MenuScreen, base)        == 0x00, "Ura1MenuScreen.base");
_Static_assert(offsetof(Ura1MenuScreen, ok_pressed)  == 0x4c, "Ura1MenuScreen.ok_pressed");
_Static_assert(offsetof(Ura1MenuScreen, lr_pressed)  == 0x4d, "Ura1MenuScreen.lr_pressed");
_Static_assert(offsetof(Ura1MenuScreen, debug_mode)  == 0x4e, "Ura1MenuScreen.debug_mode");
_Static_assert(offsetof(Ura1MenuScreen, cfdoor_open) == 0x4f, "Ura1MenuScreen.cfdoor_open");
_Static_assert(offsetof(Ura1MenuScreen, cf_vndr)     == 0x50, "Ura1MenuScreen.cf_vndr");
_Static_assert(offsetof(Ura1MenuScreen, script_en)   == 0x51, "Ura1MenuScreen.script_en");
_Static_assert(offsetof(Ura1MenuScreen, dirty_flag)  == 0x52, "Ura1MenuScreen.dirty_flag");
_Static_assert(offsetof(Ura1MenuScreen, locked_flag) == 0x53, "Ura1MenuScreen.locked_flag");
_Static_assert(sizeof(Ura1MenuScreen)                == 0x54, "Ura1MenuScreen size");

Ura1MenuScreen *ura1_menu_new(Ura1MenuScreen *self);
void            ura1_menu_delete(Ura1MenuScreen *self, uint flags);
Ura1MenuScreen *ura1_menu_get_instance(void);
Ura1MenuScreen *ura1_menu_on_event(Ura1MenuScreen *self, int event_type, int *key_rec);
Ura1MenuScreen *ura1_menu_on_enter(Ura1MenuScreen *self);
void            ura1_menu_on_exit(Ura1MenuScreen *self);
void            ura1_menu_load_flags(Ura1MenuScreen *self);
Ura1MenuScreen *ura1_menu_render(Ura1MenuScreen *self);
void            ura1_menu_set_ok_flag(Ura1MenuScreen *self);
uint8_t         ura1_menu_get_ok_flag(Ura1MenuScreen *self);
void            ura1_menu_clear_ok_flag(Ura1MenuScreen *self);
uint32_t        ura1_menu_is_toggle_row(Ura1MenuScreen *self, int row);
void            ura1_menu_set_lr_flag(Ura1MenuScreen *self);
uint8_t         ura1_menu_get_lr_flag(Ura1MenuScreen *self);
void            ura1_menu_clear_lr_flag(Ura1MenuScreen *self);
void            ura1_menu_set_dirty(Ura1MenuScreen *self, uint8_t value);
uint8_t         ura1_menu_get_dirty(Ura1MenuScreen *self);

#endif /* URA1_MENU_SCREEN_H */
