/* @k10d init_struct_and_set_four_flags @ 0x103a0682
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a structure via a helper and sets four consecutive fields to zero.
 * summary:
 *   Calls dispatch_object_teardown_1039fcfa with the first argument and 0. Then calls
 *   ui_screen_upsert_table_entry four times on the pointer offset by 2 (param_1 + 2),
 *   passing decreasing values 0x10, 0xf, 0xe, and 0xd as the second argument and 0x78 as
 *   the third. The specific roles of the callees are unknown, but the pattern suggests
 *   initializing a header and clearing a sequence of flags or counters.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void init_struct_and_set_four_flags(cls_10564530 *param_1)

{
  uint32_t *puVar1;
  
  dispatch_object_teardown_1039fcfa((cls_105643d0 *)param_1);
  puVar1 = &param_1->field5_0x8;
  ui_screen_upsert_table_entry(puVar1,0x10,0x78);
  ui_screen_upsert_table_entry(puVar1,0xf,0x78);
  ui_screen_upsert_table_entry(puVar1,0xe,0x78);
  ui_screen_upsert_table_entry(puVar1,0xd,0x78);
  return;
}
