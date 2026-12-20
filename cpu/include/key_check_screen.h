/* ---------------------------------------------------------------------------
 * key_check_screen.h — KeyCheckScreen (vtable 0x105b3ae4, 0x124 bytes, 11 methods)
 *
 * K10D service-menu button/switch/dial test screen (singleton at 0x80048db8,
 * guard _DAT_80048edc, atexit 0x80010428; Unit 187).
 * --------------------------------------------------------------------------- */
#ifndef KEY_CHECK_SCREEN_H
#define KEY_CHECK_SCREEN_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "svc_screen_base.h"

typedef struct KeyCheckScreen {
  SvcScreenBase base;            /* +0x00..+0x4b (vtable @ +0x48 = &DAT_105b3ae4) */
  void         *status_ch;       /* +0x4c: CpucomChannelMgr.status_ch */
  uint32_t      counters[17][3]; /* +0x50..+0x11b: 17 x 12-byte switch counters */
  uint8_t       flags[8];        /* +0x11c..+0x123 */
} KeyCheckScreen;

_Static_assert(offsetof(KeyCheckScreen, base)      == 0x00,  "KeyCheckScreen.base");
_Static_assert(offsetof(KeyCheckScreen, status_ch) == 0x4c,  "KeyCheckScreen.status_ch");
_Static_assert(offsetof(KeyCheckScreen, counters)  == 0x50,  "KeyCheckScreen.counters");
_Static_assert(offsetof(KeyCheckScreen, flags)     == 0x11c, "KeyCheckScreen.flags");
_Static_assert(sizeof(KeyCheckScreen)              == 0x124, "KeyCheckScreen size");

KeyCheckScreen *key_check_screen_new(KeyCheckScreen *self);
void            key_check_screen_delete(KeyCheckScreen *self, uint flags);
KeyCheckScreen *key_check_screen_get_instance(void);
KeyCheckScreen *key_check_screen_on_event(KeyCheckScreen *self, int event_type, int *key_rec);
KeyCheckScreen *key_check_screen_on_enter(KeyCheckScreen *self);
void            key_check_screen_on_exit(KeyCheckScreen *self);
void            key_check_screen_handle_keys(KeyCheckScreen *self, int *key_rec);
void            key_check_screen_reset_state(KeyCheckScreen *self);
void            key_check_screen_poll_counters(KeyCheckScreen *self, int *key_rec);
void            key_check_screen_render(KeyCheckScreen *self, int *key_rec, int mode, char *buf);
void            key_check_screen_clear_counters(KeyCheckScreen *self);

#endif /* KEY_CHECK_SCREEN_H */
