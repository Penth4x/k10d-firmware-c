/* @k10d call_subroutine_with_offset_arg_105029ea @ 0x105029ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void call_subroutine_with_offset_arg_105029ea(uint32_t param_1,int param_2)

{
  prime_ccd_ch_reg_2000_62be((int *)(param_2 + 0x10));
  return;
}
