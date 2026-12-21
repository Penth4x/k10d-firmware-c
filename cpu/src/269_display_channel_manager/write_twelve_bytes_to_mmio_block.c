/* @k10d write_twelve_bytes_to_mmio_block @ 0x105094b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void write_twelve_bytes_to_mmio_block(int param_1,uint8_t *param_2)

{
  prime_ccd_ch_reg_110_4d22((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(*param_2));
  prime_ccd_ch_reg_110_4daa((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[1]));
  prime_ccd_ch_reg_110_4dee((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[2]));
  prime_ccd_ch_reg_110_4e32((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  prime_ccd_ch_reg_112_4ea2((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_ccd_ch_reg_114_4ec4((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 6)));
  prime_ccd_ch_reg_116_4ee6((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 8)));
  prime_ccd_ch_reg_118_4f08((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 10)));
  prime_ccd_ch_reg_110_4e76((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0xc)));
  prime_ccd_ch_reg_110_4d66((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[0xe]));
  prime_ccd_ch_reg_11a_4f2a((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0x10)));
  prime_ccd_ch_reg_11c_4f4c((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0x12)));
  return;
}
