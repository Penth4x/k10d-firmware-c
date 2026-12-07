/* @k10d cls_105f9a44_delete @ 0x10528ba2
 * name: verified (structural evidence: stores vtable 0x105f9a44 to *this; heap_free(this) under (param_2 & 1))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9a44 (vtable 0x105f9a44): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9a44 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x10528bb8) overlaps instruction at (ram,0x10528bb6)
    */

void cls_105f9a44_delete(uint32_t *param_1,uint param_2)

{
  uintptr_t sp;
  uint32_t *puVar1;
  uint32_t auStack_30[2];
  
  puVar1 = &auStack_30[0];
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105f9a44/*ROM*/;
    auStack_30[0] = 0;
    auStack_30[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x415),0x10,0x20c,(void *)cls_105f91c0_delete_6,0x0);
    param_1[0x402] = (uintptr_t)(&DAT_105f9250/*ROM*/);
    param_1[0x402] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x3c2),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x382),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x36d] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x32d),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x2ed),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x2d8] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x298),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 600),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x243] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x203),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x1c3),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x1ae] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x16e),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x12e),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x119] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0xd9),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x99),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x84] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x44),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 4),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    *param_1 = 0x105d9168/*ROM*/;
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
