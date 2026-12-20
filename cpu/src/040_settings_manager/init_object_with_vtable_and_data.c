/* @k10d init_object_with_vtable_and_data @ 0x10392a64
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure by zeroing a flag, copying 8 bytes of static data,
 *   setting a self-referential pointer, and conditionally invoking a virtual method or a
 *   setup routine.
 * summary:
 *   The function writes zero to offset 0x20 of the object, calls an unknown helper, and
 *   copies 8 bytes from a static location to offset 0x70. It sets the second field to point
 *   to the third field. It then checks a status via call_two_helpers_and_return_10394a0c;
 *   if zero, it calls virtual slot 6 (offset 0x34). If non-zero, it attempts a setup via
 *   forward_three_params_to_helper_10394a38; on success, it calls three other helpers and
 *   returns the object pointer. On failure or if the initial status was zero, it calls
 *   create_and_configure_object_10393b48 with arguments (6, 1, param_1) and returns the
 *   result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

cls_10562850 * init_object_with_vtable_and_data(cls_10562850 *param_1)

{
  int iVar1;
  cls_10562850 *pcVar2;
  int iVar3;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_14[2];
    uint8_t pad_0_[3];
    byte bStack_9;
  } frame_;
  param_1->field_0x80 = 0;
  init_two_sram_objects();
  iVar1 = 8;
  do {
    iVar3 = iVar1 + -4;
    *(uint32_t *)((int)&param_1->field_0x70 + iVar1) = *(uint32_t *)(iVar1 + -0x7ffe5b5c);
    iVar1 = iVar3;
  } while (iVar3 != 0);
  param_1->field_0x8 = (uintptr_t)(&param_1->field_0xc);
  iVar1 = call_two_helpers_and_return_10394a0c();
  if (iVar1 == 0) {
    (((vtbl_entry*)(param_1->field_0x0))[6].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj);
  }
  else {
    frame_.bStack_9 = 0;
    frame_.auStack_14[0] = 0;
    frame_.auStack_14[1] = 0;
    iVar1 = forward_three_params_to_helper_10394a38(param_1,&frame_.bStack_9,&frame_.auStack_14[0],&frame_.auStack_14[1]);
    if (iVar1 != 0) {
      set_three_fields_at_offset_c(param_1,(uint)frame_.bStack_9,(short)frame_.auStack_14[0],(short)frame_.auStack_14[1]);
      call_three_init_helpers_10392d02(param_1);
      init_object_with_two_ids_10392cb2(param_1);
      ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(char*)(param_1) ->field_0x8);
      init_object_flag_and_subobj((uint32_t)get_or_create_sram_object_1040a240());
      return param_1;
    }
    (((vtbl_entry*)(param_1->field_0x0))[6].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj);
  }
  pcVar2 = (cls_10562850 *)create_and_configure_object_10393b48(6,1,param_1);
  return pcVar2;
}
