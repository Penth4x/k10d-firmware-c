/* FatfsNodeOps (18 FATFS node operation helpers) */
#include "frv_intrinsics.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"

/* @k10d dispatch_lens_update_step @ 0x1053d32c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Routes a lens firmware update operation to a handler based on the current state field,
 *   then increments a success counter.
 * summary:
 *   Reads a state integer from offset 0x48 of the context object and dispatches to one of
 *   three handlers (write_packed_nibble_to_buffer, write_swapped_word_to_buffer,
 *   store_swapped_word_at_offset) depending on whether the state is 1, 2, or 4. If the
 *   handler returns 0 (success), it increments a counter at offset 0x74 if param_3 matches
 *   the value at offset 0x50, or increments a field in the sub-object at offset 0x68 if
 *   param_3 is 0. Returns the handler's status code or -0x321 for unknown states.
 * @end */

int dispatch_lens_update_step(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint *puVar2;
  
  puVar2 = *(uint **)(param_1 + 0x68);
  iVar1 = *(int *)(param_1 + 0x48);
  if (iVar1 == 4) {
    iVar1 = store_swapped_word_at_offset((void *)param_1,puVar2,param_2,param_3);
  }
  else if (iVar1 == 2) {
    iVar1 = write_swapped_word_to_buffer((void *)param_1,puVar2,param_2,param_3);
  }
  else if (iVar1 == 1) {
    iVar1 = write_packed_nibble_to_buffer(param_1,puVar2,param_2,param_3);
  }
  else {
    iVar1 = -0x321;
  }
  if (iVar1 == 0) {
    if (param_3 == 0) {
      puVar2[6] = puVar2[6] + 1;
    }
    else if (param_3 == *(int *)(param_1 + 0x50)) {
      *(int *)(param_1 + 0x74) = *(int *)(param_1 + 0x74) + 1;
    }
  }
  return iVar1;
}

/* @k10d read_data_into_buffer @ 0x1053d3a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 298 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after dispatch_lens_update_step 0x1053d32c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "sdfs_driver.h"
int read_data_into_buffer(int param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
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
  uVar1 = fatfs_pool_alloc((void *)0x40);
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
        fatfs_pool_free(*(void **)(param_2 + 0x2c));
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

/* @k10d insert_lens_fw_block @ 0x1053d4d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Inserts or merges a lens firmware block (address, size) into a sorted list of up to 10
 *   entries.
 * summary:
 *   Takes a pointer to a structure (param_1) whose field at offset 0x1c points to an array
 *   of 8-byte entries (address, size). It searches the array for an existing entry that
 *   matches param_2 (address) or param_2+param_3 (end address), merging the size if found.
 *   If no match is found, it inserts the new block at the position that maintains sorted
 *   order by address, or appends it if the list is full/empty. The context
 *   'lens_firmware_update' suggests this manages the list of firmware chunks to be written
 *   to the lens.
 * @end */

void insert_lens_fw_block(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = 0;
  uVar4 = 0x7fffffff;
  iVar1 = *(int *)(param_1 + 0x1c);
  iVar2 = 0;
  iVar3 = 0;
  while( true ) {
    if (9 < iVar2) {
      if (uVar4 < param_3) {
        *(int *)(iVar5 * 8 + iVar1) = param_2;
        *(uint *)(iVar1 + iVar5 * 8 + 4) = param_3;
      }
      return;
    }
    if (*(int *)(iVar1 + iVar3 + 4) + *(int *)(iVar3 + iVar1) == param_2) {
      iVar1 = iVar1 + iVar2 * 8;
      *(uint *)(iVar1 + 4) = *(int *)(iVar1 + 4) + param_3;
      return;
    }
    if (*(int *)(iVar3 + iVar1) == (int)(param_2 + param_3)) {
      *(int *)(iVar2 * 8 + iVar1) = param_2;
      iVar1 = iVar1 + iVar2 * 8;
      *(uint *)(iVar1 + 4) = *(int *)(iVar1 + 4) + param_3;
      return;
    }
    if (*(int *)(iVar1 + iVar3 + 4) == 0) break;
    if (*(uint *)(iVar1 + iVar3 + 4) < uVar4) {
      uVar4 = *(uint *)(iVar1 + iVar3 + 4);
      iVar5 = iVar2;
    }
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 8;
  }
  *(int *)(iVar2 * 8 + iVar1) = param_2;
  *(uint *)(iVar1 + iVar2 * 8 + 4) = param_3;
  return;
}

