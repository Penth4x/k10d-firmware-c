/* ---------------------------------------------------------------------------
 * fw_ver_screen.c — FwVerScreen — Firmware version splash screen, Konami code & 5s timeout (Unit 181)
 *
 * Methods (in ROM address order):
 *   fw_ver_screen_new           @ 0x10486cfe
 *   fw_ver_screen_delete        @ 0x10486d68
 *   fw_ver_screen_get_instance  @ 0x10486db8
 *   fw_ver_screen_on_event      @ 0x10486dea
 *   fw_ver_screen_on_enter      @ 0x10486e64
 *   fw_ver_screen_on_exit       @ 0x10486eb0
 *   fw_ver_screen_on_timeout    @ 0x10486edc
 *   fw_ver_screen_start_timeout @ 0x10486ee4
 *   fw_ver_screen_stop_timeout  @ 0x10486efe
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_alarm.h"
#include "svc_screen_base.h"
#include "konami_seq.h"
#include "ura1_menu_screen.h"
#include "fw_ver_screen.h"

/* @k10d fw_ver_screen_new @ 0x10486cfe
 * name: verified (ROM-verified: Firmware Version Splash Screen constructor, vtable 0x105b2f20, 0x5c bytes)
 * unit: 181_test_mode_init
 * purpose:
 *   Constructor of class cls_105b2f20 (Firmware Version Splash Screen).
 *   Displays K10D FW version/debug banner via svc_menu_display_dispatch.
 *   Heap-allocates the object when this is NULL, initializes base + timer fields, returns it.
 * @end */
int fw_ver_screen_new(FwVerScreen *self)

{
  int *konami_obj;

  if ((self != (FwVerScreen *)0x0) ||
     (self = (FwVerScreen *)heap_alloc((void *)0x5c), self != (FwVerScreen *)0x0)) {

    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)self));
    rtos_alarm_new((RtosAlarm *)self->timer_obj);
    self->vtable = ((uintptr_t)&DAT_105b2f20/*ROM*/);
    self->timer_obj[1] = ((uintptr_t)&DAT_105b2f50/*ROM*/);
    self->timeout_flag = '\0';
    konami_obj = (int *)konami_s0_get_instance();
    self->konami_seq = (uint32_t)konami_obj;
    rtos_alarm_create((RtosAlarm *)(self->timer_obj));
  }
  return (int)self;
}

