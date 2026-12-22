/* FatfsChunkOps (18 FATFS data chunk/block operation helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_chunk_ops.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"

/* @k10d write_data_in_blocks @ 0x105429e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 328 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after clear_lens_update_entry 0x105429bc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_media_io.h"
#include "fatfs_transfer_ops.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"
int write_data_in_blocks(int param_1,int param_2,uint32_t *param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  void *pvVar5;
  uint *puVar6;
  /* stock frame offsets 0x48..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_48[2];
    uint uStack_40;
    int iStack_3c;
    uint uStack_38;
    uint uStack_34;
    uint uStack_30;
    int iStack_2c;
  } frame_;
  puVar6 = (uint *)frame_.auStack_48;
  frame_.uStack_30 = *(uint *)(param_1 + 0xc);
  iVar2 = 0;
  uVar3 = param_3[1];
  frame_.uStack_40 = param_3[2];
  uVar1 = unsigned_divide(frame_.uStack_40,frame_.uStack_30);
  iVar4 = uVar1 + *(int *)(param_1 + 0x38) + (param_2 + -2) * *(int *)(param_1 + 0x14);
  uVar1 = frame_.uStack_40 - uVar1 * frame_.uStack_30;
  pvVar5 = (void *)*param_3;
  frame_.uStack_38 = uVar1;
  if (uVar1 != 0) {
    if (uVar1 + uVar3 <= frame_.uStack_30) {
      *puVar6 = uVar3;
      puVar6[1] = uVar1;
      iVar2 = write_two_buffer_blocks(param_1,iVar4,iVar4,pvVar5,*puVar6,puVar6[1]);
      if (iVar2 == 0) {
        iVar4 = param_3[1];
      }
      else {
        iVar4 = 0;
      }
      *param_4 = iVar4;
      return iVar2;
    }
    frame_.iStack_3c = frame_.uStack_30 - uVar1;
    *puVar6 = frame_.iStack_3c;
    puVar6[1] = frame_.uStack_38;
    iVar2 = write_two_buffer_blocks(param_1,iVar4,iVar4,pvVar5,*puVar6,puVar6[1]);
    if (iVar2 < 0) {
      *param_4 = 0;
      return iVar2;
    }
    uVar3 = uVar3 - frame_.iStack_3c;
    pvVar5 = (void *)((int)pvVar5 + frame_.iStack_3c);
    iVar4 = iVar4 + 1;
  }
  uVar1 = unsigned_divide(uVar3,frame_.uStack_30);
  frame_.uStack_34 = uVar1;
  if (uVar1 != 0) {
    *puVar6 = (uint)&frame_.iStack_2c;
    iVar2 = transfer_data_via_virtual_method(param_1,iVar4,uVar1,(int)pvVar5,(int *)*puVar6);
    uVar3 = uVar3 - frame_.uStack_30 * frame_.iStack_2c;
    if (iVar2 < 0) {
      *param_4 = param_3[1] - uVar3;
      return iVar2;
    }
    iVar4 = iVar4 + frame_.uStack_34;
    pvVar5 = (void *)((int)pvVar5 + frame_.uStack_30 * frame_.iStack_2c);
  }
  if (uVar3 != 0) {
    *puVar6 = uVar3;
    puVar6[1] = 0;
    iVar2 = write_two_buffer_blocks(param_1,iVar4,iVar4,pvVar5,*puVar6,puVar6[1]);
    if (iVar2 == 0) {
      uVar3 = 0;
    }
  }
  *param_4 = param_3[1] - uVar3;
  return iVar2;
}

/* @k10d write_2d_region_with_padding @ 0x10542b28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 486 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_data_in_blocks 0x105429e4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_media_io.h"
int write_2d_region_with_padding(int param_1,int param_2,int param_3,uint32_t *param_4,int *param_5)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  /* stock frame offsets 0x48..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_48[2];
    uint uStack_40;
    int iStack_3c;
    void* pvStack_38;
    uint uStack_34;
    uint uStack_30;
    uint uStack_2c;
    uint uStack_28;
    int iStack_24;
  } frame_;
  puVar7 = (uint *)frame_.auStack_48;
  frame_.uStack_28 = *(uint *)(param_1 + 0xc);
  iVar3 = 0;
  iVar6 = *(int *)(param_1 + 0x38) + (param_3 + -2) * *(int *)(param_1 + 0x14);
  iVar4 = *(int *)(param_1 + 0x38) + (param_2 + -2) * *(int *)(param_1 + 0x14);
  uVar5 = param_4[1];
  frame_.uStack_40 = param_4[2];
  frame_.uStack_2c = unsigned_divide(frame_.uStack_40,frame_.uStack_28);
  frame_.uStack_34 = frame_.uStack_40 - frame_.uStack_2c * frame_.uStack_28;
  frame_.pvStack_38 = (void *)*param_4;
  if (frame_.uStack_2c != 0) {
    iVar3 = send_two_channel_block((int)(param_1), (int)(iVar6), (int)(iVar4), (int)(frame_.uStack_2c));
    if (iVar3 < 0) {
      *param_5 = 0;
      return iVar3;
    }
    iVar4 = iVar4 + frame_.uStack_2c;
    iVar6 = iVar6 + frame_.uStack_2c;
  }
  uVar2 = frame_.uStack_34;
  pvVar1 = frame_.pvStack_38;
  if (frame_.uStack_34 != 0) {
    if (frame_.uStack_28 < frame_.uStack_34 + uVar5) {
      frame_.iStack_3c = frame_.uStack_28 - frame_.uStack_34;
      *puVar7 = frame_.uStack_28 - frame_.uStack_34;
      puVar7[1] = frame_.uStack_34;
      iVar3 = write_two_buffer_blocks(param_1,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
      if (iVar3 < 0) {
        *param_5 = 0;
        return iVar3;
      }
      uVar5 = uVar5 - frame_.iStack_3c;
      frame_.pvStack_38 = (void *)((int)frame_.pvStack_38 + frame_.iStack_3c);
    }
    else {
      *puVar7 = uVar5;
      puVar7[1] = uVar2;
      iVar3 = write_two_buffer_blocks(param_1,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
      if (iVar3 < 0) {
        *param_5 = 0;
        return iVar3;
      }
      uVar5 = 0;
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 1;
  }
  uVar2 = unsigned_divide(uVar5,frame_.uStack_28);
  pvVar1 = frame_.pvStack_38;
  frame_.uStack_30 = uVar2;
  if (uVar2 != 0) {
    *puVar7 = (uint)&frame_.iStack_24;
    iVar3 = transfer_data_via_virtual_method(param_1,iVar4,uVar2,(int)pvVar1,(int *)*puVar7);
    uVar5 = uVar5 - frame_.uStack_28 * frame_.iStack_24;
    if (iVar3 < 0) {
      *param_5 = param_4[1] - uVar5;
      return iVar3;
    }
    iVar4 = iVar4 + frame_.uStack_30;
    iVar6 = iVar6 + frame_.uStack_30;
    frame_.pvStack_38 = (void *)((int)frame_.pvStack_38 + frame_.uStack_28 * frame_.iStack_24);
  }
  pvVar1 = frame_.pvStack_38;
  if (uVar5 != 0) {
    *puVar7 = uVar5;
    puVar7[1] = 0;
    iVar3 = write_two_buffer_blocks(param_1,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
    if (iVar3 < 0) {
      *param_5 = param_4[1] - uVar5;
      return iVar3;
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 1;
  }
  *param_5 = param_4[1];
  frame_.uStack_2c = unsigned_divide((*(int *)(param_1 + 0x10) - param_4[2]) - param_4[1],frame_.uStack_28);
  if (frame_.uStack_2c != 0) {
    iVar3 = send_two_channel_block((int)(param_1), (int)(iVar6), (int)(iVar4), (int)(frame_.uStack_2c));
  }
  return iVar3;
}

/* @k10d write_buffered_data_block @ 0x10542d0e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a data block from a source buffer to a destination, handling alignment and
 *   padding.
 * summary:
 *   The function calculates an offset within a data structure based on parameters. It calls
 *   unsigned_divide to determine a boundary or alignment constraint. It then calls
 *   transfer_data_via_virtual_method to write the main aligned data block,
 *   transmit_buffer_segment to write any remaining unaligned bytes, and
 *   write_via_virtual_interface to handle padding or termination if required. The total
 *   bytes written are returned in param_5.
 * @end */
