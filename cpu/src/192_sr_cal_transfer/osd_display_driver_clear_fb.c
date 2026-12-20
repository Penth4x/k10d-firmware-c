/* @k10d osd_display_driver_clear_fb @ 0x1048f70c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed copy_three_calibration_regions)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Copies three fixed-size data regions to offset destinations using a helper function.
 * summary:
 *   The function calls osd_display_driver_fill_rect up to four times to transfer data
 *   blocks. It conditionally copies a 0x140-byte block to param_2 + 0x70800 if param_3 is
 *   non-zero. It then unconditionally copies a 0x280-byte block to param_2, followed by two
 *   0x140-byte blocks to param_2 + 0x4b000 and param_2 + 0x5dc00. The helper
 *   osd_display_driver_fill_rect appears to handle the actual memory or register
 *   transfer with size and offset parameters.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* SR calibration table copy: 0x280B@0x70800, 0x140B@0x4b000, 0xf0B@0x5dc00. */

void osd_display_driver_clear_fb(int param_1,int param_2,int param_3)

{
  if (param_3 != 0) {
    osd_display_driver_fill_rect(param_1,param_2 + 0x70800,0,0x140,0x1e0,0x140);
  }
  osd_display_driver_fill_rect(param_1,param_2,0,0x280,0x1e0,0x280);
  osd_display_driver_fill_rect(param_1,param_2 + 0x4b000,0x80,0x140,0xf0,0x140);
  osd_display_driver_fill_rect(param_1,param_2 + 0x5dc00,0x80,0x140,0xf0,0x140);
  return;
}
