/* FatfsSectorOps (20 byte-swapped little-endian FAT16/32 sector/cluster I/O helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"

/* @k10d loop_transfer_data_chunks @ 0x1053bf8c
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iteratively transfers data chunks via a helper until the requested byte count is
 *   exhausted.
 * summary:
 *   Validates that each chunk size (param_3) is at least 2 and does not exceed the limit
 *   stored at param_1+0x4c. Calls validate_segmented_data_table to process a chunk, using
 *   the returned values in _cfg_24.iStack_20 and _cfg_24.uStack_1c to decrement the remaining count
 *   (param_4) and update the chunk size for the next iteration. Returns -0x390 on
 *   validation failure or propagates errors from the callee, and stores the final chunk
 *   size in *param_5 on success.
 * @end */

int __attribute__((noinline, noipa)) loop_transfer_data_chunks(int param_1,uint *param_2,uint param_3,int param_4,uint *param_5)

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
    iVar1 = validate_segmented_data_table((void *)param_1,param_2,param_4,&_cfg_24.uStack_24);
    if (iVar1 != 0) {
      return iVar1;
    }
    param_4 = param_4 - _cfg_24.iStack_20;
    _cfg_24.uStack_24 = _cfg_24.uStack_1c;
  } while (param_4 != 0);
  *param_5 = _cfg_24.uStack_1c;
  return 0;
}

/* @k10d write_swapped_word_to_buffer @ 0x1053bfe0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "fatfs_node_ops.h"

int write_swapped_word_to_buffer(void *param_1,uint *param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  /* stock frame offsets 0x2c..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[1];
    uint uStack_28;
  } frame_;
  int local_24;
  
  piVar4 = (int *)frame_.auStack_2c;
  frame_.uStack_28 = param_2[5];
  uVar1 = unsigned_divide(param_3,frame_.uStack_28);
  iVar3 = *(int *)((int)param_1 + 0x30);
  uVar2 = compute_modulo_10544c28(param_3,frame_.uStack_28);
  *piVar4 = (int)&local_24;
  iVar3 = allocate_lens_fw_segment(param_1,param_2,iVar3 + uVar1,1,(int *)*piVar4);
  if (iVar3 == 0) {
    iVar3 = *(int *)(local_24 + 8);
    if (*(int *)(local_24 + 0xc) != 1) {
      *(uint32_t *)(local_24 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)(local_24 + 4);
    }
    *(ushort *)(uVar2 * 2 + iVar3) =
         (ushort)((param_4 & 0xffff) << 8) | (ushort)((param_4 & 0xffff) >> 8);
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d process_lens_firmware_blocks @ 0x1053c070
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 858 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_swapped_word_to_buffer 0x1053bfe0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_media_io.h"
#include "fatfs_node_ops.h"
/* WARNING: Instruction at (ram,0x1053c1e0) overlaps instruction at (ram,0x1053c1de)
    */