/* @k10d merge_lens_fw_block_entry @ 0x1053d582
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Updates a lens firmware block descriptor by merging a new size into a matching entry or
 *   zeroing it.
 * summary:
 *   Iterates over an array of 8-byte descriptors (0x50 bytes total) found via a pointer
 *   chain in param_1. It locates an entry whose first field matches the sum of param_2[0]
 *   and param_2[1]. If found, it merges the second field (size) using a split-add
 *   algorithm; otherwise, it resets the entry to zero. The function is part of the lens
 *   firmware update module.
 * @end */

uint32_t merge_lens_fw_block_entry(void *param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  piVar2 = (int *)0x0;
  piVar1 = (int *)0x0;
  iVar4 = *(int *)(*(int *)((int)param_1 + 0x68) + 0x1c);
  for (iVar3 = 0; iVar3 < 0x50; iVar3 = iVar3 + 8) {
    if (*(int *)(iVar4 + iVar3 + 4) != 0) {
      if (*(int *)(iVar3 + iVar4) == *param_2 + param_2[1]) {
        piVar2 = (int *)(iVar4 + iVar3);
      }
      if ((piVar1 == (int *)0x0) || ((uint)piVar1[1] < *(uint *)(iVar4 + iVar3 + 4))) {
        piVar1 = (int *)(iVar4 + iVar3);
      }
    }
  }
  if (piVar2 != (int *)0x0) {
    if ((piVar2 == piVar1) && ((uint)param_2[1] <= (uint)piVar2[1])) {
      uVar5 = (uint)(piVar2[1] + param_2[1]) >> 1;
      *piVar2 = *param_2 + uVar5;
      piVar2[1] = (piVar2[1] + param_2[1]) - uVar5;
    }
    else {
      *piVar2 = 0;
      piVar2[1] = 0;
    }
  }
  return 0;
}

/* @k10d allocate_lens_fw_buffer_1053d612 @ 0x1053d612
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a contiguous block of memory from a lens firmware update buffer pool,
 *   returning the pointer and size.
 * summary:
 *   The function manages a pool of memory blocks (up to 10, each 8 bytes: pointer + size)
 *   located at offset 0x68 of the context object. It first attempts to find a free block
 *   large enough for param_2. If none is found, it calls iterate_struct_array_entries and
 *   dispatch_lens_fw_update_step_1053d0fa, likely to expand the pool or free unused blocks,
 *   then retries. Upon success, it updates the block's size, the pool's total free count
 *   (puVar7[6]), and returns the allocated pointer and size in param_3. This is a standard
 *   memory allocator for the lens firmware update process.
 * @end */

