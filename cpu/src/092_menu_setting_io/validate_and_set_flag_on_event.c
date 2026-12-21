/* @k10d validate_and_set_flag_on_event @ 0x1040a290
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 092_menu_setting_io (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
uint32_t validate_and_set_flag_on_event(cls_10599b14 *param_1,uint32_t param_2,int *param_3)

{
  uint32_t bit;

  param_1->field_0x40 = param_2;
  param_1->field_0x44 = (uintptr_t)(param_3);
  /* stock: each event id raises its own bit (set in the branch delay slot before the shared
     set_flg_obj tail) */
  switch (param_1->field_0x40) {
  case 0xc0001:
    if ((uint)param_3 > 3) return 0;
    bit = 0x1;
    break;
  case 0xc0002: bit = 0x2; break;
  case 0xc0003: bit = 0x4; break;
  case 0xc0004: bit = 0x8; break;
  case 0xc0005: bit = 0x10; break;
  case 0xc0006: bit = 0x20; break;
  case 0x1000e:
    set_flag_from_pointer((int)(param_1),(int *)(param_3));
    bit = 0x80;
    break;
  case 0xc0007: bit = 0x100; break;
  case 0xc0008:
    if ((uint)param_3 > 3) return 0;
    bit = 0x200;
    break;
  default:
    return 0;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x18), bit);
  return 0;
}
