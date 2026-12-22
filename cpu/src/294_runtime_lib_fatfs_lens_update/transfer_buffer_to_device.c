/* @k10d transfer_buffer_to_device @ 0x105375a0
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transfers a buffer to a peripheral device in chunks, handling offset alignment and
 *   error recovery.
 * summary:
 *   The function iterates through a data buffer (param_1) and sends it to a device in
 *   chunks determined by lens_fw_get_block_ptr. It uses memcpy_bytes to perform the actual
 *   data copy and compute_indexed_lookup_value to commit the transfer. On error, it may
 *   call transfer_buffer_in_chunks_10537882 to adjust state or retry. The specific target
 *   device (lens, companion chip, etc.) is not explicitly identified in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_chunk_ops.h"
#include "fatfs_transfer_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_sector_ops.h"
#include "fatfs_node_ops.h"
#include "runtime_lib_ops.h"

int transfer_buffer_to_device(void *param_1,uint param_2,int *param_3)

{
  struct {
    uint uStack_34;
    uint uStack_30;
    uint uStack_2c;
    uint uStack_28;
    int iStack_24;
  } _cfg_34;
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint8_t *puVar5;
  int *piVar6;
  uint8_t auStack_78 [8];
  struct {   /* stock frame layout: SP-0x70 .. SP-0x64 (0xc bytes) */
    void *pvStack_70;  /* +0x00 */
    uint uStack_6c;  /* +0x04 */
    uint uStack_68;  /* +0x08 */
  
  uint8_t tail_[8];
} _cfg_70;
  struct {   /* stock frame layout: the callee reads past auStack_64 */
    uint auStack_64[2];
    void * pvStack_5c;
    uint uStack_58;
    uint32_t uStack_54;
    int auStack_50[2];
    uint uStack_48;  /* +0x1c */
    uint uStack_44;  /* +0x20 */
    void *pvStack_40;  /* +0x24 */
    uint uStack_3c;  /* +0x28 */
    uint uStack_38;  /* +0x2c */
  
  uint8_t tail_[4];
} _cfg_64;
  piVar6 = (int *)auStack_78;
  puVar5 = auStack_78;
  _cfg_64.uStack_44 = *(uint *)((int)param_1 + 0x10);
  if (_cfg_64.uStack_44 < (uint)param_3[2]) {
    uVar1 = unsigned_divide(param_3[2],_cfg_64.uStack_44);
    iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,param_2,uVar1 - 1,&_cfg_34.uStack_34);
    if (iVar2 != 0) {
      return iVar2;
    }
    _cfg_64.uStack_3c = compute_modulo_10544c28(param_3[2],_cfg_64.uStack_44);
    _cfg_64.pvStack_40 = (void *)*param_3;
    uVar1 = param_3[1];
    piVar6 = (int *)puVar5;
  }
  else {
    _cfg_64.uStack_3c = 0;
    _cfg_64.pvStack_40 = (void *)(*param_3 + (_cfg_64.uStack_44 - param_3[2]));
    uVar1 = param_3[1] - (_cfg_64.uStack_44 - param_3[2]);
    _cfg_34.uStack_34 = param_2;
  }
  iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,_cfg_34.uStack_34,1,&_cfg_34.uStack_2c);
  if (iVar2 == 0) {
    _cfg_70.pvStack_70 = _cfg_64.pvStack_40;
    _cfg_70.uStack_68 = _cfg_64.uStack_3c;
    _cfg_70.uStack_6c = uVar1;
    _cfg_64.uStack_38 = uVar1;
    do {
      uVar4 = _cfg_64.uStack_44;
      if (uVar1 == 0) {
LAB_105377b6:
        _cfg_70.uStack_6c = _cfg_64.uStack_38 - uVar1;
        if (uVar1 != 0) {
          _cfg_64.pvStack_5c = _cfg_64.pvStack_40;
          _cfg_64.uStack_54 = 0;
          _cfg_64.uStack_58 = uVar1;
          _cfg_64.uStack_48 = unsigned_divide(uVar1,_cfg_64.uStack_44);
          uVar1 = compute_modulo_10544c28(uVar1,uVar4);
          if (uVar1 != 0) {
            _cfg_64.uStack_48 = _cfg_64.uStack_48 + 1;
          }
          uVar1 = _cfg_64.uStack_48;
          *piVar6 = (int)&_cfg_34.uStack_30;
          piVar6[1] = 1;
          iVar2 = send_data_chunk_with_retry(param_1,uVar1,(int *)&_cfg_64.pvStack_5c,&_cfg_64.auStack_50[0],(int *)*piVar6,
                               *(byte *)((int)piVar6 + 7));
          if (iVar2 != 0) {
            if (iVar2 == -6) {
              return -6;
            }
            if (_cfg_64.auStack_50[1] != 0) {
              dispatch_lens_fw_update_step_1053d138(param_1,_cfg_34.uStack_30,*(uint32_t *)((int)param_1 + 0x54),0);
            }
            if (_cfg_70.uStack_6c == 0) {
              return iVar2;
            }
            iVar3 = transfer_buffer_in_chunks_10537882(param_1,param_2,param_3[2],(int *)&_cfg_70.pvStack_70);
            if (iVar3 == 0) {
              return iVar2;
            }
            return -999;
          }
          iVar2 = dispatch_lens_update_step((int)param_1,_cfg_34.uStack_34,_cfg_34.uStack_30);
          if (iVar2 != 0) {
            return iVar2;
          }
        }
        return 0;
      }
      if ((_cfg_34.uStack_2c < 2) || (*(uint *)((int)param_1 + 0x4c) < _cfg_34.uStack_2c)) {
        if (_cfg_34.uStack_2c <= *(uint *)((int)param_1 + 0x50)) {
          return -0x38f;
        }
        goto LAB_105377b6;
      }
      iVar2 = lens_fw_get_block_ptr(param_1,_cfg_34.uStack_2c,&_cfg_34.iStack_24);
      if (iVar2 != 0) {
        if (_cfg_64.uStack_38 <= uVar1) {
          return iVar2;
        }
        return -999;
      }
      uVar4 = uVar1;
      if (_cfg_64.uStack_44 < _cfg_64.uStack_3c + uVar1) {
        uVar4 = _cfg_64.uStack_44 - _cfg_64.uStack_3c;
      }
      memcpy_bytes((char *)(_cfg_34.iStack_24 + 8 + _cfg_64.uStack_3c),_cfg_64.pvStack_40,uVar4);
      _cfg_64.auStack_64[0] = _cfg_34.uStack_2c;
      _cfg_64.auStack_64[1] = 1;
      iVar2 = rt_compute_indexed_lookup_value((int)param_1,_cfg_34.iStack_24 + 8,(int *)_cfg_64.auStack_64,&_cfg_34.uStack_28);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        iVar2 = transmit_data_block_with_retry(param_1,_cfg_34.iStack_24 + 8,_cfg_34.uStack_2c,(int *)&_cfg_34.uStack_30);
        if (iVar2 != 0) {
          if (_cfg_64.uStack_38 <= uVar1) {
            return iVar2;
          }
          return -999;
        }
        iVar2 = dispatch_lens_update_step((int)param_1,_cfg_34.uStack_34,_cfg_34.uStack_30);
        if (iVar2 != 0) {
          return iVar2;
        }
        _cfg_34.uStack_2c = _cfg_34.uStack_30;
      }
      _cfg_64.pvStack_40 = (void *)((int)_cfg_64.pvStack_40 + uVar4);
      _cfg_64.uStack_3c = 0;
      uVar1 = uVar1 - uVar4;
      _cfg_34.uStack_34 = _cfg_34.uStack_2c;
      iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,_cfg_34.uStack_2c,1,&_cfg_34.uStack_2c);
    } while (iVar2 == 0);
    if (uVar1 < _cfg_64.uStack_38) {
      iVar2 = -999;
    }
  }
  return iVar2;
}
