/* @k10d cpucom_ch_base_tx_mask_byte @ 0x10464ef6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

byte cpucom_ch_base_tx_mask_byte(void *param_1,int param_2,byte param_3)

{
  cpucom_ch_base_lock_tx(param_1);
  if (*(int *)((int)param_1 + 0x10) == 0) {
    param_3 = 0;
  }
  else {
    param_3 = *(byte *)(*(int *)((int)param_1 + 0x10) + param_2) & param_3;
  }
  cpucom_ch_base_unlock_tx(param_1);
  return param_3;
}
