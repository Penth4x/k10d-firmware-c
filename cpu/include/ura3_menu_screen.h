/* ---------------------------------------------------------------------------
 * ura3_menu_screen.h — Ura3MenuScreen (vtable 0x105b3658, 0x54 bytes, 10 methods)
 *
 * K10D URA-3 EEPROM Backup / Hex Editor Launcher Screen (singleton at
 * 0x80048bc0, guard _DAT_80048c14, atexit 0x80010374; Unit 184).
 * --------------------------------------------------------------------------- */
#ifndef URA3_MENU_SCREEN_H
#define URA3_MENU_SCREEN_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "svc_screen_base.h"

typedef struct Ura3MenuScreen {
  SvcScreenBase base;       /* +0x00..+0x4b (vtable @ +0x48 = &DAT_105b3658) */
  uint32_t      state_4c;   /* +0x4c */
  uint8_t       ok_pressed; /* +0x50 */
  uint8_t       _pad_51[3]; /* +0x51..+0x53 */
} Ura3MenuScreen;

_Static_assert(offsetof(Ura3MenuScreen, base)       == 0x00, "Ura3MenuScreen.base");
_Static_assert(offsetof(Ura3MenuScreen, state_4c)   == 0x4c, "Ura3MenuScreen.state_4c");
_Static_assert(offsetof(Ura3MenuScreen, ok_pressed) == 0x50, "Ura3MenuScreen.ok_pressed");
_Static_assert(sizeof(Ura3MenuScreen)               == 0x54, "Ura3MenuScreen size");

Ura3MenuScreen *ura3_menu_new(Ura3MenuScreen *self);
void            ura3_menu_delete(Ura3MenuScreen *self, uint flags);
Ura3MenuScreen *ura3_menu_get_instance(void);
Ura3MenuScreen *ura3_menu_on_event(Ura3MenuScreen *self, int event_type, int *key_rec, uint32_t extra);
Ura3MenuScreen *ura3_menu_on_enter(Ura3MenuScreen *self, uint32_t arg2, uint32_t arg3, uint32_t arg4);
void            ura3_menu_on_exit(Ura3MenuScreen *self);
Ura3MenuScreen *ura3_menu_render(Ura3MenuScreen *self, uint32_t arg2, uint32_t arg3, void *arg4);
void            ura3_menu_set_ok_flag(Ura3MenuScreen *self);
uint8_t         ura3_menu_get_ok_flag(Ura3MenuScreen *self);
void            ura3_menu_clear_ok_flag(Ura3MenuScreen *self);

#endif /* URA3_MENU_SCREEN_H */
