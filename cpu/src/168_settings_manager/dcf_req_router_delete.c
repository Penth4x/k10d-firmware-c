/* @k10d dcf_req_router_delete @ 0x1047d1b2
 * name: verified (structural evidence: stores vtable 0x105aac00 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aac00 (vtable 0x105aac00): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aac00 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_req_handler.h"

void dcf_req_router_delete(cls_105aac00 *param_1, uint param_2)

{
  if (param_1 != (cls_105aac00 *)0x0) {
    param_1->field_0x0 = 0x105aac00/*ROM*/;
    dcf_req_handler_delete((DcfReqHandler *)&param_1->base_105aacd8,2);
    dcf_req_handler_delete((DcfReqHandler *)&param_1->member_105aacd8_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
