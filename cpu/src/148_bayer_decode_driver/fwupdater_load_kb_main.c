/* @k10d fwupdater_load_kb_main @ 0x1046a260
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_kb_file with param_1, 0, and param_2, returning the boolean
 *   result as uint.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to fwupdater_load_kb_file,
 *   inserting a constant 0 as the second parameter. It converts the boolean return value of
 *   the callee to uint. No other side effects or globals are touched. The specific role of
 *   fwupdater_load_kb_file is unknown, so the camera subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint fwupdater_load_kb_main(void *param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = fwupdater_load_kb_file(param_1,0,param_2);
  return (uint)bVar1;
}
