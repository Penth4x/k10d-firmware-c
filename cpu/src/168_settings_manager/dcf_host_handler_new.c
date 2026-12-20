/* @k10d dcf_host_handler_new @ 0x1047ca90
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105aaa50; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaa50 (vtable 0x105aaa50, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105aaa50; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_req_handler.h"
#include "fat_drive_desc.h"

uint32_t * dcf_host_handler_new(cls_105aaa50 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)100), param_1 != (uint32_t *)0x0)) {
    cls_1059e4b0_new((cls_1059e4b0 *)param_1);
    dcf_req_handler_new((DcfReqHandler *)(param_1 + 1));
    cls_105a2b50_new((cls_105a2b50 *)(param_1 + 2));
    *param_1 = 0x105aaa50/*ROM*/;
    param_1[1] = 0x105aaac0/*ROM*/;
    param_1[6] = 0x105aab98/*ROM*/;
    param_1[9] = 0xffffffff;
    param_1[10] = 0;
    alloc_and_zero_20_bytes(param_1 + 0xb);
    param_1[0x10] = 0;
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(param_1 + 0x11));
    alloc_and_init_small_object(param_1 + 0x13);
    param_1[0x18] = 0xffffffff;
  }
  return param_1;
}
