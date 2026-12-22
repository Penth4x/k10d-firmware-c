/* SdfsNodePool (10 flat FATFS/SDFS open-file & transfer linked-list pool funcs) */
#include "frv_intrinsics.h"
#include "fatfs_transfer_ops.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
#include "sdfs_node_pool.h"
#include "fatfs_node_ops.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"

/* @k10d allocate_and_link_lens_fw_record @ 0x10538b86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 234 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after decrement_lens_update_step 0x10538732)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t sdfs_node_pool_alloc_and_link(int param_1,int *param_2,uint *param_3)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 100);
  piVar1 = (int *)fatfs_pool_alloc((void *)0x3c);
  if (piVar1 == (int *)0x0) {
    uVar2 = 0xfffffff4;
  }
  else {
    fill_byte_array(piVar1,0,0x3c);
    piVar1[1] = 0;
    piVar1[2] = *param_2;
    *(uint16_t *)(piVar1 + 3) = *(uint16_t *)(param_2 + 1);
    *(uint16_t *)((int)piVar1 + 0xe) = *(uint16_t *)((int)param_2 + 6);
    piVar1[4] = param_2[2];
    *(uint16_t *)(piVar1 + 5) = *(uint16_t *)(param_2 + 3);
    *(uint16_t *)((int)piVar1 + 0x16) = *(uint16_t *)((int)param_2 + 0xe);
    piVar1[6] = param_2[4];
    piVar1[7] = param_2[5];
    piVar1[9] = param_2[7];
    piVar1[10] = param_2[8];
    piVar1[0xb] = param_2[9];
    piVar1[8] = param_2[6];
    piVar1[0xc] = param_2[10];
    piVar1[0xd] = param_2[0xb];
    piVar1[0xe] = param_2[0xc];
    *(int *)(iVar3 + 0x10) = *(int *)(iVar3 + 0x10) + 1;
    if (*(int *)(iVar3 + 0x14) == 0) {
      *(int **)(iVar3 + 0x14) = piVar1;
    }
    if (*(int *)(iVar3 + 0x18) == 0) {
      *piVar1 = 0;
    }
    else {
      *piVar1 = *(int *)(iVar3 + 0x18);
      *(int **)(*(int *)(iVar3 + 0x18) + 4) = piVar1;
    }
    *(int **)(iVar3 + 0x18) = piVar1;
    *param_3 = (uint)piVar1 >> 2;
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d get_lens_fw_update_offset @ 0x10538c70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after allocate_and_link_lens_fw_record 0x10538b88)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sdfs_node_pool_get_offset(uint32_t param_1,int *param_2)

{
  int iVar1;
  int iStack_10;
  
  iVar1 = sdfs_node_pool_has_id(param_1,&iStack_10);
  if (iVar1 == 0) {
    iVar1 = 0;
    *param_2 = iStack_10 + 8;
  }
  return iVar1;
}

/* @k10d remove_lens_fw_update_node @ 0x10538c98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 128 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after get_lens_fw_update_offset 0x10538c72)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sdfs_node_pool_remove(uint32_t param_1)

{
  int iVar1;
  int *piStack_10;
  
  iVar1 = sdfs_node_pool_has_id(param_1, (int *)&piStack_10);
  if (iVar1 == 0) {
    iVar1 = *(int *)(*(int *)(piStack_10[2] + 0xc) + 100);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + -1;
    if (*(int **)(iVar1 + 0x14) == piStack_10) {
      *(int *)(iVar1 + 0x14) = piStack_10[1];
    }
    if (*(int **)(iVar1 + 0x18) == piStack_10) {
      *(int *)(iVar1 + 0x18) = *piStack_10;
    }
    if (*piStack_10 != 0) {
      *(int *)(*piStack_10 + 4) = piStack_10[1];
    }
    if ((int *)piStack_10[1] != (int *)0x0) {
      *(int *)piStack_10[1] = *piStack_10;
    }
    sdfs_node_pool_release_ctx(piStack_10);
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d process_lens_data_transfer @ 0x10538d1a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Executes a data transfer loop with retry logic and finalizes the operation based on
 *   status flags.
 * summary:
 *   The function initiates a transfer sequence by checking state via
 *   scan_record_array_for_marker and dispatch_by_mode_field_1053dc22. If ready, it enters a
 *   loop calling allocate_lens_fw_buffer_1053d612 and write_via_virtual_interface to move
 *   data, handling specific error codes (-6, -0x1c) and retries via
 *   merge_lens_fw_block_entry. It compares a value at offset 0x28 before and after the
 *   loop; if changed, it byte-swaps the value and sends a command via
 *   write_two_buffer_blocks. Finally, it calls lens_fw_update_step_1053db22 and potentially
 *   free_pending_update_nodes to complete the process.
 * @end */
