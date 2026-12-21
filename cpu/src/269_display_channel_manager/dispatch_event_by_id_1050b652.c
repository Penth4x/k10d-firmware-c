/* @k10d dispatch_event_by_id_1050b652 @ 0x1050b652
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
/* Each event id that this object answers sets its own bit in the event flag at +0x68 (or, for 0xf00001 /
 * 0xf00007, does something else). Stock tests the ids in a compare tree and branches to one tail per bit
 * (0x1050b7e4..0x1050b824); every path returns 0. */
uint32_t dispatch_event_by_id_1050b652(cls_105d5584 *param_1,int param_2)

{
  int *piVar1;
  uint32_t bits;

  switch (param_2) {
  case 1:
  case 0x800001: case 0x800002:
  case 0xa00001: case 0xa00002: case 0xa00003: case 0xa00005: case 0xa00006:
  case 0xc00003:
  case 0x10e0001: case 0x10f0001: case 0x10f0002: case 0x10f0003:
    bits = 0x1; break;                                  /* 0x1050b7fc */
  case 0x600001:            bits = 0x10000; break;      /* 0x1050b7e4 */
  case 0x700003:
  case 0x700006:            bits = 0x20000; break;      /* 0x1050b7f4 */
  case 0x1130001:           bits = 0x40000; break;      /* 0x1050b812 */
  case 0xa00007:            bits = 0x80000; break;      /* 0x1050b80a */
  case 0x900001:            bits = 0x100000; break;     /* 0x1050b81a */
  case 0xf00003:            bits = 0x200000; break;     /* 0x1050b824 */
  case 0xa00004:            bits = 0x400000; break;     /* 0x1050b800 */
  case 0xf00001:                                        /* 0x1050b83a */
    piVar1 = (int *)(param_1->field_0x58);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x1160002);
    }
    return 0;
  case 0xf00007:                                        /* 0x1050b85e: stb */
    *(uint8_t *)&param_1->field_0x80 = 1;
    return 0;
  default:
    return 0;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x68), bits);
  return 0;
}
