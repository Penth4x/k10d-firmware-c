/* @k10d svc_cpucom_send_cmd_0x0b_sync @ 0x10470732
 * ServiceCtrl: clears +0x44 bit 1, sends cmd 0x0b via +0x40 & +0x04, waits +0x44 bit 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void svc_cpucom_send_cmd_0x0b_sync(int param_1)

{
  eventflag_clr_flg((uint32_t *)(param_1 + 0x44),1);
  write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x40)),0xb,1);
  send_data_via_cpucom(*(int **)(param_1 + 0x40),(char *)(param_1 + 4));
  twai_flg_obj((uint32_t *)(param_1 + 0x44),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  return;
}