int allocate_lens_fw_buffer_1053d612(void *param_1,uint param_2,uint32_t *param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  
  puVar7 = *(uint **)((int)param_1 + 0x68);
  if (puVar7[6] == 0) {
    iVar5 = -0x1c;
  }
  else {
    uVar6 = puVar7[7];
    while( true ) {
      iVar5 = 0;
      uVar4 = 0;
      iVar8 = 0;
      iVar3 = 0;
      iVar2 = 0;
      do {
        if (*(int *)(uVar6 + iVar2 + 4) != 0) {
          if (param_2 <= *(uint *)(uVar6 + iVar2 + 4)) {
            *param_3 = *(uint32_t *)(iVar3 * 8 + uVar6);
            param_3[1] = param_2;
            piVar1 = (int *)(iVar3 * 8 + uVar6);
            *piVar1 = *piVar1 + param_2;
            iVar8 = uVar6 + iVar3 * 8;
            *(uint *)(iVar8 + 4) = *(int *)(iVar8 + 4) - param_2;
            puVar7[6] = puVar7[6] - param_2;
            return 0;
          }
          if (uVar4 < *(uint *)(uVar6 + iVar2 + 4)) {
            uVar4 = *(uint *)(uVar6 + iVar2 + 4);
            iVar8 = iVar3;
          }
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 8;
      } while (iVar3 < 10);
      if (uVar4 != 0) break;
      iVar8 = iterate_struct_array_entries(param_1,puVar7);
      if (iVar8 != 0) {
        return iVar8;
      }
      iVar8 = dispatch_lens_fw_update_step_1053d0fa(param_1,puVar7);
      if (iVar8 != 0) {
        return iVar8;
      }
    }
    *param_3 = *(uint32_t *)(iVar8 * 8 + uVar6);
    param_3[1] = uVar4;
    piVar1 = (int *)(iVar8 * 8 + uVar6);
    *piVar1 = *piVar1 + uVar4;
    iVar8 = uVar6 + iVar8 * 8;
    *(uint *)(iVar8 + 4) = *(int *)(iVar8 + 4) - uVar4;
    puVar7[6] = puVar7[6] - uVar4;
  }
  return iVar5;
}

/* @k10d split_lens_fw_block @ 0x1053d6fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Splits a 5-word lens firmware block at an offset, adjusting head/tail lengths and
 *   copying shared metadata.
 * summary:
 *   Operates on a structure of 5-word records (likely lens firmware blocks/chunks) where
 *   field 0 is a start index, field 1 is a length, and fields 3/4 are shared metadata. If
 *   the requested split point is within the current block, it splits the block into two,
 *   updating the head length and creating a new tail record with the adjusted start index.
 *   If the split point is beyond the current block, it advances the head to the new index
 *   and then splits the resulting block. Returns a pointer to the head record. No callees
 *   are invoked.
 * @end */

int * split_lens_fw_block(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  
  iVar1 = *param_1;
  if (iVar1 == param_2) {
    piVar2 = param_1;
    if (param_3 < (uint)param_1[1]) {
      piVar3 = param_1 + param_3 * 5;
      *piVar3 = iVar1 + param_3;
      piVar3[1] = param_1[1] - param_3;
      piVar3[4] = param_1[4];
      piVar3[3] = param_1[3];
      param_1[1] = param_3;
    }
  }
  else {
    iVar1 = param_2 - iVar1;
    piVar2 = param_1 + iVar1 * 5;
    *piVar2 = param_2;
    piVar2[1] = param_1[1] - iVar1;
    piVar2[4] = param_1[4];
    piVar2[3] = param_1[3];
    param_1[1] = iVar1;
    if (param_3 < (uint)piVar2[1]) {
      piVar2[param_3 * 5] = param_2 + param_3;
      piVar2[param_3 * 5 + 1] = piVar2[1] - param_3;
      piVar2[param_3 * 5 + 4] = param_1[4];
      piVar2[param_3 * 5 + 3] = param_1[3];
      piVar2[1] = param_3;
    }
  }
  return piVar2;
}

/* @k10d allocate_lens_fw_segment @ 0x1053d792
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates or splits a memory segment in the lens firmware update buffer to fit a
 *   requested size.
 * summary:
 *   Iterates through a list of memory segments (param_2) to find a block that fits param_3
 *   bytes. If a suitable block is found, it calls split_lens_fw_block to process it. If no
 *   block fits, it attempts to split an existing segment or allocate new memory via
 *   write_buffer_via_virtual_method. The module context 'lens_firmware_update' indicates
 *   this manages the buffer for receiving lens firmware data.
 * @end */

/* WARNING: Instruction at (ram,0x1053d8d8) overlaps instruction at (ram,0x1053d8d6)
    */

int allocate_lens_fw_segment(void *param_1,uint *param_2,uint param_3,uint param_4,int *param_5)

{
  struct {   /* the stock frame: SP-0x3c .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[16];
    uint uStack_2c;
    uint8_t _pad_14[4];
    uint uStack_24;
    uint8_t _pad_1c[32];
  } _frm;
  uint uVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  uint *puVar5;
  int *piVar6;
  uint8_t *puVar7;
  int *piVar8;
  
  piVar8 = (int *)((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0);
  puVar7 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0);
  _frm.uStack_24 = 0xffffffff;
  for (uVar1 = 0; uVar1 < *param_2; uVar1 = uVar1 + puVar5[1]) {
    puVar5 = (uint *)(param_2[9] + uVar1 * 0x14);
    uVar3 = *puVar5;
    if ((uVar3 <= param_3) && (param_3 < puVar5[1] + uVar3)) {
      param_2[4] = (uVar1 + *puVar5) - param_3;
      iVar2 = (uintptr_t)(split_lens_fw_block(puVar5,param_3,param_4));
      *param_5 = iVar2;
      *(int *)(*param_5 + 0x10) = *(int *)(*param_5 + 0x10) + 1;
      return 0;
    }
    if (((param_3 < uVar3) && (uVar3 < param_4 + param_3)) && (uVar3 < _frm.uStack_24)) {
      _frm.uStack_24 = uVar3;
    }
    if (puVar5[1] == 0) {
      return -999;
    }
  }
  if (_frm.uStack_24 == 0xffffffff) {
    if (param_4 < *param_2) {
      uVar1 = 0;
      _frm.uStack_2c = 0xffffffff;
      merge_overlapping_fw_blocks(param_1,param_2);
      for (uVar3 = 0; uVar3 < *param_2; uVar3 = uVar3 + piVar6[1]) {
        piVar6 = (int *)(param_2[9] + uVar3 * 0x14);
        if (param_3 == (uint)(*piVar6 + piVar6[1])) {
          uVar1 = uVar3 + piVar6[1];
          if (*param_2 <= uVar1) {
            uVar1 = 0;
          }
          _frm.uStack_2c = 0xffffffff;
          break;
        }
        if ((uint)piVar6[4] < _frm.uStack_2c) {
          uVar1 = uVar3;
          _frm.uStack_2c = piVar6[4];
        }
      }
      puVar5 = (uint *)(param_2[9] + uVar1 * 0x14);
      if ((_frm.uStack_2c != 0xffffffff) && (param_2[4] == uVar1)) {
        uVar1 = uVar1 + puVar5[1];
        if (*param_2 <= uVar1) {
          uVar1 = 0;
        }
        puVar5 = (uint *)(param_2[9] + uVar1 * 0x14);
      }
      param_2[4] = uVar1;
      if (param_4 < puVar5[1]) {
        puVar5[param_4 * 5] = *puVar5 + param_4;
        puVar5[param_4 * 5 + 1] = puVar5[1] - param_4;
        puVar5[param_4 * 5 + 4] = puVar5[4];
        puVar5[param_4 * 5 + 3] = puVar5[3];
        puVar5[1] = param_4;
      }
      if ((puVar5[3] == 1) && (iVar2 = write_sequential_data_blocks((int)param_1,param_2,(int *)puVar5), iVar2 != 0)
         ) {
        return iVar2;
      }
    }
    else {
      piVar8 = (int *)((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0);
      if ((param_2[1] != *param_2) &&
         (iVar2 = iterate_struct_array_entries(param_1,param_2), piVar8 = (int *)puVar7, iVar2 != 0)) {
        return iVar2;
      }
      puVar5 = (uint *)param_2[9];
      puVar5[1] = *param_2;
    }
    *puVar5 = 0;
    puVar5[3] = 0xffffffff;
    uVar1 = puVar5[1];
    pvVar4 = (void *)puVar5[2];
    *piVar8 = (int)&_frm.uStack_24;
    iVar2 = write_buffer_via_virtual_method(param_1,param_3,uVar1,pvVar4,(int *)*piVar8);
    if (iVar2 == 0) {
      *puVar5 = param_3;
      puVar5[4] = 0;
      puVar5[3] = 0;
      iVar2 = 0;
      *param_5 = (int)puVar5;
    }
    else {
      *puVar5 = 0;
      *param_5 = 0;
      if (iVar2 == -6) {
        iVar2 = -6;
      }
      else {
        iVar2 = -0x385;
      }
    }
  }
  else {
    iVar2 = allocate_lens_fw_segment(param_1,param_2,param_3,_frm.uStack_24 - param_3,param_5);
  }
  return iVar2;
}

/* @k10d merge_overlapping_fw_blocks @ 0x1053d9d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Merges adjacent or overlapping firmware block descriptors in a list when their
 *   addresses and lengths intersect.
 * summary:
 *   Iterates through a list of block descriptors (stride 0x14) pointed to by param_2[9].
 *   For each pair of consecutive blocks, if they share the same type (field 3) and their
 *   address ranges overlap (start1 + len1 >= start2), it merges them by extending the first
 *   block's length, adjusting a cursor in param_2[4] if it falls within the merged region,
 *   and taking the maximum of field 4. The module context is lens firmware update,
 *   suggesting these blocks represent segments of the lens CPU firmware image being
 *   prepared for transfer.
 * @end */

void merge_overlapping_fw_blocks(void *param_1,uint *param_2)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  
  piVar3 = (int *)param_2[9];
  for (uVar5 = ((int *)param_2[9])[1]; uVar5 < *param_2; uVar5 = uVar5 + piVar4[1]) {
    piVar4 = (int *)(param_2[9] + uVar5 * 0x14);
    piVar2 = piVar4;
    if ((piVar3[3] == piVar4[3]) && (*piVar3 + piVar3[1] == *piVar4)) {
      iVar1 = piVar3[1] + piVar4[1];
      piVar3[1] = iVar1;
      if (param_2[4] == uVar5) {
        param_2[4] = param_2[4] - iVar1;
      }
      piVar2 = piVar3;
      if ((uint)piVar3[4] < (uint)piVar4[4]) {
        piVar3[4] = piVar4[4];
      }
    }
    piVar3 = piVar2;
  }
  return;
}

/* @k10d write_sequential_data_blocks @ 0x1053da40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of data blocks by calling a lower-level write routine for each
 *   element in a count.
 * summary:
 *   The function iterates from 1 to the count stored at param_1+0x24, calling
 *   transfer_data_via_virtual_method for each iteration with an offset calculated from
 *   param_3[0] plus the iteration index times the stride at param_1+0x3c. It propagates
 *   specific error codes (-6 and -0x386) from the callee. On success, it sets param_3[3] to
 *   0 and increments a counter at param_2+4 by the value in param_3[1].
 * @end */

int write_sequential_data_blocks(int param_1,void *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iStack_1c;
  
  iVar1 = transfer_data_via_virtual_method(param_1,*param_3,param_3[1],param_3[2],&iStack_1c);
  if (iVar1 == 0) {
    for (uVar5 = 1; uVar5 < *(uint *)(param_1 + 0x24); uVar5 = uVar5 + 1) {
      iVar1 = *(int *)(param_1 + 0x3c);
      iVar2 = *param_3;
      uVar3 = param_3[1];
      iVar4 = param_3[2];
      /* stock passes the local's address (fp-4) as the fifth, stack, argument -- as in the first call */
      iVar1 = transfer_data_via_virtual_method(param_1,iVar2 + uVar5 * iVar1,uVar3,iVar4,&iStack_1c);
      if (iVar1 != 0) {
        if (iVar1 == -6) {
          return -6;
        }
        return -0x386;
      }
      iVar1 = 0;
    }
    param_3[3] = 0;
    *(int *)((int)param_2 + 4) = *(int *)((int)param_2 + 4) + param_3[1];
  }
  else if (iVar1 != -6) {
    iVar1 = -0x386;
  }
  return iVar1;
}

/* @k10d iterate_struct_array_entries @ 0x1053dace
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of 0x14-byte structures, calling a handler on entries whose
 *   fourth field equals 1 until one returns non-zero.
 * summary:
 *   The function loops through an array of structures pointed to by param_2[9], where each
 *   entry is 0x14 bytes. It checks if the fourth field (piVar2[3]) is 1, and if so, calls
 *   write_sequential_data_blocks to process the entry. The loop advances by the value in
 *   the second field (piVar2[1]) and terminates when the index exceeds the count in
 *   *param_2 or when write_sequential_data_blocks returns non-zero. It calls
 *   merge_overlapping_fw_blocks at the start and end of the loop, likely for initialization
 *   or cleanup of the state associated with param_1.
 * @end */

int iterate_struct_array_entries(void *param_1,uint *param_2)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  merge_overlapping_fw_blocks(param_1,param_2);
  uVar1 = 0;
  while( true ) {
    if (*param_2 <= uVar1) {
      merge_overlapping_fw_blocks(param_1,param_2);
      return iVar3;
    }
    piVar2 = (int *)(param_2[9] + uVar1 * 0x14);
    if ((piVar2[3] == 1) && (iVar3 = write_sequential_data_blocks((int)param_1,param_2,piVar2), iVar3 != 0)) break;
    uVar1 = uVar1 + piVar2[1];
  }
  return iVar3;
}

/* @k10d lens_fw_update_step_1053db22 @ 0x1053db22
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Executes a single step of the lens firmware update sequence, conditionally triggering a
 *   follow-up action if the state is 4.
 * summary:
 *   Reads a pointer from offset 0x68 of the context object and passes it to
 *   iterate_struct_array_entries. If that call returns 0 and the state field at offset 0x48
 *   is 4, it calls send_swapped_word_to_device with the context and pointer. The module
 *   context indicates this is part of the lens CPU firmware update process.
 * @end */

int __attribute__((noinline, noipa)) lens_fw_update_step_1053db22(int param_1)

{
  int iVar1;
  uint *puVar2;
  
  puVar2 = *(uint **)(param_1 + 0x68);
  iVar1 = iterate_struct_array_entries((void *)param_1,puVar2);
  if ((iVar1 == 0) && (*(int *)(param_1 + 0x48) == 4)) {
    iVar1 = send_swapped_word_to_device(param_1,puVar2);
  }
  return iVar1;
}

/* @k10d FUN_1053db52 @ 0x1053db52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after lens_fw_update_step_1053db22 0x1053db22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1053db52(int param_1,uint32_t *param_2)

{
  *param_2 = *(uint32_t *)(*(int *)(param_1 + 0x68) + 0x18);
  return 0;
}

/* @k10d process_block_range @ 0x1053db60
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over up to 10 block descriptors and processes data within a specified range
 *   using dispatch_lens_fw_update_step_1053d2bc.
 * summary:
 *   Reads a pointer to an array of 10 block descriptors from param_1+0x68. For each
 *   descriptor with a non-zero length, it calls dispatch_lens_fw_update_step_1053d2bc
 *   repeatedly to process data within the range defined by param_1+0x4c and param_1+0x50.
 *   Returns 0 on success or error codes on failure. The specific nature of the blocks and
 *   the processing is not determinable from the pseudocode alone.
 * @end */

int process_block_range(void *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uStack_1c;
  
  iVar1 = *(int *)(*(int *)((int)param_1 + 0x68) + 0x1c);
  uVar3 = 2;
  uVar5 = 0;
  do {
    if (*(int *)(iVar1 + uVar5 * 8 + 4) != 0) {
      if (uVar3 != *(uint *)(uVar5 * 8 + iVar1)) {
        uVar4 = 0;
        do {
          iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,uVar3,1,&uStack_1c);
          if (iVar2 == 0) {
            uVar4 = uVar4 + 1;
            if ((uStack_1c < 2) ||
               (((*(uint *)((int)param_1 + 0x4c) < uStack_1c &&
                 (uStack_1c <= *(uint *)((int)param_1 + 0x50))) ||
                (uVar3 = uStack_1c, *(uint *)((int)param_1 + 0x4c) < uVar4)))) {
              return -0x390;
            }
          }
          else {
            if (iVar2 != -0x390) {
              return iVar2;
            }
            if (uVar4 != 0) {
              return -0x390;
            }
            if (uVar3 == *(uint *)((int)param_1 + 0x4c)) break;
            uVar3 = uVar3 + 1;
          }
        } while (uVar3 <= *(uint *)((int)param_1 + 0x50));
      }
      uVar3 = *(int *)(uVar5 * 8 + iVar1) + *(int *)(uVar5 * 8 + iVar1 + 4);
      if (*(uint *)((int)param_1 + 0x4c) <= uVar3) {
        return 0;
      }
    }
    uVar5 = uVar5 + 1;
    if (9 < uVar5) {
      return 0;
    }
  } while( true );
}

