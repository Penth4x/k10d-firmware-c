/* @k10d exif_mn_parse_picture_mode @ 0x1049bbe8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three consecutive helper functions, passing the two input parameters to the
 *   last two.
 * summary:
 *   The function acts as a simple wrapper or dispatcher. It first calls
 *   exif_mn_parse_picture_mode_a with no arguments, then calls exif_mn_parse_picture_mode_b
 *   and exif_mn_parse_picture_mode_c, forwarding param_1 and param_2 to both. It is
 *   called as virtual method slot 4 of class cls_105b5834. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_mn_parse_picture_mode(uint32_t param_1,uint32_t param_2)

{
  exif_mn_parse_picture_mode_a((uint32_t)param_1, (uint32_t)param_2);
  exif_mn_parse_picture_mode_b(param_1,param_2);
  exif_mn_parse_picture_mode_c(param_1,param_2);
  return;
}
