/* @k10d fwupdater_load_user_main @ 0x1046a43e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_user_file with param_1, the constant 3, and param_2,
 *   returning the boolean result.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   fwupdater_load_user_file, inserting the literal integer 3 as the second
 *   parameter. It converts the callee's boolean return value to a uint. The specific role
 *   of fwupdater_load_user_file is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint fwupdater_load_user_main(void *param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = fwupdater_load_user_file(param_1,3,param_2);
  return (uint)bVar1;
}
