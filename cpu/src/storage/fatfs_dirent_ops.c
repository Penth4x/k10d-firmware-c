/* FatfsDirentOps (15 FAT32 0x20-byte dir-entry record scanners + 0xe5 padding helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_dirent_ops.h"

/* @k10d forward_lens_update_request @ 0x10539656
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Forwards three parameters to a lens firmware update helper and returns its result.
 * summary:
 *   This is a thin wrapper that calls match_lens_fw_info_fields with param_3, param_1, and
 *   param_2 (reordering the first two arguments) and returns the callee's return value
 *   directly. It resides in the lens_firmware_update module, which handles communication
 *   with the lens CPU for firmware updates. The function itself performs no logic beyond
 *   argument reordering and delegation.
 * @end */
#include "fatfs_dir_ops.h"

uint32_t __attribute__((noinline, noipa)) forward_lens_update_request(void *param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  
  uVar1 = match_lens_fw_info_fields(param_3,param_1,param_2);
  return uVar1;
}

/* @k10d validate_and_dispatch_lens_write @ 0x10539670
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates a lens write request (pointer and length) and dispatches it to a lower-level
 *   write routine.
 * summary:
 *   Sets the output length (param_4) to 0x10. Returns -999 if the data pointer (param_3) is
 *   NULL, or -2 if the requested length (param_2) exceeds the capacity stored at offset
 *   0x1c of param_1. Otherwise, it calls write_buffer_via_virtual_method to perform the
 *   operation, passing a calculated offset based on param_2 and the base address at offset
 *   0x34 of param_1. Maps a return code of -5 from the callee to -0x387.
 * @end */
#include "fatfs_media_io.h"

int __attribute__((noinline, noipa)) validate_and_dispatch_lens_write(void *param_1,uint param_2,uint32_t *param_3,uint32_t *param_4)

{
  int iVar1;
  int iStack_18;
  
  *param_4 = 0x10;
  if ((void *)*param_3 == 0) {
    iVar1 = -999;
  }
  else if (*(uint *)((int)param_1 + 0x1c) < param_2) {
    iVar1 = -2;
  }
  else {
    iVar1 = write_buffer_via_virtual_method(param_1,*(int *)((int)param_1 + 0x34) + ((param_2 - 1 & 0x7ffffff) >> 4),1,
                         (void *)*param_3,&iStack_18);
    if (iVar1 == -5) {
      iVar1 = -0x387;
    }
  }
  return iVar1;
}

/* @k10d write_block_with_offset_check @ 0x105396ce
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a data block to a device, validating the offset against a size limit and
 *   handling buffer reallocation if needed.
 * summary:
 *   The function checks if the calculated offset (param_3 * 0x20) exceeds the size stored
 *   at param_1+0x10. If it does, it calls unsigned_divide to potentially resize the buffer
 *   and dispatch_lens_fw_update_step_1053d2bc to perform the write. It then validates the
 *   result against a limit at param_1+0x50. Finally, it calls lens_fw_get_block_ptr to
 *   finalize the operation and updates the output pointer param_4 with the new offset. The
 *   specific device or data type is not identifiable from the code alone.
 * @end */
#include "fatfs_transfer_ops.h"
#include "fatfs_sector_ops.h"

int __attribute__((noinline, noipa)) write_block_with_offset_check(void *param_1,uint param_2,int param_3,int *param_4,uint32_t *param_5,
                uint *param_6)

{
  int iVar1;
  uint uVar2;
  uint32_t auStack_20[2];
  
  *param_5 = *(uint32_t *)((int)param_1 + 0x18);
  uVar2 = (param_3 + -1) * 0x20;
  if (uVar2 < *(uint *)((int)param_1 + 0x10)) {
    *param_6 = param_2;
  }
  else {
    auStack_20[0] = unsigned_divide(uVar2,*(uint *)((int)param_1 + 0x10));
    iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,param_2,auStack_20[0],param_6);
    if (iVar1 < 0) {
      return iVar1;
    }
    if (*(uint *)((int)param_1 + 0x50) < *param_6) {
      return -2;
    }
  }
  iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,*param_6,1,&auStack_20[0]);
  if ((iVar1 == 0) && (iVar1 = lens_fw_get_block_ptr(param_1,*param_6,(int *)&auStack_20[1]), iVar1 == 0)) {
    *param_4 = (*(int *)&auStack_20[1]) + 8;
  }
  return iVar1;
}

/* @k10d process_0x20_byte_records @ 0x1053975e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates through a buffer of 0x20-byte records, dispatching based on the first byte and
 *   calling helpers to process data chunks.
 * summary:
 *   The function loops through a memory region containing 0x20-byte aligned records. It
 *   inspects the first byte of each record (checking for values like 0xe5, 0, or 0xf) and
 *   the 12th byte to determine the action. It calls helper functions
 *   (forward_lens_update_request, swap_lens_info_fields, match_lens_fw_info_fields) to
 *   process the record data, often writing to a destination buffer (param_3). It returns an
 *   error code or success (0) with updated offsets in param_3. The specific subsystem is
 *   not identifiable from the code alone.
 * @end */
#include "fatfs_dir_ops.h"

/* WARNING: Instruction at (ram,0x105398a8) overlaps instruction at (ram,0x105398a6)
    */

int process_0x20_byte_records(void *param_1,uint param_2,uint *param_3)

