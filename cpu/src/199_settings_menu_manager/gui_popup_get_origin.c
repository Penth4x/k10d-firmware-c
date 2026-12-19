/* @k10d gui_popup_get_origin @ 0x10494fee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_popup_set_rect 0x10494f30)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_get_origin(int out_pair, int raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  int prev_off;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_18;
    uint8_t auStack_14[8];
    uint8_t tail_[4];
  } frame_;
  int copy_off;

  FUN_1045c290((int)(frame_.auStack_14), (int)self->popup_rect);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(prev_off + out_pair) = *(uint32_t *)((int)&frame_.uStack_18 + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
}