int sdfs_node_pool_process_transfer(void *param_1)

{
  struct {
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    int aiStack_20[2];  /* +0x0c */
    int iStack_18;  /* +0x14 */
    uint8_t _pad_18[4];  /* +0x18 */
    int iStack_10;  /* +0x1c */
  
  uint8_t tail_[4];
  } _cfg_2c;
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint32_t *puVar6;
  uint32_t auStack_40[2];
  uint8_t auStack_38 [12];
  uint uStack_c;
  
  puVar6 = (uint32_t *)auStack_40;
  _cfg_2c.iStack_10 = 1;
  iVar2 = scan_record_array_for_marker(param_1,&_cfg_2c.uStack_2c,auStack_38);
  if (iVar2 != 0) {
    if (iVar2 == -6) {
      return -6;
    }
    if (iVar2 == -999) {
      return -999;
    }
    _cfg_2c.iStack_10 = 0;
  }
  iVar2 = (*(code *)&dispatch_by_mode_field_1053dc22)(param_1);
  if (iVar2 == 0) {
    clear_lens_fw_update_info((int)param_1);
    if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
      if (*(uint *)((int)param_1 + 0x48) == 4) {
        _cfg_2c.iStack_18 = *(int *)((int)param_1 + 0x28);
        while( true ) {
          iVar2 = allocate_lens_fw_buffer_1053d612(param_1,1,_cfg_2c.aiStack_20);
          if (iVar2 != 0) {
            if (iVar2 != -0x1c) {
              return iVar2;
            }
            lens_fw_update_step_1053db22((int)param_1);
            return -0x388;
          }
          iVar2 = dispatch_lens_update_step((int)param_1,_cfg_2c.aiStack_20[0],*(int *)((int)param_1 + 0x54));
          if (iVar2 != 0) {
            return iVar2;
          }
          *(int *)((int)param_1 + 0x28) = _cfg_2c.aiStack_20[0];
          iVar1 = *(int *)((int)param_1 + 0x14);
          iVar2 = _cfg_2c.aiStack_20[0] + -2;
          iVar5 = *(int *)((int)param_1 + 0x38);
          uVar3 = unsigned_divide(*(uint *)((int)param_1 + 0x10),*(uint *)((int)param_1 + 0xc));
          iVar2 = write_via_virtual_interface(param_1,iVar5 + iVar2 * iVar1,uVar3);
          if (iVar2 == 0) break;
          if (iVar2 == -6) {
            return -6;
          }
          iVar2 = merge_lens_fw_block_entry(param_1,_cfg_2c.aiStack_20);
          if ((iVar2 == 0) &&
             (iVar2 = dispatch_lens_update_step((int)param_1,_cfg_2c.aiStack_20[0],*(int *)((int)param_1 + 0x50)),
             iVar2 != 0)) {
            return iVar2;
          }
        }
        if (_cfg_2c.iStack_18 != *(int *)((int)param_1 + 0x28)) {
          uStack_c = (*(uint *)((int)param_1 + 0x28) & 0xff0000) >> 8 |
                     *(uint *)((int)param_1 + 0x28) >> 0x18 |
                     (*(uint *)((int)param_1 + 0x28) & 0xff00) << 8 |
                     *(int *)((int)param_1 + 0x28) << 0x18;
          *puVar6 = 4;
          puVar6[1] = 0x2c;
          iVar2 = write_two_buffer_blocks((int)param_1,0,0,&uStack_c,*puVar6,puVar6[1]);
          if (iVar2 != 0) {
            return iVar2;
          }
        }
      }
    }
    else {
      iVar2 = *(int *)((int)param_1 + 0x34);
      uVar4 = *(int *)((int)param_1 + 0x1c) << 5;
      uVar3 = unsigned_divide(uVar4,*(uint *)((int)param_1 + 0xc));
      uVar4 = compute_modulo_10544c28(uVar4,*(uint *)((int)param_1 + 0xc));
      if (uVar4 != 0) {
        uVar3 = uVar3 + 1;
      }
      iVar2 = write_via_virtual_interface(param_1,iVar2,uVar3);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x388;
      }
    }
    iVar2 = lens_fw_update_step_1053db22((int)param_1);
    if (iVar2 == 0) {
      if (_cfg_2c.iStack_10 == 1) {
        _cfg_2c.uStack_2c = *(uint32_t *)((int)param_1 + 0x28);
        _cfg_2c.uStack_28 = 1;
        _cfg_2c.uStack_24 = 1;
        iVar2 = build_lens_fw_update_packet((void *)(param_1), (int *)(&_cfg_2c.uStack_2c), (void *)(auStack_38));
        if (iVar2 != 0) {
          return iVar2;
        }
      }
      sdfs_node_pool_free_pending(param_1);
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* @k10d free_pending_update_nodes @ 0x10538f4c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Unlinks and frees all nodes from two doubly-linked lists within a lens update context
 *   structure.
 * summary:
 *   The function takes a pointer to a context object, accesses two linked-list headers at
 *   offsets 0x64 and 0x18, and iterates through each list. For every node, it performs
 *   standard doubly-linked list removal (updating head/tail/prev/next pointers) and calls a
 *   deallocation routine (fatfs_pool_free or
 *   release_lens_update_context_1053905e). This is a cleanup routine for the lens firmware
 *   update module.
 * @end */
void sdfs_node_pool_free_pending(void *param_1)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  
  piVar3 = *(int **)((int)param_1 + 100);
  piVar1 = (int *)piVar3[2];
  while (piVar2 = piVar1, piVar2 != (int *)0x0) {
    piVar1 = (int *)*piVar2;
    if (piVar2[2] == 1) {
      *piVar3 = *piVar3 + -1;
      if ((int *)piVar3[1] == piVar2) {
        piVar3[1] = piVar2[1];
      }
      if ((int *)piVar3[2] == piVar2) {
        piVar3[2] = *piVar2;
      }
      if (*piVar2 != 0) {
        *(int *)(*piVar2 + 4) = piVar2[1];
      }
      if ((int *)piVar2[1] != (int *)0x0) {
        *(int *)piVar2[1] = *piVar2;
      }
      fatfs_pool_free(piVar2);
    }
  }
  piVar1 = (int *)piVar3[6];
  while (piVar1 != (int *)0x0) {
    piVar2 = (int *)*piVar1;
    piVar3[4] = piVar3[4] + -1;
    if ((int *)piVar3[5] == piVar1) {
      piVar3[5] = piVar1[1];
    }
    if ((int *)piVar3[6] == piVar1) {
      piVar3[6] = *piVar1;
    }
    if (*piVar1 != 0) {
      *(int *)(*piVar1 + 4) = piVar1[1];
    }
    if ((int *)piVar1[1] != (int *)0x0) {
      *(int *)piVar1[1] = *piVar1;
    }
    sdfs_node_pool_release_ctx(piVar1);
    piVar1 = piVar2;
  }
  return;
}

