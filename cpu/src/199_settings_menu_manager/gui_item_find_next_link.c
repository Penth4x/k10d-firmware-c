/* @k10d gui_item_find_next_link @ 0x1049460e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_item_set_visible 0x10494596)
 * purpose:
 *   Reached from the candidate only through 4 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_item_find_next_link(int raw_self, int key_dir)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  void **link_ptr;

  link_ptr = self->next_links.begin;
  if (link_ptr != self->next_links.end) {
    do {
      const GuiNextLink *link = (const GuiNextLink *)*link_ptr;
      if (link->key_dir == key_dir) {
        return (uint32_t)(uintptr_t)link->target;
      }
      link_ptr = link_ptr + 1;
    } while (link_ptr != self->next_links.end);
  }
  return 0;
}
