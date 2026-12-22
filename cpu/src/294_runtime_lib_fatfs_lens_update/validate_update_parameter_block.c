/* @k10d validate_update_parameter_block @ 0x10537d08
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates a parameter block and populates a configuration structure with derived size
 *   and offset fields.
 * summary:
 *   Calls write_buffer_via_virtual_method to extract fields into a local buffer, then
 *   checks for a 'U' magic signature and version constraints. It performs arithmetic on
 *   extracted parameters using unsigned_divide for alignment or size calculations,
 *   populating the structure at param_1 with validated values. Returns 0 on success or
 *   negative error codes (e.g., -0x38e) if validation fails.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_lib_ops.h"

/* WARNING: Instruction at (ram,0x10537f50) overlaps instruction at (ram,0x10537f4e)
    */

int validate_update_parameter_block(uint8_t *cfg)

{
  uint32_t uVar1;
  int status;
  uint entry_count;
  uint block_count;
  uint total_size;
  /* the boot sector, read whole (stock: 512 bytes at r14-0x214); its BPB fields by offset */
  uint8_t sec[512];
  uint computed_offset;
  uint aligned_size;
  int out_val;

  status = write_buffer_via_virtual_method(cfg, 0, 1, sec, &out_val);
  if (status == 0) {
    if ((sec[0x1fe] == 'U') && (sec[0x1ff] == 0xaa)) {
      if ((sec[0x15] == 0xf0) || (0xf7 < sec[0x15])) {
        *(uint *)(cfg + 0xc) = (uint)CONCAT11(sec[0x0c], sec[0x0b]);
        if (CONCAT11(sec[0x0c], sec[0x0b]) == 0x200) {
          entry_count = (uint)sec[0x0d];
          *(uint *)(cfg + 0x14) = entry_count;
          if (((entry_count == 0) || (0x80 < entry_count)) ||
              (entry_count = rt_log2_of_power_of_two(entry_count), (int)entry_count < 0)) {
            status = -0x38e;
          }
          else {
            *(int *)(cfg + 0x10) = *(int *)(cfg + 0xc) * *(int *)(cfg + 0x14);
            *(uint *)(cfg + 0x18) =
                (uint)(*(int *)(cfg + 0xc) * *(int *)(cfg + 0x14)) >> 5;
            *(uint *)(cfg + 0x30) = (uint)CONCAT11(sec[0x0f], sec[0x0e]);
            if (CONCAT11(sec[0x0f], sec[0x0e]) == 0) {
              status = -0x38e;
            }
            else {
              *(uint *)(cfg + 0x24) = (uint)sec[0x10];
              if (sec[0x10] == 0) {
                status = -0x38e;
              }
              else {
                *(uint *)(cfg + 0x1c) = (uint)CONCAT11(sec[0x12], sec[0x11]);
                aligned_size = unsigned_divide(
                    ((uint)CONCAT11(sec[0x12], sec[0x11]) * 0x20 +
                     *(uint *)(cfg + 0xc)) - 1,
                    *(uint *)(cfg + 0xc));
                *(uint *)(cfg + 0x20) = (uint)CONCAT11(sec[0x14], sec[0x13]);
                if ((CONCAT11(sec[0x14], sec[0x13]) == 0) &&
                    (status = CONCAT13(sec[0x23],
                        CONCAT12(sec[0x22], CONCAT11(sec[0x21], sec[0x20]))),
                     *(int *)(cfg + 0x20) = status, status == 0)) {
                  status = -0x38e;
                }
                else {
                  entry_count = (uint)CONCAT11(sec[0x17], sec[0x16]);
                  if (entry_count == 0) {
                    status = CONCAT13(sec[0x27],
                        CONCAT12(sec[0x26], CONCAT11(sec[0x25], sec[0x24])));
                    *(int *)(cfg + 0x3c) = status;
                    if (status == 0) {
                      return -0x38e;
                    }
                  }
                  else {
                    *(uint *)(cfg + 0x3c) = entry_count;
                  }
                  total_size = *(uint *)(cfg + 0x20);
                  computed_offset = *(int *)(cfg + 0x30) +
                                    *(int *)(cfg + 0x3c) * *(int *)(cfg + 0x24) +
                                    aligned_size;
                  if (computed_offset < total_size) {
                    block_count = unsigned_divide(total_size - computed_offset,
                                                  *(uint *)(cfg + 0x14));
                    if (block_count < 0xfff5) {
                      if (entry_count == 0) {
                        return -0x38e;
                      }
                      if (block_count < 0xff5) {
                        if (0x40000 < total_size) {
                          return -0x38e;
                        }
                        *(uint32_t *)(cfg + 0x44) = 1;
                        *(uint32_t *)(cfg + 0x48) = 1;
                        entry_count = unsigned_divide(
                            *(int *)(cfg + 0x3c) * *(int *)(cfg + 0xc) * 2, 3);
                        *(uint *)(cfg + 0x4c) = entry_count;
                        *(uint32_t *)(cfg + 0x50) = 0xff7;
                        *(uint32_t *)(cfg + 0x54) = 0xfff;
                        entry_count = unsigned_divide(
                            (((block_count + 2) * 3 >> 1) + *(uint *)(cfg + 0xc)) - 1,
                            *(uint *)(cfg + 0xc));
                      }
                      else {
                        if (0x400000 < total_size) {
                          return -0x38e;
                        }
                        if (total_size < 0x10000) {
                          uVar1 = 4;
                        }
                        else {
                          uVar1 = 6;
                        }
                        *(uint32_t *)(cfg + 0x44) = uVar1;
                        *(uint32_t *)(cfg + 0x48) = 2;
                        *(uint *)(cfg + 0x4c) =
                            (uint)(*(int *)(cfg + 0x3c) * *(int *)(cfg + 0xc)) >> 1;
                        *(uint32_t *)(cfg + 0x50) = 0xfff7;
                        *(uint32_t *)(cfg + 0x54) = 0xffff;
                        entry_count = unsigned_divide(
                            ((block_count + 2) * 2 + *(uint *)(cfg + 0xc)) - 1,
                            *(uint *)(cfg + 0xc));
                      }
                      *(uint32_t *)(cfg + 0x28) = 0;
                      *(int *)(cfg + 0x34) =
                          *(int *)(cfg + 0x3c) * *(int *)(cfg + 0x24) +
                          *(int *)(cfg + 0x30);
                      *(uint32_t *)(cfg + 0x40) = 0;
                      *(uint32_t *)(cfg + 0x2c) = 0;
                    }
                    else {
                      if (entry_count != 0) {
                        return -0x38e;
                      }
                      *(uint32_t *)(cfg + 0x44) = 0xb;
                      *(uint32_t *)(cfg + 0x48) = 4;
                      *(uint *)(cfg + 0x4c) =
                          (uint)(*(int *)(cfg + 0x3c) * *(int *)(cfg + 0xc)) >> 2;
                      *(uint32_t *)(cfg + 0x50) = 0xffffff7;
                      *(uint32_t *)(cfg + 0x54) = 0xfffffff;
                      entry_count = unsigned_divide(
                          ((block_count + 2) * 4 + *(uint *)(cfg + 0xc)) - 1,
                          *(uint *)(cfg + 0xc));
                      total_size = CONCAT13(sec[0x2f],
                          CONCAT12(sec[0x2e], CONCAT11(sec[0x2d], sec[0x2c])));
                      *(uint *)(cfg + 0x28) = total_size;
                      if ((total_size < 2) || (*(uint *)(cfg + 0x4c) < total_size)) {
                        return -0x38e;
                      }
                      *(uint32_t *)(cfg + 0x34) = 0;
                      if ((sec[0x28] & 0x8f) != 0) {          /* BPB_ExtFlags32 */
                        return -0x321;
                      }
                      *(uint *)(cfg + 0x40) = (uint)CONCAT11(sec[0x2b], sec[0x2a]);   /* BPB_FSVer32 */
                      *(uint *)(cfg + 0x2c) = (uint)CONCAT11(sec[0x31], sec[0x30]);
                      if (CONCAT11(sec[0x31], sec[0x30]) == 0) {
                        return -0x38e;
                      }
                    }
                    if (*(uint *)(cfg + 0x1c) == 0) {
                      if ((*(int *)(cfg + 0x48) == 1) || (*(int *)(cfg + 0x48) == 2)) {
                        return -0x38e;
                      }
                    }
                    else {
                      if (*(int *)(cfg + 0x48) == 4) {
                        return -0x38e;
                      }
                      if ((*(uint *)(cfg + 0x1c) & 0xf) != 0) {
                        *cfg = 0x11;
                      }
                    }
                    *(uint *)(cfg + 0x38) = computed_offset;
                    if (block_count + 2 < *(uint *)(cfg + 0x4c)) {
                      *(uint *)(cfg + 0x4c) = block_count + 2;
                    }
                    if (*(uint *)(cfg + 0x3c) != entry_count) {
                      *cfg = 0x11;
                    }
                    status = 0;
                  }
                  else {
                    status = -0x38e;
                  }
                }
              }
            }
          }
        }
        else {
          status = -0x38e;
        }
      }
      else {
        status = -0x38e;
      }
    }
    else {
      status = -0x38e;
    }
  }
  return status;
}
