/* @k10d write_twelve_bytes_to_mmio_block @ 0x105094b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_twelve_bytes_to_mmio_block(int param_1,uint8_t *param_2)

{
  FUN_10454d22((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(*param_2));
  FUN_10454daa((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[1]));
  FUN_10454dee((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[2]));
  FUN_10454e32((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  FUN_10454ea2((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 4)));
  FUN_10454ec4((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 6)));
  FUN_10454ee6((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 8)));
  FUN_10454f08((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 10)));
  FUN_10454e76((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0xc)));
  FUN_10454d66((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[0xe]));
  FUN_10454f2a((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0x10)));
  FUN_10454f4c((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0x12)));
  return;
}
