/* @k10d write_data_block_to_device @ 0x1054150a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates device state and writes a specified data range to the target device via a
 *   series of helper calls.
 * summary:
 *   The function checks the validity of the input pointer and the state of the device
 *   object (_cfg_20.pvStack_20). It calculates offsets and lengths using helper functions
 *   (unsigned_divide, compute_modulo_10544c28) and performs the write operation through
 *   dispatch_lens_fw_update_step_1053d2bc and dispatch_lens_fw_update_step_1053d138. It
 *   updates an internal progress or offset variable (uStack_d4) and returns the result of
 *   the final status check.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int write_data_block_to_device(char *param_1,uint param_2)

{
  struct {
    int iStack_a8;
    int iStack_a4;
    int iStack_a0;
    ushort uStack_9a;
    short sStack_96;
    short sStack_92;
  } _cfg_a8;
  struct {
    char * pcStack_2c;
    uint uStack_28;
    uint uStack_24;
  } _cfg_2c;
  struct {
    void * pvStack_20;
    int * piStack_1c;
    uint uStack_18;
    int iStack_14;
    uint uStack_10;
    uint uStack_c;
  } _cfg_20;
  void *pvVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int extraout_r4;
  int extraout_r4_00;
  uint uVar5;
  uintptr_t sp;
  int *piVar6;
  uint *in_stack_00000010;
  uint8_t auStack_e8 [4];
  struct {   /* stock frame layout: SP-0xe4 .. SP-0xc4 (0x20 bytes) */
    uint auStack_e4[3];  /* +0x00 */
    uint uStack_d8;  /* +0x0c */
    uint uStack_d4;  /* +0x10 */
    ushort uStack_d0;  /* +0x14 */
    ushort uStack_ce;  /* +0x16 */
    uint8_t _pad_18[7];  /* +0x18 */
    byte bStack_c5;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_e4;
  uint8_t auStack_b0 [4];
  int iStack_ac;
  int auStack_84[3];
  ushort uStack_76;
  short sStack_72;
  short sStack_6e;
  void *pvStack_60;
  uint uStack_5c;
  uint uStack_58;
  uint uStack_54;
  uint uStack_50;
  uint uStack_4c;
  uint uStack_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  int iStack_38;
  uint uStack_34;
  uint uStack_30;
  piVar6 = (int *)auStack_e8;
  iStack_38 = 0;
  if (in_stack_00000010 == (uint *)0x0) {
    return -0x16;
  }
  iVar2 = dispatch_parsed_string_result(param_1,&_cfg_20.pvStack_20,&_cfg_2c.pcStack_2c);
  pvVar1 = _cfg_20.pvStack_20;
  if (iVar2 != 0) {
    return iVar2;
  }
  if (*(short *)(*(int *)((int)_cfg_20.pvStack_20 + 100) + 0xe) != 0) {
    return -6;
  }
  if (*(int *)((int)_cfg_20.pvStack_20 + 0x7c) == 1) {
    return -0x1e;
  }
  *(uint32_t *)((int)_cfg_20.pvStack_20 + 0x78) = 0;
  *piVar6 = 0;
  iVar2 = resolve_file_path_and_read((int)pvVar1,_cfg_2c.pcStack_2c,(int *)&_cfg_2c.uStack_28,(int *)_cfg_e4.auStack_e4,(int *)*piVar6);
  if (iVar2 != 0) {
    if (iVar2 != -0x191) {
      return iVar2;
    }
    return -0x15;
  }
  iVar2 = process_0x20_byte_records(_cfg_20.pvStack_20,_cfg_2c.uStack_28,_cfg_e4.auStack_e4);
  if (iVar2 != 0) {
    return iVar2;
  }
  if ((_cfg_e4.bStack_c5 & 0x10) == 0x10) {
    return -0x15;
  }
  iVar2 = allocate_and_link_event_node_105382e4((int)_cfg_20.pvStack_20,7,(int *)&_cfg_20.piStack_1c,_cfg_e4.auStack_e4);
  if (iVar2 != 0) goto code_r0x10541a40;
  iVar2 = validate_lens_fw_update_params((int)_cfg_20.pvStack_20,_cfg_e4.auStack_e4);
  if (iVar2 == 0) {
    uStack_34 = _cfg_e4.uStack_d4;
    *in_stack_00000010 = _cfg_e4.uStack_d4;
    if ((_cfg_e4.bStack_c5 & 1) == 0) {
      if (param_2 == _cfg_e4.uStack_d4) {
        iVar2 = 0;
      }
      else {
        uVar5 = *(uint *)((int)_cfg_20.pvStack_20 + 0x10);
        if (_cfg_e4.uStack_d4 < param_2) {
          uStack_58 = _cfg_e4.uStack_d8;
          if (_cfg_e4.uStack_d8 == 0) {
            _cfg_2c.uStack_24 = 0;
          }
          else {
            uVar3 = unsigned_divide(_cfg_e4.uStack_d4 - 1,uVar5);
            iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)_cfg_20.pvStack_20,uStack_58,uVar3,&_cfg_2c.uStack_24);
            if (iVar2 != 0) goto code_r0x10541a2e;
          }
          uStack_3c = _cfg_2c.uStack_24;
          uVar3 = compute_modulo_10544c28(uStack_34,uVar5);
          pvVar1 = _cfg_20.pvStack_20;
          iVar2 = param_2 - uStack_34;
          *piVar6 = (int)&_cfg_2c.uStack_24;
          iVar4 = FUN_10543452((void *)(pvVar1), (uint)(uVar3), (uint)(iVar2), (uint *)(auStack_b0), (uint *)(*piVar6));
          uStack_54 = _cfg_e4.uStack_d8;
          if (_cfg_e4.uStack_d8 == 0) {
            _cfg_e4.uStack_d8 = _cfg_2c.uStack_24;
          }
          else if (uStack_3c != _cfg_2c.uStack_24) {
            if (_cfg_e4.uStack_d8 == uStack_3c) {
              _cfg_e4.uStack_d8 = _cfg_2c.uStack_24;
            }
            else {
              uVar5 = unsigned_divide(uStack_34 - 1,uVar5);
              iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)_cfg_20.pvStack_20,uStack_54,uVar5 - 1,&_cfg_20.uStack_18);
              if ((iVar2 != 0) ||
                 (iVar2 = dispatch_lens_update_step((int)_cfg_20.pvStack_20,_cfg_20.uStack_18,_cfg_2c.uStack_24), iVar2 != 0))
              goto code_r0x10541a2e;
            }
          }
          _cfg_e4.uStack_d4 = _cfg_e4.uStack_d4 + iStack_ac;
          if (param_2 < _cfg_e4.uStack_d4) {
            _cfg_e4.uStack_d4 = param_2;
          }
          iVar2 = iStack_38;
          if (((iVar4 == 0) || (iVar2 = iVar4, iVar4 == -0x1c)) &&
             (iStack_38 = iVar2, lens_fw_update_step_1053db22((int)_cfg_20.pvStack_20), iVar2 = extraout_r4,
             extraout_r4 == 0)) {
            call_single_helper_1047f97e((uint32_t)(&_cfg_a8.iStack_a8));
            _cfg_e4.uStack_ce = (ushort)(_cfg_a8.iStack_a8 / 2) | (ushort)(_cfg_a8.iStack_a4 << 5) |
                        (ushort)(_cfg_a8.iStack_a0 << 0xb);
            _cfg_e4.uStack_d0 = (_cfg_a8.sStack_96 + 1) * 0x20 | _cfg_a8.uStack_9a | (_cfg_a8.sStack_92 + -0x50) * 0x200;
            iVar2 = process_buffered_data_block(_cfg_20.pvStack_20,_cfg_e4.auStack_e4);
          }
        }
        else {
          _cfg_e4.uStack_d4 = param_2;
          call_single_helper_1047f97e((uint32_t)(&auStack_84[0]));
          _cfg_e4.uStack_ce = (ushort)(auStack_84[0] / 2) | (ushort)(auStack_84[1] << 5) |
                      (ushort)(auStack_84[2] << 0xb);
          _cfg_e4.uStack_d0 = (sStack_72 + 1) * 0x20 | uStack_76 | (sStack_6e + -0x50) * 0x200;
          if (param_2 == 0) {
            _cfg_2c.uStack_24 = _cfg_e4.uStack_d8;
            _cfg_e4.uStack_d8 = 0;
            iVar2 = process_buffered_data_block(_cfg_20.pvStack_20,_cfg_e4.auStack_e4);
            if ((iVar2 == 0) &&
               (iVar2 = dispatch_lens_fw_update_step_1053d138(_cfg_20.pvStack_20,_cfg_2c.uStack_24,*(uint32_t *)((int)_cfg_20.pvStack_20 + 0x54),0)
               , iVar2 == 0)) goto code_r0x10541a12;
          }
          else {
            iVar2 = process_buffered_data_block(_cfg_20.pvStack_20,_cfg_e4.auStack_e4);
            if (iVar2 == 0) {
              pvStack_60 = _cfg_20.pvStack_20;
              uStack_5c = _cfg_e4.uStack_d8;
              uStack_4c = param_2 - 1;
              uStack_48 = unsigned_divide(uStack_4c,uVar5);
              iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)pvStack_60,uStack_5c,uStack_48,&_cfg_2c.uStack_24);
              if (iVar2 == 0) {
                uStack_40 = unsigned_divide(uStack_34,uVar5);
                uVar3 = compute_modulo_10544c28(uStack_34,uVar5);
                if (uVar3 != 0) {
                  uStack_40 = uStack_40 + 1;
                }
                uStack_44 = unsigned_divide(param_2,uVar5);
                uStack_50 = compute_modulo_10544c28(param_2,uVar5);
                if (uStack_50 != 0) {
                  uStack_44 = uStack_44 + 1;
                }
                if ((uStack_40 <= uStack_44) ||
                   (iVar2 = dispatch_lens_fw_update_step_1053d138(_cfg_20.pvStack_20,_cfg_2c.uStack_24,
                                         *(uint32_t *)((int)_cfg_20.pvStack_20 + 0x54),
                                         *(uint32_t *)((int)_cfg_20.pvStack_20 + 0x54)), iVar2 == 0)) {
                  uStack_30 = uStack_50;
                  if (uStack_50 == 0) {
code_r0x10541a12:
                    if (iVar2 == 0) {
                      lens_fw_update_step_1053db22((int)_cfg_20.pvStack_20);
                      iVar2 = extraout_r4_00;
                      goto code_r0x10541a2e;
                    }
                  }
                  else {
                    iVar2 = write_data_block_with_offset(_cfg_20.pvStack_20,_cfg_2c.uStack_24,uStack_50);
                    if ((iVar2 == 0) || (iVar2 != -5)) goto code_r0x10541a12;
                    iVar2 = lens_fw_get_block_ptr(_cfg_20.pvStack_20,_cfg_2c.uStack_24,&_cfg_20.iStack_14);
                    if (iVar2 != 0) {
                      iVar2 = -0x389;
                      goto code_r0x10541a12;
                    }
                    fill_byte_array((char *)(_cfg_20.iStack_14 + 8 + uStack_30),0,uVar5 - uStack_30);
                    iVar2 = transmit_data_block_with_retry(_cfg_20.pvStack_20,_cfg_20.iStack_14 + 8,_cfg_2c.uStack_24,(int *)&_cfg_20.uStack_10);
                    clear_lens_update_entry(_cfg_20.pvStack_20,_cfg_2c.uStack_24);
                    if (iVar2 == 0) {
                      if (_cfg_e4.uStack_d8 == _cfg_2c.uStack_24) {
                        _cfg_e4.uStack_d8 = _cfg_20.uStack_10;
                        iVar2 = process_buffered_data_block(_cfg_20.pvStack_20,_cfg_e4.auStack_e4);
                      }
                      else {
                        iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)_cfg_20.pvStack_20,_cfg_e4.uStack_d8,uStack_48 - 1,&_cfg_20.uStack_c);
                        if (iVar2 != 0) goto code_r0x10541a24;
                        iVar2 = dispatch_lens_update_step((int)_cfg_20.pvStack_20,_cfg_20.uStack_c,_cfg_20.uStack_10);
                      }
                      goto code_r0x10541a12;
                    }
                  }
code_r0x10541a24:
                  lens_fw_update_step_1053db22((int)_cfg_20.pvStack_20);
                }
              }
            }
          }
        }
      }
    }
    else {
      iVar2 = -0x1e;
    }
  }
code_r0x10541a2e:
  *in_stack_00000010 = _cfg_e4.uStack_d4;
  decrement_lens_update_step(7,_cfg_20.piStack_1c);
code_r0x10541a40:
  if (iStack_38 != 0) {
    iVar2 = iStack_38;
  }
  return iVar2;
}
