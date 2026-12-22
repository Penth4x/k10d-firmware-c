/* @k10d dispatch_object_state_change_10372604 @ 0x10372604
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object sub-structure and updates local state flags
 *   before calling a helper.
 * summary:
 *   The function branches on param_2: if non-zero, it calls three cleanup/initialization
 *   helpers (copy_config_fields_to_struct, copy_struct_bytes_to_sram,
 *   copy_status_flags_to_buffer) and adjusts the base pointer offset. It then performs a
 *   virtual call (slot 2) on an object located at an offset within param_1. Finally, it
 *   sets a local integer to 3 and a byte to DAT_800043a0, passing these along with param_1
 *   to forward_params_to_helper_1036c258, returning true if that call returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"

bool dispatch_object_state_change_10372604(void *obj,int state_flag)

{
  int subobj_base;
  uint8_t scratch[8];
  uint32_t *buf_word;
  uint8_t *buf;

  buf_word = (uint32_t *)scratch;
  buf = scratch;
  if (state_flag == 0) {
    subobj_base = (int)obj + 0x294;
  }
  else {
    copy_config_fields_to_struct((int)obj);
    copy_struct_bytes_to_sram(obj);
    copy_status_flags_to_buffer((int)obj + 0x4a8);
    subobj_base = (int)obj + 0x80;
    buf_word = (uint32_t *)buf;
  }
  /* Virtual call: vtable at *(subobj_base+0x14), entry[2] (offset 0x10), this = adj + subobj_base */
  (((vtbl_entry *)(*(int *)(subobj_base + 0x14)))[2].fn)(
      ((vtbl_entry *)(*(int *)(subobj_base + 0x14)))[2].adj + subobj_base);
  write_ten_fields_to_subobject((int)obj);
  /* 5th arg (word) and 6th arg (byte) passed via stack slots [sp] and [sp+7] */
  *buf_word = 3;
  *(uint8_t *)((int)buf_word + 7) = DAT_800043a0/*SDRAM*/;
  subobj_base = forward_params_to_helper_1036c258(obj,(int)obj + 0x4a8,-0x7ffe7fa8,subobj_base,
                       *buf_word,*(uint8_t *)((int)buf_word + 7));
  return subobj_base == 1;
}
