/* @k10d dispatch_event_by_type_104bcec8 @ 0x104bcec8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* Map an event code to its flag pattern and deliver it per the request's mode (*param_3): mode 0/2 set
 * the pattern on the flag at param_1+0x20 (the task waiting on it wakes), mode 1 records param_3[1]
 * first; a "deferred" event (its object byte +0x1c set) goes to the listener instead; mode 3 calls the
 * object's slot 2 with the event. Stock 0x104bcec8..0x104bd0f3 (one function; 0x104bd048 is its shared
 * tail, not a separate entry). */
uint32_t dispatch_event_by_type_104bcec8(int param_1,int param_2,int *param_3)

{
  uint32_t pattern;
  int deferred;
  int mode;
  int *obj;

  *(int **)(param_1 + 0x28) = param_3;
  deferred = 0;
  switch (param_2) {
  case 0x10000: pattern = 1; break;
  case 0x10001: pattern = 2; break;
  case 0x10002: pattern = 4; break;
  case 0x10003: pattern = 8; break;
  case 0x10032: pattern = 0x10; break;
  case 0x10033: pattern = 0x20; break;
  case 0x10004: pattern = 0x40; break;
  case 0x10005: pattern = 0x80; break;
  case 0x10006: pattern = 0x100; break;
  case 0x41000: pattern = 0x200; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x10036: pattern = 0x400; break;
  case 0x10008: pattern = 0x800; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x10009: pattern = 0x1000; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x1000a: pattern = 0x2000; break;
  case 0x1000b: pattern = 0x4000; break;
  case 0x10007: pattern = 0x8000; break;
  case 0x1000c: pattern = 0x10000; break;
  case 0x1000d: pattern = 0x20000; deferred = *(uint8_t *)(param_1 + 0x1c) != 0; break;
  case 0x43000: pattern = 0x40000; break;
  case 0x1000f: pattern = 0x80000; break;
  default: return 0;
  }
  mode = *param_3;
  if (mode == 3) {
    if (!deferred) {
      return 0;
    }
    if (*(uint8_t *)(param_1 + 0x1d) != 0) {
      *(uint8_t *)((int)param_3 + 0x10) = 1;
    }
    obj = *(int **)(param_1 + 4);
    (((vtbl_entry*)(*obj))[2].fn)((int)obj + (int)((vtbl_entry*)(*obj))[2].adj,param_2);
    return 0;
  }
  if (mode == 0) {
    *(uint32_t *)(param_1 + 0x2c) = 0;
    if (deferred) goto listener;
    *(uint32_t *)(param_1 + 0x28) = 1;
  }
  else if (mode == 1) {
    *(int *)(param_1 + 0x2c) = param_3[1];
    if (deferred) goto listener;
    *(uint32_t *)(param_1 + 0x28) = 0;
  }
  else if (mode == 2) {
    *(uint32_t *)(param_1 + 0x2c) = 0;
    if (deferred) goto listener;
    *(uint32_t *)(param_1 + 0x28) = 1;
  }
  else {
    return 0;
  }
  set_flg_obj((uint32_t *)(param_1 + 0x20),pattern);
  return 0;
listener:
  invoke_listener_slot_two((int *)(param_1 + 4),param_2,(uint32_t)param_3);
  return 0;
}
