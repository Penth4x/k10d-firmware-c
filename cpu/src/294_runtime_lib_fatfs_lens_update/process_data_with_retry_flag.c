/* @k10d process_data_with_retry_flag @ 0x10544148
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 110 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after transfer_data_blocks_with_checksum 0x10543f10)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_table_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_block_io.h"
int process_data_with_retry_flag(void *param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uStack_10;
  
  iVar1 = lookup_table_entry_by_match(param_1,&uStack_10);
  iVar2 = 0;
  if (iVar1 == 0) {
    iVar1 = fatfs_start_update_if_flag_clear((void *)uStack_10);
    if (iVar1 != 0) {
      if (iVar1 != -6) {
        return iVar1;
      }
      iVar2 = 1;
    }
    iVar1 = check_lens_fw_update_status((int)(uStack_10));
    if ((iVar1 == 0) && (iVar1 = init_lens_update_context_10537c34((uint8_t *)uStack_10,iVar2), iVar2 == 1)) {
      iVar1 = -6;
    }
  }
  return iVar1;
}
