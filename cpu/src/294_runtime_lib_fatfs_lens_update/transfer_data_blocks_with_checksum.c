/* @k10d transfer_data_blocks_with_checksum @ 0x10543f10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over data blocks, computes checksums, and transfers them via a communication
 *   channel with error recovery.
 * summary:
 *   Allocates a buffer via fatfs_pool_alloc and loops through param_3 blocks. For each, it
 *   calculates a checksum (unsigned_divide/10544c28), updates state via
 *   allocate_lens_fw_buffer_1053d612/dispatch_lens_fw_update_step_1053d1f0, and transfers
 *   data using compute_indexed_lookup_value. On failure, it attempts recovery by resetting
 *   state (dispatch_lens_fw_update_step_1053d138) and frees the buffer
 *   (fatfs_pool_free).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
#include "runtime_lib_ops.h"

int transfer_data_blocks_with_checksum(int param_1,uint param_2,uint param_3,void *param_4,int *param_5)

{
  struct {
    void * pvStack_58;
    uint uStack_54;
    int iStack_50;
  
  uint8_t tail_[16];
} _cfg_58;
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int aiStack_68 [2];
  struct {
    uint8_t auStack_60[4];
    int iStack_5c;
  
  uint8_t tail_[4];
} _cfg_60;
  struct {   /* stock SP-0x4c .. SP-0x34 (auStack_4c+3 is 3-word block desc) */
    uint auStack_4c[4];
    int iStack_3c;
    uint32_t uStack_38;
  
  uint8_t tail_[4];
} _cfg_4c;
  int iStack_34;
  uint uStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  
  _cfg_4c.auStack_4c[1] = 1;
  aiStack_68[1] = 1;
  iStack_34 = 0;
  iStack_2c = *(int *)(param_1 + 0x10);
  uVar2 = *(uint *)((int)param_4 + 0x10);
  _cfg_4c.auStack_4c[0] = param_2;
  _cfg_58.pvStack_58 = (void *)fatfs_pool_alloc((void *)(uVar2));
  iVar1 = 0;
  if (_cfg_58.pvStack_58 == 0) {
    iVar1 = -0xc;
  }
  else {
    uVar3 = 0;
    _cfg_58.iStack_50 = 0;
    _cfg_58.uStack_54 = uVar2;
    uStack_28 = uVar2;
    while (uVar2 = uStack_28, uVar3 < param_3) {
      uStack_30 = unsigned_divide(param_3 - uVar3,uStack_28);
      uVar2 = compute_modulo_10544c28(param_3 - uVar3,uVar2);
      if (uVar2 != 0) {
        uStack_30 = uStack_30 + 1;
      }
      iVar1 = allocate_lens_fw_buffer_1053d612(param_4,uStack_30,_cfg_4c.auStack_4c + 3);
      if (iVar1 < 0) break;
      _cfg_4c.uStack_38 = *(uint32_t *)((int)param_4 + 0x54);
      iVar1 = dispatch_lens_fw_update_step_1053d1f0((int)param_4,_cfg_4c.auStack_4c + 3);
      if (iVar1 < 0) break;
      if (uVar3 == 0) {
        *param_5 = _cfg_4c.auStack_4c[3];
      }
      if ((iStack_34 != 0) &&
         (iVar1 = dispatch_lens_update_step((int)param_4,iStack_34,_cfg_4c.auStack_4c[3]), iVar1 != 0)) break;
      aiStack_68[0] = _cfg_4c.auStack_4c[3];
      for (iVar4 = _cfg_4c.iStack_3c; 0 < iVar4; iVar4 = iVar4 + -1) {
        if ((_cfg_4c.auStack_4c[0] < 2) || (*(uint *)(param_1 + 0x4c) < _cfg_4c.auStack_4c[0])) {
          iVar1 = -0x390;
          goto code_r0x1054410e;
        }
        _cfg_4c.auStack_4c[2] = 0;
        iVar1 = transfer_buffer_in_chunks_10542f3a((int)(param_1), (uint *)(_cfg_4c.auStack_4c), (uint32_t *)(&_cfg_58.pvStack_58), (int *)(_cfg_60.auStack_60));
        if (iVar1 != 0) {
          if (iVar1 != -0x1f5) goto code_r0x1054410e;
          if (_cfg_60.iStack_5c == 0) {
            iVar1 = -0x390;
            goto code_r0x1054410e;
          }
          fill_byte_array((char *)((int)_cfg_58.pvStack_58 + _cfg_60.iStack_5c),0,uStack_28 - _cfg_60.iStack_5c);
        }
        iVar1 = rt_compute_indexed_lookup_value((int)param_4,(int)_cfg_58.pvStack_58,aiStack_68,&uStack_24);
        if (iVar1 != 0) {
          if ((iVar1 != -5) || (iVar1 = merge_lens_fw_block_entry(param_4,(int *)(_cfg_4c.auStack_4c + 3)), iVar1 != 0))
          goto code_r0x1054410e;
          _cfg_4c.iStack_3c = _cfg_4c.iStack_3c - iVar4;
          iVar1 = dispatch_lens_fw_update_step_1053d138(param_4,aiStack_68[0],*(uint32_t *)((int)param_4 + 0x54),0);
          if (iVar1 < 0) goto code_r0x1054410e;
          break;
        }
        aiStack_68[0] = aiStack_68[0] + 1;
        uVar3 = uVar3 + _cfg_60.iStack_5c;
        _cfg_58.iStack_50 = _cfg_58.iStack_50 + _cfg_60.iStack_5c;
        if (_cfg_58.iStack_50 == iStack_2c) {
          _cfg_58.iStack_50 = 0;
          _cfg_4c.auStack_4c[0] = _cfg_4c.auStack_4c[2];
        }
      }
      if (_cfg_4c.iStack_3c != 0) {
        iStack_34 = _cfg_4c.auStack_4c[3] + _cfg_4c.iStack_3c + -1;
      }
    }
code_r0x1054410e:
    fatfs_pool_free(_cfg_58.pvStack_58);
    if ((iVar1 != 0) && (*param_5 != 0)) {
      dispatch_lens_fw_update_step_1053d138(param_4,*param_5,*(uint32_t *)((int)param_4 + 0x54),0);
      *param_5 = 0;
    }
  }
  return iVar1;
}
