#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_mode_page_table.h"
#include "scsi_mode_sense_cmd.h"

/* @k10d cls_105b75f8_new @ 0x104ada68
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b75f8; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b75f8 (vtable 0x105b75f8, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b75f8; returns param_1
 * @end */
cls_105b7748 * scsi_mode_sense_cmd_new(cls_105b75f8 *param_1,int param_2)

{
  if ((param_1 != (cls_105b75f8 *)0x0) ||
     (param_1 = (cls_105b75f8 *)heap_alloc((void *)0x28), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b75f8/*ROM*/;
    ((cls_105b7748 *)param_1)->field_0x20 = *(uint8_t *)(param_2 + 0x105b75f0/*ROM*/);
    ((cls_105b7748 *)param_1)->field_0x21 = *(uint8_t *)(param_2 + 0x105b75f3/*ROM*/);
    ((cls_105b7748 *)param_1)->field_0x24 = (uint32_t)0x0;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b75f8_delete @ 0x104adabe
 * name: verified (structural evidence: stores vtable 0x105b75f8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b75f8 (vtable 0x105b75f8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b75f8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_mode_sense_cmd_delete(cls_105b75f8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b75f8 *)0x0) {
    param_1->field_0x18 = 0x105b75f8/*ROM*/;
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d process_buffer_with_two_params @ 0x104adaf6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates input parameters and dispatches to a processing routine based on object
 *   state.
 * summary:
 *   Checks if param_2 and param_3 are non-zero. If valid, calls
 *   dispatch_virtual_slot_two_104af096 twice to retrieve configuration values from the
 *   object (using hardcoded 2,1 and dynamic bytes at offsets 8 and 0x21). Passes these
 *   along with param_1[9] and param_2 to dispatch_on_param_two_value. Depending on the
 *   result, it either calls invoke_virtual_slot_two_104ae2e4 and
 *   invoke_virtual_slot_4_104af106 or invoke_virtual_slot_two_104af0c8, returning the
 *   result of the final call.
 * @end */
uint32_t scsi_mode_sense_cmd_exec(cls_105b75f8 *param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if ((param_2 != 0) && (param_3 != 0)) {
    iVar2 = dispatch_virtual_slot_two_104af096((int)param_1,2,1);
    uVar1 = dispatch_virtual_slot_two_104af096((int)param_1,(uint)(byte)param_1->field_0x20,
                         (uint)(byte)param_1->field_0x21);
    iVar2 = scsi_mode_page_table_build(param_1->field_0x24,iVar2,param_2,uVar1);
    if (iVar2 == 0) {
      invoke_virtual_slot_two_104ae2e4(param_1);
      uVar1 = invoke_virtual_slot_4_104af106(&param_1->field_0x0);
    }
    else {
      uVar1 = invoke_virtual_slot_two_104af0c8(&param_1->field_0x0,param_2,iVar2);
    }
  }
  return uVar1;
}
