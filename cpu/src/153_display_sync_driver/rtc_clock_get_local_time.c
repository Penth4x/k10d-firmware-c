/* @k10d rtc_clock_get_local_time @ 0x1046c9f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Reads three properties from param_1 and passes them to a handler function along with
 *   param_2.
 * summary:
 *   The function calls rtc_clock_get_unix_sec to retrieve an integer value
 *   into a local variable, then calls rtc_clock_get_active_city and
 *   rtc_clock_is_active_dst to retrieve two other values. It stores the low byte of the
 *   third value in a local array and finally calls rtc_clock_sec_to_date, passing
 *   param_1, param_2, the first integer, the second value, and the stored byte. The
 *   specific roles of the properties and the handler are unknown as the callees are
 *   unnamed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void rtc_clock_get_local_time(uint32_t param_1,void *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint8_t *puVar4;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_20[4];
    uint8_t pad_0_[16];
    int iStack_c;
  } frame_;
  puVar4 = frame_.auStack_20;
  frame_.iStack_c = 0;
  rtc_clock_get_unix_sec(param_1,&frame_.iStack_c);
  iVar1 = frame_.iStack_c;
  uVar2 = rtc_clock_get_active_city(param_1);
  uVar3 = rtc_clock_is_active_dst(param_1);
  puVar4[3] = (char)uVar3;
  rtc_clock_sec_to_date(param_1,param_2,iVar1,uVar2,puVar4[3]);
  return;
}
