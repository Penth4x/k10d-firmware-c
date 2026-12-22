/* @k10d init_struct_and_dispatch @ 0x104e6e08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Initializes fields in two structures, calls a helper to populate a local buffer, and
 *   dispatches to a secondary function based on a saved flag.
 * summary:
 *   The function clears a field at offset 0x78 in param_1 and zeroes fields at 0xc and 0x10
 *   in param_2 while saving the value at 0xc. It calls fatfs_get_rtc_timestamp to fill
 *   a local stack buffer, then packs the results into 16-bit fields at 0x14, 0x16, and 0x1c
 *   in param_2. Finally, it calls process_buffered_data_block; if that returns 0 and the
 *   saved flag is non-zero, it calls dispatch_lens_fw_update_step_1053d138 with the flag
 *   and a value from param_1+0x54.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"

int init_struct_and_dispatch(int param_1,void *param_2)

{
  int tm_buf[6];
  int iVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0x78) = 0;
  iVar2 = *(int *)((int)param_2 + 0xc);
  *(uint32_t *)((int)param_2 + 0x10) = 0;
  *(uint32_t *)((int)param_2 + 0xc) = 0;
  fatfs_get_rtc_timestamp((uint32_t)tm_buf);
  *(ushort *)((int)param_2 + 0x16) =
       (ushort)(tm_buf[0] / 2) | (ushort)(tm_buf[1] << 5) | (ushort)(tm_buf[2] << 0xb);
  *(ushort *)((int)param_2 + 0x14) =
       (ushort)(((short)tm_buf[4] + 1) * 0x20 | (ushort)tm_buf[3] | ((short)tm_buf[5] + -0x50) * 0x200);
  *(uint16_t *)((int)param_2 + 0x1c) = *(uint16_t *)((int)param_2 + 0x14);
  iVar1 = process_buffered_data_block((void *)(param_1),(void *)(param_2));
  if (iVar1 == 0) {
    if (iVar2 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = dispatch_lens_fw_update_step_1053d138((void *)(param_1),(uint)(iVar2),(uint)(*(uint32_t *)(param_1 + 0x54)),(uint)(0));
    }
  }
  return iVar1;
}
