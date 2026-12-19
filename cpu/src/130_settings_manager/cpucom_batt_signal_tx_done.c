/* @k10d cpucom_batt_signal_tx_done @ 0x1045d114
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_batt_signal_tx_done(int param_1)

{
  set_flg_obj((uint32_t *)(param_1 + 0x34), 0x1);
  return 0;
}