int process_lens_firmware_blocks(void *param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  void *pvVar3;
  uint16_t *puVar4;
  int iVar5;
  ushort *puVar6;
  int *piVar7;
  uint uVar8;
  int *piVar9;
  /* stock frame offsets 0x68..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_68[1];
    int iStack_64;
    uint uStack_60;
    uint uStack_5c;
    uint uStack_58;
    uint uStack_54;
    int iStack_50;
    uint uStack_4c;
    int iStack_48;
    uint uStack_44;
    uint uStack_40;
    int iStack_3c;
    uint uStack_38;
    int* piStack_34;
    uint uStack_30;
    int iStack_2c;
    uint8_t auStack_28[4];
    uint8_t auStack_24[6];
    ushort uStack_1e;
    uint8_t tail_[4];
  } frame_;
  piVar9 = (int *)frame_.auStack_68;
  frame_.uStack_1e = (ushort)((uint)*(uint32_t *)((int)param_1 + 0x50) >> 8) & 0xff |
              (ushort)((*(uint *)((int)param_1 + 0x50) & 0xff) << 8);
  frame_.iStack_2c = 0;
  frame_.uStack_30 = unsigned_divide(*(uint *)((int)param_1 + 0x4c),param_2[5]);
  uVar1 = compute_modulo_10544c28(*(uint *)((int)param_1 + 0x4c),param_2[5]);
  if (uVar1 != 0) {
    frame_.uStack_30 = frame_.uStack_30 + 1;
  }
  if (*param_2 == frame_.uStack_30) {
    frame_.piStack_34 = (int *)param_2[9];
    if (*(int *)((int)frame_.piStack_34 + 0xc) != 1) {
      *(uint32_t *)((int)frame_.piStack_34 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)((int)frame_.piStack_34 + 4);
    }
    *(uint *)((int)frame_.piStack_34 + 4) = *param_2;
    puVar4 = *(uint16_t **)((int)frame_.piStack_34 + 8);
    *puVar4 = 0xf8ff;
    puVar4[1] = 0xffff;
    frame_.uStack_38 = *(uint *)((int)param_1 + 0x4c);
    uVar1 = 0;
    frame_.iStack_3c = 2;
    puVar6 = puVar4 + 2;
    frame_.iStack_64 = 2;
    for (frame_.uStack_40 = 2; frame_.iStack_64 = frame_.iStack_64 + 1, frame_.uStack_40 < frame_.uStack_38; frame_.uStack_40 = frame_.uStack_40 + 1)
    {
      if (*puVar6 == frame_.uStack_1e) {
        frame_.iStack_2c = frame_.iStack_2c + 1;
        if (uVar1 != 0) {
          insert_lens_fw_block((int)param_2,frame_.iStack_3c,uVar1);
        }
        uVar1 = 0;
        frame_.iStack_3c = frame_.iStack_64;
      }
      else {
        uVar1 = uVar1 + 1;
        *puVar6 = 0;
      }
      puVar6 = puVar6 + 1;
    }
    if (uVar1 != 0) {
      insert_lens_fw_block((int)param_2,frame_.iStack_3c,uVar1);
    }
  }
  else {
    frame_.uStack_44 = 0;
    iVar2 = iterate_struct_array_entries(param_1,param_2);
    if (iVar2 != 0) {
      return iVar2;
    }
    piVar7 = (int *)param_2[9];
    uVar1 = *param_2;
    iVar5 = *(int *)((int)param_1 + 0x30);
    pvVar3 = (void *)piVar7[2];
    *piVar9 = (int)frame_.auStack_28;
    iVar2 = write_buffer_via_virtual_method(param_1,iVar5,uVar1,pvVar3,(int *)*piVar9);
    frame_.iStack_48 = iVar5;
    frame_.piStack_34 = piVar7;
    if (iVar2 != 0) {
      if (iVar2 == -6) {
        return -6;
      }
      return -0x385;
    }
    piVar7[1] = *param_2;
    puVar4 = (uint16_t *)piVar7[2];
    *puVar4 = 0xf8ff;
    puVar4[1] = 0xffff;
    puVar6 = puVar4 + 2;
    frame_.uStack_4c = param_2[5] * uVar1;
    frame_.iStack_50 = 2;
    frame_.uStack_54 = 2;
    frame_.uStack_58 = 2;
    uVar8 = 0;
    do {
      frame_.uStack_60 = frame_.uStack_58;
      if (*(uint *)((int)param_1 + 0x4c) < frame_.uStack_4c) {
        frame_.uStack_4c = *(uint *)((int)param_1 + 0x4c);
      }
      for (; frame_.uStack_60 = frame_.uStack_60 + 1, frame_.uStack_58 < frame_.uStack_4c; frame_.uStack_58 = frame_.uStack_58 + 1) {
        if (*puVar6 == frame_.uStack_1e) {
          frame_.iStack_2c = frame_.iStack_2c + 1;
          if (uVar8 != 0) {
            insert_lens_fw_block((int)param_2,frame_.uStack_54,uVar8);
          }
          uVar8 = 0;
          frame_.uStack_54 = frame_.uStack_60;
        }
        else {
          uVar8 = uVar8 + 1;
          if (*puVar6 != 0) {
            *puVar6 = 0;
            frame_.iStack_50 = frame_.iStack_50 + 1;
          }
        }
        puVar6 = puVar6 + 1;
      }
      if (frame_.iStack_50 != 0) {
        for (frame_.uStack_5c = 0; frame_.uStack_5c < *(uint *)((int)param_1 + 0x24); frame_.uStack_5c = frame_.uStack_5c + 1) {
          iVar2 = frame_.iStack_48 + frame_.uStack_5c * *(int *)((int)param_1 + 0x3c);
          iVar5 = frame_.piStack_34[2];
          *piVar9 = (int)frame_.auStack_24;
          iVar2 = transfer_data_via_virtual_method((int)param_1,iVar2,uVar1,iVar5,(int *)*piVar9);
          if (iVar2 != 0) {
            if (iVar2 == -6) {
              return -6;
            }
            return -0x386;
          }
        }
        frame_.iStack_50 = 0;
      }
      iVar2 = frame_.iStack_48 + uVar1;
      frame_.uStack_44 = frame_.uStack_44 + uVar1;
      frame_.iStack_48 = iVar2;
      if ((frame_.uStack_30 - frame_.uStack_44 < uVar1) && (uVar1 = frame_.uStack_30 - frame_.uStack_44, uVar1 == 0)) break;
      pvVar3 = (void *)frame_.piStack_34[2];
      *piVar9 = (int)frame_.auStack_28;
      iVar2 = write_buffer_via_virtual_method(param_1,iVar2,uVar1,pvVar3,(int *)*piVar9);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x385;
      }
      *frame_.piStack_34 = frame_.iStack_48;
      puVar6 = (ushort *)frame_.piStack_34[2];
      frame_.uStack_4c = param_2[5] * uVar1 + frame_.uStack_4c;
    } while (frame_.uStack_44 < frame_.uStack_30);
    if (uVar8 != 0) {
      insert_lens_fw_block((int)param_2,frame_.uStack_54,uVar8);
    }
    if (*frame_.piStack_34 != *(int *)((int)param_1 + 0x30)) {
      *frame_.piStack_34 = *(int *)((int)param_1 + 0x30);
      iVar2 = *(int *)((int)param_1 + 0x30);
      uVar1 = *param_2;
      pvVar3 = (void *)frame_.piStack_34[2];
      *piVar9 = (int)frame_.auStack_28;
      iVar2 = write_buffer_via_virtual_method(param_1,iVar2,uVar1,pvVar3,(int *)*piVar9);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x385;
      }
    }
  }
  param_2[6] = (*(int *)((int)param_1 + 0x4c) - frame_.iStack_2c) - 2;
  *(int *)((int)param_1 + 0x74) = frame_.iStack_2c;
  return 0;
}

/* @k10d run_sequential_subroutine_chain @ 0x1053c3ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Executes a three-step sequence of subroutines, releasing allocated resources if any
 *   step fails.
 * summary:
 *   The function sets a field in param_2 and calls allocate_lens_update_buffers_1053b1e4,
 *   then fetch_and_scan_buffer_segments, and finally transfer_data_in_chunks_1053cb50 in
 *   sequence. If any call returns a non-zero error, it calls fatfs_pool_free to
 *   free three pointers stored in param_2 (indices 3, 7, and 9) before returning the error
 *   code. The specific role of the subroutines is not determinable from the pseudocode
 *   alone.
 * @end */
#include "sdfs_driver.h"

int __attribute__((noinline, noipa)) run_sequential_subroutine_chain(int param_1,uint *param_2)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  /* stock frame offsets 0x1c..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_1c[1];
    uint8_t auStack_18[4];
  } frame_;
  piVar3 = (int *)frame_.auStack_1c;
  param_2[5] = *(uint *)(param_1 + 0xc) >> 2;
  iVar1 = allocate_lens_update_buffers_1053b1e4(param_1,param_2);
  if (iVar1 == 0) {
    iVar1 = fetch_and_scan_buffer_segments(param_1,param_2);
    if (iVar1 == 0) {
      uVar2 = *(uint *)(param_1 + 0x28);
      *piVar3 = (int)frame_.auStack_18;
      iVar1 = transfer_data_in_chunks_1053cb50(param_1,param_2,uVar2,1,(uint *)*piVar3);
      if (iVar1 != 0) {
        fatfs_pool_free((void *)param_2[9]);
        fatfs_pool_free((void *)param_2[3]);
        fatfs_pool_free((void *)param_2[7]);
        if ((iVar1 != -6) && (iVar1 != -0x385)) {
          iVar1 = -0x38e;
        }
      }
    }
    else {
      fatfs_pool_free((void *)param_2[9]);
      fatfs_pool_free((void *)param_2[3]);
      fatfs_pool_free((void *)param_2[7]);
    }
  }
  return iVar1;
}

/* @k10d fetch_and_scan_buffer_segments @ 0x1053c478
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Fetches data into a buffer in chunks and reports the offsets and lengths of non-zero
 *   segments.
 * summary:
 *   The function iterates through a buffer (param_2[9]) in chunks capped at 0x100 bytes,
 *   calling write_buffer_via_virtual_method to populate the memory. After each fetch, it
 *   scans the chunk for zero-valued words and calls insert_lens_fw_block to report the
 *   offset and length of each contiguous non-zero run. It returns 0 on success or specific
 *   error codes (0xfffffffa, 0xfffffc7b) if the transfer call fails.
 * @end */
#include "fatfs_media_io.h"
#include "fatfs_node_ops.h"

/* WARNING: Instruction at (ram,0x1053c534) overlaps instruction at (ram,0x1053c532)
    */

uint32_t __attribute__((noinline, noipa)) fetch_and_scan_buffer_segments(int param_1,uint *param_2)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  /* stock frame offsets 0x4c..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_4c[1];
    uint uStack_48;
    uint uStack_44;
    uint uStack_40;
    uint uStack_3c;
    int iStack_38;
    uint uStack_34;
    int iStack_30;
    int* piStack_2c;
    int* piStack_28;
    uint8_t auStack_24[4];
  } frame_;
  piVar7 = (int *)frame_.auStack_4c;
  frame_.uStack_34 = 0;
  frame_.uStack_3c = *param_2;
  if (0x100 < frame_.uStack_3c) {
    frame_.uStack_3c = 0x100;
  }
  frame_.uStack_44 = unsigned_divide(*(uint *)(param_1 + 0x4c),param_2[5]);
  uVar1 = compute_modulo_10544c28(*(uint *)(param_1 + 0x4c),param_2[5]);
  if (uVar1 != 0) {
    frame_.uStack_44 = frame_.uStack_44 + 1;
  }
  frame_.piStack_28 = (int *)param_2[9];
  frame_.piStack_28[1] = *param_2;
  piVar6 = (int *)frame_.piStack_28[2];
  frame_.iStack_30 = *(int *)(param_1 + 0x30);
  frame_.uStack_48 = *(uint *)(param_1 + 0x4c);
  uVar1 = 0;
  while( true ) {
    iVar3 = frame_.iStack_30;
    if (frame_.uStack_44 <= uVar1) {
      param_2[6] = frame_.uStack_34;
      param_2[8] = frame_.uStack_34;
      if (*frame_.piStack_28 != *(int *)(param_1 + 0x30)) {
        *frame_.piStack_28 = *(int *)(param_1 + 0x30);
        iVar3 = *(int *)(param_1 + 0x30);
        uVar1 = frame_.piStack_28[1];
        *piVar7 = (int)frame_.auStack_24;
        iVar3 = write_buffer_via_virtual_method((void *)param_1,iVar3,uVar1,piVar6,(int *)*piVar7);
        if (iVar3 != 0) {
          if (iVar3 == -6) {
            return 0xfffffffa;
          }
          return 0xfffffc7b;
        }
      }
      return 0;
    }
    uVar5 = frame_.uStack_3c;
    if (frame_.uStack_44 - uVar1 < frame_.uStack_3c) {
      uVar5 = frame_.uStack_44 - uVar1;
    }
    frame_.uStack_40 = uVar5;
    frame_.iStack_38 = uVar1 * param_2[5];
    *piVar7 = (int)frame_.auStack_24;
    iVar3 = write_buffer_via_virtual_method((void *)param_1,iVar3,uVar5,piVar6,(int *)*piVar7);
    if (iVar3 != 0) break;
    *frame_.piStack_28 = frame_.iStack_30;
    uVar1 = uVar1 + frame_.uStack_40;
    iVar3 = param_2[5] * frame_.uStack_40;
    frame_.iStack_30 = frame_.iStack_30 + frame_.uStack_40;
    if (frame_.uStack_48 < (uint)(frame_.iStack_38 + iVar3)) {
      iVar3 = frame_.uStack_48 - frame_.iStack_38;
    }
    frame_.piStack_2c = piVar6 + iVar3;
    piVar4 = piVar6;
    if (uVar1 == 0) {
      piVar4 = piVar6 + 2;
    }
    piVar2 = (int *)0x0;
    for (; piVar4 < frame_.piStack_2c; piVar4 = piVar4 + 1) {
      if (*piVar4 == 0) {
        if (piVar2 == (int *)0x0) {
          piVar2 = piVar4;
        }
      }
      else if (piVar2 != (int *)0x0) {
        uVar5 = (uint)((int)piVar4 - (int)piVar2) >> 2;
        insert_lens_fw_block((int)param_2,((uint)((int)piVar2 - (int)piVar6) >> 2) + frame_.iStack_38,uVar5);
        piVar2 = (int *)0x0;
        frame_.uStack_34 = frame_.uStack_34 + uVar5;
      }
    }
    if (piVar2 != (int *)0x0) {
      uVar5 = (uint)((int)piVar4 - (int)piVar2) >> 2;
      insert_lens_fw_block((int)param_2,((uint)((int)piVar2 - (int)piVar6) >> 2) + frame_.iStack_38,uVar5);
      frame_.uStack_34 = frame_.uStack_34 + uVar5;
    }
  }
  if (iVar3 == -6) {
    return 0xfffffffa;
  }
  return 0xfffffc7b;
}

/* @k10d write_swapped_data_range @ 0x1053c640
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a range of data to a destination buffer, performing byte-swapping and updating
 *   progress counters.
 * summary:
 *   The function calculates a destination address using unsigned_divide and
 *   compute_modulo_10544c28, then calls allocate_lens_fw_segment to perform the write. It
 *   iterates through a range of addresses, byte-swapping data (likely for endianness
 *   conversion) and updating progress counters in param_2. The module context
 *   'lens_firmware_update' suggests this is part of a firmware update process, but the
 *   function itself only handles data transfer and byte-swapping.
 * @end */
#include "fatfs_node_ops.h"

int __attribute__((noinline, noipa)) write_swapped_data_range(void *param_1,uint *param_2,uint param_3,uint param_4,uint param_5)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x3c..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[1];
    int iStack_38;
    int iStack_34;
    uint uStack_30;
    uint uStack_2c;
  } frame_;
  uint *local_28;
  
  piVar6 = (int *)frame_.auStack_3c;
  frame_.iStack_38 = *(int *)((int)param_1 + 0xc);
  uVar1 = unsigned_divide(param_3,param_2[5]);
  iVar3 = *(int *)((int)param_1 + 0x30);
  frame_.uStack_30 = compute_modulo_10544c28(param_3,param_2[5]);
  frame_.uStack_30 = frame_.uStack_30 << 2;
  *piVar6 = (int)&local_28;
  iVar3 = allocate_lens_fw_segment(param_1,param_2,iVar3 + uVar1,1,(int *)*piVar6);
  if (iVar3 == 0) {
    uVar4 = local_28[2];
    uVar1 = *(uint *)(frame_.uStack_30 + uVar4) >> 0x18 | (*(uint *)(frame_.uStack_30 + uVar4) & 0xff0000) >> 8 |
            (*(uint *)(frame_.uStack_30 + uVar4) & 0xff00) << 8 |
            (*(uint *)(frame_.uStack_30 + uVar4) & 0xf) << 0x18;
    if ((uVar1 == 0) || (uVar1 == *(uint *)((int)param_1 + 0x50))) {
      iVar3 = 0;
    }
    else {
      if (local_28[3] != 1) {
        local_28[3] = 1;
        param_2[1] = param_2[1] - local_28[1];
      }
      *(uint *)(frame_.uStack_30 + uVar4) =
           (param_5 & 0xff0000) >> 8 | param_5 >> 0x18 | (param_5 & 0xff00) << 8 | param_5 << 0x18;
      if (param_5 == 0) {
        param_2[6] = param_2[6] + 1;
      }
      else if (param_5 == *(uint *)((int)param_1 + 0x50)) {
        *(int *)((int)param_1 + 0x74) = *(int *)((int)param_1 + 0x74) + 1;
      }
      while (((1 < uVar1 && (uVar1 <= *(uint *)((int)param_1 + 0x4c))) && (uVar1 != param_4))) {
        frame_.uStack_2c = unsigned_divide(uVar1,param_2[5]);
        frame_.uStack_2c = *(int *)((int)param_1 + 0x30) + frame_.uStack_2c;
        uVar2 = compute_modulo_10544c28(uVar1,param_2[5]);
        uVar5 = frame_.uStack_2c;
        uVar2 = uVar2 << 2;
        frame_.uStack_30 = uVar2;
        if (*local_28 != frame_.uStack_2c) {
          *piVar6 = (int)&local_28;
          iVar3 = allocate_lens_fw_segment(param_1,param_2,uVar5,1,(int *)*piVar6);
          if (iVar3 != 0) {
            return iVar3;
          }
          uVar4 = local_28[2];
        }
        frame_.iStack_34 = 0;
        uVar5 = uVar1;
        while( true ) {
          iVar3 = frame_.iStack_34 + 1;
          uVar1 = *(uint *)(uVar2 + uVar4) >> 0x18 | (*(uint *)(uVar2 + uVar4) & 0xff0000) >> 8 |
                  (*(uint *)(uVar2 + uVar4) & 0xff00) << 8 |
                  (*(uint *)(uVar2 + uVar4) & 0xf) << 0x18;
          uVar2 = uVar2 + 4;
          frame_.iStack_34 = iVar3;
          if ((uVar1 != uVar5 + 1) || (*(uint *)((int)param_1 + 0x50) < uVar1)) break;
          if ((uVar1 == param_4) || (uVar5 = uVar1, local_28[1] * frame_.iStack_38 <= uVar2)) break;
        }
        if (local_28[3] != 1) {
          local_28[3] = 1;
          param_2[1] = param_2[1] - local_28[1];
        }
        fill_byte_array((char *)(uVar4 + frame_.uStack_30),0,iVar3 * 4);
        param_2[6] = param_2[6] + iVar3;
      }
      iVar3 = 0;
    }
  }
  return iVar3;
}