/* @k10d replace_id_in_linked_lists @ 0x1053900c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
void sdfs_node_pool_replace_id(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)((int)param_1 + 100);
  for (iVar2 = *(int *)(iVar1 + 4); iVar2 != 0; iVar2 = *(int *)(iVar2 + 4)) {
    if (*(int *)(iVar2 + 0x10) == param_2) {
      *(uint32_t *)(iVar2 + 0x10) = param_3;
    }
    if (*(int *)(iVar2 + 0x1c) == param_2) {
      *(uint32_t *)(iVar2 + 0x1c) = param_3;
    }
  }
  for (iVar1 = *(int *)(iVar1 + 0x14); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    if (*(int *)(iVar1 + 0x1c) == param_2) {
      *(uint32_t *)(iVar1 + 0x1c) = param_3;
    }
    if (*(int *)(iVar1 + 0x28) == param_2) {
      *(uint32_t *)(iVar1 + 0x28) = param_3;
    }
  }
  return;
}

/* @k10d release_lens_update_context_1053905e @ 0x1053905e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Releases the lens firmware update context object and its embedded sub-object at offset
 *   0x34.
 * summary:
 *   The function takes a context pointer and calls fatfs_pool_free on the
 *   pointer stored at offset 0x34, then calls fatfs_pool_free on the context
 *   pointer itself. This pattern is consistent with freeing a composite object and its
 *   owned member. It is called from three functions within the lens_firmware_update module,
 *   suggesting it is a cleanup or teardown routine for the lens CPU firmware update
 *   process.
 * @end */
