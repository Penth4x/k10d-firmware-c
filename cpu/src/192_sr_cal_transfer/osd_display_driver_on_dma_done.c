/* @k10d osd_display_driver_on_dma_done @ 0x1048f43a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Sets a flag in the object at offset 0x24 if the event code is 0xa00003 or 0xa00001.
 * summary:
 *   Checks if param_2 matches either 0xa00003 or 0xa00001. If so, calls set_flg_obj on the
 *   memory location at param_1 + 0x24. Returns 0. This is virtual slot 2 of cls_105b3fbc.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t osd_display_driver_on_dma_done(cls_105b3fbc *param_1,int param_2)

{
  /* B-15 merged-case fix (d328): decompiler merged these two codes into one set_flg_obj(...,0x20000);
   * original disasm (0x1048f43a) raises a DIFFERENT bit each: 0xa00003->0x10000, 0xa00001->0x20000. */
  if (param_2 == 0xa00003) {
    set_flg_obj((void *)&param_1->field_0x24, 0x10000);
  }
  else if (param_2 == 0xa00001) {
    set_flg_obj((void *)&param_1->field_0x24, 0x20000);
  }
  return 0;
}
