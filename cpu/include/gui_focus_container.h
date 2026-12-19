/* ---------------------------------------------------------------------------
 * gui_focus_container.h — GuiFocusContainer widget class (vtable 0x105b47b4, 0x68 bytes, 5 methods)
 *
 * Focus-prioritizing container extending GuiContainer (same 0x68-byte layout),
 * drawing unfocused children before the focused child so focus highlights
 * render on top.
 * --------------------------------------------------------------------------- */
#ifndef GUI_FOCUS_CONTAINER_H
#define GUI_FOCUS_CONTAINER_H

#include "gui_container.h"

typedef GuiContainer GuiFocusContainer;

GuiFocusContainer *gui_focus_container_new(GuiFocusContainer *self);
void               gui_focus_container_delete(GuiFocusContainer *self, uint flags);
void               gui_focus_container_on_enter(GuiFocusContainer *self);
void               gui_focus_container_draw_children(GuiFocusContainer *self,
                                                     uint32_t flags, void *arg3, void *arg4);
void               gui_focus_container_on_exit(GuiFocusContainer *self);

#endif /* GUI_FOCUS_CONTAINER_H */
