/* @k10d cls_105d624c_delete @ 0x10513e8c
 * name: verified (structural evidence: stores vtable 0x105d624c to *this; heap_free(this) under (param_2 & 1))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d624c (vtable 0x105d624c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d624c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "irq_dispatcher.h"
#include "rtos_task.h"
#include "rtos_cyclic.h"

/* WARNING: Instruction at (ram,0x10513ea0) overlaps instruction at (ram,0x10513e9e)
    */
/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

void cls_105d624c_delete(cls_105d624c *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_1c[2];
  
  puVar1 = (uint32_t *)auStack_1c;
  if (param_1 != (cls_105d624c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d624c/*ROM*/);
    param_1->field_0x4 = 0x105d62a4/*ROM*/;
    param_1->field_0x8 = 0x105d62bc/*ROM*/;
    ((uint32_t *)&(param_1->field_0xc))[0] = (uint32_t)((void *)0x105d62dc/*ROM*/);
    param_1->field_0x24 = 0x105d6304/*ROM*/;
    param_1->field_0x30 = 0x105d631c/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x34c), 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x344, 2);
    virtual_destructor_free_10428222(&param_1->field_0x328,2);
    free_heap_if_flagged_10513c18(&param_1->field_0x304,2);
    free_heap_if_flagged_10513c18(&param_1->field_0x2e8,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x178),0xa,0xc,(void *)free_heap_if_flag_set_10516a8c,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xf8),0xa,0xc,(void *)free_heap_if_flag_set_10516a8c,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x78),0xa,0xc,(void *)free_heap_if_flag_set_10516a8c,0);
    rtos_cyclic_delete((RtosCyclic *)(&param_1->field_0x28),0);
    rtos_task_delete((RtosTask *)(&((uint32_t *)&(param_1->field_0xc))[2]),0);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0xc,0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