/* @k10d fill_buffer_with_byte_swapped_indices @ 0x1053c89e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Fills a buffer with byte-swapped index values, advancing through it in chunks via a
 *   helper call.
 * summary:
 *   The function computes a destination offset using unsigned_divide and
 *   compute_modulo_10544c28, then loops calling allocate_lens_fw_segment to obtain chunk
 *   sizes and offsets. For each chunk, it writes a sequence of byte-swapped (endianness-
 *   reversed) integer values into the buffer at the computed offset. It updates a counter
 *   in param_2[1] and returns an error code if allocate_lens_fw_segment fails. The specific
 *   data being written (indices vs firmware) is not determinable from the code alone.
 * @end */
#include "fatfs_node_ops.h"

int __attribute__((noinline, noipa)) fill_buffer_with_byte_swapped_indices(void *param_1,uint *param_2,uint *param_3)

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
  frame_.uStack_34 = *(uint *)((int)param_1 + 0xc);
  frame_.uStack_30 = (*param_3 + param_3[1]) - 1;
  uVar5 = *param_3;
  frame_.uStack_28 = unsigned_divide(uVar5,param_2[5]);
  frame_.uStack_28 = *(int *)((int)param_1 + 0x30) + frame_.uStack_28;
  uVar2 = compute_modulo_10544c28(uVar5,param_2[5]);
  uVar2 = uVar2 * 4;
  frame_.uStack_38 = unsigned_divide(uVar2 + param_3[1] * 4,frame_.uStack_34);
  uVar3 = compute_modulo_10544c28(uVar2 + param_3[1] * 4,frame_.uStack_34);
  uVar3 = frame_.uStack_38 + (uVar3 != 0);
