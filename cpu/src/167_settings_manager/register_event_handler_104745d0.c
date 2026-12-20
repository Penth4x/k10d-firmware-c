/* @k10d register_event_handler_104745d0 @ 0x104745d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs an event descriptor and registers it with a handler manager, returning
 *   success status.
 * summary:
 *   The function retrieves a handler object via call_helper_with_field_at_offset_8_10476864
 *   and invokes a virtual method (slot 2) to get a context. It initializes a local
 *   structure (auStack_48) using alloc_and_init_0x3c_object and
 *   copy_string_to_offset_10477b94, then sets a parameter (uVar1) via
 *   format_integer_as_four_digits_10477702. It calls sdfs_locked_find_file_info to
 *   perform the registration; if successful, it updates the output structure (param_2) with
 *   the result and a pointer, cleans up temporary objects, and returns 1. If registration
 *   fails or the handler is null, it returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

uint32_t register_event_handler_104745d0(int param_1,uint32_t *param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint32_t uVar5;
  void *pvVar6;
  uint32_t uVar7;
  uint32_t *puVar8;
  /* stock frame offsets 0x90..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {   /* stock SP-0x90 .. SP-0x8 as one region: the 0x20 object at -0x68, the 0x3c object at -0x48 */
    uint8_t auStack_90[4];       /* -0x90: the outgoing stack argument */
    uint8_t pad_0_[0x24];        /* -0x8c */
    cls_105ab468 cStack_68;      /* -0x68 */
    uint8_t auStack_48[0x3c];    /* -0x48 */
    uint32_t uStack_c;           /* -0x0c */
  } frame_;
  puVar8 = (uint32_t *)frame_.auStack_90;
  uVar1 = *(ushort *)((int)param_2 + 10);
  uVar7 = param_2[1];
  piVar4 = (int *)call_helper_with_field_at_offset_8_10476864(*(int *)(param_1 + 8),(uint32_t)*(ushort *)((int)param_2 + 8));   /* stock: lduh @(param_2+8),r5 (0x104745ec) */
  if (piVar4 != (int *)0x0) {
    iVar2 = param_1 + 0xc;
    uVar5 = (((vtbl_entry*)(*piVar4))[2].fn)((int)((vtbl_entry*)(*piVar4))[2].adj + (int)piVar4);
    copy_8_byte_block_if_valid(iVar2,(void*)(uVar5));
    alloc_and_init_0x3c_object(frame_.auStack_48);
    copy_string_to_offset_10477b94(frame_.auStack_48);
    format_integer_as_four_digits_10477702(frame_.auStack_48,(uint)uVar1);
    uVar5 = dcf_ext_registry_get_instance();
    uVar7 = (uint32_t)(dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar5,uVar7));
    FUN_104778ee((int)(frame_.auStack_48), (int)(uVar7), (int)(3));
    frame_.uStack_c = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&frame_.cStack_68));
    iVar3 = *(int *)(param_1 + 4);
    uVar7 = FUN_104779aa((int)(iVar2));
    uVar5 = FUN_10477aaa((int)(frame_.auStack_48));
    *puVar8 = (uint32_t)(&frame_.cStack_68);
    iVar3 = sdfs_locked_find_file_info((SdFsLocked *)(uintptr_t)(iVar3), (void*)(uVar7), (void*)(uVar5), &frame_.uStack_c, *puVar8);
    if (iVar3 != 0) {
      copy_12_bytes_if_length_12(iVar2,(void*)(&frame_.cStack_68));
      *param_2 = frame_.uStack_c;
      if (*(int *)(param_1 + 4) == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(param_1 + 4) + 4;
      }
      param_2[4] = iVar3;
      param_2[5] = frame_.cStack_68.field_0x10;
      pvVar6 = (void *)FUN_10477a62((int)(iVar2));
      copy_null_terminated_string((char *)((int)param_2 + 0x19),pvVar6);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&frame_.cStack_68), 2);
      free_heap_if_flag_set_1047740c(frame_.auStack_48,2);
      return 1;
    }
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&frame_.cStack_68), 2);
    free_heap_if_flag_set_1047740c(frame_.auStack_48,2);
  }
  return 0;
}
