/* @k10d process_event_with_callback_10476426 @ 0x10476426
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event, invokes a virtual handler, and dispatches the result to a listener.
 * summary:
 *   The function first calls invoke_virtual_slot_two_and_store_result to validate the input
 *   object and event ID. If valid, it retrieves a handler object via read_field_at_offset_c
 *   and calls its virtual method at offset 0x1c. Upon success, it constructs a temporary
 *   object (auStack_44), initializes it with alloc_and_init_0x3c_object and
 *   copy_string_to_offset_10477b94, and sets a parameter from param_2. It then calls
 *   sdfs_locked_find_first to dispatch the event data and finally cleans up the
 *   temporary objects. Returns 1 on success, 0 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

uint32_t process_event_with_callback_10476426(int param_1,uint16_t *param_2,uint32_t param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  void *pvVar4;
  uint32_t *puVar5;
  uint32_t auStack_a0[1];
  uint32_t uStack_8c;
  struct {   /* stock SP-0x7c .. SP-0x8 (0x74 bytes): 0x18-byte find header + cls_105ab468 + 0x3c obj */
    uint32_t auStack_7c[2];
    uint8_t uStack_74;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_64;  /* +0x18 */
    uint8_t auStack_44[60];  /* +0x38 */
  } _cfg_7c;
  
  puVar5 = (uint32_t *)auStack_a0;
  uStack_8c = 0;
  iVar1 = invoke_virtual_slot_two_and_store_result(param_1,*param_2,*(uint32_t *)(param_1 + 0x10));
  if (((iVar1 != 0) && (piVar2 = (int *)read_field_at_offset_c(*(int *)(param_1 + 0xc),(uint)(ushort)param_2[1]), piVar2 != (int *)0x0)
      ) && (iVar1 = (((vtbl_entry*)(*piVar2))[3].fn)
                              ((int)((vtbl_entry*)(*piVar2))[3].adj + (int)piVar2,param_3), iVar1 != 0))
  {
    alloc_and_init_0x3c_object(_cfg_7c.auStack_44);
    copy_string_to_offset_10477b94(_cfg_7c.auStack_44);
    format_integer_as_four_digits_10477702(_cfg_7c.auStack_44,(uint)(ushort)param_2[1]);
    uVar3 = dcf_ext_registry_get_instance();
    uVar3 = (uint32_t)(dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar3,param_3));
    FUN_104778ee((int)(_cfg_7c.auStack_44), (int)(uVar3), (int)(3));
    _cfg_7c.auStack_7c[0] = 0;
    _cfg_7c.auStack_7c[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_7c.cStack_64));
    _cfg_7c.uStack_74 = 0;
    iVar1 = *(int *)(param_1 + 4);
    pvVar4 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
    uVar3 = FUN_10477aaa((int)(_cfg_7c.auStack_44));
    *puVar5 = (uint32_t)(&_cfg_7c.auStack_7c[0]);
    sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar1), pvVar4, (void*)(uVar3), 0, *puVar5);
    sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_7c.auStack_7c[0]);
    sd_file_info_assign((SdFileInfo *)(uintptr_t)(param_4), (SdFileInfo *)(uintptr_t)(&_cfg_7c.cStack_64));
    uStack_8c = 1;
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_7c.cStack_64), 2);
    free_heap_if_flag_set_1047740c(_cfg_7c.auStack_44,2);
  }
  return uStack_8c;
}
