/* @k10d init_object_and_dispatch_state_10396b9e @ 0x10396b9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object's internal pointer, calls a sequence of setup functions, and
 *   dispatches a virtual method based on a status check.
 * summary:
 *   The function sets param_1[1] to point to param_1+2, then calls several initialization
 *   routines (call_helper_with_second_field_10396d1e,
 *   clear_flag_and_call_two_helpers_104d8346, etc.). It performs a status check via
 *   check_flag_and_set_out_param_104d810e; if the status is non-zero, it calls a series of
 *   additional setup functions (get_or_init_global_object_103964f8, set_subfield_flag_pair,
 *   etc.) before invoking a virtual method at offset 0x34. Finally, it calls
 *   heap_free_if_flagged and returns the updated object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "rom_product_info.h"

cls_10562f68 * init_object_and_dispatch_state_10396b9e(cls_10562f68 *param_1)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  /* stock frame offsets 0x1a..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    uint8_t auStack_1a[13];
    uint8_t auStack_d[4];
    char cStack_9;
  } frame_;
  param_1->field_0x4 = (uintptr_t)(&param_1->field_0x8);
  call_helper_with_second_field_10396d1e((void *)(uint32_t)param_1);
  iVar1 = get_value_from_object();
  clear_flag_and_call_two_helpers_104d8346((uint32_t)add_offset_to_pointer_104df392(iVar1));
  camera_model_info_new((int)frame_.auStack_d);
  uVar2 = rom_info_get_dcf_version((uint32_t)(frame_.auStack_d));
  format_string_to_buffer_10545140(frame_.auStack_1a,(char *)0x10562fe0/*ROM*/,(void *)((int)uVar2 >> 8),(void *)(uVar2 & 0xff));
  iVar1 = get_value_from_object();
  iVar1 = add_offset_to_pointer_104df392(iVar1);
  pcVar3 = (char *)camera_model_info_get_maker_corp((uint32_t)(frame_.auStack_d));
  pcVar4 = (char *)rom_info_get_model_name(frame_.auStack_d);
  set_three_object_properties(iVar1,pcVar3,frame_.auStack_1a,pcVar4);
  frame_.cStack_9 = '\0';
  iVar1 = get_value_from_object();
  iVar1 = add_offset_to_pointer_104df392(iVar1);
  iVar1 = check_flag_and_set_out_param_104d810e(iVar1,&frame_.cStack_9);
  if (iVar1 == 0) {
    if (frame_.cStack_9 == '\0') {
      (((vtbl_entry*)(param_1->field_0x0))[6].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj);
      param_1 = (cls_10562f68 *)create_and_configure_object_10393b48(0,0,param_1);
    }
  }
  else {
    set_subfield_flag_pair((uint32_t)get_or_init_global_object_103964f8());
    set_object_field_c_to_one_then_zero((uint32_t)get_or_init_singleton_1039201c());
    reset_four_subobjects((uint32_t)get_or_create_singleton_object_10395bd6());
    call_virtual_slot_two_10393058((uint32_t)get_or_init_singleton_10392e96());
    (((vtbl_entry*)(param_1->field_0x0))[6].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj);
    param_1 = (cls_10562f68 *)get_or_init_sram_object_103973c4();
  }
  camera_model_info_delete(frame_.auStack_d,2);
  return param_1;
}
