/* @k10d read_data_into_buffer @ 0x1053d3a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 298 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after dispatch_lens_update_step 0x1053d32c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int read_data_into_buffer(int param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uintptr_t sp;
  /* stock frame offsets 0x2c..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint uStack_2c;
    int iStack_28;
    uint uStack_24;
    int iStack_20;
    int iStack_1c;
  } frame_;
  frame_.iStack_20 = 0;
  *(uint32_t *)(param_2 + 0x28) = 0;
  uVar1 = alloc_pool2_block((void *)0x40);
  *(uint32_t *)(param_2 + 0x2c) = uVar1;
  if (*(int *)(param_2 + 0x2c) == 0) {
    uVar2 = unsigned_divide(*(int *)(param_2 + 0x10) - 1,*(uint *)(param_1 + 0x10));
    iVar3 = dispatch_lens_fw_update_step_1053d2bc(param_1,*(uint *)(param_2 + 0x14),uVar2,(uint *)(param_2 + 0x18));
  }
  else {
    fill_byte_array(*(void **)(param_2 + 0x2c),0,0x40);
    uVar2 = unsigned_divide(*(uint *)(param_2 + 0x10),*(uint *)(param_1 + 0x10));
    uVar4 = compute_modulo_10544c28(*(uint *)(param_2 + 0x10),*(uint *)(param_1 + 0x10));
    if (uVar4 != 0) {
      uVar2 = uVar2 + 1;
    }
    frame_.uStack_2c = *(uint *)(param_2 + 0x14);
    iVar3 = frame_.iStack_20 << 3;
    while (uVar2 != 0) {
      frame_.iStack_1c = dispatch_lens_fw_update(param_1,uVar2,&frame_.uStack_2c);
      if (frame_.iStack_1c != 0) {
        release_heap_block_1047f9bc(*(void **)(param_2 + 0x2c));
        *(uint32_t *)(param_2 + 0x2c) = 0;
        return frame_.iStack_1c;
      }
      if (iVar3 < 0x40) {
        *(uint *)(iVar3 + *(int *)(param_2 + 0x2c)) = frame_.uStack_2c;
        *(int *)(*(int *)(param_2 + 0x2c) + iVar3 + 4) = frame_.iStack_28;
        *(int *)(param_2 + 0x28) = *(int *)(param_2 + 0x28) + frame_.iStack_28;
        iVar3 = iVar3 + 8;
        if (iVar3 == 0x40) {
          *(uint *)(param_2 + 0x30) = frame_.uStack_24;
        }
      }
      uVar2 = uVar2 - frame_.iStack_28;
      frame_.iStack_1c = 0;
      if (*(uint *)(param_1 + 0x50) < frame_.uStack_24) {
        if (uVar2 != 0) {
          return -0x390;
        }
        *(uint *)(param_2 + 0x18) = frame_.uStack_2c + frame_.iStack_28 + -1;
      }
      else {
        frame_.uStack_2c = frame_.uStack_24;
      }
    }
    if (*(int *)(param_2 + 0x18) == 0) {
      iVar3 = -0x390;
    }
    else {
      iVar3 = 0;
    }
  }
  return iVar3;
}