#include "fatfs_media_io.h"

int __attribute__((noinline, noipa)) write_buffered_data_block(int param_1,int param_2,int param_3,void *param_4,int *param_5,char param_6)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  /* stock frame offsets 0x30..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_30[1];
    int iStack_2c;
    uint uStack_28;
    void* pvStack_24;
    uint uStack_20;
    int iStack_1c;
  } frame_;
  piVar6 = (int *)frame_.auStack_30;
  *param_5 = 0;
  frame_.uStack_20 = *(uint *)(param_1 + 0xc);
  uVar4 = *(uint *)(param_1 + 0x14);
  iVar5 = *(int *)(param_1 + 0x38) + (param_2 + -2) * uVar4;
  frame_.pvStack_24 = (void *)param_3;
  uVar2 = unsigned_divide((uint)param_4,frame_.uStack_20);
  pvVar1 = frame_.pvStack_24;
  frame_.uStack_28 = uVar2;
  if (uVar2 != 0) {
    *piVar6 = (int)&frame_.iStack_1c;
    iVar3 = transfer_data_via_virtual_method(param_1,iVar5,uVar2,(int)pvVar1,(int *)*piVar6);
    frame_.iStack_2c = frame_.uStack_20 * frame_.iStack_1c;
    *param_5 = frame_.iStack_2c;
    if (iVar3 < 0) {
      return iVar3;
    }
    param_4 = (void *)((int)param_4 - frame_.iStack_2c);
    frame_.pvStack_24 = (void *)((int)frame_.pvStack_24 + frame_.iStack_2c);
    uVar4 = uVar4 - frame_.uStack_28;
    iVar5 = iVar5 + frame_.uStack_28;
  }
  if (param_4 != 0) {
    iVar3 = transmit_buffer_segment(param_1,iVar5,frame_.pvStack_24,param_4);
    if (iVar3 < 0) {
      return iVar3;
    }
    *param_5 = *param_5 + (int)param_4;
    iVar5 = iVar5 + 1;
    uVar4 = uVar4 - 1;
  }
  if ((uVar4 == 0) || (param_6 == '\0')) {
    iVar5 = 0;
  }
  else {
    iVar5 = write_via_virtual_interface((void *)param_1,iVar5,uVar4);
  }
  return iVar5;
}

/* @k10d write_data_block_with_offset @ 0x10542dd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "fatfs_media_io.h"

int __attribute__((noinline, noipa)) write_data_block_with_offset(void *param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *(uint *)((int)param_1 + 0xc);
  iVar2 = *(int *)((int)param_1 + 0x14);
  iVar3 = *(int *)((int)param_1 + 0x38);
  uVar1 = unsigned_divide(param_3,uVar4);
  iVar3 = iVar3 + (param_2 + -2) * iVar2 + uVar1;
  uVar1 = iVar2 - uVar1;
  uVar4 = compute_modulo_10544c28(param_3,uVar4);
  if (uVar4 != 0) {
    iVar2 = write_two_buffers_via_vtable((int)(param_1), (uint32_t)(iVar3), (uint32_t)(iVar3), (int)(uVar4));
    if (iVar2 < 0) {
      return iVar2;
    }
    iVar3 = iVar3 + 1;
    uVar1 = uVar1 - 1;
  }
  if (uVar1 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = write_via_virtual_interface(param_1,iVar3,uVar1);
  }
  return iVar2;
}

/* @k10d compute_lens_fw_block_offset_10542e98 @ 0x10542e98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Calculates a byte offset within a lens firmware image using a block index and size,
 *   then passes it to a transfer routine.
 * summary:
 *   The function reads a block size (param_1+0xc) and a stride/step (param_1+0x14) from a
 *   context structure. It calls unsigned_divide to determine a base index (uVar1) from
 *   param_5, then computes a remainder offset (param_5 - uVar1 * block_size). This offset,
 *   along with param_6 and a calculated address (param_1+0x38 + (param_2-2)*stride +
 *   uVar1), is passed to transfer_buffer_with_alignment, which likely handles the actual
 *   data transfer or memory copy for the lens firmware update.
 * @end */
#include "fatfs_node_ops.h"

