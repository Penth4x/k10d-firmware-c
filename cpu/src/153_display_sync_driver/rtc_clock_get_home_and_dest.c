/* @k10d rtc_clock_get_home_and_dest @ 0x1046ca2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Reads a state value from param_1, then invokes a shared handler twice with param_2 and
 *   param_3.
 * summary:
 *   The function calls rtc_clock_get_unix_sec to populate a local integer,
 *   then calls rtc_clock_get_home_city. It queries a boolean flag via
 *   rtc_clock_is_home_dst and passes the integer, flag, and param_2 to
 *   rtc_clock_sec_to_date. It then calls rtc_clock_get_dest_city,
 *   queries another flag via rtc_clock_is_dest_dst, and passes the same integer, new
 *   flag, and param_3 to rtc_clock_sec_to_date. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void rtc_clock_get_home_and_dest(int param_1,uint16_t *param_2,uint16_t *param_3)

{
  int iVar1;
  uint32_t uVar_set;
  bool bVar2;
  uint8_t *puVar3;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_24[4];
    uint8_t pad_0_[20];
    int iStack_c;
  } frame_;
  puVar3 = frame_.auStack_24;
  frame_.iStack_c = 0;
  rtc_clock_get_unix_sec(param_1,&frame_.iStack_c);
  iVar1 = frame_.iStack_c;
  uVar_set = rtc_clock_get_home_city(param_1);
  bVar2 = rtc_clock_is_home_dst(param_1);
  puVar3[3] = bVar2;
  rtc_clock_sec_to_date(param_1,param_2,iVar1,uVar_set,puVar3[3]);
  iVar1 = frame_.iStack_c;
  uVar_set = rtc_clock_get_dest_city(param_1);
  bVar2 = rtc_clock_is_dest_dst(param_1);
  puVar3[3] = bVar2;
  rtc_clock_sec_to_date(param_1,param_3,iVar1,uVar_set,puVar3[3]);
  return;
}
