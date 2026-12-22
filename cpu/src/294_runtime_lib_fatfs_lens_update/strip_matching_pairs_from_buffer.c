/* @k10d strip_matching_pairs_from_buffer @ 0x1053b832
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 256 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_packed_nibble_to_buffer 0x1053b7e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
uint32_t strip_matching_pairs_from_buffer(int param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  uint uVar9;
  int iVar10;
  
  iVar6 = *(int *)(param_2 + 0x24);
  *(uint32_t *)(iVar6 + 0xc) = 1;
  pbVar7 = *(byte **)(iVar6 + 8);
  uVar2 = *(uint *)(param_1 + 0x50);
  iVar10 = 0;
  *pbVar7 = 0xf8;
  pbVar7[1] = 0xff;
  pbVar7[2] = 0xff;
  uVar3 = *(uint *)(param_1 + 0x4c);
  uVar5 = 0;
  iVar6 = 2;
  for (uVar9 = 2; uVar9 < uVar3; uVar9 = uVar9 + 2) {
    pbVar8 = pbVar7 + 3;
    uVar1 = (ushort)*pbVar8 | (pbVar7[4] & 0xf) << 8;
    if (uVar1 == (ushort)uVar2) {
      iVar10 = iVar10 + 1;
      if (uVar5 != 0) {
        insert_lens_fw_block(param_2,iVar6,uVar5);
      }
      iVar6 = uVar9 + 1;
      uVar5 = 0;
    }
    else {
      uVar5 = uVar5 + 1;
      if (uVar1 != 0) {
        *pbVar8 = 0;
        pbVar7[4] = pbVar7[4] & 0xf0;
      }
    }
    if (uVar3 <= uVar9 + 1) break;
    uVar4 = (uint)pbVar7[5] << 4 | (int)(pbVar7[4] & 0xf0) >> 4;
    if (uVar4 == (uVar2 & 0xffff)) {
      iVar10 = iVar10 + 1;
      if (uVar5 != 0) {
        insert_lens_fw_block(param_2,iVar6,uVar5);
      }
      iVar6 = uVar9 + 2;
      uVar5 = 0;
    }
    else {
      uVar5 = uVar5 + 1;
      if (uVar4 != 0) {
        pbVar7[4] = pbVar7[4] & 0xf;
        pbVar7[5] = 0;
      }
    }
    pbVar7 = pbVar8;
  }
  if (uVar5 != 0) {
    insert_lens_fw_block(param_2,iVar6,uVar5);
  }
  *(int *)(param_2 + 0x18) = (*(int *)(param_1 + 0x4c) - iVar10) + -2;
  *(int *)(param_1 + 0x74) = iVar10;
  return 0;
}