{
  struct {
    byte * pbStack_30;
    uint uStack_2c;
    uint uStack_28;
  } _cfg_30;
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  uint32_t auStack_2ec[2];
  byte abStack_2e4 [672];
  uint auStack_44[3];
  int iStack_38;
  uint uStack_34;
  piVar6 = (int *)auStack_2ec;
  uVar3 = 1;
  if (param_2 != *(uint *)((int)param_1 + 0x28)) {
    uVar3 = 3;
  }
  _cfg_30.uStack_2c = param_2;
  uVar5 = uVar3;
  do {
    uVar1 = _cfg_30.uStack_2c;
    if (param_2 == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      _cfg_30.pbStack_30 = abStack_2e4;
      iStack_38 = validate_and_dispatch_lens_write(param_1, uVar5, (uint32_t *)&_cfg_30.pbStack_30, &uStack_34);
      uVar1 = compute_modulo_10544c28(uVar5 - 1,uStack_34);
    }
    else {
      *piVar6 = (int)&uStack_34;
      piVar6[1] = (int)&_cfg_30.uStack_2c;
      iStack_38 = write_block_with_offset_check(param_1,uVar1,uVar3,(int *)&_cfg_30.pbStack_30,(uint32_t *)*piVar6,
                               (uint *)piVar6[1]);
      for (; uStack_34 < uVar3; uVar3 = uVar3 - uStack_34) {
      }
      uVar1 = uVar3 - 1;
    }
    if (iStack_38 != 0) {
      return iStack_38;
    }
    if (0x10000 < uVar5) {
      return -0x38f;
    }
    _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + uVar1 * 0x20;
    uVar1 = uStack_34 - uVar1;
LAB_10539838:
    do {
      if (*_cfg_30.pbStack_30 != 0xe5) {
        if (*_cfg_30.pbStack_30 == 0) {
          return -2;
        }
        if (_cfg_30.pbStack_30[0xb] == 0xf) {
          if ((*_cfg_30.pbStack_30 & 0x40) == 0) {
            uVar5 = uVar5 + 1;
            uVar3 = uVar3 + 1;
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + 0x20;
            goto LAB_10539838;
          }
          uVar4 = (*_cfg_30.pbStack_30 & 0xffffffbf) + 1;
          if (0x15 < uVar4) {
            uVar5 = uVar5 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + 0x20;
            goto LAB_10539838;
          }
          if (uVar1 < uVar4) {
            auStack_44[0] = _cfg_30.uStack_2c;
            auStack_44[1] = uVar3;
            auStack_44[2] = uVar4;
            iStack_38 = dispatch_param2_command((int)param_1,(int *)&auStack_44[0],abStack_2e4);
            if (iStack_38 != 0) {
              return iStack_38;
            }
            iVar2 = validate_block_sequence(abStack_2e4,uVar4,&_cfg_30.uStack_28);
            if (iVar2 != 0) {
              uVar5 = uVar5 + _cfg_30.uStack_28;
              uVar3 = uVar3 + _cfg_30.uStack_28;
              break;
            }
            iVar2 = forward_lens_update_request(abStack_2e4,uVar4,param_3);
            if (iVar2 == -1) {
              uVar5 = uVar5 + uVar4;
              uVar3 = uVar3 + uVar4;
              break;
            }
            swap_lens_info_fields(abStack_2e4,uVar4,param_3);
          }
          else {
            iStack_38 = validate_block_sequence(_cfg_30.pbStack_30,uVar4,&_cfg_30.uStack_28);
            if (iStack_38 != 0) {
              uVar5 = uVar5 + _cfg_30.uStack_28;
              uVar3 = uVar3 + _cfg_30.uStack_28;
              if (uVar1 <= _cfg_30.uStack_28) break;
              uVar1 = uVar1 - _cfg_30.uStack_28;
              _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + _cfg_30.uStack_28 * 0x20;
              goto LAB_10539838;
            }
            iVar2 = forward_lens_update_request(_cfg_30.pbStack_30,uVar4,param_3);
            if (iVar2 == -1) {
              uVar5 = uVar5 + uVar4;
              uVar3 = uVar3 + uVar4;
              if (uVar1 <= uVar4) break;
              uVar1 = uVar1 - uVar4;
              _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + uVar4 * 0x20;
              goto LAB_10539838;
            }
            swap_lens_info_fields(_cfg_30.pbStack_30,uVar4,param_3);
          }
        }
        else {
          if ((param_3[8] == 0x10) || ((_cfg_30.pbStack_30[0xb] & 8) != 0)) {
            uVar5 = uVar5 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + 0x20;
            goto LAB_10539838;
          }
          uVar4 = 1;
          iVar2 = match_lens_fw_info_fields(param_3,_cfg_30.pbStack_30,1);
          if (iVar2 == -1) {
            uVar5 = uVar5 + 1;
            uVar3 = uVar3 + 1;
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + 0x20;
            goto LAB_10539838;
          }
          swap_lens_info_fields(_cfg_30.pbStack_30,1,param_3);
        }
        *param_3 = param_2;
        param_3[1] = uVar5;
        param_3[2] = uVar4;
        return 0;
      }
      uVar5 = uVar5 + 1;
      uVar3 = uVar3 + 1;
      uVar1 = uVar1 - 1;
      _cfg_30.pbStack_30 = _cfg_30.pbStack_30 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}

/* @k10d iterate_32byte_records @ 0x10539a62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 722 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_0x20_byte_records 0x1053975e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x10539b9e) overlaps instruction at (ram,0x10539b9c)
    */

int iterate_32byte_records(void *param_1,int param_2,uint32_t param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  /* stock frame offsets 0x2e0..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2e0[2];
    byte abStack_2d8[672];
    int iStack_38;
    uint32_t uStack_34;
    uint uStack_30;
    uint uStack_2c;
    byte* pbStack_28;
    uint uStack_24;
  } frame_;
  piVar4 = (int *)frame_.auStack_2e0;
  do {
    if (*(int *)(param_2 + 0x14) == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      frame_.pbStack_28 = frame_.abStack_2d8;
      iVar2 = validate_and_dispatch_lens_write(param_1, *(uint32_t *)(param_2 + 0x1c), (uint32_t *)&frame_.pbStack_28, &frame_.uStack_2c);
      uVar1 = compute_modulo_10544c28(*(int *)(param_2 + 0x1c) - 1,frame_.uStack_2c);
    }
    else {
      uVar1 = *(uint *)(param_2 + 0x20);
      iVar2 = *(int *)(param_2 + 0x24);
      *piVar4 = (int)&frame_.uStack_2c;
      piVar4[1] = param_2 + 0x20;
      iVar2 = write_block_with_offset_check(param_1,uVar1,iVar2,(int *)&frame_.pbStack_28,(uint32_t *)*piVar4,
                           (uint *)piVar4[1]);
      while (frame_.uStack_2c < *(uint *)(param_2 + 0x24)) {
        *(uint *)(param_2 + 0x24) = *(uint *)(param_2 + 0x24) - frame_.uStack_2c;
      }
      uVar1 = *(int *)(param_2 + 0x24) - 1;
    }
    if (iVar2 != 0) {
      return iVar2;
    }
    if (0x10000 < *(uint *)(param_2 + 0x1c)) {
      return -0x38f;
    }
    frame_.pbStack_28 = frame_.pbStack_28 + uVar1 * 0x20;
    uVar1 = frame_.uStack_2c - uVar1;
LAB_10539b4a:
    do {
      if (*frame_.pbStack_28 != 0xe5) {
        if (*frame_.pbStack_28 == 0) {
          return -2;
        }
        if (frame_.pbStack_28[0xb] == 0xf) {
          if ((*frame_.pbStack_28 & 0x40) == 0) {
            *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
            iVar2 = *(int *)(param_2 + 0x24) + 1;
            if (uVar1 < 2) {
              *(int *)(param_2 + 0x24) = iVar2;
              break;
            }
            *(int *)(param_2 + 0x24) = iVar2;
            uVar1 = uVar1 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_10539b4a;
          }
          uVar3 = (*frame_.pbStack_28 & 0xffffffbf) + 1;
          if (0x15 < uVar3) {
            *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
            iVar2 = *(int *)(param_2 + 0x24) + 1;
            if (uVar1 < 2) {
              *(int *)(param_2 + 0x24) = iVar2;
              break;
            }
            *(int *)(param_2 + 0x24) = iVar2;
            uVar1 = uVar1 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_10539b4a;
          }
          if (uVar1 < uVar3) {
            frame_.iStack_38 = *(int *)(param_2 + 0x20);
            frame_.uStack_34 = *(uint32_t *)(param_2 + 0x24);
            frame_.uStack_30 = uVar3;
            iVar2 = dispatch_param2_command((int)param_1,&frame_.iStack_38,frame_.abStack_2d8);
            if (iVar2 != 0) {
              return iVar2;
            }
            iVar2 = validate_block_sequence(frame_.abStack_2d8,uVar3,&frame_.uStack_24);
            if (iVar2 != 0) {
              *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + frame_.uStack_24;
              *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + frame_.uStack_24;
              break;
            }
            extract_lens_fw_header_fields((int)(frame_.abStack_2d8), (int)(uVar3), (void *)(param_3));
          }
          else {
            iVar2 = validate_block_sequence(frame_.pbStack_28,uVar3,&frame_.uStack_24);
            if (iVar2 != 0) {
              *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + frame_.uStack_24;
              *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + frame_.uStack_24;
              if (uVar1 <= frame_.uStack_24) break;
              uVar1 = uVar1 - frame_.uStack_24;
              frame_.pbStack_28 = frame_.pbStack_28 + frame_.uStack_24 * 0x20;
              goto LAB_10539b4a;
            }
            extract_lens_fw_header_fields((int)(frame_.pbStack_28), (int)(uVar3), (void *)(param_3));
          }
          *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + uVar3;
          *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + uVar3;
        }
        else {
          *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
          *(int *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + 1;
          if ((frame_.pbStack_28[0xb] & 8) != 0) {
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_10539b4a;
          }
          extract_lens_fw_header_fields((int)(frame_.pbStack_28), (int)(1), (void *)(param_3));
        }
        return 0;
      }
      *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
      *(int *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + 1;
      uVar1 = uVar1 - 1;
      frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}

/* @k10d process_32_byte_record_stream_10539d34 @ 0x10539d34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates through a stream of 32-byte records, validating headers and dispatching
 *   payloads based on flag bits.
 * summary:
 *   The function processes an array of 0x20-byte records obtained from
 *   validate_and_dispatch_lens_write or write_block_with_offset_check. It skips records
 *   with header 0xe5, errors on 0x00, and processes others based on flags at offset 0xb and
 *   bit 6 of the header. It calls validate_block_sequence to determine payload lengths and
 *   memcpy_bytes to transmit data blocks. The specific protocol semantics (e.g., lens
 *   firmware) are not verifiable from the code alone.
 * @end */

/* WARNING: Instruction at (ram,0x10539e74) overlaps instruction at (ram,0x10539e72)
    */

int process_32_byte_record_stream_10539d34(void *param_1,int param_2,uint param_3,int *param_4,void *param_5)

{
  struct {
    byte * pbStack_2c;
    uint uStack_28;
    uint uStack_24;
  } _cfg_2c;
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint32_t auStack_23c[2];
  byte abStack_234 [512];
  int iStack_34;
  uint uStack_30;
  piVar5 = (int *)auStack_23c;
  _cfg_2c.uStack_28 = param_2;
  uVar4 = param_3;
  do {
    uVar2 = _cfg_2c.uStack_28;
    if (param_2 == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      _cfg_2c.pbStack_2c = abStack_234;
      iStack_34 = validate_and_dispatch_lens_write(param_1, uVar4, (uint32_t *)&_cfg_2c.pbStack_2c, &uStack_30);
      uVar2 = compute_modulo_10544c28(uVar4 - 1,uStack_30);
    }
    else {
      *piVar5 = (int)&uStack_30;
      piVar5[1] = (int)&_cfg_2c.uStack_28;
      iStack_34 = write_block_with_offset_check(param_1,uVar2,param_3,(int *)&_cfg_2c.pbStack_2c,(uint32_t *)*piVar5,
                               (uint *)piVar5[1]);
      for (; uStack_30 < param_3; param_3 = param_3 - uStack_30) {
      }
      uVar2 = param_3 - 1;
    }
    if (iStack_34 != 0) {
      return iStack_34;
    }
    if (0x10000 < uVar4) {
      return -0x38f;
    }
    _cfg_2c.pbStack_2c = _cfg_2c.pbStack_2c + uVar2 * 0x20;
    uVar2 = uStack_30 - uVar2;
LAB_10539e00:
    do {
      if (*_cfg_2c.pbStack_2c != 0xe5) {
        if (*_cfg_2c.pbStack_2c == 0) {
          return -2;
        }
        *param_4 = param_2;
        param_4[1] = uVar4;
        if (_cfg_2c.pbStack_2c[0xb] == 0xf) {
          if ((*_cfg_2c.pbStack_2c & 0x40) == 0) {
            uVar4 = uVar4 + 1;
            param_3 = param_3 + 1;
            if (uVar2 < 2) break;
            uVar2 = uVar2 - 1;
            _cfg_2c.pbStack_2c = _cfg_2c.pbStack_2c + 0x20;
            goto LAB_10539e00;
          }
          uVar1 = (*_cfg_2c.pbStack_2c & 0xffffffbf) + 1;
          param_4[2] = uVar1;
          if (0x15 < uVar1) {
            uVar4 = uVar4 + 1;
            if (uVar2 < 2) {
              param_3 = param_3 + 1;
              break;
            }
            param_3 = param_3 + 1;
            uVar2 = uVar2 - 1;
            _cfg_2c.pbStack_2c = _cfg_2c.pbStack_2c + 0x20;
            goto LAB_10539e00;
          }
          if (uVar2 < (uint)param_4[2]) {
            iStack_34 = dispatch_param2_command((int)param_1,param_4,param_5);
            if (iStack_34 != 0) {
              return iStack_34;
            }
            iVar3 = validate_block_sequence(param_5,param_4[2],&_cfg_2c.uStack_24);
            if (iVar3 != 0) {
              uVar4 = uVar4 + _cfg_2c.uStack_24;
              param_3 = param_3 + _cfg_2c.uStack_24;
              break;
            }
          }
          else {
            iStack_34 = validate_block_sequence(_cfg_2c.pbStack_2c,param_4[2],&_cfg_2c.uStack_24);
            if (iStack_34 != 0) {
              uVar4 = uVar4 + _cfg_2c.uStack_24;
              param_3 = param_3 + _cfg_2c.uStack_24;
              if (uVar2 <= _cfg_2c.uStack_24) break;
              uVar2 = uVar2 - _cfg_2c.uStack_24;
              _cfg_2c.pbStack_2c = _cfg_2c.pbStack_2c + _cfg_2c.uStack_24 * 0x20;
              goto LAB_10539e00;
            }
            memcpy_bytes(param_5,_cfg_2c.pbStack_2c,param_4[2] << 5);
          }
        }
        else {
          if ((_cfg_2c.pbStack_2c[0xb] & 8) != 0) {
            uVar4 = uVar4 + 1;
            if (uVar2 < 2) {
              param_3 = param_3 + 1;
              break;
            }
            param_3 = param_3 + 1;
            uVar2 = uVar2 - 1;
            _cfg_2c.pbStack_2c = _cfg_2c.pbStack_2c + 0x20;
            goto LAB_10539e00;
          }
          param_4[2] = 1;
          memcpy_bytes(param_5,_cfg_2c.pbStack_2c,param_4[2] << 5);
        }
        return 0;
      }
      uVar4 = uVar4 + 1;
      param_3 = param_3 + 1;
      uVar2 = uVar2 - 1;
      _cfg_2c.pbStack_2c = _cfg_2c.pbStack_2c + 0x20;
    } while (uVar2 != 0);
  } while( true );
}

/* @k10d process_32_byte_record_stream_10539f70 @ 0x10539f70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 296 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_32_byte_record_stream_10539d34 0x10539d34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_dir_ops.h"
/* WARNING: Instruction at (ram,0x1053a096) overlaps instruction at (ram,0x1053a094)
    */

int process_32_byte_record_stream_10539f70(void *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x2f8..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2f8[2];
    byte abStack_2f0[672];
    uint uStack_50;
    uint uStack_4c;
    uint uStack_48;
    uint uStack_44;
    uint uStack_40;
    uint uStack_3c;
    int iStack_38;
    uint uStack_34;
    byte* pbStack_30;
    uint uStack_2c;
    uint uStack_28;
  } frame_;
  piVar6 = (int *)frame_.auStack_2f8;
  frame_.uStack_3c = 0;
  frame_.uStack_40 = 0;
  frame_.uStack_44 = 0;
  uVar3 = 1;
  if (param_2 != *(uint *)((int)param_1 + 0x28)) {
    uVar3 = 3;
  }
  frame_.uStack_2c = param_2;
  uVar4 = uVar3;
  do {
    uVar1 = frame_.uStack_2c;
    if (param_2 == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      frame_.pbStack_30 = frame_.abStack_2f0;
      frame_.iStack_38 = validate_and_dispatch_lens_write(param_1, uVar4, (uint32_t *)&frame_.pbStack_30, &frame_.uStack_34);
      uVar1 = compute_modulo_10544c28(uVar4 - 1,frame_.uStack_34);
    }
    else {
      *piVar6 = (int)&frame_.uStack_34;
      piVar6[1] = (int)&frame_.uStack_2c;
      frame_.iStack_38 = write_block_with_offset_check(param_1,uVar1,uVar3,(int *)&frame_.pbStack_30,(uint32_t *)*piVar6,
                               (uint *)piVar6[1]);
      for (; frame_.uStack_34 < uVar3; uVar3 = uVar3 - frame_.uStack_34) {
      }
      uVar1 = uVar3 - 1;
    }
    if (frame_.iStack_38 != 0) {
      if (frame_.iStack_38 != -2) {
        return frame_.iStack_38;
      }
code_r0x1053a2ae:
      if (frame_.uStack_44 == 0) {
        if (frame_.uStack_3c == 0) {
          frame_.uStack_3c = uVar4;
        }
        if ((param_2 == 0) &&
           (frame_.uStack_40 + ((*(int *)((int)param_1 + 0x1c) + 1) - uVar4) < param_3[2])) {
          return -0x32a;
        }
        frame_.uStack_44 = frame_.uStack_3c;
        if (0x10001 < param_3[2] + frame_.uStack_3c) {
          return -0x1c;
        }
      }
      *param_3 = param_2;
      param_3[1] = frame_.uStack_44;
      return 0;
    }
    if (0x10000 < uVar4) {
      return -0x38f;
    }
    frame_.pbStack_30 = frame_.pbStack_30 + uVar1 * 0x20;
    uVar1 = frame_.uStack_34 - uVar1;
LAB_1053a07c:
    do {
      if (*frame_.pbStack_30 != 0xe5) {
        if (*frame_.pbStack_30 == 0) goto code_r0x1053a2ae;
        if (((frame_.uStack_44 == 0) && (frame_.uStack_3c != 0)) && (param_3[2] <= frame_.uStack_40)) {
          frame_.uStack_44 = frame_.uStack_3c;
        }
        frame_.uStack_3c = 0;
        frame_.uStack_40 = 0;
        if (frame_.pbStack_30[0xb] == 0xf) {
          if ((*frame_.pbStack_30 & 0x40) == 0) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          uVar5 = (*frame_.pbStack_30 & 0xffffffbf) + 1;
          if (0x15 < uVar5) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          if (uVar1 < uVar5) {
            frame_.uStack_50 = frame_.uStack_2c;
            frame_.uStack_4c = uVar3;
            frame_.uStack_48 = uVar5;
            frame_.iStack_38 = dispatch_param2_command((int)param_1,(int *)&frame_.uStack_50,frame_.abStack_2f0);
            if (frame_.iStack_38 != 0) {
              return frame_.iStack_38;
            }
            iVar2 = validate_block_sequence(frame_.abStack_2f0,uVar5,&frame_.uStack_28);
            if (iVar2 != 0) {
              uVar4 = uVar4 + frame_.uStack_28;
              uVar3 = uVar3 + frame_.uStack_28;
              break;
            }
            iVar2 = match_lens_fw_info_fields(param_3,frame_.abStack_2f0,uVar5);
            if (iVar2 == -1) {
              uVar4 = uVar4 + uVar5;
              uVar3 = uVar3 + uVar5;
              break;
            }
            swap_lens_info_fields(frame_.abStack_2f0,uVar5,param_3);
          }
          else {
            frame_.iStack_38 = validate_block_sequence(frame_.pbStack_30,uVar5,&frame_.uStack_28);
            if (frame_.iStack_38 != 0) {
              uVar4 = uVar4 + frame_.uStack_28;
              uVar3 = uVar3 + frame_.uStack_28;
              if (uVar1 <= frame_.uStack_28) break;
              uVar1 = uVar1 - frame_.uStack_28;
              frame_.pbStack_30 = frame_.pbStack_30 + frame_.uStack_28 * 0x20;
              goto LAB_1053a07c;
            }
            iVar2 = match_lens_fw_info_fields(param_3,frame_.pbStack_30,uVar5);
            if (iVar2 == -1) {
              uVar4 = uVar4 + uVar5;
              uVar3 = uVar3 + uVar5;
              if (uVar1 <= uVar5) break;
              uVar1 = uVar1 - uVar5;
              frame_.pbStack_30 = frame_.pbStack_30 + uVar5 * 0x20;
              goto LAB_1053a07c;
            }
            swap_lens_info_fields(frame_.pbStack_30,uVar5,param_3);
          }
        }
        else {
          if ((frame_.pbStack_30[0xb] & 8) != 0) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          uVar5 = 1;
          iVar2 = match_lens_fw_info_fields(param_3,frame_.pbStack_30,1);
          if (iVar2 == -1) {
            uVar4 = uVar4 + 1;
            uVar3 = uVar3 + 1;
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          swap_lens_info_fields(frame_.pbStack_30,1,param_3);
        }
        *param_3 = param_2;
        param_3[1] = uVar4;
        param_3[2] = uVar5;
        return -0x11;
      }
      if (frame_.uStack_3c == 0) {
        frame_.uStack_3c = uVar4;
      }
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 + 1;
      frame_.uStack_40 = frame_.uStack_40 + 1;
      uVar1 = uVar1 - 1;
      frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}

/* @k10d iterate_0x20_byte_records @ 0x1053a314
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 444 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_32_byte_record_stream_10539f74 0x10539f74)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x1053a4ac) overlaps instruction at (ram,0x1053a4aa)
    */

int iterate_0x20_byte_records(void *param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x2e0..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2e0[2];
    uint8_t auStack_2d8[672];
    uint uStack_38;
    uint uStack_34;
    uint uStack_30;
    uint uStack_2c;
    byte* pbStack_28;
    uint uStack_24;
    uint uStack_20;
    uint8_t tail_[4];
  } frame_;
  piVar6 = (int *)frame_.auStack_2e0;
  uVar5 = 3;
  frame_.uStack_24 = param_2;
  uVar4 = 3;
  do {
    uVar3 = frame_.uStack_24;
    if (param_2 == 0) {
      return -999;
    }
    *piVar6 = (int)&frame_.uStack_2c;
    piVar6[1] = (int)&frame_.uStack_24;
    iVar1 = write_block_with_offset_check(param_1,uVar3,uVar4,(int *)&frame_.pbStack_28,(uint32_t *)*piVar6,
                         (uint *)piVar6[1]);
    if (iVar1 != 0) {
      if (iVar1 == -2) {
        return 0;
      }
      return iVar1;
    }
    for (; frame_.uStack_2c < uVar4; uVar4 = uVar4 - frame_.uStack_2c) {
    }
    if (0x10000 < uVar5) {
      return -0x38f;
    }
    frame_.pbStack_28 = frame_.pbStack_28 + (uVar4 - 1) * 0x20;
    uVar3 = frame_.uStack_2c - (uVar4 - 1);
LAB_1053a3b6:
    do {
      if (*frame_.pbStack_28 != 0xe5) {
        if (*frame_.pbStack_28 == 0) {
          return 0;
        }
        if (frame_.pbStack_28[0xb] == 0xf) {
          if ((*frame_.pbStack_28 & 0x40) == 0) {
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + 1;
            if (uVar3 < 2) break;
            uVar3 = uVar3 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_1053a3b6;
          }
          uVar2 = (*frame_.pbStack_28 & 0xffffffbf) + 1;
          if (0x15 < uVar2) {
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + 1;
            if (uVar3 < 2) break;
            uVar3 = uVar3 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_1053a3b6;
          }
          if (uVar3 < uVar2) {
            frame_.uStack_38 = frame_.uStack_24;
            frame_.uStack_34 = uVar4;
            frame_.uStack_30 = uVar2;
            iVar1 = dispatch_param2_command((int)param_1,(int *)&frame_.uStack_38,frame_.auStack_2d8);
            if (iVar1 != 0) {
              return iVar1;
            }
            iVar1 = validate_block_sequence(frame_.auStack_2d8,frame_.uStack_30,&frame_.uStack_20);
            if (iVar1 != 0) {
              uVar5 = uVar5 + frame_.uStack_20;
              uVar4 = uVar4 + frame_.uStack_20;
              break;
            }
          }
          else {
            iVar1 = validate_block_sequence(frame_.pbStack_28,uVar2,&frame_.uStack_20);
            if (iVar1 != 0) {
              uVar5 = uVar5 + frame_.uStack_20;
              uVar4 = uVar4 + frame_.uStack_20;
              if (uVar3 <= frame_.uStack_20) break;
              uVar3 = uVar3 - frame_.uStack_20;
              frame_.pbStack_28 = frame_.pbStack_28 + frame_.uStack_20 * 0x20;
              goto LAB_1053a3b6;
            }
          }
        }
        else if ((frame_.pbStack_28[0xb] & 8) != 0) {
          uVar5 = uVar5 + 1;
          if (uVar3 < 2) {
            uVar4 = uVar4 + 1;
            break;
          }
          uVar4 = uVar4 + 1;
          uVar3 = uVar3 - 1;
          frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
          goto LAB_1053a3b6;
        }
        return -0x27;
      }
      uVar5 = uVar5 + 1;
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 - 1;
      frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
    } while (uVar3 != 0);
  } while( true );
}

/* @k10d scan_record_array_for_marker @ 0x1053a4d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1053a634) overlaps instruction at (ram,0x1053a632)
    */

int scan_record_array_for_marker(void *param_1,uint32_t *param_2,void *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  /* stock frame offsets 0x2e0..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2e0[2];
    char acStack_2d8[672];
    uint uStack_38;
    int iStack_34;
    uint auStack_30[2];
    char* pcStack_28;
  } frame_;
  piVar6 = (int *)frame_.auStack_2e0;
  uVar4 = 0;
  iVar5 = 0;
  frame_.uStack_38 = 0;
  uVar3 = 1;
  frame_.auStack_30[1] = *(uint *)((int)param_1 + 0x28);
  uVar2 = 1;
LAB_1053a4ec:
  do {
    uVar1 = frame_.auStack_30[1];
    if (*(int *)((int)param_1 + 0x28) == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      frame_.pcStack_28 = frame_.acStack_2d8;
      frame_.iStack_34 = validate_and_dispatch_lens_write(param_1, uVar3, (uint32_t *)&frame_.pcStack_28, &frame_.auStack_30[0]);
      uVar1 = compute_modulo_10544c28(uVar3 - 1,frame_.auStack_30[0]);
    }
    else {
      *piVar6 = (int)&frame_.auStack_30[0];
      piVar6[1] = (int)&frame_.auStack_30[1];
      frame_.iStack_34 = write_block_with_offset_check(param_1,uVar1,uVar2,(int *)&frame_.pcStack_28,(uint32_t *)*piVar6,
                               (uint *)piVar6[1]);
      for (; frame_.auStack_30[0] < uVar2; uVar2 = uVar2 - frame_.auStack_30[0]) {
      }
      uVar1 = uVar2 - 1;
    }
    if (frame_.iStack_34 != 0) {
      if (frame_.iStack_34 != -2) {
        return frame_.iStack_34;
      }
LAB_1053a646:
      if (frame_.uStack_38 == 0) {
        frame_.uStack_38 = uVar4;
        if (uVar4 == 0) {
          frame_.uStack_38 = uVar3;
        }
        if ((*(int *)((int)param_1 + 0x28) == 0) &&
           (iVar5 + ((*(int *)((int)param_1 + 0x1c) + 1) - uVar3) == 0)) {
          return -0x32a;
        }
        if (0x10000 < frame_.uStack_38) {
          return -0x1c;
        }
      }
      *param_2 = *(uint32_t *)((int)param_1 + 0x28);
      param_2[1] = frame_.uStack_38;
      param_2[2] = 1;
      fill_byte_array(param_3,0x20,0xb);
      *(uint8_t *)((int)param_3 + 0xb) = 0;
      return -2;
    }
    if (0x10000 < uVar3) {
      return -0x38f;
    }
    frame_.pcStack_28 = frame_.pcStack_28 + uVar1 * 0x20;
    uVar1 = frame_.auStack_30[0] - uVar1;
    do {
      for (; *frame_.pcStack_28 != 0xe5; frame_.pcStack_28 = frame_.pcStack_28 + 0x20) {
        if (*frame_.pcStack_28 == '\0') goto LAB_1053a646;
        if (((frame_.uStack_38 == 0) && (uVar4 != 0)) && (iVar5 != 0)) {
          frame_.uStack_38 = uVar4;
        }
        iVar5 = 0;
        uVar4 = 0;
        if (frame_.pcStack_28[0xb] == '\b') {
          *param_2 = *(uint32_t *)((int)param_1 + 0x28);
          param_2[1] = uVar3;
          param_2[2] = 1;
          memcpy_bytes(param_3,frame_.pcStack_28,0xb);
          *(uint8_t *)((int)param_3 + 0xb) = 0;
          return 0;
        }
        uVar3 = uVar3 + 1;
        if (uVar1 < 2) {
          uVar2 = uVar2 + 1;
          goto LAB_1053a4ec;
        }
        uVar2 = uVar2 + 1;
        uVar1 = uVar1 - 1;
      }
      if (uVar4 == 0) {
        uVar4 = uVar3;
      }
      uVar3 = uVar3 + 1;
      uVar2 = uVar2 + 1;
      iVar5 = iVar5 + 1;
      uVar1 = uVar1 - 1;
      frame_.pcStack_28 = frame_.pcStack_28 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}

/* @k10d build_lens_fw_update_packet @ 0x1053a6e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 170 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after compute_byte_checksum 0x1053a6be)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "sdfs_driver.h"
int build_lens_fw_update_packet(void *param_1,int *param_2,void *param_3)

{
  /* stock frame offsets 0x5c..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[11];
    uint8_t uStack_51;
    uint8_t pad_0_[2];
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint8_t pad_1_[2];
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint8_t pad_2_[6];
    int iStack_3c;
    int iStack_38;
    uint8_t pad_3_[4];
    uint uStack_30;
    int iStack_2c;
    uint8_t tail_[16];
  } frame_;
  fill_byte_array(frame_.auStack_5c,0,0x20);
  memcpy_bytes(frame_.auStack_5c,param_3,0xb);
  frame_.uStack_51 = 8;
  fatfs_get_rtc_timestamp((uint32_t)&frame_.iStack_3c);
  frame_.uStack_4c = (uint16_t)(((frame_.uStack_30 | (frame_.iStack_2c + 1) * 0x20) & 0xff) << 8);
  frame_.uStack_4e = (uint16_t)(((frame_.iStack_3c / 2 | frame_.iStack_38 << 5) & 0xffU) << 8);
  frame_.uStack_4a = frame_.uStack_4c;
  frame_.uStack_46 = frame_.uStack_4e;
  frame_.uStack_44 = frame_.uStack_4c;
  return write_data_block_to_buffer(param_1,param_2,frame_.auStack_5c);
}

/* @k10d validate_block_sequence @ 0x1053a78c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Checks a sequence of 0x20-byte blocks for termination markers, status flags, and
 *   checksums.
 * summary:
 *   Iterates through param_2 blocks of 0x20 bytes starting at param_1. For each block, it
 *   checks for termination markers (0xe5 or 0x00), verifies a status byte at offset 0xb,
 *   compares a checksum byte at offset 0xd against a value computed by
 *   compute_byte_checksum, and checks a flag at offset 0x1a. Returns 0 on success or a
 *   negative error code with the failing index in param_3.
 * @end */
#include "runtime_lib_ops.h"

uint32_t __attribute__((noinline, noipa)) validate_block_sequence(void *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  if (param_2 < 2) {
    if (*(char *)((int)param_1 + 0xb) == '\x0f') {
      *param_3 = 1;
      return 0xfffffe6e;
    }
  }
  else {
    uVar1 = rt_compute_byte_checksum((char *)((int)param_1 + (param_2 - 1) * 0x20));
    uVar3 = 0;
    iVar2 = 0;
    uVar4 = param_2;
    while (uVar4 = uVar4 - 1, uVar3 < param_2 - 1) {
      if ((*(char *)(iVar2 + (int)param_1) == 0xe5) || (*(char *)(iVar2 + (int)param_1) == '\0')) {
        *param_3 = uVar3;
        return 0xfffffe70;
      }
      if (*(char *)((int)param_1 + iVar2 + 0xb) != '\x0f') {
        *param_3 = uVar3;
        return 0xfffffe6e;
      }
      if ((*(byte *)(iVar2 + (int)param_1) & 0xffffffbf) != uVar4) {
        *param_3 = uVar3 + 1;
        return 0xfffffe6e;
      }
      if (uVar1 != *(byte *)((int)param_1 + iVar2 + 0xd)) {
        *param_3 = uVar3 + 1;
        return 0xfffffe6e;
      }
      uVar3 = uVar3 + 1;
      if (*(short *)((int)param_1 + iVar2 + 0x1a) != 0) {
        *param_3 = uVar3;
        return 0xfffffe6e;
      }
      iVar2 = iVar2 + 0x20;
    }
    if ((*(char *)((param_2 - 1) * 0x20 + (int)param_1) == 0xe5) ||
       (*(char *)((param_2 - 1) * 0x20 + (int)param_1) == '\0')) {
      *param_3 = param_2 - 1;
      return 0xfffffe70;
    }
    if ((*(byte *)((int)param_1 + (param_2 - 1) * 0x20 + 0xb) & 8) != 0) {
      *param_3 = param_2;
      return 0xfffffe6e;
    }
  }
  return 0;
}

/* @k10d build_lens_update_packet_1053a8a4 @ 0x1053a8a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Populates a 0x20-byte lens firmware update packet with byte-swapped parameters and
 *   flags.
 * summary:
 *   Calculates the destination packet address within an array pointed to by param_2 using
 *   an index from param_1. Calls format_lens_fw_info_line to initialize the packet header,
 *   then copies and byte-swaps various 16-bit and 32-bit fields from the source structure
 *   (param_1) into the packet. Sets specific flag bits (0x08 and 0x10) in the packet's
 *   status byte based on bits 0 and 1 of a control word in the source structure.
 * @end */
#include "path_str_utils.h"

void build_lens_update_packet_1053a8a4(int param_1,void *param_2)

{
  uint uVar1;
  void *pvVar2;
  
  pvVar2 = (void *)((int)param_2 + (*(int *)(param_1 + 8) + -1) * 0x20);
  format_lens_fw_info_line((char *)(param_1 + 0x28),(int)(param_1 + 0x24),(uint8_t *)(pvVar2));
  *(uint8_t *)((int)pvVar2 + 0xb) = *(uint8_t *)(param_1 + 0x1f);
  *(uint8_t *)((int)pvVar2 + 0xc) = 0;
  if ((*(uint *)(param_1 + 0x20) & 1) != 0) {
    *(byte *)((int)pvVar2 + 0xc) = *(byte *)((int)pvVar2 + 0xc) | 8;
  }
  if ((*(uint *)(param_1 + 0x20) & 2) != 0) {
    *(byte *)((int)pvVar2 + 0xc) = *(byte *)((int)pvVar2 + 0xc) | 0x10;
  }
  *(ushort *)((int)pvVar2 + 0x18) =
       *(ushort *)(param_1 + 0x14) << 8 | *(ushort *)(param_1 + 0x14) >> 8;
  *(ushort *)((int)pvVar2 + 0x16) =
       *(ushort *)(param_1 + 0x16) << 8 | *(ushort *)(param_1 + 0x16) >> 8;
  *(ushort *)((int)pvVar2 + 0x10) =
       *(ushort *)(param_1 + 0x18) << 8 | *(ushort *)(param_1 + 0x18) >> 8;
  *(ushort *)((int)pvVar2 + 0xe) =
       *(ushort *)(param_1 + 0x1a) << 8 | *(ushort *)(param_1 + 0x1a) >> 8;
  *(uint8_t *)((int)pvVar2 + 0xd) = *(uint8_t *)(param_1 + 0x1e);
  *(ushort *)((int)pvVar2 + 0x12) =
       *(ushort *)(param_1 + 0x1c) << 8 | *(ushort *)(param_1 + 0x1c) >> 8;
  uVar1 = *(uint *)(param_1 + 0x10);
  *(uint *)((int)pvVar2 + 0x1c) =
       uVar1 << 0x18 | (uVar1 & 0xff0000) >> 8 | uVar1 >> 0x18 | (uVar1 & 0xff00) << 8;
  uVar1 = *(uint *)(param_1 + 0xc) & 0xffff;
  *(ushort *)((int)pvVar2 + 0x1a) = (ushort)(uVar1 << 8) | (ushort)(uVar1 >> 8);
  *(ushort *)((int)pvVar2 + 0x14) =
       (ushort)((*(uint *)(param_1 + 0xc) >> 0x10) << 8) |
       (ushort)(byte)(*(uint *)(param_1 + 0xc) >> 0x18);
  return;
}

/* @k10d swap_lens_info_fields @ 0x1053a9b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Copies and byte-swaps fields from a lens data record into a destination structure.
 * summary:
 *   The function indexes into an array of 0x20-byte records using param_2, then copies
 *   specific fields to param_3. It performs byte-swapping on 16-bit and 32-bit values,
 *   indicating a conversion between big-endian (FR60Lite) and little-endian (lens) formats.
 *   It also decodes a status byte at offset 0xc to set flags in the destination. The module
 *   context 'lens_firmware_update' and the byte-swapping behavior strongly suggest this is
 *   preparing lens data for communication with the lens CPU.
 * @end */
#include "path_str_utils.h"

void __attribute__((noinline, noipa)) swap_lens_info_fields(void *param_1,uint param_2,void *param_3)

{
  void *pvVar1;
  
  *(uint *)((int)param_3 + 8) = param_2;
  pvVar1 = (void *)((int)param_1 + (param_2 - 1) * 0x20);
  *(uint *)((int)param_3 + 0xc) =
       ((*(ushort *)((int)pvVar1 + 0x14) & 0xff) << 8 |
       (int)(uint)*(ushort *)((int)pvVar1 + 0x14) >> 8) << 0x10 |
       (*(ushort *)((int)pvVar1 + 0x1a) & 0xff) << 8 |
       (int)(uint)*(ushort *)((int)pvVar1 + 0x1a) >> 8;
  *(uint *)((int)param_3 + 0x10) =
       (*(uint *)((int)pvVar1 + 0x1c) & 0xff0000) >> 8 | *(uint *)((int)pvVar1 + 0x1c) >> 0x18 |
       (*(uint *)((int)pvVar1 + 0x1c) & 0xff00) << 8 | *(int *)((int)pvVar1 + 0x1c) << 0x18;
  *(ushort *)((int)param_3 + 0x14) =
       *(short *)((int)pvVar1 + 0x18) << 8 | *(ushort *)((int)pvVar1 + 0x18) >> 8;
  *(ushort *)((int)param_3 + 0x16) =
       *(short *)((int)pvVar1 + 0x16) << 8 | *(ushort *)((int)pvVar1 + 0x16) >> 8;
  *(ushort *)((int)param_3 + 0x18) =
       *(short *)((int)pvVar1 + 0x10) << 8 | *(ushort *)((int)pvVar1 + 0x10) >> 8;
  *(ushort *)((int)param_3 + 0x1a) =
       *(short *)((int)pvVar1 + 0xe) << 8 | *(ushort *)((int)pvVar1 + 0xe) >> 8;
  *(ushort *)((int)param_3 + 0x1c) =
       *(short *)((int)pvVar1 + 0x12) << 8 | *(ushort *)((int)pvVar1 + 0x12) >> 8;
  *(uint8_t *)((int)param_3 + 0x1e) = *(uint8_t *)((int)pvVar1 + 0xd);
  *(uint8_t *)((int)param_3 + 0x1f) = *(uint8_t *)((int)pvVar1 + 0xb);
  if (*(int *)((int)param_3 + 0x20) == 0xff) {
    if ((*(byte *)((int)pvVar1 + 0xc) & 0x18) == 0) {
      if (param_2 < 2) {
        *(uint32_t *)((int)param_3 + 0x20) = 0;
      }
      else {
        *(uint32_t *)((int)param_3 + 0x20) = 0x10;
      }
    }
    else {
      *(uint32_t *)((int)param_3 + 0x20) = 0;
      if ((*(byte *)((int)pvVar1 + 0xc) & 8) != 0) {
        *(uint32_t *)((int)param_3 + 0x20) = 1;
      }
      if ((*(byte *)((int)pvVar1 + 0xc) & 0x10) != 0) {
        *(uint *)((int)param_3 + 0x20) = *(uint *)((int)param_3 + 0x20) | 2;
      }
    }
  }
  copy_lens_fw_field((int)pvVar1,(char *)((int)param_3 + 0x28));
  copy_three_char_field((int)pvVar1,(int)param_3 + 0x24);
  return;
}

/* @k10d extract_lens_fw_header_fields @ 0x1053ab02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 158 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after swap_lens_info_fields 0x1053a9b6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "runtime_lib_ops.h"
void __attribute__((noinline, noipa)) extract_lens_fw_header_fields(int param_1,int param_2,void *param_3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(param_1 + (param_2 + -1) * 0x20);
  *(ushort *)((int)param_3 + 0x20e) =
       CONCAT11(*(uint8_t *)((int)pvVar1 + 0x19),*(uint8_t *)((int)pvVar1 + 0x18));
  *(ushort *)((int)param_3 + 0x210) =
       CONCAT11(*(uint8_t *)((int)pvVar1 + 0x17),*(uint8_t *)((int)pvVar1 + 0x16));
  *(uint *)((int)param_3 + 0x214) =
       CONCAT13(*(uint8_t *)((int)pvVar1 + 0x1f),
                CONCAT12(*(uint8_t *)((int)pvVar1 + 0x1e),
                         CONCAT11(*(uint8_t *)((int)pvVar1 + 0x1d),
                                  *(uint8_t *)((int)pvVar1 + 0x1c))));
  *(uint8_t *)((int)param_3 + 0x20d) = *(uint8_t *)((int)pvVar1 + 0xb);
  rt_append_dot_to_buffer(pvVar1,(void *)((int)param_3 + 0x200));
  memcpy_bytes(param_3,(void *)((int)param_3 + 0x200),0xd);
  return;
}

/* @k10d init_buffer_with_0xe5_padding @ 0x1053aba0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes a local buffer with 0xe5 padding in 0x20-byte chunks based on a count from
 *   param_2.
 * summary:
 *   Calls dispatch_param2_command to set up a local buffer, then validate_block_sequence to
 *   process it based on a count from param_2. It fills the buffer with 0xe5 bytes in
 *   0x20-byte chunks and finally calls write_data_block_to_buffer. Returns 0 on success or
 *   -0x38f on failure.
 * @end */

int __attribute__((noinline, noipa)) init_buffer_with_0xe5_padding(void *param_1,void *param_2)

{
  int iVar1;
  uint uVar2;
  uint8_t local_2b4 [672];
  uint uStack_14;
  
  iVar1 = dispatch_param2_command((int)param_1,param_2,local_2b4);
  if (iVar1 == 0) {
    iVar1 = validate_block_sequence(local_2b4,*(uint *)((int)param_2 + 8),&uStack_14);
    if (iVar1 == 0) {
      iVar1 = 0;
      for (uVar2 = 0; uVar2 < *(uint *)((int)param_2 + 8); uVar2 = uVar2 + 1) {
        local_2b4[iVar1] = 0xe5;
        iVar1 = iVar1 + 0x20;
      }
      iVar1 = write_data_block_to_buffer(param_1,param_2,local_2b4);
    }
    else {
      iVar1 = -0x38f;
    }
  }
  return iVar1;
}
