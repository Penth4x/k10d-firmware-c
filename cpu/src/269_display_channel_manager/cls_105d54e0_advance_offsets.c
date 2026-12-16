/* @k10d cls_105d54e0_advance_offsets @ 0x1050b102
 * name: verified (task #24: recovered uncatalogued virtual slot 2 of cls_105d54e0 @ 0x105d54f4; 22 bytes)
 * unit: 269_display_channel_manager (address-natural: after cls_105d54e0_delete 0x1050b034)
 * purpose:
 *   Virtual method slot 2 of cls_105d54e0: adds field_0x10 to both field_0x1c and field_0x20.
 * summary:
 *   Stock disasm 0x1050b102..0x1050b118 (11 insns, leaf): loads uint32_t step = param_1->field_0x10,
 *   adds it to param_1->field_0x1c and param_1->field_0x20, and returns.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105d54e0_advance_offsets(cls_105d54e0 *param_1)
{
  uint32_t step = param_1->field_0x10;
  param_1->field_0x1c += step;
  param_1->field_0x20 += step;
}
