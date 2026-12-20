/* ---------------------------------------------------------------------------
 * gui_drawable.h — GuiDrawable base class (vtable 0x105b3cdc, 0x24 bytes, 12 methods)
 *
 * Base class of all K10D OSD GUI drawable primitives (Unit 187).
 * --------------------------------------------------------------------------- */
#ifndef GUI_DRAWABLE_H
#define GUI_DRAWABLE_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

typedef struct GuiDrawable {
  uint16_t x;           /* +0x00 */
  uint16_t y;           /* +0x02 */
  uint32_t y_plane;     /* +0x04: active OSD Y luma plane */
  uint32_t u_plane;     /* +0x08: Cb chroma plane (0 = packed after Y) */
  uint32_t v_plane;     /* +0x0c: Cr chroma plane */
  uint32_t alpha_plane; /* +0x10: 4-bit alpha plane */
  uint16_t surf_w;      /* +0x14: surface width */
  uint16_t surf_h;      /* +0x16: surface height */
  uint8_t  alpha_en;    /* +0x18: alpha enable flag (1 = write 0xee alpha) */
  uint8_t  dirty;       /* +0x19 */
  uint8_t  _pad_1a[2];
  void    *surface;     /* +0x1c: OsdTripleBuffer* */
  uint32_t vtable;      /* +0x20: &DAT_105b3cdc */
} GuiDrawable;

_Static_assert(offsetof(GuiDrawable, x)           == 0x00, "GuiDrawable.x");
_Static_assert(offsetof(GuiDrawable, y)           == 0x02, "GuiDrawable.y");
_Static_assert(offsetof(GuiDrawable, y_plane)     == 0x04, "GuiDrawable.y_plane");
_Static_assert(offsetof(GuiDrawable, surf_w)      == 0x14, "GuiDrawable.surf_w");
_Static_assert(offsetof(GuiDrawable, surf_h)      == 0x16, "GuiDrawable.surf_h");
_Static_assert(offsetof(GuiDrawable, alpha_en)    == 0x18, "GuiDrawable.alpha_en");
_Static_assert(offsetof(GuiDrawable, dirty)       == 0x19, "GuiDrawable.dirty");
_Static_assert(offsetof(GuiDrawable, surface)     == 0x1c, "GuiDrawable.surface");
_Static_assert(offsetof(GuiDrawable, vtable)      == 0x20, "GuiDrawable.vtable");
_Static_assert(sizeof(GuiDrawable)                == 0x24, "GuiDrawable size");

void gui_drawable_new(GuiDrawable *self);
void gui_drawable_new_init(GuiDrawable *self, int geom_src, uint32_t x, uint32_t y,
                           uint8_t visible, uint8_t dirty);
void gui_drawable_delete(GuiDrawable *self, uint flags);
void gui_drawable_draw_clipped(GuiDrawable *self, int clip_rect);
void gui_drawable_stub_noop(void);
void gui_drawable_bind_surface(GuiDrawable *self);
void gui_drawable_get_pos(int out_pair, GuiDrawable *self);
void gui_drawable_set_pos(GuiDrawable *self, uint32_t *pos_pair);
void gui_drawable_set_geom(GuiDrawable *self, int geom_src, uint16_t x, uint16_t y,
                           uint8_t visible, uint8_t dirty);
void gui_drawable_set_dirty(GuiDrawable *self, uint8_t dirty);
void gui_drawable_set_surface(GuiDrawable *self, uint32_t surface);
void gui_drawable_set_visible(GuiDrawable *self, uint8_t visible);

#endif /* GUI_DRAWABLE_H */
