/* @k10d dispatch_event_to_object_slot @ 0x1037c1ce
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via menu_item_register and invokes its virtual slot 2 for four
 *   specific event codes.
 * summary:
 *   The function checks param_2 against four constants (0x305000e through 0x3050011). For
 *   each match, it calls menu_item_register(param_1) to obtain an object pointer, then
 *   performs a virtual call to slot 2 (offset 0xc in the vtable) passing the adjusted
 *   object pointer and param_3. The caller is identified as virtual method slot 4 of class
 *   cls_105576e0, suggesting this is part of an event dispatch mechanism, but the specific
 *   camera subsystem role is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_event_to_object_slot(int menu_item_id, int event_code, uint32_t event_data)

{
  int obj;
  int vtbl_base;
  int this_adj;

  if (event_code == 0x305000e) {
    obj = menu_item_register(menu_item_id,0x3050016);
    vtbl_base = *(int *)(obj + 0xc);
    this_adj = *(short *)(vtbl_base + 8);
    ((vtbl_entry *)vtbl_base)[1].fn(obj + this_adj, event_data);
  }
  else if (event_code == 0x305000f) {
    obj = menu_item_register(menu_item_id,0x3050017);
    vtbl_base = *(int *)(obj + 0xc);
    this_adj = *(short *)(vtbl_base + 8);
    ((vtbl_entry *)vtbl_base)[1].fn(obj + this_adj, event_data);
  }
  else if (event_code == 0x3050010) {
    obj = menu_item_register(menu_item_id,0x3050018);
    vtbl_base = *(int *)(obj + 0xc);
    this_adj = *(short *)(vtbl_base + 8);
    ((vtbl_entry *)vtbl_base)[1].fn(obj + this_adj, event_data);
  }
  else if (event_code == 0x3050011) {
    obj = menu_item_register(menu_item_id,0x3050019);
    vtbl_base = *(int *)(obj + 0xc);
    this_adj = *(short *)(vtbl_base + 8);
    ((vtbl_entry *)vtbl_base)[1].fn(obj + this_adj, event_data);
  }
  return;
}
