/* @k10d cls_1059be70_delete @ 0x1040f944
 * name: verified (structural evidence: stores vtable 0x1059be70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059be70 (vtable 0x1059be70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059be70 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "irq_driver_base.h"

void cls_1059be70_delete(cls_1059be70 *param_1,uint param_2)

{
  if (param_1 != (cls_1059be70 *)0x0) {
    param_1->field_0x4 = 0x1059be70/*ROM*/;
    param_1->field_0x8 = 0x1059bfe8/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x74), 2);
    free_heap_if_flagged_1040f6ae((int)&param_1->field_0x24,2);
    param_1->field_0x4 = 0x1059bcc8/*ROM*/;
    param_1->field_0x8 = 0x1059be38/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