int __attribute__((noinline, noipa)) compute_lens_fw_block_offset_10542e98(int param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint32_t auStack_28[2];
  
  piVar5 = (int *)auStack_28;
  iVar2 = *(int *)(param_1 + 0x14);
  uVar4 = *(uint *)(param_1 + 0xc);
  iVar3 = *(int *)(param_1 + 0x38);
  uVar1 = unsigned_divide(param_5,uVar4);
  *piVar5 = param_5 - uVar1 * uVar4;
  piVar5[1] = param_6;
  /* stock returns this call's result (it is the last call; r4 untouched after it) */
  return transfer_buffer_with_alignment(param_1,iVar3 + (param_2 + -2) * iVar2 + uVar1,(void *)param_3,(void *)param_4,
               *piVar5,(int *)piVar5[1]);
}

/* @k10d compute_lens_fw_offset @ 0x10542eec
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Calculates a byte offset into the lens firmware image based on row/column indices and
 *   element size.
 * summary:
 *   Reads the element size from offset 0x14 of the context object and the base address from
 *   offset 0x38. It calls write_buffer_via_virtual_method with a computed address (base +
 *   (row-2)*size) and a column offset (col*size), likely to fetch or validate data. The
 *   result is passed to unsigned_divide along with the element size, and the final value is
 *   stored in param_4. The module context is lens firmware update.
 * @end */
#include "fatfs_media_io.h"

int __attribute__((noinline, noipa)) compute_lens_fw_offset(void *param_1,void *param_2,int *param_3,uint *param_4)

{
  int iVar1;
  uint uVar2;
  uint uStack_1c;
  
  uVar2 = *(uint *)((int)param_1 + 0x14);
  iVar1 = write_buffer_via_virtual_method(param_1,*(int *)((int)param_1 + 0x38) + (*param_3 + -2) * uVar2,
                       param_3[1] * uVar2,param_2,(int *)&uStack_1c);
  uVar2 = unsigned_divide(uStack_1c,uVar2);
  *param_4 = uVar2;
  return iVar1;
}

/* @k10d transfer_buffer_in_chunks_10542f3a @ 0x10542f3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 280 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after compute_lens_fw_offset 0x10542eec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x10543050) overlaps instruction at (ram,0x1054304e)
    */

int transfer_buffer_in_chunks_10542f3a(int param_1,uint *param_2,uint32_t *param_3,int *param_4)