LAB_1053c9d0:
  do {
    uVar1 = frame_.uStack_28;
    if (uVar3 == 0) {
      *(uint *)(uVar2 + frame_.iStack_2c) =
           (param_3[2] & 0xff0000) >> 8 | param_3[2] >> 0x18 | (param_3[2] & 0xff00) << 8 |
           param_3[2] << 0x18;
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
    uVar2 = uVar2 << 2;
    if (*(int *)(local_24 + 0xc) != 1) {
      *(uint32_t *)(local_24 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)(local_24 + 4);
    }
    do {
      if (frame_.uStack_30 <= uVar5) goto LAB_1053c9d0;
      uVar5 = uVar5 + 1;
      *(uint *)(uVar2 + frame_.iStack_2c) =
           (uVar5 & 0xff0000) >> 8 | uVar5 >> 0x18 | (uVar5 & 0xff00) << 8 | uVar5 * 0x1000000;
      uVar2 = uVar2 + 4;
    } while (uVar2 < *(int *)(local_24 + 4) * frame_.uStack_34);
    uVar2 = 0;
  } while( true );
}

/* @k10d process_data_block_sequence @ 0x1053ca0e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates through a sequence of data blocks, processing each via a helper and validating
 *   a final extracted value against a range.
 * summary:
 *   The function loops through blocks defined by parameters, calling
 *   allocate_lens_fw_segment for each. It accumulates a counter and extracts a value
 *   (unaff_r9) from the data stream. Finally, it checks if this value is within a range
 *   specified in the object at param_1 (offsets 0x4c-0x50), returning an error code if
 *   invalid or storing the result in param_4.
 * @end */
