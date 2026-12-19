/* @k10d gui_factory_delete @ 0x10496838
 * name: verified (structural evidence: cls_105a5c2c_delete on self->info_tables; heap_free under (flags & 1))
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deletes a GuiComponentFactory: calls the info_tables vector destructor, then frees
 *   the heap block if the flag bit is set.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_factory_delete(int raw_self, uint flags)
{
  GuiComponentFactory *self = (GuiComponentFactory *)(void *)raw_self;

  if ((raw_self != 0) && (cls_105a5c2c_delete((cls_105a5c2c *)&self->info_tables, 2), (flags & 1) != 0)) {
    heap_free((void *)raw_self);
  }
}