{
  int iVar1;
  uint uVar2;
  void *pvVar3;
  void *pvVar4;
  int iVar5;
  void *pvVar6;
  uint *puVar7;
  /* stock frame offsets 0x40..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_40[2];
    uint uStack_38;
    int iStack_34;
    uint uStack_30;
    void* pvStack_2c;
    uint uStack_28;
  } frame_;
  puVar7 = (uint *)frame_.auStack_40;
  frame_.iStack_34 = param_3[2];
  iVar5 = 0;
  pvVar4 = (void *)param_3[1];
  pvVar6 = (void *)*param_3;
  frame_.uStack_30 = *(uint *)(param_1 + 0x10);
  frame_.uStack_38 = (uint)(frame_.iStack_34 + (int)pvVar4) / (uint)frame_.uStack_30;
  uVar2 = (uint)(frame_.iStack_34 + (int)pvVar4) % (uint)frame_.uStack_30;
  if (uVar2 != 0) {
    frame_.uStack_38 = frame_.uStack_38 + 1;
  }
  if ((param_2[1] == 0) || (param_2[2] == 0)) {
    iVar5 = dispatch_lens_fw_update((int)(param_1),(int)(frame_.uStack_38),(void *)(param_2));
    if (iVar5 < 0) goto code_r0x105431bc;
  }
  else if (frame_.uStack_38 < param_2[1]) {
    param_2[1] = frame_.uStack_38;
    param_2[2] = *param_2 + frame_.uStack_38;
  }
  frame_.pvStack_2c = (void *)(param_2[1] * frame_.uStack_30);
  if (frame_.iStack_34 != 0) {
    pvVar3 = pvVar4;
    if (frame_.pvStack_2c <= (void *)(frame_.iStack_34 + (int)pvVar4)) {
      pvVar3 = (void *)((int)frame_.pvStack_2c - frame_.iStack_34);
    }
    uVar2 = *param_2;
    *puVar7 = frame_.iStack_34;
    puVar7[1] = (uint)&frame_.uStack_28;
    iVar5 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(uVar2),(int)(pvVar6),(int)(pvVar3),(uint)(*puVar7),(int)(puVar7[1]));
    pvVar4 = (void *)((int)pvVar4 - frame_.uStack_28);
    pvVar6 = (void *)((int)pvVar6 + frame_.uStack_28);
    if (iVar5 < 0) {
      uVar2 = ((uint)(frame_.iStack_34 + frame_.uStack_28) / (uint)(frame_.uStack_30));
      *param_4 = *param_2 + uVar2;
      goto code_r0x105431bc;
    }
    iVar1 = *param_2 + param_2[1] + -1;
    if (pvVar4 == 0) {
      *param_4 = iVar1;
      goto code_r0x105431bc;
    }
    *param_4 = iVar1;
    frame_.uStack_38 = frame_.uStack_38 - param_2[1];
    if ((param_2[2] < 2) || (*(uint *)(param_1 + 0x4c) < param_2[2])) {
      if (*(uint *)(param_1 + 0x50) < param_2[2]) {
        iVar5 = -0x1f5;
      }
      else {
        iVar5 = -0x390;
      }
      goto code_r0x105431bc;
    }
    *param_2 = param_2[2];
    iVar5 = dispatch_lens_fw_update((int)(param_1),(int)(frame_.uStack_38),(void *)(param_2));
    if (iVar5 < 0) goto code_r0x105431bc;
    frame_.pvStack_2c = (void *)(param_2[1] * frame_.uStack_30);
  }
  while (pvVar4 != 0) {
    if (pvVar4 < frame_.pvStack_2c) {
      uVar2 = *param_2;
      *puVar7 = 0;
      puVar7[1] = (uint)&frame_.uStack_28;
      iVar5 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(uVar2),(int)(pvVar6),(int)(pvVar4),(uint)(*puVar7),(int)(puVar7[1]));
      pvVar4 = (void *)((int)pvVar4 - frame_.uStack_28);
      pvVar6 = (void *)((int)pvVar6 + frame_.uStack_28);
      if (frame_.uStack_28 != 0) {
        frame_.pvStack_2c = (void *)((uint)(frame_.uStack_28) / (uint)(frame_.uStack_30));
        uVar2 = ((uint)(frame_.uStack_28) % (uint)(frame_.uStack_30));
        if (uVar2 == 0) {
          frame_.pvStack_2c = (void *)((int)frame_.pvStack_2c - 1);
        }
        *param_4 = *param_2 + (int)frame_.pvStack_2c;
      }
      if ((iVar5 < 0) || (pvVar4 != 0)) break;
    }
    else {
      iVar5 = compute_lens_fw_offset((void *)(param_1),(void *)(pvVar6),(int *)(param_2),(uint *)(&frame_.uStack_28));
      pvVar4 = (void *)((int)pvVar4 - frame_.uStack_28 * frame_.uStack_30);
      pvVar6 = (void *)((int)pvVar6 + frame_.uStack_28 * frame_.uStack_30);
      if (iVar5 < 0) {
        *param_4 = *param_2 + frame_.uStack_28;
        break;
      }
      *param_4 = *param_2 + param_2[1] + -1;
      frame_.uStack_38 = frame_.uStack_38 - param_2[1];
      if (pvVar4 != 0) {
        uVar2 = param_2[2];
        if ((uVar2 < 2) || (*(uint *)(param_1 + 0x4c) < uVar2)) {
          if (*(uint *)(param_1 + 0x50) < param_2[2]) {
            iVar5 = -0x1f5;
          }
          else {
            iVar5 = -0x390;
          }
          break;
        }
        *param_2 = uVar2;
        iVar5 = dispatch_lens_fw_update((int)(param_1),(int)(frame_.uStack_38),(void *)(param_2));
        if (iVar5 != 0) break;
        frame_.pvStack_2c = (void *)(param_2[1] * frame_.uStack_30);
      }
    }
  }
code_r0x105431bc:
  param_4[1] = param_3[1] - (int)pvVar4;
  return iVar5;
}

/* @k10d calculate_lens_fw_transfer_bounds @ 0x105431d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 280 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after transfer_buffer_in_chunks_10542f3e 0x10542f3e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int calculate_lens_fw_transfer_bounds(int param_1,int *param_2,uint32_t *param_3,int *param_4)

{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  void *pvVar4;
  void *pvVar5;
  int iVar6;
  int iStack_24;
  uint uStack_20;
  
  pvVar5 = (void *)param_3[1];
  uVar2 = *(uint *)(param_1 + 0x10);
  pvVar1 = (void *)(param_2[1] * uVar2);
  uVar3 = param_3[2];
  if (uVar3 == 0) {
    if (pvVar5 < pvVar1) {
      iStack_24 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(*param_2),(int)((void *)*param_3),(int)(pvVar5),(uint)(0),(int)&uStack_20);
      iVar6 = (int)pvVar5 - uStack_20;
      if (uStack_20 != 0) {
        uVar3 = ((uint)(uStack_20) / (uint)(uVar2));
        uVar2 = ((uint)(uStack_20) % (uint)(uVar2));
        if (uVar2 == 0) {
          uVar3 = uVar3 - 1;
        }
        *param_4 = *param_2 + uVar3;
      }
    }
    else {
      iStack_24 = compute_lens_fw_offset((void *)(param_1),(void *)(*param_3),(int *)(param_2),(uint *)(&uStack_20));
      iVar6 = (int)pvVar5 - uStack_20 * uVar2;
      if (iStack_24 < 0) {
        *param_4 = *param_2 + uStack_20;
      }
      else {
        *param_4 = *param_2 + param_2[1] + -1;
      }
    }
  }
  else {
    pvVar4 = pvVar5;
    if (pvVar1 <= (void *)(uVar3 + (int)pvVar5)) {
      pvVar4 = (void *)((int)pvVar1 - uVar3);
    }
    iStack_24 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(*param_2),(int)((void *)*param_3),(int)(pvVar4),(uint)(uVar3),(int)&uStack_20);
    iVar6 = (int)pvVar5 - uStack_20;
    if (iStack_24 < 0) {
      uVar2 = ((uint)(param_3[2] + uStack_20) / (uint)(uVar2));
      *param_4 = *param_2 + uVar2;
    }
    else {
      *param_4 = *param_2 + param_2[1] + -1;
    }
  }
  param_4[1] = param_3[1] - iVar6;
  return iStack_24;
}

/* @k10d iterate_context_blocks @ 0x105432ec
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over a count of items in a context, calling a per-item handler and updating
 *   progress pointers.
 * summary:
 *   The function loops param_2 times, calling allocate_lens_fw_buffer_1053d612 to fetch an
 *   item index and write_data_block_with_offset to process it. It updates param_3 with the
 *   current index and a calculated offset (index * stride from param_1+0x10), and sets
 *   param_4 to the first processed index. Error handling calls merge_lens_fw_block_entry
 *   and dispatch_lens_update_step for cleanup or state checks. The specific domain (lens
 *   firmware) is not verifiable from the code alone.
 * @end */
#include "fatfs_node_ops.h"

int __attribute__((noinline, noipa)) iterate_context_blocks(void *param_1,int param_2,int *param_3,int *param_4)

{
  struct {
    int iStack_3c;
    int iStack_38;
    uint32_t uStack_34;
    int iStack_30;
    int iStack_2c;
    int iStack_28;
    int iStack_24;
  } _cfg_3c;
  int iVar1;
  int iVar2;
  int iVar3;
  iVar1 = 0;
  _cfg_3c.iStack_28 = *(int *)((int)param_1 + 0x10);
  *param_3 = *param_4;
  param_3[1] = 0;
  _cfg_3c.iStack_2c = param_2;
code_r0x1054342a:
  if (_cfg_3c.iStack_2c != 0) {
    while (iVar1 = allocate_lens_fw_buffer_1053d612(param_1,_cfg_3c.iStack_2c,&_cfg_3c.iStack_3c), -1 < iVar1) {
      _cfg_3c.uStack_34 = *(uint32_t *)((int)param_1 + 0x54);
      iVar1 = dispatch_lens_fw_update_step_1053d1f0((int)param_1,&_cfg_3c.iStack_3c);
      if ((iVar1 < 0) ||
         ((*param_3 != 0 && (iVar1 = dispatch_lens_update_step((int)param_1,*param_3,_cfg_3c.iStack_3c), iVar1 != 0))))
      break;
      _cfg_3c.iStack_24 = _cfg_3c.iStack_38;
      iVar3 = param_2 - _cfg_3c.iStack_2c;
      _cfg_3c.iStack_30 = iVar3 * _cfg_3c.iStack_28;
      iVar2 = _cfg_3c.iStack_3c;
      while( true ) {
        if (_cfg_3c.iStack_24 < 1) {
          _cfg_3c.iStack_2c = param_2 - iVar3;
          goto code_r0x1054342a;
        }
        iVar1 = write_data_block_with_offset(param_1,iVar2,0);
        if (iVar1 != 0) break;
        _cfg_3c.iStack_30 = _cfg_3c.iStack_30 + _cfg_3c.iStack_28;
        *param_3 = iVar2;
        param_3[1] = _cfg_3c.iStack_30;
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 1;
        if (*param_4 == 0) {
          *param_4 = _cfg_3c.iStack_3c;
        }
        _cfg_3c.iStack_24 = _cfg_3c.iStack_24 + -1;
      }
      _cfg_3c.iStack_2c = param_2 - iVar3;
      if (((((iVar1 == -6) || (iVar1 = merge_lens_fw_block_entry(param_1,&_cfg_3c.iStack_3c), iVar1 != 0)) ||
           ((*param_3 != 0 &&
            (iVar1 = dispatch_lens_update_step((int)param_1,*param_3,*(int *)((int)param_1 + 0x54)), iVar1 != 0))
           )) || (iVar1 = dispatch_lens_update_step((int)param_1,iVar2,*(int *)((int)param_1 + 0x50)), iVar1 != 0
                 )) ||
         ((1 < _cfg_3c.iStack_24 &&
          (iVar1 = dispatch_lens_fw_update_step_1053d138(param_1,iVar2 + 1,*(uint32_t *)((int)param_1 + 0x54),0),
          iVar1 != 0)))) break;
    }
  }
  param_3[1] = (param_2 - _cfg_3c.iStack_2c) * _cfg_3c.iStack_28;
  return iVar1;
}

/* @k10d transfer_buffer_block @ 0x10543452
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 278 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after iterate_context_blocks 0x105432ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_transfer_ops.h"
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

/* @k10d send_data_chunk_with_retry @ 0x10543568
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transmits a block of data from a buffer using a communication helper, handling retries
 *   and updating progress pointers.
 * summary:
 *   The function iterates through a data buffer (param_1) to send chunks via
 *   compute_indexed_lookup_value and allocate_lens_fw_buffer_1053d612. It manages a retry
 *   counter (iStack_28) and updates output pointers (param_3, param_4, param_5) to track
 *   the current position and remaining bytes. Error codes like -6 trigger specific recovery
 *   paths involving merge_lens_fw_block_entry and dispatch_lens_update_step.
 * @end */
#include "fatfs_node_ops.h"
#include "runtime_lib_ops.h"

/* WARNING: Instruction at (ram,0x105436e0) overlaps instruction at (ram,0x105436de)
    */

int send_data_chunk_with_retry(void *param_1,int param_2,int *param_3,int *param_4,int *param_5,byte param_6)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  uint32_t auStack_48[2];
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    int auStack_40[2];
    uint32_t uStack_38;
  
  uint8_t tail_[8];
} _cfg_40;
  int aiStack_34 [2];
  int *piStack_2c;
  int iStack_28;
  void *pvStack_24;
  uint uStack_20;
  int iStack_4;
  
  piVar4 = (int *)auStack_48;
  *param_5 = 0;
  *param_4 = 0;
  param_4[1] = 0;
  pvVar3 = (void *)param_3[1];
  pvStack_24 = *(void **)((int)param_1 + 0x10);
  iStack_4 = param_2;
  do {
    iStack_28 = 2;
LAB_10543590:
    while( true ) {
      while( true ) {
        piStack_2c = &_cfg_40.auStack_40[0];
        iVar1 = allocate_lens_fw_buffer_1053d612(param_1,iStack_4,piStack_2c);
        if (iVar1 < 0) {
          return iVar1;
        }
        _cfg_40.uStack_38 = *(uint32_t *)((int)param_1 + 0x54);
        if ((*param_4 != 0) && (iVar1 = dispatch_lens_update_step((int)param_1,*param_4,_cfg_40.auStack_40[0]), iVar1 < 0)) {
          return iVar1;
        }
        iVar1 = dispatch_lens_fw_update_step_1053d1f0((int)param_1,piStack_2c);
        if (iVar1 < 0) {
          return iVar1;
        }
        if (pvVar3 <= (void *)(_cfg_40.auStack_40[1] * (int)pvStack_24) &&_cfg_40.auStack_40[1] * (int)pvStack_24 - (int)pvVar3 != 0) break;
        iVar1 = rt_compute_indexed_lookup_value((int)param_1,*param_3,piStack_2c,&uStack_20);
        *param_3 = (int)pvStack_24 * uStack_20 + *param_3;
        pvVar3 = (void *)((int)pvVar3 - (int)pvStack_24 * uStack_20);
        if (-1 < iVar1) goto LAB_10543882;
        if (iVar1 == -6) {
          return -6;
        }
        iVar1 = merge_lens_fw_block_entry(param_1,piStack_2c);
        if (iVar1 != 0) {
          return iVar1;
        }
        if (uStack_20 != 0) {
          if (*param_5 == 0) {
            *param_5 = _cfg_40.auStack_40[0];
          }
          *param_4 = _cfg_40.auStack_40[0] + uStack_20 + -1;
          param_4[1] = param_3[1] - (int)pvVar3;
          iVar1 = dispatch_lens_update_step((int)param_1,*param_4,*(int *)((int)param_1 + 0x54));
          if (iVar1 < 0) {
            return iVar1;
          }
        }
        iVar1 = dispatch_lens_fw_update_step_1053d138(param_1,_cfg_40.auStack_40[0] + uStack_20,*(uint32_t *)((int)param_1 + 0x54),0);
        if (iVar1 < 0) {
          return iVar1;
        }
        iStack_4 = iStack_4 - uStack_20;
        iStack_28 = iStack_28 + -1;
        if (iStack_28 < 1) {
          return -0x38a;
        }
      }
      if (pvVar3 <= pvStack_24) break;
      _cfg_40.auStack_40[1] = _cfg_40.auStack_40[1] + -1;
      iVar1 = rt_compute_indexed_lookup_value((int)param_1,*param_3,piStack_2c,&uStack_20);
      *param_3 = (int)pvStack_24 * uStack_20 + *param_3;
      pvVar3 = (void *)((int)pvVar3 - (int)pvStack_24 * uStack_20);
      _cfg_40.auStack_40[1] = _cfg_40.auStack_40[1] + 1;
      if ((uStack_20 != 0) && (*param_5 == 0)) {
        *param_5 = _cfg_40.auStack_40[0];
      }
      if (-1 < iVar1) {
        *param_4 = _cfg_40.auStack_40[0] + _cfg_40.auStack_40[1] + -2;
        param_4[1] = param_3[1] - (int)pvVar3;
        break;
      }
      if (iVar1 == -6) {
        return -6;
      }
      iVar1 = merge_lens_fw_block_entry(param_1,piStack_2c);
      if (iVar1 != 0) {
        return iVar1;
      }
      if (uStack_20 != 0) {
        *param_4 = _cfg_40.auStack_40[0] + uStack_20 + -1;
        param_4[1] = param_3[1] - (int)pvVar3;
        iVar1 = dispatch_lens_update_step((int)param_1,*param_4,*(int *)((int)param_1 + 0x54));
        if (iVar1 < 0) {
          return iVar1;
        }
      }
      iVar1 = dispatch_lens_fw_update_step_1053d138(param_1,_cfg_40.auStack_40[0] + uStack_20,*(uint32_t *)((int)param_1 + 0x54),0);
      if (iVar1 < 0) {
        return iVar1;
      }
      iStack_4 = iStack_4 - uStack_20;
      iStack_28 = iStack_28 + -1;
      if (iStack_28 < 1) {
        return -0x38a;
      }
    }
    iVar2 = *param_3;
    iVar1 = _cfg_40.auStack_40[0] + _cfg_40.auStack_40[1];
    *piVar4 = (int)&uStack_20;
    piVar4[1] = (uint)param_6;
    iVar1 = write_buffered_data_block((int)param_1,iVar1 + -1,iVar2,pvVar3,(int *)*piVar4,
                         *(char *)((int)piVar4 + 7));
    if (iVar1 < 0) {
      if (iVar1 == -6) {
        return -6;
      }
      aiStack_34[0] = _cfg_40.auStack_40[0] + _cfg_40.auStack_40[1] + -1;
      aiStack_34[1] = 1;
      iVar1 = merge_lens_fw_block_entry(param_1,aiStack_34);
      if (iVar1 != 0) {
        return iVar1;
      }
      iVar1 = dispatch_lens_update_step((int)param_1,*param_4,*(int *)((int)param_1 + 0x54));
      if (iVar1 < 0) {
        return iVar1;
      }
      iVar1 = dispatch_lens_update_step((int)param_1,_cfg_40.auStack_40[0] + _cfg_40.auStack_40[1] + -1,*(int *)((int)param_1 + 0x50));
      if (iVar1 < 0) {
        return iVar1;
      }
      iStack_28 = iStack_28 + -1;
      iStack_4 = 1;
      if (iStack_28 < 1) {
        return -0x38a;
      }
      goto LAB_10543590;
    }
    *param_3 = *param_3 + uStack_20;
    pvVar3 = (void *)((int)pvVar3 - uStack_20);
LAB_10543882:
    *param_4 = _cfg_40.auStack_40[0] + _cfg_40.auStack_40[1] + -1;
    param_4[1] = param_3[1] - (int)pvVar3;
    iStack_4 = iStack_4 - _cfg_40.auStack_40[1];
    if (*param_5 == 0) {
      *param_5 = _cfg_40.auStack_40[0];
    }
    if (pvVar3 == 0) {
      return 0;
    }
  } while( true );
}