#include "fatfs_node_ops.h"

int __attribute__((noinline, noipa)) process_data_block_sequence(void *param_1,uint *param_2,uint param_3,uint *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint caller_r9 = 0;
  uint uVar6;
  int *piVar7;
  /* stock frame offsets 0x3c..0x2c: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[1];
    uint uStack_38;
    uint uStack_34;
    uint8_t tail_[4];
  } frame_;
  int local_2c;
  
  piVar7 = (int *)frame_.auStack_3c;
  uVar6 = *(uint *)((int)param_1 + 0xc);
  frame_.uStack_38 = *param_4;
  frame_.uStack_34 = unsigned_divide(frame_.uStack_38,param_2[5]);
  frame_.uStack_34 = *(int *)((int)param_1 + 0x30) + frame_.uStack_34;
  uVar2 = compute_modulo_10544c28(frame_.uStack_38,param_2[5]);
  uVar2 = uVar2 * 4;
  uVar3 = unsigned_divide(uVar2 + param_3 * 4,uVar6);
  uVar6 = compute_modulo_10544c28(uVar2 + param_3 * 4,uVar6);
  if (uVar6 != 0) {
    uVar3 = uVar3 + 1;
  }
  uVar6 = 0;
  do {
    uVar1 = frame_.uStack_34;
    *piVar7 = (int)&local_2c;
    iVar4 = allocate_lens_fw_segment(param_1,param_2,uVar1,uVar3,(int *)*piVar7);
    if (iVar4 != 0) {
      return iVar4;
    }
    iVar4 = *(int *)(local_2c + 8);
    for (iVar5 = *(int *)(local_2c + 4) * param_2[5] - (uVar2 >> 2); iVar5 != 0; iVar5 = iVar5 + -1)
    {
      caller_r9 = *(uint *)(uVar2 + iVar4) >> 0x18 | (*(uint *)(uVar2 + iVar4) & 0xff0000) >> 8 |
                 (*(uint *)(uVar2 + iVar4) & 0xff00) << 8 | (*(uint *)(uVar2 + iVar4) & 0xf) << 0x18
      ;
      uVar6 = uVar6 + 1;
      if ((frame_.uStack_38 + 1 != caller_r9) || (param_3 <= uVar6)) goto LAB_1053cb1a;
      frame_.uStack_38 = caller_r9;
      uVar2 = uVar2 + 4;
    }
    uVar3 = uVar3 - *(int *)(local_2c + 4);
    uVar2 = 0;
    frame_.uStack_34 = *(int *)(local_2c + 4) + frame_.uStack_34;
  } while (uVar3 != 0);
LAB_1053cb1a:
  if ((caller_r9 < 2) ||
     ((*(uint *)((int)param_1 + 0x4c) < caller_r9 && (caller_r9 <= *(uint *)((int)param_1 + 0x50)))))
  {
    iVar4 = -0x390;
  }
  else {
    param_4[1] = uVar6;
    param_4[2] = caller_r9;
    iVar4 = 0;
  }
  return iVar4;
}

/* @k10d transfer_data_in_chunks_1053cb50 @ 0x1053cb50
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transfers a buffer in chunks by repeatedly calling a per-chunk transfer routine until
 *   the total byte count is exhausted.
 * summary:
 *   Loops over param_4 (total bytes), calling process_data_block_sequence with a chunk size
 *   (param_3) and a destination pointer (param_2). It validates that each chunk size is at
 *   least 2 and does not exceed a limit stored at param_1+0x4c, returning -0x390 on
 *   failure. On success, it stores the final chunk size in *param_5. The caller context
 *   suggests this is part of a firmware update process, but the function itself performs
 *   generic chunked data transfer.
 * @end */

int __attribute__((noinline, noipa)) transfer_data_in_chunks_1053cb50(int param_1,void *param_2,uint param_3,int param_4,uint *param_5)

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
    iVar1 = process_data_block_sequence((void *)param_1,param_2,param_4,&_cfg_24.uStack_24);
    if (iVar1 != 0) {
      return iVar1;
    }
    param_4 = param_4 - _cfg_24.iStack_20;
    _cfg_24.uStack_24 = _cfg_24.uStack_1c;
  } while (param_4 != 0);
  *param_5 = _cfg_24.uStack_1c;
  return 0;
}

/* @k10d store_swapped_word_at_offset @ 0x1053cba4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Computes a destination offset and stores a byte-swapped 32-bit word at that location in
 *   a buffer.
 * summary:
 *   The function calls unsigned_divide and compute_modulo_10544c28 to derive an index and
 *   offset. It invokes allocate_lens_fw_segment with a pointer to a local structure, likely
 *   to retrieve or update buffer metadata. If successful, it byte-swaps param_4 and writes
 *   it to the calculated address, adjusting a counter in param_2 if a flag in the local
 *   structure is not set.
 * @end */
#include "fatfs_node_ops.h"

