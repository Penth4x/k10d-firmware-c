/* @k10d build_menu_with_dynamic_item @ 0x103d679a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 077_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Writes two 16-bit values derived from an object field into two fixed offsets of the
 *   object.
 * summary:
 *   The function reads a 16-bit value from offset 0x2a of the object pointed to by param_1.
 *   It calls menu_item_register with the object's first word and gui_numeric_set_format to write 2
 *   bytes to offsets 0x2a and 0xb. It then computes a second 16-bit value based on the
 *   original field (0xc if zero, the value if less than 0xc, or value minus 0xc if greater)
 *   and writes it to offset 0xb. The callees menu_item_register and gui_numeric_set_format are
 *   unnamed, so the specific subsystem is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "ui_screen_base.h"

void build_menu_with_dynamic_item(cls_1059639c *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  ushort uVar1;
  uint32_t uVar2;
  short *psVar3;
  short auStack_c[2];
  
  uVar2 = menu_item_register(*param_1,0x18c0059);
  psVar3 = (short *)((int)param_1 + 0x2a);
  gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(psVar3),(uint8_t)(2),(uint8_t)(0));
  uVar2 = menu_item_register(*param_1,0x18c005e);
  gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(param_1 + 0xb),(uint8_t)(2),(uint8_t)(0));
  uVar1 = *(ushort *)((int)param_1 + 0x2a);
  if (uVar1 == 0) {
    auStack_c[0] = 0xc;
    uVar2 = menu_item_register(*param_1,0x18c0054);
    psVar3 = &auStack_c[0];
  }
  else if ((uVar1 < 0xc) || (uVar1 == 0xc)) {
    uVar2 = menu_item_register(*param_1,0x18c0054);
  }
  else {
    auStack_c[1] = uVar1 - 0xc;
    uVar2 = menu_item_register(*param_1,0x18c0054);
    psVar3 = &auStack_c[1];
  }
  gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(psVar3),(uint8_t)(2),(uint8_t)(0));
  uVar2 = menu_item_register(*param_1,0x18c005e);
  gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(param_1 + 0xb),(uint8_t)(2),(uint8_t)(0));
  return;
}
