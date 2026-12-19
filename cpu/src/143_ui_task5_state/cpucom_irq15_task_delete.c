/* @k10d cpucom_irq15_task_delete @ 0x104670ce
 * CpucomIrq15Task: dtor — destroy sub-objects, heap_free if flagged.
 * VERIFIED: stores vtable 0x105a7ea0 to *this; heap_free(this) under (param_2 & 1)
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_irq15_task_delete(cls_105a7ea0 *param_1, uint param_2)

{
  if (param_1 != (cls_105a7ea0 *)0x0) {
    param_1->field_0x0 = 0x105a7ea0/*ROM*/;
    param_1->field_0x4 = 0x105a7ef0/*ROM*/;
    param_1->field_0x8 = 0x105a7f08/*ROM*/;
    param_1->field_0x1c = 0x105a7f28/*ROM*/;
    param_1->field_0x20 = 0x105a7f40/*ROM*/;
    release_object_and_free_heap(((char *)param_1 + 0x3c), 2);
    cls_105a2af8_delete(((char *)param_1 + 0x28), 2);
    cls_1059e408_delete((cls_1059e408 *)(void *)((char *)param_1 + 0x20), 0);
    cls_105a2c1c_delete(((char *)param_1 + 0xc), 0);
    reset_vtable_and_free_if_owned_10428142(&param_1->base_1059e458, 0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478, 0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
}
