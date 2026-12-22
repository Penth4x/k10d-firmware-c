/* ---------------------------------------------------------------------------
 * lens_com_check_screen.c — LensComCheckScreen — MODSET/URA2 Lens Com Check screen (Unit 181)
 *
 * Methods (in ROM address order):
 *   lens_com_check_screen_new          @ 0x10486f18
 *   lens_com_check_screen_delete       @ 0x10486f98
 *   lens_com_check_screen_get_instance @ 0x10486ff6
 *   lens_com_check_screen_on_event     @ 0x10487028
 *   lens_com_check_screen_on_enter     @ 0x1048705e
 *   lens_com_check_screen_on_exit      @ 0x10487092
 *   lens_com_check_screen_task_loop    @ 0x104870b0
 *   lens_com_check_screen_run_test     @ 0x104870fa
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "svc_screen_base.h"
#include "lens_com_check_screen.h"

/* @k10d lens_com_check_screen_new @ 0x10486f18
 * name: verified (ROM-verified: Lens Communication Check Screen constructor, vtable 0x105b2f68, 0x6c bytes)
 * unit: 181_test_mode_init
 * purpose:
 *   Constructor of class cls_105b2f68 (Lens Communication Check Screen).
 *   Runs svc_lens_comm_check / svc_lens_comm_check_cancel.
 *   Heap-allocates the object when this is NULL, initializes base + wait_flg + task pool, returns it.
 * @end */
int lens_com_check_screen_new(LensComCheckScreen *self)

{
  if ((self != (LensComCheckScreen *)0x0) ||
     (self = (LensComCheckScreen *)heap_alloc((void *)0x6c), self != (LensComCheckScreen *)0x0)) {

    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)self));
    rtos_task_new((RtosTask *)self->task_base);
    self->vtable = ((uintptr_t)&DAT_105b2f68/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b2f98/*ROM*/);
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg));
    self->done_flag = 0;
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(self->wake_flg), 0);
    rtos_task_alloc_and_create((RtosTask *)self->task_base, 0x10, 0x1000, 4);
  }
  return (int)self;
}

/* @k10d lens_com_check_screen_delete @ 0x10486f98
 * name: verified (ROM-verified: Lens Communication Check Screen destructor, vtable 0x105b2f68)
 * unit: 181_test_mode_init
 * purpose:
 *   Deleting destructor of class cls_105b2f68 (Lens Communication Check Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void lens_com_check_screen_delete(LensComCheckScreen *self, uint flags)

{

  if (self != (LensComCheckScreen *)0x0) {
    self->vtable = ((uintptr_t)&DAT_105b2f68/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b2f98/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg), 2);
    rtos_task_delete((RtosTask *)self->task_base, 0);
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d lens_com_check_screen_get_instance @ 0x10486ff6
 * name: verified (ROM-verified: Lens Communication Check Screen singleton getter)
 * unit: 181_test_mode_init
 * purpose:
 *   Lazily initializes a singleton Lens Communication Check Screen object at 0x80048a18 using a flag at 0x80048a84.
 * @end */
uint32_t lens_com_check_screen_get_instance(void)

{
  if (_DAT_80048a84/*SDRAM*/ == 0) {
    _DAT_80048a84/*SDRAM*/ = 1;
    lens_com_check_screen_new((LensComCheckScreen *)0x80048a18/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)(0x80010324/*SDRAM*/));
  }
  return 0x80048a18/*SDRAM*/;
}

/* @k10d lens_com_check_screen_on_event @ 0x10487028
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot 2 — event handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 2) for class cls_105b2f68 (Lens Communication Check Screen).
 *   If param_2==2 and +0x68 non-zero, returns NULL. If param_2==1, sets +0x31=1 and calls cancel.
 * @end */
LensComCheckScreen * lens_com_check_screen_on_event(LensComCheckScreen *self, int event_type)

{

  if (event_type == 2) {
    if (self->done_flag != '\0') {
      self = (LensComCheckScreen *)0x0;
    }
  }
  else if (event_type == 1) {
    self->exit_flag = 1;
    svc_lens_comm_check_cancel(self->svc_ctx);
  }
  return self;
}

/* @k10d lens_com_check_screen_on_enter @ 0x1048705e
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot 3 — on-enter handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 3) for class cls_105b2f68 (Lens Communication Check Screen).
 *   Sets fields, enables display output, clears +0x68, and sets wait_flg bit 0.
 * @end */
LensComCheckScreen * lens_com_check_screen_on_enter(LensComCheckScreen *self)

{

  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(self));
  self->done_flag = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->wake_flg), 0x1);
  return self;
}

/* @k10d lens_com_check_screen_on_exit @ 0x10487092
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot 4 — on-exit handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 4) for class cls_105b2f68 (Lens Communication Check Screen).
 *   Calls trigger_sr_cal_transfer and call_helper_with_second_field in sequence.
 * @end */
void lens_com_check_screen_on_exit(LensComCheckScreen *self)

{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)self));
  return;
}

/* @k10d lens_com_check_screen_task_loop @ 0x104870b0
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot — task loop polling wait_flg)
 * unit: 181_test_mode_init
 * purpose:
 *   Task loop for class cls_105b2f68 (Lens Communication Check Screen).
 *   Polls wait_flg at +0x60 until bit 0 is set, then calls run_test and sets +0x1a=1.
 * @end */
void lens_com_check_screen_task_loop(LensComCheckScreen *self)

{
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->wake_flg), 1, (uint32_t *)(void *)(&wake_mask), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(self->wake_flg), wake_mask);
    } while ((wake_mask & 1) == 0);
    lens_com_check_screen_run_test(self);
    self->done_flag = 1;
  } while( true );
}

/* @k10d lens_com_check_screen_run_test @ 0x104870fa
 * name: verified (ROM-verified: Lens Communication Check Screen helper — runs lens comm check and waits for exit flag)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears +0x31, calls svc_lens_comm_check, then polls +0x31 until non-zero (exit flag).
 * @end */
uint32_t * lens_com_check_screen_run_test(LensComCheckScreen *self)

{
  char exit_state;

  self->exit_flag = 0;
  svc_lens_comm_check(self->svc_ctx);
  exit_state = self->exit_flag;
  while (exit_state == '\0') {
    exit_state = self->exit_flag;
  }
  return (uint32_t *)(void *)self;
}
