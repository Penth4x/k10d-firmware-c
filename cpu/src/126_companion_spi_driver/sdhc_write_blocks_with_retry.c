/* @k10d sdhc_write_blocks_with_retry @ 0x10448e8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdhc_cmd_transfer.h"
#include "sdhc_core_io.h"

#include "sdhc_regs.h"
#include "sdhc_init_xfer.h"
int sdhc_write_blocks_with_retry(void *param_1,int param_2,uint param_3,int param_4,int param_5)

{
  int iVar1;
  bool bVar3;
  int iVar2;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = sdhc_block_to_card_addr(param_1,param_2);
  iVar1 = sdhc_send_command_with_flag_10448392(param_1,iVar1,param_5);
  if (iVar1 == 0) {
LAB_10448ef8:
    iVar1 = 0;
    if (param_3 != 0) {
      sdhc_send_cmd12_stop_tx(param_1);
      bVar3 = true;
      goto LAB_10448f42;
    }
  }
  else {
    do {
      bVar3 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((bVar3) || (iVar1 = widget_frame_pump(param_1,param_4), iVar1 == 0)) goto LAB_10448ef8;
      param_4 = param_4 + 0x200;
      param_3 = param_3 - 1;
    } while (param_3 != 0);
  }
  iVar1 = 0;
  iVar2 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
  if (iVar2 == 0) {
    sdhc_send_cmd12_stop_tx(param_1);
  }
  else {
    if (param_5 == 1) {
      sdhc_send_cmd12_stop_tx(param_1);
    }
    iVar1 = poll_object_until_flag_set(param_1);
  }
  bVar3 = iVar1 == 0;
LAB_10448f42:
  if (bVar3) {
    rearui_draw_active_screen(param_1);
  }
  return iVar1;
}
