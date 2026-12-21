/* @k10d cls_10594f8c_new @ 0x103c0e4e
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x10594f8c; returns param_1)
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10594f8c (vtable 0x10594f8c, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x10594f8c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "fat_drive_desc.h"

int cls_10594f8c_new(cls_10594f8c *_self_p1,uint32_t param_2,void *r6_in,void *r7_in)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x38), param_1 != (uint32_t *)0x0)) {
    cls_105956e0_new(param_1);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 5));
    param_1[4] = 0x10594f8c/*ROM*/;
    param_1[5] = 0x1059501c/*ROM*/;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(param_1 + 9));
    param_1[0xb] = 0;
    *(uint8_t *)(param_1 + 0xc) = 0;
    *(uint8_t *)((int)param_1 + 0x31) = 0;
    *(uint8_t *)((int)param_1 + 0x32) = 0;
    *(uint8_t *)((int)param_1 + 0x33) = 0;
    *(uint8_t *)(param_1 + 0xd) = 0;
    *(uint8_t *)((int)param_1 + 0x35) = 0;
    *(uint8_t *)((int)param_1 + 0x36) = 0;
    *(uint8_t *)((int)param_1 + 0x37) = 0;
    (((vtbl_entry*)(param_1[4]))[2].fn)((int)((vtbl_entry*)(param_1[4]))[2].adj + (int)param_1);
    (((vtbl_entry*)(param_1[4]))[3].fn)((int)((vtbl_entry*)(param_1[4]))[3].adj + (int)param_1);
    instantiate_and_link_object_graph_103be3a4((cls_10594f8c *)param_1, 0, r6_in, r7_in);
  }
  return (int)param_1;
}
