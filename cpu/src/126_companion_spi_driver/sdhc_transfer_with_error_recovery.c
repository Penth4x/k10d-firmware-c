/* @k10d sdhc_transfer_with_error_recovery @ 0x10449658
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes an SDHC data transfer sequence, handling error interrupts and cleanup on
 *   failure.
 * summary:
 *   The function initiates a transfer by writing a 16-bit value to an offset in the SDHC
 *   context (param_1+0x110). It then calls a sequence of helper functions
 *   (invoke_sdhc_buffer_write, shift_value_if_flag_clear, sdhc_send_cmd_123a) to process
 *   the transfer. If an error interrupt is pending (checked via
 *   sdhc_error_interrupt_pending), it triggers a cleanup routine
 *   (check_sdhc_command_success). On success or specific error conditions, it calls
 *   poll_object_until_flag_set and finally rearui_draw_active_screen for post-transfer
 *   cleanup. The return value indicates the status of the operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdhc_cmd_transfer.h"
#include "sdhc_core_io.h"

#include "sdhc_regs.h"
#include "sdhc_init_xfer.h"
int sdhc_transfer_with_error_recovery(void *param_1,int param_2,uint param_3,uint32_t param_4,int param_5)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = sdhc_dma_transfer_buffer(param_1,param_4,param_3);
  iVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_cmd18_read_multi(param_1,iVar1,param_5);
    if (iVar1 != 0) {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar2) {
        sdhc_send_cmd12_stop_tx((void *)(uint32_t)param_1);
        bVar2 = true;
        goto LAB_104496fa;
      }
      iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
      if (iVar1 == 0) {
        sdhc_send_cmd12_stop_tx(param_1);
      }
      else {
        if (param_5 == 1) {
          sdhc_send_cmd12_stop_tx(param_1);
        }
        iVar3 = poll_object_until_flag_set(param_1);
      }
    }
  }
  bVar2 = iVar3 == 0;
LAB_104496fa:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}
