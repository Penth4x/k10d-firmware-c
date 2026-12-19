/* @k10d svc_cpu_adj_flg_clear @ 0x1046d9c0
 * ServiceCtrl: MODSET[8] CPU_ADJ_FLG_CLEAR — clears +0x44 bit 1, sends CPUCOM cmd 0x65 via 10462982, waits +0x44 bit 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void svc_cpu_adj_flg_clear(int param_1)

{
  eventflag_clr_flg(svc_obj_get_done_flg(param_1), 1);
  send_cpucom_command_sequence_10462982((char *)(uintptr_t)svc_obj_get_cpucom_drv(param_1), (char *)svc_obj_get_listener_cb(param_1));
  twai_flg_obj(svc_obj_get_done_flg(param_1), 1, (void *)0x0, _DAT_105a2af0/*ROM*/);
}
