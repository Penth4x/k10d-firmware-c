/* @k10d cls_1055a304_new @ 0x103903dc
 * name: verified (structural evidence: heap_alloc(0x84) when NULL; stores vtable 0x1055a304; returns param_1)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1055a304 (vtable 0x1055a304, 0x84 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x84) when NULL; stores vtable 0x1055a304; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_alarm.h"
#include "shooting_mode_ctx_ops.h"

uint32_t * cls_1055a304_new(cls_1055a304 *_self_p1)

{
  uint32_t *obj = (uint32_t *)(void *)_self_p1;
  if ((obj != (uint32_t *)0x0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x84), obj != (uint32_t *)0x0)) {
    cls_1059e128_new(obj);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(obj + 0x10));
    rtos_alarm_new((RtosAlarm *)(obj + 0x11));
    obj[0] = 0x1055a304/*ROM*/;
    obj[1] = 0x1055a3cc/*ROM*/;
    obj[6] = 0x1055a3ec/*ROM*/;
    obj[0xb] = 0x1055a41c/*ROM*/;
    obj[0xc] = 0x1055a434/*ROM*/;
    obj[0xd] = 0x1055a454/*ROM*/;
    obj[0x10] = 0x1055a494/*ROM*/;
    obj[0x12] = 0x1055a4ac/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(obj + 0x13)));
    obj[0x15] = 0;
    obj[0x16] = 0;
    *(uint8_t *)(obj + 0x17) = 1;
    *(uint8_t *)((int)obj + 0x5d) = 0;
    *(uint8_t *)((int)obj + 0x5e) = 0;
    *(uint8_t *)((int)obj + 0x5f) = 1;
    obj[0x18] = 0;
    obj[0x19] = 0;
    cls_1055a4c4_new((cls_1055a4c4 *)(obj + 0x1a));
    *(uint8_t *)(obj + 0x20) = 0;
  }
  return obj;
}
