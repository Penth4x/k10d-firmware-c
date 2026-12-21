/* @k10d cls_10596f7c_new @ 0x103e482a
 * name: verified (structural evidence: heap_alloc(0x50) when NULL; stores vtable 0x10596f7c; returns param_1)
 * unit: 083_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10596f7c (vtable 0x10596f7c, 0x50 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x50) when NULL; stores vtable 0x10596f7c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_alarm.h"
#include "fat_drive_desc.h"

int cls_10596f7c_new(cls_10596f7c *_self_p1,uint32_t param_2,void *r6_in,void *r7_in)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  int iVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x50), param_1 != (uint32_t *)0x0)) {
    cls_105956e0_new(param_1);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 5));
    rtos_alarm_new((RtosAlarm *)(param_1 + 6));
    param_1[4] = 0x10596f7c/*ROM*/;
    param_1[5] = 0x10597014/*ROM*/;
    param_1[7] = 0x1059702c/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 8)));
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    *(uint8_t *)(param_1 + 0xd) = 0;
    *(uint8_t *)((int)param_1 + 0x35) = 0;
    *(uint8_t *)((int)param_1 + 0x36) = 0;
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)((uint8_t *)((int)param_1 + 0x37)));
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    *(uint8_t *)(param_1 + 0x12) = 0;
    param_1[0x13] = 0;
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(param_1 + 8), 0);
    (((vtbl_entry*)(param_1[4]))[2].fn)((int)((vtbl_entry*)(param_1[4]))[2].adj + (int)param_1);
    (((vtbl_entry*)(param_1[4]))[3].fn)((int)((vtbl_entry*)(param_1[4]))[3].adj + (int)param_1);
    init_child_objects_and_link((cls_10596f7c *)param_1, 0, r6_in, r7_in);
    iVar1 = get_or_create_singleton_object_103b9478();
    param_1[0x13] = *(uint32_t *)(iVar1 + 4);
    rtos_alarm_create((RtosAlarm *)(param_1 + 6));
  }
  return (int)param_1;
}