/* @k10d fw_ver_screen_delete @ 0x10486d68
 * name: verified (ROM-verified: Firmware Version Splash Screen destructor, vtable 0x105b2f20)
 * unit: 181_test_mode_init
 * purpose:
 *   Deleting destructor of class cls_105b2f20 (Firmware Version Splash Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void fw_ver_screen_delete(FwVerScreen *self, uint flags)

{

  if (self != (FwVerScreen *)0x0) {
    self->vtable = ((uintptr_t)&DAT_105b2f20/*ROM*/);
    self->timer_obj[1] = ((uintptr_t)&DAT_105b2f50/*ROM*/);
    rtos_alarm_delete((RtosAlarm *)self->timer_obj, 0);
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((uint)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d fw_ver_screen_get_instance @ 0x10486db8
 * name: verified (ROM-verified: Firmware Version Splash Screen singleton getter)
 * unit: 181_test_mode_init
 * purpose:
 *   Lazily initializes a singleton Firmware Version Splash Screen object at 0x800489b8 using a flag at 0x80048a14.
 * @end */
uint32_t fw_ver_screen_get_instance(void)

{
  if (iRam80048a14 == 0) {
    iRam80048a14 = 1;
    fw_ver_screen_new((FwVerScreen *)0x800489b8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010310/*SDRAM*/);
  }
  return 0x800489b8/*SDRAM*/;
}

/* @k10d fw_ver_screen_on_event @ 0x10486dea
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 2 — event handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 2) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   When param_2 is 2, invokes virtual slot 2 on the Konami-code recognizer sub-object at +0x54.
 * @end */
FwVerScreen * fw_ver_screen_on_event(FwVerScreen *self, int event_type, uint32_t event_data)

{
  int *konami_result;
  int *singleton_a;
  FwVerScreen *next_screen;
  uint32_t konami_obj;

  next_screen = self;
  if (event_type == 2) {
    konami_obj = self->konami_seq;
    konami_result = fw_ver_screen_konami_seq_handle_event(konami_obj, event_data, event_data);
    self->konami_seq = (uint32_t)(konami_result);
    singleton_a = (int *)konami_match_get_instance();
    if (konami_result == singleton_a) {
      next_screen = (FwVerScreen *)ura1_menu_get_instance();
      ((FwVerScreen *)(void *)next_screen)->menu_cursor = 2;
    }
    else {
      singleton_a = (void*)self->konami_seq;
      konami_result = (int *)konami_fail_get_instance();
      if (singleton_a == konami_result) {
        next_screen = (FwVerScreen *)0x0;
      }
    }
  }
  else if (event_type == 1) {
    next_screen = (FwVerScreen *)0x0;
  }
  if (self->timeout_flag != '\0') {
    next_screen = (FwVerScreen *)0x0;
  }
  return next_screen;
}

/* @k10d fw_ver_screen_on_enter @ 0x10486e64
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 3 — on-enter handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 3) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   Sets up display output, dispatches menu display, and starts a 5000ms auto-dismiss timer.
 * @end */
FwVerScreen * fw_ver_screen_on_enter(FwVerScreen *self)

{
  int *konami_obj;
  int debug_mode;
  int dispatch_param;

  konami_obj = (int *)konami_s0_get_instance();
  self->konami_seq = (uintptr_t)(konami_obj);
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(self));
  debug_mode = svc_is_debug_mode_enabled(self->svc_ctx);
  if (debug_mode == 0) {
    dispatch_param = 0;
  } else {
    dispatch_param = 2;
  }
  svc_menu_display_dispatch(self->svc_ctx, dispatch_param, debug_mode, __frv_reg_unset(7));
  fw_ver_screen_start_timeout(self, 5000);
  return self;
}

/* @k10d fw_ver_screen_on_exit @ 0x10486eb0
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 4 — on-exit handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 4) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   Calls four helpers in sequence: stop_timeout, set_fields, trigger_cal_transfer, call_helper.
 * @end */
void fw_ver_screen_on_exit(FwVerScreen *self)

{
  fw_ver_screen_stop_timeout(self);
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)self));
  return;
}

/* @k10d fw_ver_screen_on_timeout @ 0x10486edc
 * name: verified (ROM-verified: Firmware Version Splash Screen timer expire callback)
 * unit: 181_test_mode_init
 * purpose:
 *   Timer expire callback — sets the byte at offset +0x58 to 1 (marks timeout as fired).
 * @end */
void fw_ver_screen_on_timeout(FwVerScreen *self)

{
  self->timeout_flag = 1;
}

/* @k10d fw_ver_screen_start_timeout @ 0x10486ee4
 * name: verified (ROM-verified: Firmware Version Splash Screen helper — clears +0x58 and starts timer)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears the byte at offset +0x58 and starts a timer with the given ms delay.
 * @end */
bool fw_ver_screen_start_timeout(FwVerScreen *self, int timeout_ms)

{
  bool alloc_success;

  self->timeout_flag = 0;
  alloc_success = rtos_alarm_start((RtosAlarm *)(self->timer_obj), timeout_ms);
  return alloc_success;
}

/* @k10d fw_ver_screen_stop_timeout @ 0x10486efe
 * name: verified (ROM-verified: Firmware Version Splash Screen helper — clears +0x58 and stops timer)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears the byte at offset +0x58 and stops the timer.
 * @end */
void fw_ver_screen_stop_timeout(FwVerScreen *self)

{

  self->timeout_flag = 0;
  rtos_alarm_stop((RtosAlarm *)(self->timer_obj));
}