void sdfs_node_pool_release_ctx(void *param_1)

{
  fatfs_pool_free(*(void **)((int)param_1 + 0x34));
  fatfs_pool_free(param_1);
  return;
}

/* @k10d check_lens_fw_entry_present @ 0x10539084
 * name: model (proposed by the local model from the decompile, confidence 0.78)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Searches two lens firmware descriptor tables for a matching entry pointer and returns 0
 *   if found, -2 if not.
 * summary:
 *   Iterates over two 0x80-byte records at _DAT_80014980. For each non-empty record, it
 *   follows a linked list starting at offset 100 (plus 4) and compares each node pointer to
 *   param_1. Returns 0 on a match, otherwise 0xfffffffe (-2). The module context is lens
 *   firmware update, so this likely checks whether a given lens firmware image or
 *   descriptor is already registered in the update tables.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sdfs_node_pool_has_entry(void *param_1)

{
  void *pvVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = 0;
  do {
    if (*(char *)(iVar2 * 0x80 + (char*)_DAT_80014980/*SDRAM*/) != '\0') {
      pvVar1 = *(void **)(*(int *)((char*)_DAT_80014980/*SDRAM*/ + iVar2 * 0x80 + 100) + 4);
      while (pvVar1 != 0) {
        bVar3 = pvVar1 == param_1;
        pvVar1 = *(void **)((int)pvVar1 + 4);
        if (bVar3) {
          return 0;
        }
      }
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  return 0xfffffffe;
}

/* @k10d FUN_105390ca @ 0x105390ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_entry_present 0x10539084)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t sdfs_node_pool_find_slot(int param_1,short *param_2)

{
  int iVar1;
  
  *param_2 = 0;
  for (iVar1 = *(int *)(*(int *)(param_1 + 100) + 0x14); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    *param_2 = *param_2 + 1;
  }
  return 0;
}

/* @k10d check_lens_fw_id_in_list @ 0x105390ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sdfs_node_pool_has_id(int param_1,int *param_2)

{
  char *pcVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  
  if (_DAT_80014980/*SDRAM*/ == 0) {
    uVar2 = 0xfffffda7;
  }
  else {
    *param_2 = param_1 << 2;
    iVar4 = 0;
    do {
      pcVar1 = (char *)((char*)_DAT_80014980/*SDRAM*/ + iVar4 * 0x80);
      if (*pcVar1 != '\0') {
        iVar3 = *(int *)(*(int *)(pcVar1 + 100) + 0x14);
        while (iVar3 != 0) {
          bVar5 = iVar3 == *param_2;
          iVar3 = *(int *)(iVar3 + 4);
          if (bVar5) {
            return 0;
          }
        }
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 2);
    uVar2 = 0xfffffff7;
  }
  return uVar2;
}
