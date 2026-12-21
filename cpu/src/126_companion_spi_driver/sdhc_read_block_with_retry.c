/* @k10d sdhc_read_block_with_retry @ 0x10448732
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
uint32_t sdhc_read_block_with_retry(int param_1,uint32_t *param_2,uint param_3)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_disable_err_int_status((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x110))), (ushort)(0x20));
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110)),0x200);
  iVar1 = sdhc_send_command((void *)param_1,0xe3a,0,0x10);
  uVar3 = 0;
  if ((((iVar1 != 0) && ((*(uint *)(param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
      (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110))), !bVar2)) &&
     ((iVar1 = sdhc_read_buffer((void *)param_1,param_2,param_3), iVar1 != 0 &&
      (iVar1 = sdhc_wait_data_ready((void *)param_1,100), iVar1 != 0)))) {
    uVar3 = 1;
  }
  sdhc_enable_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110)),0x20);
  return uVar3;
}
