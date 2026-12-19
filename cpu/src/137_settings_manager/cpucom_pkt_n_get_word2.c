/* @k10d cpucom_pkt_n_get_word2 @ 0x104609e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint16_t cpucom_pkt_n_get_word2(cls_105a6f84 *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  uint16_t uVar1;
  
  uVar1 = (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,3);
  return uVar1;
}
