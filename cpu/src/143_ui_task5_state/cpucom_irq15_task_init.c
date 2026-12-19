/* @k10d cpucom_irq15_task_init @ 0x10467180
 * CpucomIrq15Task: init — wait wake_flg, alloc pool + task, set cmd/insize, store cb.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_irq15_task_init(int raw_self)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
  void *msg;

  wait_flg_obj((char *)self->wake_flg, 0);
  alloc_pool_and_init_task((cls_105a2c1c *)self->task_obj, 7, 0x800, 4);
  msg = (void *)self->idle_req;
  cpucom_msg_set_cmd(msg, 0);
  cpucom_resp_set_insize(msg, 0);
  set_object_field_at_offset_0x14(msg, (char *)&self->cb_vtable);
  write_word_at_offset_16(msg, 0);
  return 1;
}