/* @k10d allocate_lens_update_buffer_1053dc86 @ 0x1053dc86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x204-byte buffer for lens firmware update and stores the pointer in the
 *   context structure.
 * summary:
 *   Calls fatfs_pool_alloc to allocate 0x204 bytes. On success, initializes the first word
 *   of the buffer to 0x100 and stores the pointer at offset 0x70 of the context object
 *   passed in param_1. Returns 0 on success or -12 (0xfffffff4) on allocation failure. The
 *   module context indicates this is part of the lens firmware update process.
 * @end */
#include "sdfs_driver.h"

uint32_t allocate_lens_update_buffer_1053dc86(void *ctx)

{
  uint32_t *lens_buf;
  uint32_t status;

  lens_buf = (uint32_t *)fatfs_pool_alloc((void *)0x204);
  if (lens_buf == (uint32_t *)0x0) {
    status = 0xfffffff4;
  }
  else {
    *lens_buf = 0x100;
    *(uint32_t **)((int)ctx + 0x70) = lens_buf;
    status = 0;
  }
  return status;
}

/* @k10d release_lens_update_resource @ 0x1053dcb8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Frees the object stored at offset 0x70 of the lens firmware update context if it is
 *   non-null.
 * summary:
 *   Checks the pointer at param_1+0x70; if non-zero, calls fatfs_pool_free on
 *   it and then nulls the field. This is a standard cleanup/teardown step for a resource
 *   held by the lens firmware update module. The specific nature of the resource at 0x70 is
 *   not revealed by the callee name.
 * @end */
