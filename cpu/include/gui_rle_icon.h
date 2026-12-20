/* ---------------------------------------------------------------------------
 * gui_rle_icon.h — GuiRleIcon (vtable 0x105b3ea0, 0x28 bytes, 9 methods)
 *
 * RLE-compressed OSD icon drawable (Unit 191). Inherits GuiDrawable; looks up
 * icon_id in the ROM icon catalog (0x10225f4c, stride 0x1c) and decodes Y/U/V
 * RLE streams with chroma-key transparency ('i'/0xd4/0xea) and optional 4-bit alpha.
 * --------------------------------------------------------------------------- */
#ifndef GUI_RLE_ICON_H
#define GUI_RLE_ICON_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"

typedef struct GuiRleIcon {
  GuiDrawable base;     /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3ea0) */
  uint16_t    icon_id;  /* +0x24: ROM RLE icon catalog ID */
  uint16_t    pad_26;   /* +0x26 */
} GuiRleIcon;

_Static_assert(offsetof(GuiRleIcon, base)    == 0x00, "GuiRleIcon.base");
_Static_assert(offsetof(GuiRleIcon, icon_id) == 0x24, "GuiRleIcon.icon_id");
_Static_assert(sizeof(GuiRleIcon)            == 0x28, "GuiRleIcon size");

GuiRleIcon *gui_rle_icon_new(GuiRleIcon *self);
GuiRleIcon *gui_rle_icon_new_init(GuiRleIcon *self, void *geom_src,
                                  uint32_t x, uint32_t y, uint16_t icon_id,
                                  uint8_t alpha_en, uint8_t dirty);
void        gui_rle_icon_delete(GuiRleIcon *self, uint flags);
void        gui_rle_icon_draw(GuiRleIcon *self);
void        gui_rle_icon_get_bounds(int out_rect, GuiRleIcon *self);
void        gui_rle_icon_set_id(GuiRleIcon *self, uint16_t icon_id);
short      *gui_rle_icon_lookup_entry(GuiRleIcon *self);
void        gui_rle_icon_draw_alpha(GuiRleIcon *self);
void        gui_rle_icon_draw_opaque(GuiRleIcon *self);

#endif /* GUI_RLE_ICON_H */
