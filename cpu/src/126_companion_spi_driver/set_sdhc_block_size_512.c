/* @k10d set_sdhc_block_size_512 @ 0x1044a84a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdhc_cmd_transfer.h"

#include "sdhc_regs.h"
bool set_sdhc_block_size_512(void *param_1)

{
  int iVar1;
  
  iVar1 = sdhc_send_cmd16_set_blklen(param_1,0x200);
  if (iVar1 != 0) {
    sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x200);
  }
  return iVar1 != 0;
}
