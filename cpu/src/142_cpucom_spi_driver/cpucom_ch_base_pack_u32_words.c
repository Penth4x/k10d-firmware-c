/* @k10d cpucom_ch_base_pack_u32_words @ 0x10465232
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint cpucom_ch_base_pack_u32_words(void *param_1,uint param_2,int param_3)

{
  return param_3 << 0x10 | param_2;
}
