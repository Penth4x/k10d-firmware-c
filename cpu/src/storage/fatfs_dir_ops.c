/* FatfsDirOps (20 FATFS path-resolution / directory-entry / cluster-chain helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_dir_ops.h"
#include "fatfs_dirent_ops.h"

/* @k10d process_buffered_data_block @ 0x1053ac22
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Conditionally prepares and processes a data block based on a count field, then updates
 *   state and completes the operation.
 * summary:
 *   Checks if the count at offset 8 of param_2 is greater than 1. If so, it calls
 *   dispatch_param2_command to prepare data into a local buffer and validate_block_sequence
 *   to process that buffer, returning an error code (-0x38f) on failure. It then calls
 *   build_lens_update_packet_1053a8a4 to update the state of param_2 with the buffer
 *   contents and finally calls write_data_block_to_buffer to complete the operation,
 *   returning its result. The module context suggests this is part of a firmware update
 *   process, but the function itself performs generic data block processing.
 * @end */

int process_buffered_data_block(void *param_1,void *param_2)

{
  int iVar1;
  /* stock frame offsets 0x2bc..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2bc[672];
    uint uStack_1c;
  } frame_;
  if (1 < *(uint *)((int)param_2 + 8)) {
    iVar1 = dispatch_param2_command((int)param_1,param_2,frame_.auStack_2bc);
    if (iVar1 != 0) {
      return iVar1;
    }
    iVar1 = validate_block_sequence(frame_.auStack_2bc,*(uint *)((int)param_2 + 8),&frame_.uStack_1c);
    if (iVar1 != 0) {
      return -0x38f;
    }
  }
  build_lens_update_packet_1053a8a4((int)param_2,frame_.auStack_2bc);
  iVar1 = write_data_block_to_buffer(param_1,param_2,frame_.auStack_2bc);
  return iVar1;
}

/* @k10d validate_and_swap_block_fields @ 0x1053ac8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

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

/* @k10d send_two_word_command_pair @ 0x1053ad94
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Sends a 3-element command array and a byte-swapped 32-bit value via two sequential
 *   helper calls.
 * summary:
 *   The function constructs a 3-element array [param_2, 2, 1] and passes it to
 *   dispatch_param2_command. If that call succeeds (returns 0), it byte-swaps the 32-bit
 *   param_3 into two 16-bit stack variables and calls write_data_block_to_buffer with the
 *   same array. The callees are unnamed, so the specific protocol role is not determinable
 *   from this function alone.
 * @end */

int send_two_word_command_pair(void *param_1,int param_2,uint param_3)

{
  int iVar1;
  /* stock frame offsets 0x44..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_44[20];
    ushort uStack_30;
    uint8_t pad_0_[4];
    ushort uStack_2a;
    uint8_t pad_1_[4];
    int aiStack_24[3];
  } frame_;
  frame_.aiStack_24[1] = 2;
  frame_.aiStack_24[2] = 1;
  frame_.aiStack_24[0] = param_2;
  iVar1 = dispatch_param2_command((int)param_1,frame_.aiStack_24,frame_.auStack_44);
  if (iVar1 == 0) {
    frame_.uStack_2a = (ushort)((param_3 & 0xffff) << 8) | (ushort)((param_3 & 0xffff) >> 8);
    frame_.uStack_30 = (ushort)(byte)(param_3 >> 0x18) | (ushort)((param_3 >> 0x10) << 8);
    iVar1 = write_data_block_to_buffer(param_1,frame_.aiStack_24,frame_.auStack_44);
  }
  return iVar1;
}

/* @k10d resolve_file_path_and_read @ 0x1053adfc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Resolves a file path against a directory structure and reads the file contents into an
 *   output buffer.
 * summary:
 *   The function parses the input path (param_2), handling root directories and stripping
 *   trailing dots/spaces. It uses parse_delimited_token to resolve the file and
 *   allocate_lens_update_slot to access a directory structure. It then calls
 *   init_lens_update_context_1053b0ae to read file data into param_4 and
 *   process_0x20_byte_records to process the loaded data. The module context suggests this
 *   is part of a firmware loading sequence, but the function itself performs generic file
 *   path resolution and reading.
 * @end */
#include "fatfs_media_io.h"
#include "path_str_utils.h"

/* WARNING: Instruction at (ram,0x1053af30) overlaps instruction at (ram,0x1053af2e)
    */

int resolve_file_path_and_read(int param_1,char *param_2,int *param_3,int *param_4,int *param_5)

{
  bool bVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  /* Stock reserves a 0x4c4-byte frame (sub r15) and hands parse_delimited_token the pointer fp-0x2be: it writes
   * the path components BACKWARDS, below that pointer (stock 0x1053ae62..). A 675-byte local starting at the
   * pointer left no room below it: the components overwrote the locals beneath (the level counter), only the
   * file name was kept and the file was created in the card root. Keep stock's frame: local_2e3 = fp-0x2bf. */
  char frame_buf_[0x4c4];
  char *const local_2e3 = frame_buf_ + (0x4c4 - 0x2bf);
  int iStack_40;
  int *piStack_3c;
  int iStack_38;
  uint32_t auStack_34[4];
  
  *(uint8_t *)(param_4 + 9) = 0;
  if ((*param_2 == '\\') || (*param_2 == '/')) {
    piStack_3c = (int *)0x0;
  }
  else {
    iVar4 = allocate_lens_update_slot((int *)&auStack_34[3]);
    if (iVar4 != 0) {
      return iVar4;
    }
    piStack_3c = *(int **)((uint)*(ushort *)(param_1 + 10) * 8 + (*(int *)&auStack_34[3]) + 0xc);
  }
  piVar5 = piStack_3c;
  local_2e3[1] = 0;
  pcVar2 = (char *)parse_delimited_token(param_2,local_2e3 + 1,(int *)&auStack_34[0],(int *)&auStack_34[1]);
  if (auStack_34[0] != 0) {
    for (pcVar3 = local_2e3; *pcVar3 == '\0'; pcVar3 = pcVar3 + -1) {
    }
    while ((*pcVar3 == '.' || (*pcVar3 == ' '))) {
      *pcVar3 = '\0';
      if (pcVar3 == pcVar2) {
        return -0x208;
      }
      pcVar3 = pcVar3 + -1;
      if (*pcVar3 == '\0') {
        return -0x208;
      }
    }
  }
  do {
    if (piVar5 == (int *)0x0) {
LAB_1053afba:
      *param_3 = *(int *)(param_1 + 0x28);
      if (auStack_34[0] == 0) {
        *param_4 = *param_3;
        param_4[1] = 0;
        param_4[2] = 0;
        param_4[3] = *param_3;
        *(uint8_t *)((int)param_4 + 0x1f) = 0x10;
        param_4[4] = 0;
        *(uint16_t *)(param_4 + 5) = 0;
        *(uint16_t *)((int)param_4 + 0x16) = 0;
        *(uint16_t *)(param_4 + 6) = 0;
        *(uint16_t *)((int)param_4 + 0x1a) = 0;
        *(uint16_t *)(param_4 + 7) = 0;
        *(uint8_t *)((int)param_4 + 0x1e) = 0;
        param_4[8] = 0xff;
        *(uint8_t *)(param_4 + 9) = 0;
        *(uint8_t *)(param_4 + 10) = 0;
        return -0x191;
      }
LAB_1053b098:
      while( true ) {
        if (auStack_34[0] < 2) {
          iVar4 = init_lens_update_context_1053b0ae(pcVar2,param_4);
          return iVar4;
        }
        iStack_38 = count_string_bytes(pcVar2);
        iVar4 = init_lens_update_context_1053b0ae(pcVar2,param_4);
        if (iVar4 != 0) {
          return iVar4;
        }
        iVar4 = process_0x20_byte_records((void *)param_1,*param_3,(uint *)param_4);
        if (iVar4 != 0) {
          return iVar4;
        }
        if ((*(byte *)((int)param_4 + 0x1f) & 0x10) != 0x10) break;
        if (((param_5 != (int *)0x0) && (*param_5 == *param_4)) && (param_5[1] == param_4[1])) {
          return -0x334;
        }
        *param_3 = param_4[3];
        pcVar2 = pcVar2 + iStack_38 + 1;
        auStack_34[0] = auStack_34[0] - 1;
      }
      return -0x14;
    }
    if ((*(int *)&auStack_34[1]) == 0) {
      if (piVar5 != (int *)0x0) {
        *param_3 = piVar5[3];
        if (auStack_34[0] == 0) {
          iVar4 = dispatch_param2_command(param_1,piVar5,local_2e3 + 3);
          if (iVar4 != 0) {
            return iVar4;
          }
          iVar4 = validate_block_sequence(local_2e3 + 3,piVar5[2],&auStack_34[2]);
          if (iVar4 != 0) {
            return -0x38f;
          }
          param_4[8] = 0xff;
          swap_lens_info_fields(local_2e3 + 3,piVar5[2],param_4);
          iVar4 = 0xc;
          do {
            iVar6 = iVar4 + -4;
            bVar1 = 3 < iVar4;
            *(uint32_t *)(iVar6 + (int)param_4) = *(uint32_t *)(iVar6 + (int)piVar5);
            iVar4 = iVar6;
          } while (bVar1 && iVar6 != 0);
          return -0x191;
        }
        if ((param_5 != (int *)0x0) && (piStack_3c != (int *)0x0)) {
          iStack_40 = *param_5;
          piVar5 = piStack_3c;
          do {
            if ((iStack_40 == *piVar5) && (param_5[1] == piVar5[1])) {
              return -0x334;
            }
            piVar5 = (int *)piVar5[4];
          } while (piVar5 != (int *)0x0);
        }
        goto LAB_1053b098;
      }
      goto LAB_1053afba;
    }
    piVar5 = (int *)piVar5[4];
    (*(int *)&auStack_34[1]) = (*(int *)&auStack_34[1]) + -1;
  } while( true );
}

/* @k10d init_lens_update_context_1053b0ae @ 0x1053b0ae
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Zeroes a lens firmware update context structure and calls a helper to initialize its
 *   tail fields.
 * summary:
 *   Clears offsets 0xc through 0x24 of the structure pointed to by param_2. Calls
 *   parse_dotted_version_string with param_1 and pointers into the structure at offsets
 *   0x28, 0x24, and 0x20. If the callee returns 0, sets the field at offset 8 to 1 and
 *   returns 0; otherwise returns the callee's value. The module context is lens firmware
 *   update.
 * @end */
#include "path_str_utils.h"

int __attribute__((noinline, noipa)) init_lens_update_context_1053b0ae(void *param_1,void *param_2)

{
  int iVar1;
  
  *(uint32_t *)((int)param_2 + 0xc) = 0;
  *(uint32_t *)((int)param_2 + 0x10) = 0;
  *(uint16_t *)((int)param_2 + 0x14) = 0;
  *(uint16_t *)((int)param_2 + 0x16) = 0;
  *(uint16_t *)((int)param_2 + 0x18) = 0;
  *(uint16_t *)((int)param_2 + 0x1a) = 0;
  *(uint16_t *)((int)param_2 + 0x1c) = 0;
  *(uint8_t *)((int)param_2 + 0x1e) = 0;
  *(uint8_t *)((int)param_2 + 0x1f) = 0;
  *(uint8_t *)((int)param_2 + 0x24) = 0;
  iVar1 = parse_dotted_version_string(param_1,(byte *)((int)param_2 + 0x28),(byte *)((int)param_2 + 0x24),
                       (uint32_t *)((int)param_2 + 0x20));
  if (iVar1 == 0) {
    *(uint32_t *)((int)param_2 + 8) = 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d match_lens_fw_info_fields @ 0x1053b10e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Compares two fixed-offset text fields in a lens info struct against a formatted
 *   response buffer.
 * summary:
 *   The function validates that the string at param_1+0x28 matches the first field of a
 *   0x20-byte record in param_2, and the string at param_1+0x24 matches the second field.
 *   It enforces minimum field lengths of 8 and 11 characters, padding with spaces if
 *   shorter. Returns 0 on successful match, -1 on mismatch. Used in the lens firmware
 *   update module to verify lens identification data.
 * @end */

uint32_t match_lens_fw_info_fields(void *param_1,void *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint32_t uVar4;
  char *pcVar5;
  
  iVar2 = 0;
  pcVar3 = (char *)((int)param_2 + (param_3 + -1) * 0x20);
  pcVar5 = (char *)((int)param_1 + 0x28);
  if (*pcVar3 == '\x05') {
    cVar1 = *pcVar5;
    pcVar5 = (char *)((int)param_1 + 0x29);
    if (cVar1 != 0xe5) {
      return 0xffffffff;
    }
    iVar2 = 1;
  }
  do {
    if (*pcVar5 != pcVar3[iVar2]) {
      return 0xffffffff;
    }
    pcVar5 = pcVar5 + 1;
    iVar2 = iVar2 + 1;
  } while (*pcVar5 != '\0');
  if (iVar2 < 8) {
    if (pcVar3[iVar2] != ' ') {
      return 0xffffffff;
    }
    iVar2 = 8;
  }
  pcVar5 = (char *)((int)param_1 + 0x24);
  while( true ) {
    if (*pcVar5 == '\0') {
      if ((iVar2 < 0xb) && (pcVar3[iVar2] != ' ')) {
        uVar4 = 0xffffffff;
      }
      else {
        uVar4 = 0;
      }
      return uVar4;
    }
    if (*pcVar5 != pcVar3[iVar2]) break;
    pcVar5 = pcVar5 + 1;
    iVar2 = iVar2 + 1;
  }
  return 0xffffffff;
}

/* @k10d validate_lens_fw_update_params @ 0x1053b1b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Checks if the lens firmware update parameters are valid based on a mode and size field.
 * summary:
 *   Reads a mode/size field at offset 0xc of param_2. If it is 0, it requires the field at
 *   0x10 to be non-zero. If it is non-zero, it must be at least 2 and not exceed the value
 *   at offset 0x4c of param_1. Returns 0xfffffc71 on failure, 0 on success. Part of the
 *   lens firmware update module.
 * @end */

uint32_t validate_lens_fw_update_params(int param_1,void *param_2)

{
  uint uVar1;
  
  uVar1 = *(uint *)((int)param_2 + 0xc);
  if (uVar1 == 0) {
    if (*(int *)((int)param_2 + 0x10) != 0) {
      return 0xfffffc71;
    }
  }
  else if ((uVar1 < 2) || (*(uint *)(param_1 + 0x4c) < uVar1)) {
    return 0xfffffc71;
  }
  return 0;
}

/* @k10d allocate_lens_update_buffers_1053b1e4 @ 0x1053b1e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes memory structures for lens firmware update data based on
 *   calculated segment count.
 * summary:
 *   Calculates the number of data segments (capped at 0x1800) using helper functions on the
 *   lens object. Allocates three buffers: a header array (0x14 bytes per segment), a data
 *   buffer (segment count * segment size), and a 0x50-byte status/control block.
 *   Initializes the header array with pointers to the data buffer and zeroed flags. Returns
 *   0 on success or -12 (0xfffffff4) on allocation failure, freeing any partially allocated
 *   buffers.
 * @end */
#include "sdfs_driver.h"

uint32_t __attribute__((noinline, noipa)) allocate_lens_update_buffers_1053b1e4(int param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  uVar1 = unsigned_divide(*(uint *)(param_1 + 0x4c),param_2[5]);
  uVar2 = compute_modulo_10544c28(*(uint *)(param_1 + 0x4c),param_2[5]);
  if (uVar2 != 0) {
    uVar1 = uVar1 + 1;
  }
  uVar7 = *(uint *)(param_1 + 0xc);
  uVar2 = unsigned_divide(0x1800,uVar7);
  if (uVar1 < uVar2) {
    uVar2 = uVar1;
  }
  *param_2 = uVar2;
  param_2[2] = uVar7 * uVar2;
  param_2[1] = uVar2;
  uVar1 = fatfs_pool_alloc((void *)(uVar2 * 0x14));
  param_2[9] = uVar1;
  if (param_2[9] == 0) {
    uVar3 = 0xfffffff4;
  }
  else {
    uVar1 = fatfs_pool_alloc((void *)(param_2[2]));
    param_2[3] = uVar1;
    if (param_2[3] == 0) {
      fatfs_pool_free((void *)param_2[9]);
      uVar3 = 0xfffffff4;
    }
    else {
      uVar1 = fatfs_pool_alloc((void *)0x50);
      param_2[7] = uVar1;
      if (param_2[7] == 0) {
        fatfs_pool_free((void *)param_2[9]);
        fatfs_pool_free((void *)param_2[3]);
        uVar3 = 0xfffffff4;
      }
      else {
        fill_byte_array((void *)param_2[7],0,0x50);
        uVar6 = param_2[9];
        *(uint *)(uVar6 + 4) = uVar2;
        iVar4 = 0;
        iVar5 = 0;
        for (uVar1 = 0; uVar1 < uVar2; uVar1 = uVar1 + 1) {
          *(uint *)(uVar6 + iVar4 + 8) = param_2[3] + iVar5;
          *(uint32_t *)(uVar6 + iVar4 + 0xc) = 0;
          iVar5 = iVar5 + uVar7;
          iVar4 = iVar4 + 0x14;
        }
        uVar3 = 0;
      }
    }
  }
  return uVar3;
}

/* @k10d allocate_lens_update_buffers_1053b310 @ 0x1053b310
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes memory structures for the lens firmware update process.
 * summary:
 *   The function reads a size parameter from the input structure (capped at 12) and
 *   allocates three heap blocks: a 20-byte header, a data buffer sized by the input, and a
 *   0x50-byte auxiliary buffer. It initializes the auxiliary buffer to zero and populates
 *   the header with pointers and metadata before calling scan_lens_fw_update_blocks to
 *   finalize the setup. On failure, it frees the allocated blocks and returns an error
 *   code.
 * @end */
#include "fatfs_media_io.h"
#include "sdfs_driver.h"

int allocate_lens_update_buffers_1053b310(int param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  void *pvVar3;
  uint32_t *puVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x20..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_20[1];
    uint8_t auStack_1c[4];
  } frame_;
  piVar6 = (int *)frame_.auStack_20;
  param_2[5] = 0;
  param_2[4] = 0;
  uVar5 = *(uint *)(param_1 + 0x3c);
  if (0xc < uVar5) {
    uVar5 = 0xc;
  }
  *param_2 = uVar5;
  param_2[2] = *(int *)(param_1 + 0xc) * uVar5;
  uVar1 = fatfs_pool_alloc((void *)0x14);
  param_2[9] = uVar1;
  if (uVar1 == 0) {
    iVar2 = -0xc;
  }
  else {
    uVar1 = fatfs_pool_alloc((void *)(param_2[2]));
    param_2[3] = uVar1;
    if (uVar1 == 0) {
      fatfs_pool_free((void *)param_2[9]);
      iVar2 = -0xc;
    }
    else {
      pvVar3 = (void *)fatfs_pool_alloc((void *)0x50);
      param_2[7] = (uint)pvVar3;
      if (pvVar3 == 0) {
        fatfs_pool_free((void *)param_2[9]);
        fatfs_pool_free((void *)param_2[3]);
        iVar2 = -0xc;
      }
      else {
        fill_byte_array(pvVar3,0,0x50);
        iVar2 = *(int *)(param_1 + 0x30);
        pvVar3 = (void *)param_2[3];
        *piVar6 = (int)frame_.auStack_1c;
        iVar2 = write_buffer_via_virtual_method((void *)param_1,iVar2,uVar5,pvVar3,(int *)*piVar6);
        puVar4 = (uint32_t *)param_2[9];
        if (iVar2 == 0) {
          *puVar4 = *(uint32_t *)(param_1 + 0x30);
          puVar4[1] = uVar5;
          puVar4[2] = param_2[3];
          puVar4[3] = 0;
          puVar4[4] = 0;
          iVar2 = scan_lens_fw_update_blocks(param_1,(int)param_2);
        }
        else {
          fatfs_pool_free(puVar4);
          fatfs_pool_free((void *)param_2[3]);
          fatfs_pool_free((void *)param_2[7]);
          if (iVar2 != -6) {
            iVar2 = -0x385;
          }
        }
      }
    }
  }
  return iVar2;
}

/* @k10d scan_lens_fw_update_blocks @ 0x1053b43c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "fatfs_node_ops.h"

uint32_t __attribute__((noinline, noipa)) scan_lens_fw_update_blocks(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint32_t uStack_24;
  
  uVar4 = 0;
  uVar5 = 0;
  uVar3 = 0;
  iVar9 = *(int *)(param_2 + 0xc);
  iVar8 = 0;
  uStack_24 = 3;
  uVar1 = *(uint *)(param_1 + 0x4c);
  iVar10 = 4;
  iVar2 = 5;
  for (uVar6 = 2; uVar6 < uVar1; uVar6 = uVar6 + 2) {
    if ((*(char *)(uStack_24 + iVar9) == '\0') && ((*(byte *)(iVar10 + iVar9) & 0xf) == 0)) {
      iVar8 = iVar8 + 1;
      if (uVar6 == uVar3 + 1) {
        uVar4 = uVar4 + 1;
        uVar3 = uVar6;
      }
      else {
        if (uVar4 != 0) {
          insert_lens_fw_block(param_2,uVar5,uVar4);
        }
        uVar4 = 1;
        uVar3 = uVar6;
        uVar5 = uVar6;
      }
    }
    uVar7 = uVar6 + 1;
    if (uVar1 <= uVar7) break;
    if (((*(byte *)(iVar10 + iVar9) & 0xf0) == 0) && (*(char *)(iVar2 + iVar9) == '\0')) {
      iVar8 = iVar8 + 1;
      if (uVar7 == uVar3 + 1) {
        uVar4 = uVar4 + 1;
        uVar3 = uVar7;
      }
      else {
        if (uVar4 != 0) {
          insert_lens_fw_block(param_2,uVar5,uVar4);
        }
        uVar4 = 1;
        uVar3 = uVar7;
        uVar5 = uVar7;
      }
    }
    uStack_24 = uStack_24 + 3;
    iVar2 = iVar2 + 3;
    iVar10 = iVar10 + 3;
  }
  if (uVar4 != 0) {
    insert_lens_fw_block(param_2,uVar5,uVar4);
  }
  *(int *)(param_2 + 0x18) = iVar8;
  return 0;
}

/* @k10d write_lens_fw_byte @ 0x1053b514
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a single byte to a packed bitstream buffer and updates progress counters.
 * summary:
 *   The function calculates a bit offset from param_3 and writes param_5 into the buffer
 *   pointed to by param_2+0xc, handling both even and odd bit alignments. It increments a
 *   counter at param_2+0x18 if the written value is zero, or a counter at param_1+0x74 if
 *   it matches a value at param_1+0x50. A subsequent loop clears bits in the buffer while a
 *   condition involving param_4 and param_1+0x4c is met.
 * @end */

uint32_t write_lens_fw_byte(void *param_1,void *param_2,uint param_3,uint param_4,uint param_5)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = *(int *)((int)param_2 + 0xc);
  *(uint32_t *)(*(int *)((int)param_2 + 0x24) + 0xc) = 1;
  iVar3 = param_3 + (param_3 >> 1);
  if ((param_3 & 1) == 0) {
    uVar4 = (uint)*(byte *)(iVar3 + iVar2) | (*(byte *)(iVar3 + 1 + iVar2) & 0xf) << 8;
    *(char *)(iVar3 + iVar2) = (char)param_5;
    *(byte *)(iVar3 + 1 + iVar2) = *(byte *)(iVar3 + 1 + iVar2) & 0xf0 | (byte)(param_5 >> 8) & 0xf;
  }
  else {
    uVar4 = (uint)*(byte *)(iVar3 + 1 + iVar2) << 4 | (int)(*(byte *)(iVar3 + iVar2) & 0xf0) >> 4;
    *(byte *)(iVar3 + iVar2) = *(byte *)(iVar3 + iVar2) & 0xf | (byte)(param_5 << 4);
    *(char *)(iVar3 + 1 + iVar2) = (char)(param_5 >> 4);
  }
  if (param_5 == 0) {
    *(int *)((int)param_2 + 0x18) = *(int *)((int)param_2 + 0x18) + 1;
  }
  else if (param_5 == *(uint *)((int)param_1 + 0x50)) {
    *(int *)((int)param_1 + 0x74) = *(int *)((int)param_1 + 0x74) + 1;
  }
  while (((1 < uVar4 && (uVar4 <= *(uint *)((int)param_1 + 0x4c))) && (uVar4 != param_4))) {
    iVar3 = uVar4 + (uVar4 >> 1);
    if ((uVar4 & 1) == 0) {
      uVar4 = (uint)*(byte *)(iVar3 + iVar2) | (*(byte *)(iVar3 + 1 + iVar2) & 0xf) << 8;
      *(uint8_t *)(iVar3 + iVar2) = 0;
      bVar1 = *(byte *)(iVar3 + 1 + iVar2) & 0xf0;
    }
    else {
      uVar4 = (uint)*(byte *)(iVar3 + 1 + iVar2) << 4 | (int)(*(byte *)(iVar3 + iVar2) & 0xf0) >> 4;
      *(byte *)(iVar3 + iVar2) = *(byte *)(iVar3 + iVar2) & 0xf;
      bVar1 = 0;
    }
    *(byte *)(iVar3 + 1 + iVar2) = bVar1;
    *(int *)((int)param_2 + 0x18) = *(int *)((int)param_2 + 0x18) + 1;
  }
  return 0;
}

/* @k10d pack_lens_fw_crc_table @ 0x1053b640
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t pack_lens_fw_crc_table(uint32_t param_1,void *param_2,uint *param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar2 = *(int *)((int)param_2 + 0xc);
  *(uint32_t *)(*(int *)((int)param_2 + 0x24) + 0xc) = 1;
  uVar6 = (*param_3 + param_3[1]) - 1;
  uVar4 = *param_3;
  uVar5 = uVar4;
  for (; uVar5 = uVar5 + 1, uVar4 < uVar6; uVar4 = uVar4 + 1) {
    iVar3 = uVar4 + (uVar4 >> 1);
    if ((uVar4 & 1) == 0) {
      *(char *)(iVar3 + iVar2) = (char)uVar4 + '\x01';
      bVar1 = *(byte *)(iVar3 + 1 + iVar2) & 0xf0 | (byte)(uVar5 >> 8) & 0xf;
    }
    else {
      *(byte *)(iVar3 + iVar2) = *(byte *)(iVar3 + iVar2) & 0xf | (char)uVar5 * '\x10';
      bVar1 = (byte)(uVar5 >> 4);
    }
    *(byte *)(iVar3 + 1 + iVar2) = bVar1;
  }
  iVar3 = uVar6 + (uVar6 >> 1);
  if ((uVar6 & 1) == 0) {
    *(char *)(iVar3 + iVar2) = (char)param_3[2];
    *(byte *)(iVar3 + 1 + iVar2) =
         *(byte *)(iVar3 + 1 + iVar2) & 0xf0 | (byte)(param_3[2] >> 8) & 0xf;
  }
  else {
    *(byte *)(iVar3 + iVar2) = *(byte *)(iVar3 + iVar2) & 0xf | (byte)(param_3[2] << 4);
    *(char *)(iVar3 + 1 + iVar2) = (char)(param_3[2] >> 4);
  }
  return 0;
}

/* @k10d transfer_buffer_in_chunks_1053b78e @ 0x1053b78e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transfers a buffer in chunks by repeatedly calling a helper, validating chunk size
 *   against a limit.
 * summary:
 *   Loops over param_4 bytes, calling decode_packed_nibble_value with the current chunk
 *   size (param_3) and adjusting the remaining count by the amount actually transferred
 *   (_cfg_24.iStack_20). It validates that the chunk size is at least 2 and does not exceed the
 *   limit at param_1+0x4c, returning -0x390 on failure. The final transferred chunk size is
 *   stored in *param_5. The module context suggests lens firmware update, but the function
 *   itself only performs chunked buffer transfer.
 * @end */
#include "runtime_lib_ops.h"

int transfer_buffer_in_chunks_1053b78e(int param_1,void *param_2,uint param_3,int param_4,uint *param_5)

{
  struct {
    uint uStack_24;
    int iStack_20;
    uint uStack_1c;
  } _cfg_24;
  int iVar1;
  _cfg_24.uStack_24 = param_3;
  do {
    if ((_cfg_24.uStack_24 < 2) || (*(uint *)(param_1 + 0x4c) < _cfg_24.uStack_24)) {
      return -0x390;
    }
    iVar1 = rt_decode_packed_nibble_value(param_1,param_2,param_4,&_cfg_24.uStack_24);
    if (iVar1 != 0) {
      return iVar1;
    }
    param_4 = param_4 - _cfg_24.iStack_20;
    _cfg_24.uStack_24 = _cfg_24.uStack_1c;
  } while (param_4 != 0);
  *param_5 = _cfg_24.uStack_1c;
  return 0;
}

/* @k10d write_packed_nibble_to_buffer @ 0x1053b7e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t write_packed_nibble_to_buffer(uint32_t param_1,void *param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)((int)param_2 + 0x24);
  *(uint32_t *)(iVar1 + 0xc) = 1;
  iVar2 = *(int *)(iVar1 + 8);
  iVar1 = param_3 + (param_3 >> 1);
  if ((param_3 & 1) == 0) {
    *(char *)(iVar1 + iVar2) = (char)param_4;
    *(byte *)(iVar1 + 1 + iVar2) = *(byte *)(iVar1 + 1 + iVar2) & 0xf0 | (byte)(param_4 >> 8) & 0xf;
  }
  else {
    *(byte *)(iVar1 + iVar2) = *(byte *)(iVar1 + iVar2) & 0xf | (byte)(param_4 << 4);
    *(char *)(iVar1 + 1 + iVar2) = (char)(param_4 >> 4);
  }
  return 0;
}

/* @k10d strip_matching_pairs_from_buffer @ 0x1053b832
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 256 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_packed_nibble_to_buffer 0x1053b7e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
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

/* @k10d init_lens_update_context_1053b932 @ 0x1053b932
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes a lens update context by setting a field and calling two setup routines,
 *   freeing buffers on failure.
 * summary:
 *   The function writes a shifted value from param_1 into param_2[5], then calls
 *   allocate_lens_update_buffers_1053b1e4. If that returns 0, it calls
 *   write_buffer_in_chunks_1053b988; if that returns non-zero, it frees three pointers in
 *   param_2 (indices 9, 3, 7) via fatfs_pool_free. The cleanup pattern suggests
 *   param_2 holds allocated resources for a lens-related operation, but the specific
 *   firmware loading role is not confirmed by the code itself.
 * @end */
#include "sdfs_driver.h"

int init_lens_update_context_1053b932(int param_1,uint *param_2)

{
  int iVar1;
  
  param_2[5] = *(uint *)(param_1 + 0xc) >> 1;
  iVar1 = allocate_lens_update_buffers_1053b1e4(param_1,param_2);
  if ((iVar1 == 0) && (iVar1 = write_buffer_in_chunks_1053b988(param_1,param_2), iVar1 != 0)) {
    fatfs_pool_free((void *)param_2[9]);
    fatfs_pool_free((void *)param_2[3]);
    fatfs_pool_free((void *)param_2[7]);
  }
  return iVar1;
}

/* @k10d write_buffer_in_chunks_1053b988 @ 0x1053b988
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a buffer to a destination in chunks of up to 0x100 bytes, tracking zero-byte
 *   runs.
 * summary:
 *   The function iterates through a source buffer, calling write_buffer_via_virtual_method
 *   to write chunks of data. It scans each written chunk for zero bytes and calls
 *   insert_lens_fw_block when a run of zeros is detected or completed. It returns specific
 *   error codes if the underlying write operation fails.
 * @end */
#include "fatfs_media_io.h"
#include "fatfs_node_ops.h"

uint32_t __attribute__((noinline, noipa)) write_buffer_in_chunks_1053b988(int param_1,uint *param_2)

{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  /* stock frame offsets 0x58..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_58[1];
    uint uStack_54;
    uint uStack_50;
    uint uStack_4c;
    uint uStack_48;
    uint uStack_44;
    uint uStack_40;
    uint uStack_3c;
    uint uStack_38;
    uint uStack_34;
    int iStack_30;
    void* pvStack_2c;
    int* piStack_28;
    uint8_t auStack_24[4];
  } frame_;
  piVar7 = (int *)frame_.auStack_58;
  frame_.uStack_3c = 0;
  frame_.uStack_40 = 0;
  frame_.uStack_34 = 0;
  uVar5 = 0;
  frame_.uStack_44 = *param_2;
  if (0x100 < frame_.uStack_44) {
    frame_.uStack_44 = 0x100;
  }
  frame_.uStack_4c = unsigned_divide(*(uint *)(param_1 + 0x4c),param_2[5]);
  uVar3 = compute_modulo_10544c28(*(uint *)(param_1 + 0x4c),param_2[5]);
  if (uVar3 != 0) {
    frame_.uStack_4c = frame_.uStack_4c + 1;
  }
  frame_.piStack_28 = (int *)param_2[9];
  frame_.piStack_28[1] = *param_2;
  frame_.pvStack_2c = (void *)frame_.piStack_28[2];
  uVar3 = 2;
  uVar6 = 2;
  frame_.iStack_30 = *(int *)(param_1 + 0x30);
  frame_.uStack_50 = *(uint *)(param_1 + 0x4c);
  frame_.uStack_54 = 0;
  while( true ) {
    pvVar1 = frame_.pvStack_2c;
    iVar4 = frame_.iStack_30;
    if (frame_.uStack_4c <= frame_.uStack_54) {
      if (uVar5 != 0) {
        insert_lens_fw_block((int)param_2,frame_.uStack_3c,uVar5);
      }
      pvVar1 = frame_.pvStack_2c;
      param_2[6] = frame_.uStack_34;
      if (*frame_.piStack_28 != *(int *)(param_1 + 0x30)) {
        *frame_.piStack_28 = *(int *)(param_1 + 0x30);
        iVar4 = *(int *)(param_1 + 0x30);
        uVar5 = frame_.piStack_28[1];
        *piVar7 = (int)frame_.auStack_24;
        iVar4 = write_buffer_via_virtual_method((void *)param_1,iVar4,uVar5,pvVar1,(int *)*piVar7);
        if (iVar4 != 0) {
          if (iVar4 == -6) {
            return 0xfffffffa;
          }
          return 0xfffffc7b;
        }
      }
      return 0;
    }
    uVar2 = frame_.uStack_44;
    if (frame_.uStack_4c - frame_.uStack_54 < frame_.uStack_44) {
      uVar2 = frame_.uStack_4c - frame_.uStack_54;
    }
    frame_.uStack_48 = uVar2;
    *piVar7 = (int)frame_.auStack_24;
    iVar4 = write_buffer_via_virtual_method((void *)param_1,iVar4,uVar2,pvVar1,(int *)*piVar7);
    if (iVar4 != 0) break;
    *frame_.piStack_28 = frame_.iStack_30;
    frame_.iStack_30 = frame_.iStack_30 + frame_.uStack_48;
    frame_.uStack_54 = frame_.uStack_54 + frame_.uStack_48;
    frame_.uStack_38 = param_2[5] * frame_.uStack_48;
    iVar4 = uVar6 << 1;
    for (; (uVar6 < frame_.uStack_38 && (uVar3 < frame_.uStack_50)); uVar3 = uVar3 + 1) {
      if (*(short *)(iVar4 + (int)frame_.pvStack_2c) == 0) {
        frame_.uStack_34 = frame_.uStack_34 + 1;
        if (uVar3 == frame_.uStack_40 + 1) {
          uVar5 = uVar5 + 1;
          frame_.uStack_40 = uVar3;
        }
        else {
          if (uVar5 != 0) {
            insert_lens_fw_block((int)param_2,frame_.uStack_3c,uVar5);
          }
          frame_.uStack_3c = uVar3;
          frame_.uStack_40 = uVar3;
          uVar5 = 1;
        }
      }
      uVar6 = uVar6 + 1;
      iVar4 = iVar4 + 2;
    }
    uVar6 = 0;
  }
  if (iVar4 == -6) {
    return 0xfffffffa;
  }
  return 0xfffffc7b;
}

/* @k10d process_sequential_data_blocks @ 0x1053bb28
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates through a range of data blocks, performing a write operation on each and
 *   updating progress counters.
 * summary:
 *   The function uses unsigned_divide and compute_modulo_10544c28 to calculate offsets and
 *   addresses for blocks starting from param_3. It calls allocate_lens_fw_segment to
 *   process each block, updating counters in param_2 (specifically param_2[1] and
 *   param_2[6]) and a state field in param_1. The loop continues until the target block
 *   (param_4) is reached or the maximum block count (param_1+0x4c) is exceeded.
 * @end */
#include "fatfs_node_ops.h"

int process_sequential_data_blocks(void *param_1,uint *param_2,uint param_3,uint param_4,uint param_5)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  /* stock frame offsets 0x3c..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[1];
    int iStack_38;
    uint uStack_34;
    uint uStack_30;
    uint uStack_2c;
  } frame_;
  uint *local_28;
  
  piVar5 = (int *)frame_.auStack_3c;
  frame_.iStack_38 = *(int *)((int)param_1 + 0xc);
  uVar1 = unsigned_divide(param_3,param_2[5]);
  iVar4 = *(int *)((int)param_1 + 0x30);
  frame_.uStack_30 = compute_modulo_10544c28(param_3,param_2[5]);
  frame_.uStack_30 = frame_.uStack_30 << 1;
  *piVar5 = (int)&local_28;
  iVar4 = allocate_lens_fw_segment(param_1,param_2,iVar4 + uVar1,1,(int *)*piVar5);
  if (iVar4 == 0) {
    frame_.uStack_34 = local_28[2];
    uVar1 = (int)(uint)*(ushort *)(frame_.uStack_30 + frame_.uStack_34) >> 8 |
            (*(ushort *)(frame_.uStack_30 + frame_.uStack_34) & 0xff) << 8;
    if ((uVar1 == 0) || (uVar1 == *(uint *)((int)param_1 + 0x50))) {
      iVar4 = 0;
    }
    else {
      if (local_28[3] != 1) {
        local_28[3] = 1;
        param_2[1] = param_2[1] - local_28[1];
      }
      *(ushort *)(frame_.uStack_30 + frame_.uStack_34) =
           (ushort)(param_5 >> 8) & 0xff | (ushort)((param_5 & 0xffff) << 8);
      if (param_5 == 0) {
        param_2[6] = param_2[6] + 1;
      }
      else if (param_5 == *(uint *)((int)param_1 + 0x50)) {
        *(int *)((int)param_1 + 0x74) = *(int *)((int)param_1 + 0x74) + 1;
      }
      while (((1 < uVar1 && (uVar1 <= *(uint *)((int)param_1 + 0x4c))) && (uVar1 != param_4))) {
        uVar2 = unsigned_divide(uVar1,param_2[5]);
        uVar2 = *(int *)((int)param_1 + 0x30) + uVar2;
        uVar3 = compute_modulo_10544c28(uVar1,param_2[5]);
        uVar3 = uVar3 << 1;
        frame_.uStack_30 = uVar3;
        frame_.uStack_2c = uVar2;
        if (*local_28 != uVar2) {
          *piVar5 = (int)&local_28;
          iVar4 = allocate_lens_fw_segment(param_1,param_2,uVar2,1,(int *)*piVar5);
          if (iVar4 != 0) {
            return iVar4;
          }
          frame_.uStack_34 = local_28[2];
        }
        iVar4 = 0;
        uVar2 = uVar1;
        while( true ) {
          iVar4 = iVar4 + 1;
          uVar1 = (int)(uint)*(ushort *)(uVar3 + frame_.uStack_34) >> 8 |
                  (*(ushort *)(uVar3 + frame_.uStack_34) & 0xff) << 8;
          uVar3 = uVar3 + 2;
          if ((uVar1 != uVar2 + 1) || (*(uint *)((int)param_1 + 0x50) < uVar1)) break;
          if ((uVar1 == param_4) || (uVar2 = uVar1, local_28[1] * frame_.iStack_38 <= uVar3)) break;
        }
        if (local_28[3] != 1) {
          local_28[3] = 1;
          param_2[1] = param_2[1] - local_28[1];
        }
        fill_byte_array((char *)(frame_.uStack_34 + frame_.uStack_30),0,iVar4 * 2);
        param_2[6] = param_2[6] + iVar4;
      }
      iVar4 = 0;
    }
  }
  return iVar4;
}

/* @k10d transmit_data_block_with_progress @ 0x1053bd1e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transmits a data block in chunks, updating a progress counter and byte-swapping values
 *   into a buffer.
 * summary:
 *   The function iterates over a data structure (param_3), calling allocate_lens_fw_segment
 *   to process chunks. It uses unsigned_divide and compute_modulo_10544c28 to calculate
 *   offsets and sizes. It writes 16-bit values with byte-swapping into a buffer at an
 *   offset determined by the callee allocate_lens_fw_segment. The loop continues until the
 *   entire block is processed or an error occurs.
 * @end */
#include "fatfs_node_ops.h"

int transmit_data_block_with_progress(void *param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x3c..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[1];
    uint uStack_38;
    uint uStack_34;
    uint uStack_30;
    int iStack_2c;
    uint uStack_28;
  } frame_;
  int local_24;
  
  piVar6 = (int *)frame_.auStack_3c;
  frame_.iStack_2c = 0;
  frame_.uStack_30 = *(uint *)((int)param_1 + 0xc);
  frame_.uStack_34 = (*param_3 + param_3[1]) - 1;
  uVar5 = *param_3;
  frame_.uStack_28 = unsigned_divide(uVar5,param_2[5]);
  frame_.uStack_28 = *(int *)((int)param_1 + 0x30) + frame_.uStack_28;
  uVar2 = compute_modulo_10544c28(uVar5,param_2[5]);
  uVar2 = uVar2 * 2;
  frame_.uStack_38 = unsigned_divide(uVar2 + param_3[1] * 2,frame_.uStack_30);
  uVar3 = compute_modulo_10544c28(uVar2 + param_3[1] * 2,frame_.uStack_30);
  uVar3 = frame_.uStack_38 + (uVar3 != 0);
LAB_1053be3e:
  do {
    uVar1 = frame_.uStack_28;
    if (uVar3 == 0) {
      *(ushort *)(uVar2 + frame_.iStack_2c) =
           (ushort)(param_3[2] >> 8) & 0xff | (ushort)((param_3[2] & 0xffff) << 8);
      return 0;
    }
    *piVar6 = (int)&local_24;
    iVar4 = allocate_lens_fw_segment(param_1,param_2,uVar1,uVar3,(int *)*piVar6);
    if (iVar4 != 0) {
      return iVar4;
    }
    frame_.uStack_28 = *(int *)(local_24 + 4) + frame_.uStack_28;
    uVar3 = uVar3 - *(int *)(local_24 + 4);
    uVar2 = compute_modulo_10544c28(uVar5,param_2[5]);
    frame_.iStack_2c = *(int *)(local_24 + 8);
    uVar2 = uVar2 << 1;
    if (*(int *)(local_24 + 0xc) != 1) {
      *(uint32_t *)(local_24 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)(local_24 + 4);
    }
    do {
      if (frame_.uStack_34 <= uVar5) goto LAB_1053be3e;
      uVar5 = uVar5 + 1;
      *(ushort *)(uVar2 + frame_.iStack_2c) =
           (ushort)((uVar5 & 0xffff) << 8) | (ushort)((uVar5 & 0xffff) >> 8);
      uVar2 = uVar2 + 2;
    } while (uVar2 < *(int *)(local_24 + 4) * frame_.uStack_30);
    uVar2 = 0;
  } while( true );
}

/* @k10d validate_segmented_data_table @ 0x1053be68
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates a segment table, byte-swaps values, and validates them against a range stored
 *   in param_1.
 * summary:
 *   The function reads a base offset from param_1+0x30 and uses
 *   unsigned_divide/compute_modulo_10544c28 to compute indices into a buffer. It loops
 *   through segments defined by allocate_lens_fw_segment, performing byte-swapping on
 *   16-bit values and checking if they fall within a range defined by param_1+0x4c and
 *   param_1+0x50. On success, it writes the count and last value to param_4[1] and
 *   param_4[2]; otherwise, it returns error -0x390. The specific role (e.g., firmware
 *   header vs. generic table) is not determinable from the code alone.
 * @end */
#include "fatfs_node_ops.h"

int validate_segmented_data_table(void *param_1,uint *param_2,uint param_3,uint *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint caller_r11 = 0;
  int *piVar6;
  /* stock frame offsets 0x3c..0x2c: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[1];
    uint uStack_38;
    uint uStack_34;
    uint8_t tail_[4];
  } frame_;
  int local_2c;
  
  piVar6 = (int *)frame_.auStack_3c;
  uVar5 = *(uint *)((int)param_1 + 0xc);
  frame_.uStack_38 = *param_4;
  frame_.uStack_34 = unsigned_divide(frame_.uStack_38,param_2[5]);
  frame_.uStack_34 = *(int *)((int)param_1 + 0x30) + frame_.uStack_34;
  uVar2 = compute_modulo_10544c28(frame_.uStack_38,param_2[5]);
  uVar2 = uVar2 * 2;
  uVar3 = unsigned_divide(uVar2 + param_3 * 2,uVar5);
  uVar5 = compute_modulo_10544c28(uVar2 + param_3 * 2,uVar5);
  if (uVar5 != 0) {
    uVar3 = uVar3 + 1;
  }
  uVar5 = 0;
  do {
    uVar1 = frame_.uStack_34;
    *piVar6 = (int)&local_2c;
    iVar4 = allocate_lens_fw_segment(param_1,param_2,uVar1,uVar3,(int *)*piVar6);
    if (iVar4 != 0) {
      return iVar4;
    }
    for (iVar4 = *(int *)(local_2c + 4) * param_2[5] - (uVar2 >> 1); iVar4 != 0; iVar4 = iVar4 + -1)
    {
      caller_r11 = (int)(uint)*(ushort *)(uVar2 + *(int *)(local_2c + 8)) >> 8 |
                  (*(ushort *)(uVar2 + *(int *)(local_2c + 8)) & 0xff) << 8;
      uVar5 = uVar5 + 1;
      if ((frame_.uStack_38 + 1 != caller_r11) || (param_3 <= uVar5)) goto LAB_1053bf56;
      frame_.uStack_38 = caller_r11;
      uVar2 = uVar2 + 2;
    }
    uVar3 = uVar3 - *(int *)(local_2c + 4);
    uVar2 = 0;
    frame_.uStack_34 = *(int *)(local_2c + 4) + frame_.uStack_34;
  } while (uVar3 != 0);
LAB_1053bf56:
  if ((caller_r11 < 2) ||
     ((*(uint *)((int)param_1 + 0x4c) < caller_r11 && (caller_r11 <= *(uint *)((int)param_1 + 0x50))))
     ) {
    iVar4 = -0x390;
  }
  else {
    param_4[1] = uVar5;
    param_4[2] = caller_r11;
    iVar4 = 0;
  }
  return iVar4;
}
