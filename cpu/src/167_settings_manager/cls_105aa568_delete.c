/* @k10d cls_105aa568_delete @ 0x10477cac
 * name: verified (structural evidence: stores vtable 0x105aa568 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa568 (vtable 0x105aa568): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa568 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "dcf_reply_buf.h"

void cls_105aa568_delete(cls_105aa568 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa568 *)0x0) {
    param_1->field_0x0 = 0x105aa568/*ROM*/;
    param_1->field_0x4 = 0x105aa598/*ROM*/;
    dcf_reply_buf_delete((DcfReplyBuf *)((char *)param_1 + 0x74),2);
    free_heap_if_flag_set_1047740c(((char *)param_1 + 0x28),2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