#include "sdfs_driver.h"

uint32_t release_lens_update_resource(void *ctx)

{
  void *sub_obj = *(void **)((int)ctx + 0x70);
  if (sub_obj != 0) {
    fatfs_pool_free(sub_obj);
    *(uint32_t *)((int)ctx + 0x70) = 0;
  }
  return 0;
}

/* @k10d write_aligned_data_block @ 0x1053dce0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a data block to a device, splitting the operation into unaligned and aligned
 *   segments based on the current offset.
 * summary:
 *   The function calculates the alignment of the starting offset (param_5) using
 *   unsigned_divide and compute_modulo_10544c28. It splits the write into up to three
 *   parts: an initial unaligned segment, a middle aligned segment (using
 *   transfer_data_via_virtual_method), and a final unaligned segment (using
 *   write_two_buffer_blocks). It updates *param_6 with the number of bytes successfully
 *   written and returns an error code if any part fails. The specific device or subsystem
 *   is not identifiable from the pseudocode alone.
 * @end */

int write_aligned_data_block(int param_1,int param_2,int param_3,int param_4,uint param_5,int *param_6)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  /* stock frame offsets 0x38..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_38[2];
    uint uStack_30;
    uint uStack_2c;
  } frame_;
  uint local_28;
  
  puVar4 = (uint *)frame_.auStack_38;
  iVar2 = 0;
  *param_6 = 0;
  if (param_4 == 0) {
    return 0;
  }
  uVar3 = *(uint *)(param_1 + 0xc);
  local_28 = param_5 + param_4;
  frame_.uStack_30 = unsigned_divide(local_28,uVar3);
  uVar1 = compute_modulo_10544c28(local_28,uVar3);
  if (uVar1 != 0) {
    frame_.uStack_30 = frame_.uStack_30 + 1;
  }
  if (*(uint *)(param_1 + 0x20) < frame_.uStack_30 + param_2) {
    return -0x16;
  }
  uVar1 = param_4;
  frame_.uStack_2c = uVar3;
  if (param_5 != 0) {
    if (local_28 < uVar3) {
      *puVar4 = param_4;
      puVar4[1] = param_5;
      iVar2 = write_two_buffer_blocks(param_1,param_2,param_2,(void *)param_3,*puVar4,puVar4[1]);
      if (iVar2 == 0) {
        *param_6 = param_4;
        return 0;
      }
      goto LAB_1053dde6;
    }
    local_28 = uVar3 - param_5;
    *puVar4 = local_28;
    puVar4[1] = param_5;
    iVar2 = write_two_buffer_blocks(param_1,param_2,param_2,(void *)param_3,*puVar4,puVar4[1]);
    if (iVar2 < 0) goto LAB_1053dde6;
    param_2 = param_2 + 1;
    param_3 = param_3 + local_28;
    uVar1 = param_4 - local_28;
  }
  uVar3 = unsigned_divide(uVar1,frame_.uStack_2c);
  frame_.uStack_30 = uVar3;
  if (uVar3 != 0) {
    *puVar4 = (uint)&local_28;
    iVar2 = transfer_data_via_virtual_method(param_1,param_2,uVar3,param_3,(int *)*puVar4);
    uVar1 = uVar1 - local_28 * frame_.uStack_2c;
    param_3 = param_3 + local_28 * frame_.uStack_2c;
    param_2 = param_2 + local_28;
    if (iVar2 < 0) goto LAB_1053dde6;
  }
  if (uVar1 != 0) {
    *puVar4 = uVar1;
    puVar4[1] = 0;
    iVar2 = write_two_buffer_blocks(param_1,param_2,param_2,(void *)param_3,*puVar4,puVar4[1]);
    if (-1 < iVar2) {
      uVar1 = 0;
    }
  }
LAB_1053dde6:
  *param_6 = param_4 - uVar1;
  return iVar2;
}

/* @k10d transfer_buffer_with_alignment @ 0x1053ddfa
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transfers a buffer in segments, splitting the operation based on alignment
 *   calculations.
 * summary:
 *   The function calculates alignment offsets using unsigned_divide and
 *   compute_modulo_10544c28. It splits the transfer into up to three parts: an initial
 *   unaligned segment, a middle aligned segment, and a final unaligned segment. It calls
 *   write_data_via_virtual_interface and write_buffer_via_virtual_method to perform the
 *   actual transfers and reports the number of bytes processed in param_6.
 * @end */

