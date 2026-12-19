/* @k10d cpucom_irq15_task_init @ 0x10467180
 * CpucomIrq15Task: init — wait wake_flg, alloc pool + task, set cmd/insize, store cb.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_irq15_task_init(int param_1)

{
  void *msg;

  wait_flg_obj((char *)cpucom_irq15_get_wake_flg(param_1), 0);
  alloc_pool_and_init_task((cls_105a2c1c *)cpucom_irq15_get_task_obj(param_1), 7, 0x800, 4);
  msg = (void *)cpucom_irq15_get_idle_req(param_1);
  cpucom_msg_set_cmd(msg, 0);
  cpucom_resp_set_insize(msg, 0);
  set_object_field_at_offset_0x14(msg, (char *)cpucom_irq15_get_cb_subobj(param_1));
  write_word_at_offset_16(msg, 0);
  return 1;
}
