/* @k10d exif_ifd_fill_focal_length @ 0x104a2254
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls exif_ifd_calc_ev_bias_rational to compute two values, then writes them to indices 0
 *   and 1 of param_2 via write_to_dynamic_array.
 * summary:
 *   The function takes param_1 and a destination pointer/array param_2. It invokes
 *   exif_ifd_calc_ev_bias_rational with param_1 and a stack buffer to retrieve two 32-bit
 *   values. It then calls write_to_dynamic_array twice, passing param_2 and the respective
 *   index (0 and 1) along with the computed values. The specific roles of the callees and
 *   the data are unknown, so the function acts as a generic two-element writer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_ifd_fill_focal_length(uint32_t param_1,int param_2)

{
  uint32_t auStack_10[2];
  
  exif_ifd_calc_ev_bias_rational(param_1,&auStack_10[0]);
  write_to_dynamic_array(param_2,0,auStack_10[0]);
  write_to_dynamic_array(param_2,1,auStack_10[1]);
  return;
}