/* @k10d validate_lens_fw_params @ 0x105439e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Checks if two integer parameters fall within specific valid ranges, returning 0 if
 *   valid or -1 if invalid.
 * summary:
 *   The function validates param_1 and param_2 against disjoint ranges. param_1 must be in
 *   [0x81, 0x9f] or [0xe0, 0xfc], and param_2 must be in [0x40, 0x7e] or [0x80, 0xfc]. It
 *   returns 0 if both are valid, otherwise -1. Given the module context
 *   'lens_firmware_update', these likely represent lens firmware version or status codes.
 * @end */

/* WARNING: Instruction at (ram,0x105439f2) overlaps instruction at (ram,0x105439f0)
    */

uint32_t validate_lens_fw_params(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((((param_1 < 0x81) || (0x9f < param_1)) && ((param_1 < 0xe0 || (0xfc < param_1)))) ||
     (((param_2 < 0x40 || (0x7e < param_2)) && ((param_2 < 0x80 || (0xfc < param_2)))))) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d validate_and_dispatch_lens_state @ 0x10543a44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 166 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_ascii_char 0x10543a20)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_node_ops.h"
#include "sdfs_node_pool.h"
int validate_and_dispatch_lens_state(uint32_t param_1)

{
  uint16_t uVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  int *piStack_1c;
  
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&piStack_1c));
  if (iVar2 == 0) {
    if (*(int *)(*piStack_1c + 8) == 2) {
      pvVar3 = *(void **)(*piStack_1c + 0xc);
      if (*(short *)(*(int *)((int)pvVar3 + 100) + 0xe) == 0) {
        if (((*(short *)((int)piStack_1c + 6) == 0) || (piStack_1c[2] != 0)) ||
           ((iVar2 = lens_fw_update_step_1053db22((int)(pvVar3)), iVar2 == 0 &&
            (iVar2 = validate_and_swap_block_fields((void *)(pvVar3),(int *)(*piStack_1c + 0x10),(void *)(piStack_1c)), iVar2 == 0)))) {
          piVar4 = (int *)*piStack_1c;
          uVar1 = *(uint16_t *)(piStack_1c + 1);
          iVar2 = sdfs_node_pool_remove((uint32_t)(param_1));
          if (iVar2 == 0) {
            iVar2 = decrement_lens_update_step((uint16_t)(uVar1),(int *)(piVar4));
          }
        }
      }
      else {
        iVar2 = -6;
      }
    }
    else {
      iVar2 = -9;
    }
  }
  return iVar2;
}

