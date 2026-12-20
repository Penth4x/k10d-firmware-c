/* @k10d gui_filled_rect_draw @ 0x1048d3a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 5 of an embedded object when two flag fields are zero, otherwise
 *   calls a fallback handler.
 * summary:
 *   Checks that the int at offset 8 of param_1 is non-zero. If the low 5 bits of the first
 *   ushort are zero (or the ushort is zero) and the low 5 bits of the ushort at offset 0x26
 *   are also zero, it performs a virtual call to slot 5 (vtable offset 0x34) on the object
 *   pointer stored at offset 0x10, passing a this-adjusted pointer. In all other cases it
 *   calls gui_filled_rect_draw_sw. The function is virtual slot 2 of cls_105b3d9c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_filled_rect_draw(cls_105b3d9c *param_1)

{
  if (param_1->field_0x4 != 0) {
    /* stock reads the first HALFWORD (lduh @r4), not the word field_0x0 */
    if (((*(uint16_t *)&param_1->field_0x0 & 0x1f) == 0) || (*(uint16_t *)&param_1->field_0x0 == 0)) {
      if ((param_1->field_0x26 & 0x1f) == 0) {
        (((vtbl_entry*)(param_1->field_0x20))[6].fn)
                  ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x20))[6].adj);
      }
      else {
        gui_filled_rect_draw_sw((ushort *)(uint32_t)param_1);
      }
    }
    else {
      gui_filled_rect_draw_sw((ushort *)(uint32_t)param_1);
    }
  }
  return;
}
