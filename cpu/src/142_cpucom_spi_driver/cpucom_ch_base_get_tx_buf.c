/* @k10d cpucom_ch_base_get_tx_buf @ 0x10464f54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_ch_base_get_tx_buf(void *param_1)

{
  return *(uint32_t *)((int)param_1 + 0x10);
}