int transfer_buffer_with_alignment(int param_1,int param_2,void *param_3,void *param_4,int param_5,int *param_6)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  void *pvVar4;
  int *piVar5;
  /* stock frame offsets 0x34..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_34[1];
    uint uStack_30;
    void* pvStack_2c;
  } frame_;
  void *local_28;
  
  piVar5 = (int *)frame_.auStack_34;
  iVar3 = 0;
  *param_6 = 0;
  if (param_4 == 0) {
    return 0;
  }
  pvVar4 = *(void **)(param_1 + 0xc);
  local_28 = (void *)(param_5 + (int)param_4);
  frame_.uStack_30 = unsigned_divide((uint)local_28,(uint)pvVar4);
  uVar1 = compute_modulo_10544c28((uint)local_28,(uint)pvVar4);
  if (uVar1 != 0) {
    frame_.uStack_30 = frame_.uStack_30 + 1;
  }
  if (*(uint *)(param_1 + 0x20) < frame_.uStack_30 + param_2) {
    return -0x16;
  }
  pvVar2 = param_4;
  frame_.pvStack_2c = pvVar4;
  if (param_5 != 0) {
    if (local_28 < pvVar4) {
      *piVar5 = param_5;
      iVar3 = write_data_via_virtual_interface(param_1,param_2,param_3,param_4,*piVar5);
      if (iVar3 == 0) {
        *param_6 = (int)param_4;
        return 0;
      }
      goto LAB_1053defc;
    }
    local_28 = (void *)((int)pvVar4 - param_5);
    *piVar5 = param_5;
    iVar3 = write_data_via_virtual_interface(param_1,param_2,param_3,(char *)((int)pvVar4 - param_5),*piVar5);
    if (iVar3 < 0) goto LAB_1053defc;
    param_2 = param_2 + 1;
    param_3 = (void *)((int)param_3 + (int)local_28);
    pvVar2 = (void *)((int)param_4 - (int)local_28);
  }
  uVar1 = unsigned_divide((uint)pvVar2,(uint)frame_.pvStack_2c);
  frame_.uStack_30 = uVar1;
  if (uVar1 != 0) {
    *piVar5 = (int)&local_28;
    iVar3 = write_buffer_via_virtual_method((void *)param_1,param_2,uVar1,param_3,(int *)*piVar5);
    pvVar2 = (void *)((int)pvVar2 - (int)local_28 * (int)frame_.pvStack_2c);
    param_3 = (void *)((int)param_3 + (int)local_28 * (int)frame_.pvStack_2c);
    param_2 = param_2 + (int)local_28;
    if (iVar3 < 0) goto LAB_1053defc;
  }
  if (pvVar2 != 0) {
    *piVar5 = 0;
    iVar3 = write_data_via_virtual_interface(param_1,param_2,param_3,pvVar2,*piVar5);
    if (-1 < iVar3) {
      pvVar2 = (void *)0x0;
    }
  }
LAB_1053defc:
  *param_6 = (int)param_4 - (int)pvVar2;
  return iVar3;
}

/* @k10d store_value_at_offset_0x70 @ 0x1053df10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t store_value_at_offset_0x70(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x70) = param_2;
  return 0;
}

/* @k10d dispatch_by_mode_field_1053dc22 @ 0x1053dc22
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Dispatches to one of three handler functions based on the value of a mode field in the
 *   object.
 * summary:
 *   The function reads an integer from offset 0x48 of the object pointed to by param_1. It
 *   first calls fill_byte_array with a pointer from offset 0x68+0x1c and arguments 0, 0x50.
 *   It then branches on the mode field: if 4, it calls the function at 0x1053cc46; if 2, it
 *   calls 0x1053c070; if 1, it calls 0x1053b832. In all cases, the called function receives
 *   param_1 and the pointer from offset 0x68. If the mode field is any other value, it
 *   returns 0xfffffcdf (-513).
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_by_mode_field_1053dc22(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 0x68);
  fill_byte_array(*(void **)(iVar3 + 0x1c),0,0x50);
  iVar2 = *(int *)(param_1 + 0x48);
  if (iVar2 == 4) {
    uVar1 = process_block_buffer_with_gaps((void *)(param_1), (uint *)(iVar3));
  }
  else if (iVar2 == 2) {
    uVar1 = process_lens_firmware_blocks((void *)(param_1), (uint *)(iVar3));
  }
  else if (iVar2 == 1) {
    uVar1 = strip_matching_pairs_from_buffer((int)(param_1), (int)(iVar3));
  }
  else {
    uVar1 = 0xfffffcdf;
  }
  return uVar1;
}
