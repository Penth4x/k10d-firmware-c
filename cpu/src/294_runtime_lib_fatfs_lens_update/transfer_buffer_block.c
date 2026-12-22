/* @k10d transfer_buffer_block @ 0x10543452
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 278 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after iterate_context_blocks 0x105432ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_transfer_ops.h"
#include "globals.h"
#include "funcs.h"
int transfer_buffer_block(void *param_1,uint param_2,uint param_3,uint *param_4,uint *param_5)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  /* stock frame offsets 0x34..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint uStack_34;
    uint8_t pad_0_[4];
    int iStack_2c;
    uint uStack_28;
  } frame_;
  uVar1 = *(uint *)((int)param_1 + 0x10);
  *param_4 = *param_5;
  param_4[1] = 0;
  uVar3 = param_3;
  if ((*param_5 != 0) && (param_2 != 0)) {
    iVar2 = write_data_block_with_offset(param_1,*param_5,param_2);
    if (iVar2 != 0) {
      if (iVar2 != -5) {
        return iVar2;
      }
      iVar2 = lens_fw_get_block_ptr(param_1,*param_5,&frame_.iStack_2c);
      if (iVar2 != 0) {
        return -0x389;
      }
      fill_byte_array((void *)(frame_.iStack_2c + 8 + param_2),0,uVar1 - param_2);
      iVar2 = transmit_data_block_with_retry(param_1,frame_.iStack_2c + 8,*param_5,(int *)&frame_.uStack_28);
      clear_lens_update_entry(param_1,*param_5);
      if (iVar2 != 0) {
        return iVar2;
      }
      *param_5 = frame_.uStack_28;
    }
    *param_4 = *param_5;
    if (uVar1 - param_2 < param_3) {
      uVar3 = param_3 - (uVar1 - param_2);
    }
    else {
      uVar3 = 0;
    }
  }
  iVar2 = 0;
  if (uVar3 != 0) {
    frame_.uStack_34 = unsigned_divide(uVar3,uVar1);
    uVar1 = compute_modulo_10544c28(uVar3,uVar1);
    if (uVar1 != 0) {
      frame_.uStack_34 = frame_.uStack_34 + 1;
    }
    iVar2 = iterate_context_blocks(param_1,frame_.uStack_34,(int *)param_4,(int *)param_5);
  }
  uVar3 = param_4[1] + (param_3 - uVar3);
  param_4[1] = uVar3;
  if (param_3 < uVar3) {
    param_4[1] = param_3;
  }
  return iVar2;
}