int store_swapped_word_at_offset(void *param_1,uint *param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  /* stock frame offsets 0x2c..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[1];
    uint uStack_28;
  } frame_;
  int local_24;
  
  piVar4 = (int *)frame_.auStack_2c;
  frame_.uStack_28 = param_2[5];
  uVar1 = unsigned_divide(param_3,frame_.uStack_28);
  iVar3 = *(int *)((int)param_1 + 0x30);
  uVar2 = compute_modulo_10544c28(param_3,frame_.uStack_28);
  *piVar4 = (int)&local_24;
  iVar3 = allocate_lens_fw_segment(param_1,param_2,iVar3 + uVar1,1,(int *)*piVar4);
  if (iVar3 == 0) {
    iVar3 = *(int *)(local_24 + 8);
    if (*(int *)(local_24 + 0xc) != 1) {
      *(uint32_t *)(local_24 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)(local_24 + 4);
    }
    *(uint *)(uVar2 * 4 + iVar3) =
         (param_4 & 0xff0000) >> 8 | param_4 >> 0x18 | (param_4 & 0xff00) << 8 | param_4 << 0x18;
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d process_block_buffer_with_gaps @ 0x1053cc46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 854 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after store_swapped_word_at_offset 0x1053cba4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_media_io.h"
#include "fatfs_node_ops.h"
/* WARNING: Instruction at (ram,0x1053cdba) overlaps instruction at (ram,0x1053cdb8)
    */

int process_block_buffer_with_gaps(void *param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  void *pvVar3;
  uint32_t *puVar4;
  int iVar5;
  uint *puVar6;
  int *piVar7;
  uint uVar8;
  int *piVar9;
  /* stock frame offsets 0x68..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_68[1];
    int iStack_64;
    uint uStack_60;
    uint uStack_5c;
    uint uStack_58;
    uint uStack_54;
    int iStack_50;
    uint uStack_4c;
    int iStack_48;
    uint uStack_44;
    uint uStack_40;
    int iStack_3c;
    uint uStack_38;
    int* piStack_34;
    uint uStack_30;
    int iStack_2c;
    uint uStack_28;
    uint8_t auStack_24[4];
    uint8_t auStack_20[4];
    uint8_t tail_[4];
  } frame_;
  piVar9 = (int *)frame_.auStack_68;
  frame_.uStack_28 = (*(uint *)((int)param_1 + 0x50) | 0xff0000) >> 8 |
              *(uint *)((int)param_1 + 0x50) >> 0x18 |
              (*(uint *)((int)param_1 + 0x50) | 0xff00) << 8 | *(int *)((int)param_1 + 0x50) << 0x18
  ;
  frame_.iStack_2c = 0;
  frame_.uStack_30 = unsigned_divide(*(uint *)((int)param_1 + 0x4c),param_2[5]);
  uVar1 = compute_modulo_10544c28(*(uint *)((int)param_1 + 0x4c),param_2[5]);
  if (uVar1 != 0) {
    frame_.uStack_30 = frame_.uStack_30 + 1;
  }
  if (*param_2 == frame_.uStack_30) {
    frame_.piStack_34 = (int *)param_2[9];
    if (*(int *)((int)frame_.piStack_34 + 0xc) != 1) {
      *(uint32_t *)((int)frame_.piStack_34 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)((int)frame_.piStack_34 + 4);
    }
    *(uint *)((int)frame_.piStack_34 + 4) = *param_2;
    puVar4 = *(uint32_t **)((int)frame_.piStack_34 + 8);
    *puVar4 = 0xffffffff;
    puVar4[1] = 0xffffffff;
    frame_.uStack_38 = *(uint *)((int)param_1 + 0x4c);
    uVar1 = 0;
    frame_.iStack_3c = 2;
    puVar6 = puVar4 + 2;
    frame_.iStack_64 = 2;
    for (frame_.uStack_40 = 2; frame_.iStack_64 = frame_.iStack_64 + 1, frame_.uStack_40 < frame_.uStack_38; frame_.uStack_40 = frame_.uStack_40 + 1)
    {
      if (*puVar6 == frame_.uStack_28) {
        frame_.iStack_2c = frame_.iStack_2c + 1;
        if (uVar1 != 0) {
          insert_lens_fw_block((int)param_2,frame_.iStack_3c,uVar1);
        }
        uVar1 = 0;
        frame_.iStack_3c = frame_.iStack_64;
      }
      else {
        uVar1 = uVar1 + 1;
        *puVar6 = 0;
      }
      puVar6 = puVar6 + 1;
    }
    if (uVar1 != 0) {
      insert_lens_fw_block((int)param_2,frame_.iStack_3c,uVar1);
    }
  }
  else {
    frame_.uStack_44 = 0;
    iVar2 = iterate_struct_array_entries(param_1,param_2);
    if (iVar2 != 0) {
      return iVar2;
    }
    piVar7 = (int *)param_2[9];
    uVar1 = *param_2;
    iVar5 = *(int *)((int)param_1 + 0x30);
    pvVar3 = (void *)piVar7[2];
    *piVar9 = (int)frame_.auStack_24;
    iVar2 = write_buffer_via_virtual_method(param_1,iVar5,uVar1,pvVar3,(int *)*piVar9);
    frame_.iStack_48 = iVar5;
    frame_.piStack_34 = piVar7;
    if (iVar2 != 0) {
      if (iVar2 == -6) {
        return -6;
      }
      return -0x385;
    }
    piVar7[1] = *param_2;
    puVar4 = (uint32_t *)piVar7[2];
    *puVar4 = 0xffffffff;
    puVar4[1] = 0xffffffff;
    puVar6 = puVar4 + 2;
    frame_.uStack_4c = param_2[5] * uVar1;
    frame_.iStack_50 = 2;
    frame_.uStack_54 = 2;
    frame_.uStack_58 = 2;
    uVar8 = 0;
    do {
      frame_.uStack_60 = frame_.uStack_58;
      if (*(uint *)((int)param_1 + 0x4c) < frame_.uStack_4c) {
        frame_.uStack_4c = *(uint *)((int)param_1 + 0x4c);
      }
      for (; frame_.uStack_60 = frame_.uStack_60 + 1, frame_.uStack_58 < frame_.uStack_4c; frame_.uStack_58 = frame_.uStack_58 + 1) {
        if (*puVar6 == frame_.uStack_28) {
          frame_.iStack_2c = frame_.iStack_2c + 1;
          if (uVar8 != 0) {
            insert_lens_fw_block((int)param_2,frame_.uStack_54,uVar8);
          }
          uVar8 = 0;
          frame_.uStack_54 = frame_.uStack_60;
        }
        else {
          uVar8 = uVar8 + 1;
          if (*puVar6 != 0) {
            *puVar6 = 0;
            frame_.iStack_50 = frame_.iStack_50 + 1;
          }
        }
        puVar6 = puVar6 + 1;
      }
      if (frame_.iStack_50 != 0) {
        for (frame_.uStack_5c = 0; frame_.uStack_5c < *(uint *)((int)param_1 + 0x24); frame_.uStack_5c = frame_.uStack_5c + 1) {
          iVar2 = frame_.iStack_48 + frame_.uStack_5c * *(int *)((int)param_1 + 0x3c);
          iVar5 = frame_.piStack_34[2];
          *piVar9 = (int)frame_.auStack_20;
          iVar2 = transfer_data_via_virtual_method((int)param_1,iVar2,uVar1,iVar5,(int *)*piVar9);
          if (iVar2 != 0) {
            if (iVar2 == -6) {
              return -6;
            }
            return -0x386;
          }
        }
        frame_.iStack_50 = 0;
      }
      iVar2 = frame_.iStack_48 + uVar1;
      frame_.uStack_44 = frame_.uStack_44 + uVar1;
      frame_.iStack_48 = iVar2;
      if ((frame_.uStack_30 - frame_.uStack_44 < uVar1) && (uVar1 = frame_.uStack_30 - frame_.uStack_44, uVar1 == 0)) break;
      pvVar3 = (void *)frame_.piStack_34[2];
      *piVar9 = (int)frame_.auStack_24;
      iVar2 = write_buffer_via_virtual_method(param_1,iVar2,uVar1,pvVar3,(int *)*piVar9);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x385;
      }
      *frame_.piStack_34 = frame_.iStack_48;
      puVar6 = (uint *)frame_.piStack_34[2];
      frame_.uStack_4c = param_2[5] * uVar1 + frame_.uStack_4c;
    } while (frame_.uStack_44 < frame_.uStack_30);
    if (uVar8 != 0) {
      insert_lens_fw_block((int)param_2,frame_.uStack_54,uVar8);
    }
    if (*frame_.piStack_34 != *(int *)((int)param_1 + 0x30)) {
      *frame_.piStack_34 = *(int *)((int)param_1 + 0x30);
      iVar2 = *(int *)((int)param_1 + 0x30);
      uVar1 = *param_2;
      pvVar3 = (void *)frame_.piStack_34[2];
      *piVar9 = (int)frame_.auStack_24;
      iVar2 = write_buffer_via_virtual_method(param_1,iVar2,uVar1,pvVar3,(int *)*piVar9);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x385;
      }
    }
  }
  uVar1 = (*(int *)((int)param_1 + 0x4c) - frame_.iStack_2c) - 2;
  param_2[6] = uVar1;
  param_2[8] = uVar1;
  *(int *)((int)param_1 + 0x74) = frame_.iStack_2c;
  return 0;
}

/* @k10d send_swapped_word_to_device @ 0x1053cf9c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Byte-swaps a 32-bit word from a source buffer and sends it via a communication routine
 *   if the update state is active.
 * summary:
 *   Checks if the state flag at param_1+0x78 is zero. If so, it reads a 32-bit word from
 *   param_2+0x18, byte-swaps it to big-endian, and passes it to write_two_buffer_blocks
 *   with a length of 4 and a flag of 0x1e8. On success, it advances the source pointer
 *   (param_2+0x20) to match the read pointer. The module context suggests this is part of a
 *   firmware update process, but the specific target (lens) is not confirmed by the code
 *   itself.
 * @end */
#include "fatfs_media_io.h"

int send_swapped_word_to_device(int param_1,void *param_2)

{
  int iVar1;
  uint uVar2;
  uint uStack_10;
  
  if (*(int *)(param_1 + 0x78) == 0) {
    uVar2 = *(uint *)((int)param_2 + 0x18);
    if (uVar2 == *(uint *)((int)param_2 + 0x20)) {
      iVar1 = 0;
    }
    else {
      uStack_10 = (uVar2 & 0xff0000) >> 8 | uVar2 >> 0x18 | (uVar2 & 0xff00) << 8 | uVar2 << 0x18;
      iVar1 = write_two_buffer_blocks(param_1,*(uint32_t *)(param_1 + 0x2c),*(uint32_t *)(param_1 + 0x2c),
                           &uStack_10,4,0x1e8);
      if (iVar1 == 0) {
        *(uint32_t *)((int)param_2 + 0x20) = *(uint32_t *)((int)param_2 + 0x18);
      }
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d allocate_lens_update_buffer_1053d014 @ 0x1053d014
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x28-byte buffer and dispatches to a type-specific lens firmware update
 *   routine based on the value at param_1+0x48.
 * summary:
 *   The function calls fatfs_pool_alloc to allocate 0x28 bytes (40 bytes). If allocation
 *   fails, it returns -0xc. On success, it zeroes the buffer via fill_byte_array and reads
 *   a type identifier from offset 0x48 of the context structure. It then branches to one of
 *   three callees (run_sequential_subroutine_chain, init_lens_update_context_1053b932, or
 *   allocate_lens_update_buffers_1053b310) depending on whether the type is 4, 2, or 1. If
 *   the selected routine returns 0, the buffer pointer is stored at offset 0x68 of the
 *   context; otherwise, the buffer is freed via fatfs_pool_free. This fits the
 *   'lens_firmware_update' module context.
 * @end */
#include "sdfs_driver.h"

int allocate_lens_update_buffer_1053d014(void *param_1)

{
  uint *puVar1;
  int iVar2;
  
  puVar1 = (uint *)fatfs_pool_alloc((void *)0x28);
  if (puVar1 == (uint *)0x0) {
    iVar2 = -0xc;
  }
  else {
    fill_byte_array(puVar1,0,0x28);
    iVar2 = *(int *)((int)param_1 + 0x48);
    *(uint32_t *)((int)param_1 + 0x74) = 0;
    if (iVar2 == 4) {
      iVar2 = run_sequential_subroutine_chain((int)param_1,puVar1);
    }
    else if (iVar2 == 2) {
      iVar2 = init_lens_update_context_1053b932((int)param_1,puVar1);
    }
    else if (iVar2 == 1) {
      iVar2 = allocate_lens_update_buffers_1053b310((int)param_1,puVar1);
    }
    else {
      iVar2 = -0x321;
    }
    if (iVar2 == 0) {
      *(uint **)((int)param_1 + 0x68) = puVar1;
      iVar2 = 0;
    }
    else {
      fatfs_pool_free(puVar1);
    }
  }
  return iVar2;
}

/* @k10d release_lens_update_context_1053d0ac @ 0x1053d0ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Frees the lens firmware update context object and its three internal sub-objects.
 * summary:
 *   Retrieves a pointer from offset 0x68 of the input structure. If non-null, it calls
 *   fatfs_pool_free on three sub-pointers at offsets 0xc, 0x1c, and 0x24 of
 *   that object, then calls fatfs_pool_free on the object itself. Finally, it
 *   nulls the pointer at offset 0x68. This pattern is consistent with a destructor or
 *   cleanup routine for a lens firmware update state structure.
 * @end */
#include "sdfs_driver.h"

uint32_t release_lens_update_context_1053d0ac(int param_1)

{
  void *pvVar1;
  
  pvVar1 = *(void **)(param_1 + 0x68);
  if (pvVar1 != 0) {
    fatfs_pool_free(*(void **)((int)pvVar1 + 0xc));
    fatfs_pool_free(*(void **)((int)pvVar1 + 0x1c));
    fatfs_pool_free(*(void **)((int)pvVar1 + 0x24));
    fatfs_pool_free(pvVar1);
    *(uint32_t *)(param_1 + 0x68) = 0;
  }
  return 0;
}

/* @k10d dispatch_lens_fw_update_step_1053d0fa @ 0x1053d0fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t dispatch_lens_fw_update_step_1053d0fa(void *param_1,uint *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)((int)param_1 + 0x48);
  if (iVar2 == 4) {
    uVar1 = fetch_and_scan_buffer_segments((int)param_1,param_2);
  }
  else if (iVar2 == 2) {
    uVar1 = write_buffer_in_chunks_1053b988((int)param_1,param_2);
  }
  else if (iVar2 == 1) {
    uVar1 = scan_lens_fw_update_blocks((int)param_1,(int)param_2);
  }
  else {
    uVar1 = 0xfffffcdf;
  }
  return uVar1;
}

/* @k10d dispatch_lens_fw_update_step_1053d138 @ 0x1053d138
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

int dispatch_lens_fw_update_step_1053d138(void *param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint *puVar2;
  
  iVar1 = *(int *)((int)param_1 + 0x48);
  puVar2 = *(uint **)((int)param_1 + 0x68);
  if (iVar1 == 4) {
    iVar1 = write_swapped_data_range(param_1,puVar2,param_2,param_3,param_4);
  }
  else if (iVar1 == 2) {
    iVar1 = process_sequential_data_blocks(param_1,puVar2,param_2,param_3,param_4);
  }
  else if (iVar1 == 1) {
    iVar1 = write_lens_fw_byte(param_1,puVar2,param_2,param_3,param_4);
  }
  else {
    iVar1 = -0x321;
  }
  return iVar1;
}

/* @k10d loop_process_param_blocks @ 0x1053d1a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after dispatch_lens_fw_update_step_1053d138 0x1053d138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_transfer_ops.h"
#include "fatfs_node_ops.h"
/* WARNING: Instruction at (ram,0x1053d1e6) overlaps instruction at (ram,0x1053d1e4)
    */

int loop_process_param_blocks(void *param_1,uint param_2)

{
  int iVar1;
  uint uStack_14;
  
  do {
    iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,param_2,1,&uStack_14);
    if (iVar1 != 0) {
      return iVar1;
    }
    clear_lens_update_entry(param_1,param_2);
    iVar1 = dispatch_lens_update_step((int)param_1,param_2,0);
    if (iVar1 != 0) {
      return iVar1;
    }
    if (uStack_14 < 2) {
      return 0;
    }
    param_2 = uStack_14;
  } while (uStack_14 <= *(uint *)((int)param_1 + 0x4c));
  return 0;
}

/* @k10d dispatch_lens_fw_update_step_1053d1f0 @ 0x1053d1f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Routes a lens firmware update operation to a handler based on a state field in the
 *   context object.
 * summary:
 *   Reads a state integer from offset 0x48 and a pointer from offset 0x68 of the context
 *   object (param_1). Depending on the state value (1, 2, or 4), it calls one of three
 *   specific handler functions, passing the context, the pointer, and param_2. Returns
 *   -0x321 if the state is not one of the expected values. The module context indicates
 *   this is part of the lens CPU firmware update process.
 * @end */

int dispatch_lens_fw_update_step_1053d1f0(int param_1,void *param_2)

{
  int iVar1;
  uint *puVar2;
  
  iVar1 = *(int *)(param_1 + 0x48);
  puVar2 = *(uint **)(param_1 + 0x68);
  if (iVar1 == 4) {
    iVar1 = fill_buffer_with_byte_swapped_indices((void *)param_1,puVar2,param_2);
  }
  else if (iVar1 == 2) {
    iVar1 = transmit_data_block_with_progress((void *)param_1,puVar2,param_2);
  }
  else if (iVar1 == 1) {
    iVar1 = pack_lens_fw_crc_table(param_1,puVar2,param_2);
  }
  else {
    iVar1 = -0x321;
  }
  return iVar1;
}

/* @k10d dispatch_lens_fw_update @ 0x1053d24c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Routes a lens firmware update operation to a handler based on the state stored at
 *   offset 0x48.
 * summary:
 *   Checks if param_2 is zero and returns -999 if so. Otherwise, reads a state integer from
 *   param_1+0x48 and a pointer from param_1+0x68. It dispatches to one of three callees
 *   (process_data_block_sequence, validate_segmented_data_table, or
 *   decode_packed_nibble_value) depending on whether the state is 4, 2, or 1, respectively.
 *   Returns -0x321 if the state is unrecognized.
 * @end */
#include "runtime_lib_ops.h"

int dispatch_lens_fw_update(int param_1,int param_2,void *param_3)

{
  int iVar1;
  uint *puVar2;
  
  if (param_2 == 0) {
    iVar1 = -999;
  }
  else {
    puVar2 = *(uint **)(param_1 + 0x68);
    iVar1 = *(int *)(param_1 + 0x48);
    if (iVar1 == 4) {
      iVar1 = process_data_block_sequence((void *)param_1,puVar2,param_2,param_3);
    }
    else if (iVar1 == 2) {
      iVar1 = validate_segmented_data_table((void *)param_1,puVar2,param_2,param_3);
    }
    else if (iVar1 == 1) {
      iVar1 = rt_decode_packed_nibble_value(param_1,puVar2,param_2,param_3);
    }
    else {
      iVar1 = -0x321;
    }
  }
  return iVar1;
}

/* @k10d dispatch_lens_fw_update_step_1053d2bc @ 0x1053d2bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Dispatches a lens firmware update operation to a handler based on the current state
 *   stored in the context object.
 * summary:
 *   Checks the state field at offset 0x48 of the context object (param_1). If the state is
 *   1, 2, or 4, it calls the corresponding handler (transfer_buffer_in_chunks_1053b78e,
 *   loop_transfer_data_chunks, or transfer_data_in_chunks_1053cb50) passing the context, a
 *   pointer from offset 0x68, and the input parameters. If param_3 is zero, it directly
 *   sets *param_4 to param_2 and returns 0. Returns -0x321 for unknown states. The module
 *   context indicates this is part of the lens firmware update process.
 * @end */

int __attribute__((noinline, noipa)) dispatch_lens_fw_update_step_1053d2bc(int param_1,uint param_2,int param_3,uint *param_4)

{
  int iVar1;
  uint *puVar2;
  
  if (param_3 == 0) {
    *param_4 = param_2;
    iVar1 = 0;
  }
  else {
    puVar2 = *(uint **)(param_1 + 0x68);
    iVar1 = *(int *)(param_1 + 0x48);
    if (iVar1 == 4) {
      iVar1 = transfer_data_in_chunks_1053cb50(param_1,puVar2,param_2,param_3,param_4);
    }
    else if (iVar1 == 2) {
      iVar1 = loop_transfer_data_chunks(param_1,puVar2,param_2,param_3,param_4);
    }
    else if (iVar1 == 1) {
      iVar1 = transfer_buffer_in_chunks_1053b78e(param_1,puVar2,param_2,param_3,param_4);
    }
    else {
      iVar1 = -0x321;
    }
  }
  return iVar1;
}
