/* @k10d fwupdater_stat_kb_main @ 0x1046a26c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint fwupdater_stat_kb_main(int param_1,void *param_2)

{
  bool bVar1;
  
  bVar1 = fwupdater_stat_kb_file(param_1,(char *)(param_1 + 0x264),param_2);
  return (uint)bVar1;
}
