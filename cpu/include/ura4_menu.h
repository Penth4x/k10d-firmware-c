/* ura4_menu.h — URA4 Service Menu Page 4 (Unit 278, cls_105d6e14) */
#ifndef URA4_MENU_H
#define URA4_MENU_H

#include "lens_rom_ui.h"

/* URA4 menu row indices (ROM table 0x105d6ea4) */
#define URA4_ROW_LENS_LOAD   2  /* LENS ROM LOAD from FILE (C:\BACKUP.LNS -> C:\LENSEEP.LNS) */
#define URA4_ROW_LENS_SAVE   3  /* LENS ROM SAVE to FILE */
#define URA4_ROW_LENS_RW     4  /* LENS ROM READ/WRITE (Hex Editor) */
#define URA4_ROW_BOARD_VER   5  /* BOARD VER */
#define URA4_ROW_DUST_TEST   6  /* DUST REDUCTION TEST */
#define URA4_ROW_DSP_VER     7  /* DSP CHIP VER */

typedef struct Ura4MenuScreen {
  ServiceCtrl *svc_ctx;          /* +0x00 */
  uint8_t      _pad_04[0x40];    /* +0x04..+0x43 */
  uint32_t     cursor_row;       /* +0x44: selected URA4 row (2..7) */
  uint32_t     vtable;           /* +0x48 */
  uint32_t     menu_ctx;         /* +0x4c */
  uint8_t      exec_armed;       /* +0x50 */
  uint8_t      _pad_51[3];       /* +0x51..+0x53 */
} Ura4MenuScreen;

_Static_assert(offsetof(Ura4MenuScreen, svc_ctx) == 0x00, "Ura4MenuScreen.svc_ctx offset");
_Static_assert(offsetof(Ura4MenuScreen, cursor_row) == 0x44, "Ura4MenuScreen.cursor_row offset");
_Static_assert(offsetof(Ura4MenuScreen, vtable) == 0x48, "Ura4MenuScreen.vtable offset");
_Static_assert(offsetof(Ura4MenuScreen, menu_ctx) == 0x4c, "Ura4MenuScreen.menu_ctx offset");
_Static_assert(offsetof(Ura4MenuScreen, exec_armed) == 0x50, "Ura4MenuScreen.exec_armed offset");
_Static_assert(sizeof(Ura4MenuScreen) == 0x54, "Ura4MenuScreen sizeof");

/* Methods */
Ura4MenuScreen * ura4_menu_render_and_exec(Ura4MenuScreen *self, uint32_t unused_2, uint32_t unused_3, void *fmt_arg4);
void ura4_menu_set_exec_armed(Ura4MenuScreen *self);
uint8_t ura4_menu_is_exec_armed(Ura4MenuScreen *self);
void ura4_menu_clear_exec_armed(Ura4MenuScreen *self);

#endif /* URA4_MENU_H */
