/* @k10d validate_and_swap_block_fields @ 0x1053ac8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define SWAP16_(v) ((uint16_t)(((uint16_t)(v) << 8) | ((uint16_t)(v) >> 8)))

/* Read the directory block holding entry param_2[2] (1-based) of the file param_2 into one 0x2a0-byte
 * buffer (stock fp-0x2a4, the out-word at fp-4), stamp the entry's FAT fields from the file state
 * param_3 (little-endian on the card), and write the block back. A deleted (0xe5) or free entry: -0x38f. */
int validate_and_swap_block_fields(void *param_1,int *param_2,void *param_3)

{
  int iVar2;
  uint32_t uVar1;
  uint8_t *ent;
  uint uStack_1c;
  uint8_t block[0x2a0];

  iVar2 = dispatch_param2_command((int)param_1,param_2,block);
  if (iVar2 != 0) {
    return iVar2;
  }
  if (validate_block_sequence(block,param_2[2],&uStack_1c) != 0) {
    return -0x38f;
  }
  ent = block + (param_2[2] - 1) * 0x20;
  if ((*ent == 0xe5) || (*ent == 0)) {
    return -0x38f;
  }
  *(uint16_t *)(ent + 0x18) = SWAP16_(*(uint16_t *)((uint8_t *)param_3 + 0xc));   /* write date */
  *(uint16_t *)(ent + 0x16) = SWAP16_(*(uint16_t *)((uint8_t *)param_3 + 0xe));   /* write time */
  *(uint16_t *)(ent + 0x12) = SWAP16_(*(uint16_t *)((uint8_t *)param_3 + 0xc));   /* access date */
  uVar1 = *(uint32_t *)((uint8_t *)param_3 + 0x10);                               /* file size */
  *(uint32_t *)(ent + 0x1c) = uVar1 << 0x18 | (uVar1 & 0xff00) << 8 | (uVar1 & 0xff0000) >> 8 | uVar1 >> 0x18;
  uVar1 = *(uint32_t *)((uint8_t *)param_3 + 0x14);                               /* first cluster */
  *(uint16_t *)(ent + 0x1a) = SWAP16_(uVar1 & 0xffff);
  *(uint16_t *)(ent + 0x14) = SWAP16_(uVar1 >> 0x10);
  return write_data_block_to_buffer(param_1,param_2,block);
}
