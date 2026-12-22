/* @k10d scan_directory_for_files @ 0x104e5b28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates through files in a directory, filters by extension, and registers matching
 *   entries.
 * summary:
 *   The function retrieves a directory path from an object at offset 0x40, initializes a
 *   file iterator, and loops through entries. It filters filenames by checking for a
 *   specific extension (after the last dot) and calls helper functions to process valid
 *   files. It updates a counter in param_3 and calls a finalization routine with the count
 *   of processed files.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "state_buf_ops_a.h"

uint32_t scan_directory_for_files(void *param_1,int param_2,int *param_3)

{
  char cVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint32_t *puVar6;
  uint32_t auStack_178[1];
  uint uStack_164;
  uint uStack_160;
  uint32_t uStack_150;
  char acStack_148 [256];
  struct {   /* stock SP-0x48 .. SP-0x10: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_48[2];
    uint8_t uStack_40;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_30;
  } _cfg_48;
  int iStack_10;
  uint16_t uStack_a;
  
  puVar6 = (uint32_t *)auStack_178;
  fill_byte_array(acStack_148,0,0x100);
  iVar4 = (param_2 + -100) * 4;
  invoke_virtual_slot_14_104e6148(param_1,*(void **)(*(int *)((int)param_1 + 0x40) + iVar4));
  iVar4 = *(int *)(*(int *)((int)param_1 + 0x40) + iVar4);
  iVar5 = *(int *)(iVar4 + 0x18);
  (((vtbl_entry*)(iVar5))[11].fn)(iVar4 + ((vtbl_entry*)(iVar5))[11].adj,acStack_148);
  iVar4 = count_string_bytes(acStack_148);
  if (iVar4 < 0x100) {
    acStack_148[iVar4] = '\\';
    uStack_150 = 1;
    _cfg_48.auStack_48[0] = 0;
    _cfg_48.auStack_48[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_30));
    _cfg_48.uStack_40 = 0;
    uStack_164 = 0;
    uStack_160 = 0;
    iStack_10 = 0;
    iVar4 = *(int *)((int)param_1 + 0x4c);
    *puVar6 = (uintptr_t)(&_cfg_48.auStack_48[0]);
    iVar4 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar4)), (void *)(acStack_148), (char *)(uRam80010b9c), (uint32_t)(0), (uint32_t)(*puVar6));
    if (iVar4 == 1) {
      uStack_164 = 0;
      uStack_160 = 0;
      do {
        uStack_a = 0;
        iVar4 = call_two_step_helper(param_1,&_cfg_48.cStack_30,&uStack_a);
        if (iVar4 == 1) {
          pvVar2 = (void *)dcf_ext_registry_get_instance();
          iVar4 = 0;
          cVar1 = _cfg_48.cStack_30.field_0x0;
          while (cVar1 != '.') {
            cVar1 = ((uint8_t *)&_cfg_48.cStack_30 + 1)[iVar4];
            iVar4 = iVar4 + 1;
          }
          iVar4 = dcf_ext_registry_find_by_ext((DcfExtRegistry *)pvVar2,((uint8_t *)&_cfg_48.cStack_30 + 1) + iVar4);
          if (iVar4 == 0) {
            uVar3 = allocate_queue_slot((int)param_1);
            if (uVar3 == 0xffffffff) {
              uStack_150 = 0;
              break;
            }
            uStack_164 = uStack_164 + 1;
            if (uStack_160 == 0) {
              uStack_160 = uVar3;
            }
            iVar4 = (uintptr_t)(allocate_and_link_entry((int)(param_1),(int)(param_2),(int)(uVar3)));
            *(uint16_t *)(iVar4 + 0x14) = uStack_a;
            (((vtbl_entry*)(*(int *)(iVar4 + 0x18)))[8].fn)
                      (((vtbl_entry*)(*(int *)(iVar4 + 0x18)))[8].adj + iVar4,&_cfg_48.cStack_30);
            store_result_at_offset_0x1c(iVar4,&_cfg_48.cStack_30);
            invoke_virtual_slot_14_104e612e(param_1,iVar4);
            insert_sorted_list_entry(param_1,uStack_164,uVar3,&iStack_10);
          }
        }
        iVar4 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)((int)param_1 + 0x4c)), &_cfg_48.auStack_48[0]);
      } while (iVar4 != 0);
      sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)((int)param_1 + 0x4c)), &_cfg_48.auStack_48[0]);
    }
    *param_3 = (*param_3 + uStack_164) - iStack_10;
    process_pending_event_list(param_1,param_2,uStack_160,uStack_164);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_30), 2);
  }
  else {
    uStack_150 = 0;
  }
  return uStack_150;
}
