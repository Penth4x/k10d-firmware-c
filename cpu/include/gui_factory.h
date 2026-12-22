/* ---------------------------------------------------------------------------
 * gui_factory.h — GuiComponentFactory singleton (0x1c bytes, 49 methods)
 *
 * Central GUI widget factory. Maintains a vector of registered
 * GuiInformationTable descriptors and dispatches gui_factory_create_component
 * across 24 widget types. Backed by Shift-JIS ROM strings:
 *   0x105b50e0: GuiInformationTable duplicate offset
 *   0x105b511c: unregistered component ID
 *   0x105b5158: unrecognized component type
 * --------------------------------------------------------------------------- */
#ifndef GUI_FACTORY_H
#define GUI_FACTORY_H

#include "gui_component.h"
#include "exif_gui_font_ops.h"

typedef struct GuiComponentFactory {
  uint32_t     osd_ctx;      /* +0x00: OSD singleton (from get_or_init_singleton_10491684) */
  GuiPtrVec    info_tables;  /* +0x04..+0x1b: vector of GuiInformationTable* pointers      */
} GuiComponentFactory;

typedef char _gui_factory_size_check[(sizeof(GuiComponentFactory) == 0x1c) ? 1 : -1];
typedef char _gui_factory_off_info_tables_check[(offsetof(GuiComponentFactory, info_tables) == 0x04) ? 1 : -1];

/* Singleton, lifecycle, and table registration */
GuiComponentFactory *gui_factory_get_instance(void);
GuiComponentFactory *gui_factory_new(GuiComponentFactory *self);
void                 gui_factory_delete(GuiComponentFactory *self, uint flags);
void                 gui_factory_register_info_table(GuiComponentFactory *self, uint *table_id, void *arg3, void *arg4);
void                *gui_factory_create_component(GuiComponentFactory *self, void *type_tag, void *arg_c, void *arg_d);

/* Component builders */
int gui_factory_build_bitmap_item(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in);
int gui_factory_build_bitmap_leaf(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in);
int gui_factory_build_icon_item(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4);
int gui_factory_build_icon_leaf(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4);
int gui_factory_build_box(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in);
int gui_factory_build_rect(GuiComponentFactory *self, uint32_t r5_in, uint32_t r6_in, uint32_t r7_in, ushort width, ushort height);
int gui_factory_build_rounded_rect(GuiComponentFactory *self, uint32_t r5_in, uint32_t r6_in, uint32_t r7_in, ushort width, ushort height);
int gui_factory_build_frame_rect(GuiComponentFactory *self, void *pos_x, void *pos_y, void *width, ushort height);
int gui_factory_build_numeric(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in, uint8_t min_digits, char max_digits);
int gui_factory_build_progress_bar(GuiComponentFactory *self, uint16_t r5_in, int r6_in, int r7_in, uint16_t width, uint16_t height);
int gui_factory_build_overlay_leaf(GuiComponentFactory *self, uint32_t r5_in, uint32_t r6_in);
int gui_factory_build_text_left(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in, ushort style);
int gui_factory_build_text_centered(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in, ushort style);
int gui_factory_build_sprite_leaf(GuiComponentFactory *self, int sprite_id, uint32_t arg3, uint32_t arg4);
int gui_factory_build_popup(GuiComponentFactory *self, void *rect_src);
int gui_factory_new_popup_with_preview(GuiComponentFactory *self, void *rect_src, uint32_t flags, void *preview_src);
int gui_factory_build_bitmap_focus_container(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4);
int gui_factory_build_icon_focus_container(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4);
int gui_factory_build_glyph_label(GuiComponentFactory *self, byte *glyph_string, void *pos_x, void *pos_y);
int gui_factory_build_custom_leaf(GuiComponentFactory *self, uint32_t field_val, void *pos_x, void *pos_y);

/* Empty container/decorator/spacer allocators */
cls_105b44b4 *gui_factory_new_container(GuiComponentFactory *self);
cls_105b47b4 *gui_factory_new_focus_container(GuiComponentFactory *self);
cls_105b4ad4 *gui_factory_new_decorator(GuiComponentFactory *self);
GuiSpacerProxy *gui_factory_new_spacer(GuiComponentFactory *self);

/* Drawable-to-component wrappers */
int gui_factory_wrap_item(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_leaf(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_numeric(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_progress_bar(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_rect(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_rounded_rect(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_text(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_overlay_leaf(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_box(GuiComponentFactory *self, uint32_t drawable_ptr);
int gui_factory_wrap_sprite_leaf(GuiComponentFactory *self, uint32_t drawable_ptr);

/* Drawable allocators */
int gui_factory_new_bitmap_drawable(GuiComponentFactory *self, int field_value, uint32_t pair_arg_lo, uint32_t pair_arg_hi);
int gui_factory_new_icon_drawable(GuiComponentFactory *self, int field_value, void *pos_x, void *pos_y);
int gui_factory_new_rect_drawable(GuiComponentFactory *self, uint32_t color, uint32_t pos_x, uint32_t pos_y, ushort width, ushort height);
int gui_factory_new_rounded_rect_drawable(GuiComponentFactory *self, uint32_t color, uint32_t pos_x, uint32_t pos_y, ushort width, ushort height);
int gui_factory_new_numeric_drawable(GuiComponentFactory *self, int format_ptr, uint32_t pos_x, uint32_t pos_y, uint8_t min_digits, char max_digits);
int gui_factory_new_progress_drawable(GuiComponentFactory *self, uint16_t fill_color, int pos_x, int pos_y, uint16_t width, uint16_t height);
int gui_factory_new_box_drawable(GuiComponentFactory *self, int fill_color, uint32_t pos_x, uint32_t pos_y);
int gui_factory_new_overlay_drawable(GuiComponentFactory *self, uint32_t pos_x, uint32_t pos_y);
int gui_factory_new_text_left_drawable(GuiComponentFactory *self, int font_ptr, uint32_t font_size, uint32_t pos_x, ushort pos_y);
int gui_factory_new_text_centered_drawable(GuiComponentFactory *self, int font_ptr, uint32_t font_size, uint32_t pos_x, ushort pos_y);

#endif /* GUI_FACTORY_H */
