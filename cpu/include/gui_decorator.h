/* ---------------------------------------------------------------------------
 * gui_decorator.h — GuiDecoratorItem class (vtable 0x105b4ad4, 0x4c bytes, 11 methods)
 *
 * GuiItem subclass wrapping a single child GuiComponent and forwarding
 * rendering, dirty-checking, visibility, and lookup calls.
 * --------------------------------------------------------------------------- */
#ifndef GUI_DECORATOR_H
#define GUI_DECORATOR_H

#include "gui_item.h"

typedef struct GuiDecoratorItem {
  GuiItem       base;           /* +0x00..+0x47                             */
  GuiComponent *wrapped;        /* +0x48: wrapped component                 */
} GuiDecoratorItem;

typedef char _gui_decorator_size_check[(sizeof(GuiDecoratorItem) == 0x4c) ? 1 : -1];
typedef char _gui_decorator_off_wrapped_check[(offsetof(GuiDecoratorItem, wrapped) == 0x48) ? 1 : -1];

GuiDecoratorItem *gui_decorator_new(GuiDecoratorItem *self);
void              gui_decorator_delete(GuiDecoratorItem *self, uint flags);
void              gui_decorator_set_wrapped(GuiDecoratorItem *self, uint32_t wrapped);
void              gui_decorator_on_focus_blur(GuiDecoratorItem *self);
bool              gui_decorator_is_any_dirty(GuiDecoratorItem *self);
void              gui_decorator_render(GuiDecoratorItem *self);
void              gui_decorator_set_children_dirty(GuiDecoratorItem *self, uint32_t flags);
void              gui_decorator_find_by_id(GuiDecoratorItem *self, int id);
void              gui_decorator_get_drawable(GuiDecoratorItem *self);
void              gui_decorator_set_visible(GuiDecoratorItem *self, uint32_t visible);
void              gui_decorator_check_dirty(GuiDecoratorItem *self);

#endif /* GUI_DECORATOR_H */
