#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_fsm_base.h"

/* @k10d cls_105b7da4_new @ 0x104b0542
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7da4; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7da4 (vtable 0x105b7da4, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7da4; returns param_1
 * @end */
void usb_fsm_base_new(cls_105b7da4 *param_1)

{
  if ((param_1 != (cls_105b7da4 *)0x0) ||
     (param_1 = (cls_105b7da4 *)heap_alloc((void *)0xc), param_1 != (cls_105b7da4 *)0x0)) {
    param_1->field_0x8 = 0x105b7da4/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
  }
  return;
}

/* @k10d cls_105b7da4_delete @ 0x104b056c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b7da4: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Takes a this pointer (param_1) and a flags word (param_2). If the object is non-NULL,
 *   it overwrites the vtable pointer at offset 8 with 0x105b7da4 (the class's own vtable)
 *   to mark the object as destroyed. If bit 0 of param_2 is set, it calls heap_free to
 *   release the object. This is virtual slot 1 of cls_105b7da4 and follows the standard
 *   Cfront deleting-destructor idiom.
 * @end */
void usb_fsm_base_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x105b7da4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d initialize_object_and_call_virtual_slot_2 @ 0x104b058e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_fsm_base_reset_and_start(uint32_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  (((vtbl_entry*)(param_1[2]))[2].fn)((int)((vtbl_entry*)(param_1[2]))[2].adj + (int)param_1);
  return;
}

/* @k10d set_flag_and_return_bool @ 0x104b05b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_fsm_base_set_state(void *param_1,int param_2)

{
  *(int *)((int)param_1 + 4) = param_2;
  return param_2 != 0;
}
