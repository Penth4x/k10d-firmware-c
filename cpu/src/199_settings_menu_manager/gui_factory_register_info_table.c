/* @k10d gui_factory_register_info_table @ 0x1049577e
 * name: verified (structural evidence: iterates info_tables vector; console_printf on high-16-bit match)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Registers a GuiInformationTable with the factory: checks for duplicate offset (high 16 bits),
 *   then forwards the struct and second field to the linked list.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_factory_register_info_table(GuiComponentFactory *self, uint *table_id, void *arg3, void *arg4)
{
  uint *table_ptr;
  void **iter;
  uint *local_table;

  iter = self->info_tables.begin;
  table_ptr = table_id;
  if (iter != self->info_tables.end) {
    do {
      if ((*(uint *)*iter & 0xffff0000) == (*table_id & 0xffff0000)) {
        console_printf(&DAT_105b50e0/*ROM*/, table_ptr, arg3, arg4);
      }
      iter = iter + 1;
    } while (iter != self->info_tables.end);
  }
  local_table = table_id;
  forward_struct_and_second_field((int *)(void *)&self->info_tables, &local_table);
}
