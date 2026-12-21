/* @k10d copy_struct_to_buffer @ 0x103d68e8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 077_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Copies an 8-byte struct from a parameter offset into a buffer and calls a series of
 *   setter functions on it.
 * summary:
 *   The function takes a pointer, calculates an offset (param_1 + 0x2e), and calls seven
 *   functions (store_second_word through store_clamped_byte_at_offset_7) passing values
 *   from the struct at that offset. It then retrieves a pointer from
 *   rtc_clock_mgr_get_instance, stores the struct pointer in a field, copies 8
 *   bytes from the struct to a local stack buffer, and finally calls
 *   rtc_clock_hw_read_time and free_heap_if_flag_set_1045c56c. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

void copy_struct_to_buffer(void *param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  uint8_t auStack_10 [8];
  
  pvVar3 = (void *)((int)param_1 + 0x2e);
  calendar_date_set_year(pvVar3,*(uint16_t *)((int)param_1 + 0x24));
  calendar_date_set_month(pvVar3,(uint)(byte)*(uint16_t *)((int)param_1 + 0x28));
  calendar_date_set_day(pvVar3,(char)*(uint16_t *)((int)param_1 + 0x26),0);
  calendar_date_set_hour(pvVar3,(uint)(byte)*(uint16_t *)((int)param_1 + 0x2a));
  calendar_date_set_minute(pvVar3,(uint)(byte)*(uint16_t *)((int)param_1 + 0x2c));
  calendar_date_set_second(pvVar3,0);
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  rtc_clock_set_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), pvVar3);
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar2 = *(int *)(iVar1 + 4);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -1;
    auStack_10[iVar4] = *(uint8_t *)(iVar4 + (int)pvVar3);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  rtc_clock_hw_read_time((RtcClock *)(uintptr_t)(iVar2), auStack_10);
  calendar_date_delete(auStack_10,2);
  return;
}