/* @k10d check_lens_fw_update_ready @ 0x10543aea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_and_dispatch_lens_state 0x10543a46)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "sdfs_node_pool.h"
int check_lens_fw_update_ready(uint32_t param_1)

{
  uint16_t uVar1;
  int iVar2;
  int *piVar3;
  uint32_t *puStack_18;
  
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&puStack_18));
  if (iVar2 == 0) {
    piVar3 = (int *)*puStack_18;
    if (piVar3[2] == 1) {
      if (*(short *)(*(int *)(piVar3[3] + 100) + 0xe) == 0) {
        uVar1 = *(uint16_t *)(puStack_18 + 1);
        iVar2 = sdfs_node_pool_remove((uint32_t)(param_1));
        if (iVar2 == 0) {
          iVar2 = decrement_lens_update_step(uVar1,piVar3);
        }
      }
      else {
        iVar2 = -6;
      }
    }
    else {
      iVar2 = -9;
    }
  }
  return iVar2;
}

/* @k10d process_two_object_transfer @ 0x10543b54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 956 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_update_ready 0x10543aec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_node_ops.h"
#include "sdfs_driver.h"
#include "fatfs_block_io.h"
/* WARNING: Instruction at (ram,0x10543da0) overlaps instruction at (ram,0x10543d9e)
    */

