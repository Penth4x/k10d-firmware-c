/* @k10d compute_and_store_offset @ 0x1039cd5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a value from a struct field and two short parameters, then passes the result
 *   to a second function.
 * summary:
 *   The function reads a 32-bit value from offset 0x20 of the object pointed to by param_1.
 *   It calls gui_factory_create_component with this value, param_3, and two computed offsets derived
 *   from param_4 and param_5 (using a stride of 0x18). The return value of gui_factory_create_component
 *   is then passed to gui_item_add_sub_item along with param_2. The
 *   specific roles of the callees and the data structures are not known.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"

void compute_and_store_offset(int param_1,int param_2,void *param_3,short param_4,short param_5)

{
  void *pVar1;
  
  pVar1 = gui_factory_create_component((GuiComponentFactory *)(uint32_t)(*(uint32_t *)(param_1 + 0x20)),param_3,
                       (char *)((param_4 + -1) * 0x18 + 0x1a),
                       (char *)((param_5 + -1) * 0x18 + 0x12));
  gui_item_add_sub_item((GuiItem *)(uintptr_t)(param_2), pVar1);
  return;
}
