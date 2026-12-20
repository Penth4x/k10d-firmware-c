/* ---------------------------------------------------------------------------
 * ura2_menu_screen.h — Ura2MenuScreen (vtable 0x105b34ec, 0x50 bytes, 16 methods)
 *
 * K10D URA-2 Classic Service Menu Screen (singleton at 0x80048b6c, guard
 * _DAT_80048bbc, atexit 0x80010360): dispatches to AF_PINT_DISP, LensComCheck,
 * ReleaseAging, and U187 screens (Unit 184).
 * --------------------------------------------------------------------------- */
#ifndef URA2_MENU_SCREEN_H
#define URA2_MENU_SCREEN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "svc_screen_base.h"

typedef struct Ura2MenuScreen {
  SvcScreenBase base;       /* +0x00..+0x4b (vtable @ +0x48 = &DAT_105b34ec) */
  uint8_t       ok_pressed; /* +0x4c */
  uint8_t       lr_pressed; /* +0x4d */
  uint8_t       field_4e;   /* +0x4e */
  uint8_t       dirty_flag; /* +0x4f */
} Ura2MenuScreen;

_Static_assert(offsetof(Ura2MenuScreen, base)       == 0x00, "Ura2MenuScreen.base");
_Static_assert(offsetof(Ura2MenuScreen, ok_pressed) == 0x4c, "Ura2MenuScreen.ok_pressed");
_Static_assert(offsetof(Ura2MenuScreen, lr_pressed) == 0x4d, "Ura2MenuScreen.lr_pressed");
_Static_assert(offsetof(Ura2MenuScreen, dirty_flag) == 0x4f, "Ura2MenuScreen.dirty_flag");
_Static_assert(sizeof(Ura2MenuScreen)               == 0x50, "Ura2MenuScreen size");

Ura2MenuScreen *ura2_menu_new(Ura2MenuScreen *self);
void            ura2_menu_delete(Ura2MenuScreen *self, uint flags);
Ura2MenuScreen *ura2_menu_get_instance(void);
Ura2MenuScreen *ura2_menu_on_event(Ura2MenuScreen *self, int event_type, int *key_rec, uint32_t extra);
Ura2MenuScreen *ura2_menu_on_enter(Ura2MenuScreen *self, uint32_t arg2, uint32_t arg3, uint32_t arg4);
void            ura2_menu_on_exit(Ura2MenuScreen *self);
Ura2MenuScreen *ura2_menu_render(Ura2MenuScreen *self, uint32_t arg2, uint32_t arg3, void *arg4);
void            ura2_menu_set_ok_flag(Ura2MenuScreen *self);
uint8_t         ura2_menu_get_ok_flag(Ura2MenuScreen *self);
void            ura2_menu_clear_ok_flag(Ura2MenuScreen *self);
bool            ura2_menu_is_toggle_row(Ura2MenuScreen *self, int row);
void            ura2_menu_set_lr_flag(Ura2MenuScreen *self);
uint8_t         ura2_menu_get_lr_flag(Ura2MenuScreen *self);
void            ura2_menu_clear_lr_flag(Ura2MenuScreen *self);
void            ura2_menu_set_dirty(Ura2MenuScreen *self, uint8_t value);
uint8_t         ura2_menu_get_dirty(Ura2MenuScreen *self);

#endif /* URA2_MENU_SCREEN_H */