int process_two_object_transfer(uint32_t param_1,uint32_t param_2)

{
  bool bVar1;
  uint uVar2;
  uint *puVar3;
  void *pvVar4;
  int iVar5;
  int *piVar6;
  /* stock frame offsets 0xd4..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_d4[1];
    uint auStack_d0[2];
    uint32_t uStack_c8;
    uint uStack_c4;
    uint uStack_c0;
    uint16_t uStack_bc;
    uint16_t uStack_ba;
    uint8_t pad_0_[6];
    uint8_t uStack_b2;
    byte bStack_b1;
    uint32_t uStack_b0;
    char acStack_ac[4];
    char acStack_a8[12];
    int aiStack_9c[2];
    uint32_t uStack_94;
    uint uStack_90;
    uint uStack_8c;
    uint16_t uStack_88;
    uint16_t uStack_86;
    ushort uStack_84;
    ushort uStack_82;
    ushort uStack_80;
    uint8_t uStack_7e;
    byte bStack_7d;
    uint32_t uStack_7c;
    char acStack_78[4];
    char acStack_74[12];
    int iStack_68;
    int iStack_64;
    int iStack_60;
    uint8_t pad_1_[2];
    ushort uStack_5a;
    uint8_t pad_2_[2];
    short sStack_56;
    uint8_t pad_3_[2];
    short sStack_52;
    uint8_t pad_4_[12];
    uint* puStack_44;
    uint uStack_40;
    char* pcStack_3c;
    char* pcStack_38;
    uint uStack_34;
    uint uStack_30;
    void* pvStack_2c;
    void* pvStack_28;
    int* piStack_24;
    int* piStack_20;
    uint8_t tail_[4];
  } frame_;
  piVar6 = (int *)frame_.auStack_d4;
  frame_.uStack_34 = 0;
  iVar5 = dispatch_parsed_string_result((char *)(param_1),(uint32_t *)(&frame_.pvStack_2c),(int *)(&frame_.pcStack_3c));
  bVar1 = false;
  if (iVar5 != 0) {
    return iVar5;
  }
  if (*(short *)(*(int *)((int)frame_.pvStack_2c + 100) + 0xe) != 0) {
    return -6;
  }
  iVar5 = dispatch_parsed_string_result((char *)(param_2),(uint32_t *)(&frame_.pvStack_28),(int *)(&frame_.pcStack_38));
  pvVar4 = frame_.pvStack_2c;
  if (iVar5 != 0) {
    return iVar5;
  }
  if (*(short *)(*(int *)((int)frame_.pvStack_28 + 100) + 0xe) != 0) {
    return -6;
  }
  if (*(int *)((int)frame_.pvStack_28 + 0x7c) == 1) {
    return -0x1e;
  }
  *(uint32_t *)((int)frame_.pvStack_28 + 0x78) = 0;
  *piVar6 = 0;
  iVar5 = resolve_file_path_and_read((int)pvVar4,(char *)(frame_.pcStack_3c),(int *)&frame_.uStack_30,(int *)frame_.auStack_d0,(int *)*piVar6);
  if (iVar5 != 0) {
    if (iVar5 != -0x191) {
      return iVar5;
    }
    return -0x15;
  }
  frame_.puStack_44 = &frame_.uStack_30;
  iVar5 = process_0x20_byte_records((void *)(frame_.pvStack_2c),(uint)(frame_.uStack_30),(uint *)(frame_.auStack_d0));
  if (iVar5 != 0) {
    return iVar5;
  }
  if ((frame_.bStack_b1 & 0x10) != 0) {
    iVar5 = -0x15;
    goto LAB_10543efa;
  }
  iVar5 = validate_lens_fw_update_params((int)frame_.pvStack_2c,(void *)(frame_.auStack_d0));
  if (iVar5 != 0) goto LAB_10543efa;
  iVar5 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_2c,(ushort)(9),(int *)&frame_.piStack_24,(void *)(frame_.auStack_d0));
  pvVar4 = frame_.pvStack_28;
  puVar3 = frame_.puStack_44;
  if (iVar5 != 0) {
    return iVar5;
  }
  *piVar6 = 0;
  iVar5 = resolve_file_path_and_read((int)pvVar4,(char *)(frame_.pcStack_38),(int *)puVar3,(int *)(frame_.aiStack_9c),(int *)*piVar6);
  if (iVar5 == -0x191) {
    iVar5 = -0x11;
  }
  else {
    if (iVar5 != 0) goto LAB_10543efa;
    iVar5 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_28), (uint)(frame_.uStack_30), (uint *)(frame_.aiStack_9c));
  }
  if (iVar5 == -0x11) {
    if ((frame_.bStack_7d & 0x10) == 0) {
      iVar5 = validate_lens_fw_update_params((int)frame_.pvStack_28,(void *)(frame_.aiStack_9c));
      if (iVar5 != 0) goto LAB_10543efa;
      bVar1 = true;
    }
    else {
      frame_.uStack_30 = frame_.uStack_90;
      frame_.uStack_94 = frame_.uStack_c8;
      frame_.uStack_7c = frame_.uStack_b0;
      strcpy(frame_.acStack_74,frame_.acStack_a8);
      strcpy(frame_.acStack_78,frame_.acStack_ac);
      iVar5 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_28), (uint)(frame_.uStack_30), (uint *)(frame_.aiStack_9c));
      if (iVar5 != -0x11) goto joined_r0x10543da6;
      if ((frame_.bStack_7d & 0x10) != 0) {
        iVar5 = -0x15;
        goto LAB_10543efa;
      }
      bVar1 = true;
    }
  }
  else {
joined_r0x10543da6:
    if (iVar5 != 0) goto LAB_10543efa;
  }
  iVar5 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_28,(ushort)(0x18),(int *)&frame_.piStack_20,(void *)(frame_.aiStack_9c));
  pvVar4 = frame_.pvStack_28;
  uVar2 = frame_.uStack_c0;
  if (iVar5 != 0) goto LAB_10543efa;
  if ((bVar1) && ((frame_.bStack_7d & 1) != 0)) {
    iVar5 = -0x1e;
  }
  else {
    if (frame_.uStack_c0 != 0) {
      *piVar6 = (int)&frame_.uStack_34;
      iVar5 = fatfs_transfer_data_blocks_with_checksum((int)frame_.pvStack_2c,(uint)(frame_.uStack_c4),(uint)(uVar2),(void *)(pvVar4),(int *)*piVar6);
      if ((iVar5 != 0) || (iVar5 = lens_fw_update_step_1053db22((int)(frame_.pvStack_28)), iVar5 != 0)) goto LAB_10543eee;
    }
    frame_.uStack_40 = frame_.uStack_90;
    frame_.bStack_7d = frame_.bStack_b1;
    frame_.uStack_88 = frame_.uStack_bc;
    frame_.uStack_86 = frame_.uStack_ba;
    fatfs_get_rtc_timestamp((uint32_t)(&frame_.iStack_68));
    frame_.uStack_82 = (ushort)(frame_.iStack_68 / 2) | (ushort)(frame_.iStack_64 << 5) | (ushort)(frame_.iStack_60 << 0xb);
    frame_.uStack_84 = (frame_.sStack_56 + 1) * 0x20 | frame_.uStack_5a | (frame_.sStack_52 + -0x50) * 0x200;
    frame_.uStack_7e = frame_.uStack_b2;
    frame_.uStack_8c = frame_.uStack_c0;
    frame_.uStack_90 = frame_.uStack_34;
    frame_.uStack_80 = frame_.uStack_84;
    iVar5 = process_buffered_data_block((void *)(frame_.pvStack_28),(void *)(frame_.aiStack_9c));
    if (((iVar5 == 0) &&
        (((!bVar1 || (frame_.uStack_40 == 0)) ||
         (iVar5 = dispatch_lens_fw_update_step_1053d138((void *)(frame_.pvStack_28),(uint)(frame_.uStack_40),(uint)(*(uint32_t *)((int)frame_.pvStack_28 + 0x54)),(uint)(0)),
         iVar5 == 0)))) && (iVar5 = try_primary_then_fallback_loader((void *)(frame_.pvStack_28)), iVar5 == 0)) {
      iVar5 = decrement_lens_update_step((uint16_t)(0x18),(int *)(frame_.piStack_20));
      if (iVar5 == 0) {
        iVar5 = decrement_lens_update_step((uint16_t)(9),(int *)(frame_.piStack_24));
        return iVar5;
      }
      goto LAB_10543efa;
    }
  }
LAB_10543eee:
  decrement_lens_update_step((uint16_t)(0x18),(int *)(frame_.piStack_20));
LAB_10543efa:
  decrement_lens_update_step((uint16_t)(9),(int *)(frame_.piStack_24));
  return iVar5;
}

/* @k10d process_data_with_retry_flag @ 0x10544148
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 110 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after transfer_data_blocks_with_checksum 0x10543f10)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_table_ops.h"
#include "fatfs_block_io.h"
int process_data_with_retry_flag(void *param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uStack_10;
  
  iVar1 = lookup_table_entry_by_match(param_1,&uStack_10);
  iVar2 = 0;
  if (iVar1 == 0) {
    iVar1 = fatfs_start_update_if_flag_clear((void *)uStack_10);
    if (iVar1 != 0) {
      if (iVar1 != -6) {
        return iVar1;
      }
      iVar2 = 1;
    }
    iVar1 = check_lens_fw_update_status((int)(uStack_10));
    if ((iVar1 == 0) && (iVar1 = init_lens_update_context_10537c34((uint8_t *)uStack_10,iVar2), iVar2 == 1)) {
      iVar1 = -6;
    }
  }
  return iVar1;
}

/* @k10d release_lens_update_context_105441b6 @ 0x105441b6
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Frees the lens firmware update context pointer and calls two cleanup routines.
 * summary:
 *   Invokes release_lens_update_buffer and release_0x100_byte_buffer, then passes the
 *   global pointer at 0x8005b2b0 to fatfs_pool_free before nulling it. The
 *   module context is lens firmware update, and the pattern of calling a handler on a
 *   global pointer followed by clearing it is consistent with releasing or finalizing an
 *   allocated update state. The specific roles of the three callees are unknown.
 * @end */
#include "fatfs_media_io.h"
#include "sdfs_driver.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void release_lens_update_context_105441b6(void)

{
  release_lens_update_buffer();
  release_0x100_byte_buffer();
  fatfs_pool_free(_DAT_8005b2b0/*SDRAM*/);
  _DAT_8005b2b0/*SDRAM*/ = (void *)0x0;
  return;
}

/* @k10d call_function_at_0x1053e4f4 @ 0x105441e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "fatfs_media_io.h"

uint32_t call_function_at_0x1053e4f4(void)

{
  uint32_t uVar1;
  
  uVar1 = find_and_activate_lens_fw_entry();
  return uVar1;
}
