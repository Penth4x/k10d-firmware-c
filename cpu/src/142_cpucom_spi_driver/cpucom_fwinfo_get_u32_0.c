/* @k10d cpucom_fwinfo_get_u32_0 @ 0x10464c6e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions sequentially on a context pointer, passing the second's
 *   return value to the third.
 * summary:
 *   The function takes a context pointer (param_1) and calls
 *   cpucom_fwinfo_get_word1, then cpucom_fwinfo_get_word0, and finally
 *   pack_two_word_value_10465232, passing the return value of the second call as an
 *   argument to the third. It returns the result of the final call. The specific subsystem
 *   role is not determinable from the pseudocode alone, as the callees lack verified names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint cpucom_fwinfo_get_u32_0(int *param_1)

{
  uint uVar0;
  int iVar1;
  uint uVar2;
  
  uVar0 = cpucom_fwinfo_get_word1(param_1);
  iVar1 = cpucom_fwinfo_get_word0(param_1);
  uVar2 = pack_two_word_value_10465232(param_1,uVar0,iVar1);
  return uVar2;
}
