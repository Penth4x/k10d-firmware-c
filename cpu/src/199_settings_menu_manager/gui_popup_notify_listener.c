/* @k10d gui_popup_notify_listener @ 0x1049501e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object stored in a struct field, passing a computed
 *   offset and a global pointer.
 * summary:
 *   The function reads a pointer from offset 0x10 of the input struct. If non-null, it
 *   performs a virtual call on the object at that pointer using the vtable entry at offset
 *   0x2c. It passes a value derived from offset 0x28 of the object, a result from another
 *   virtual call on a different object (at offset 0xc of the input), and a pointer from
 *   offset 0x7c (or a global if null). It then clears the field at offset 0x7c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_notify_listener(int raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  int *listener = (int *)self->base.base.listener;

  if (listener != (int *)0x0) {
    int listener_vt = *listener;
    short slot5_adj = *(short *)(listener_vt + 0x28);
    const vtbl_entry *self_vt = self->base.base.base.vtable;
    uint32_t item_id = self_vt[17].fn((int)self_vt[17].adj + raw_self);
    int key_val = (int)self->pending_key;
    if (key_val == 0) {
      key_val = iRam80010500;
    }
    (((vtbl_entry *)(uintptr_t)listener_vt)[5].fn)((int)slot5_adj + (int)listener, item_id, key_val);
    self->pending_key = 0;
  }
}
