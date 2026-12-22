/* ---------------------------------------------------------------------------
 * si_all_on_screen.c — SiAllOnScreen — SI_ALL_ON superimpose test screen (Unit 186)
 *
 * Methods (in ROM address order):
 *   si_all_on_screen_new          @ 0x1048a722
 *   si_all_on_screen_delete       @ 0x1048a7a2
 *   si_all_on_screen_get_instance @ 0x1048a800
 *   si_all_on_screen_on_event     @ 0x1048a832
 *   si_all_on_screen_on_enter     @ 0x1048a868
 *   si_all_on_screen_on_exit      @ 0x1048a89c
 *   si_all_on_screen_task_loop    @ 0x1048a8ba
 *   si_all_on_screen_run_test     @ 0x1048a904
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "svc_screen_base.h"
#include "si_all_on_screen.h"

/* @k10d si_all_on_screen_new @ 0x1048a722
 * name: verified (ROM-verified: SI_ALL_ON Superimpose Screen constructor, vtable 0x105b3a84, 0x6c bytes)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Constructor of class cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 *   Heap-allocates the object when this is NULL, initializes sub-objects, returns it.
 * @end */
int si_all_on_screen_new(SiAllOnScreen *self)

{
  if ((self != (SiAllOnScreen *)0x0) ||
     (self = (SiAllOnScreen *)heap_alloc((void *)0x6c), self != (SiAllOnScreen *)0x0)) {

    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)self));
    rtos_task_new((RtosTask *)self->task_base);
    self->vtable = ((uintptr_t)&DAT_105b3a84/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b3ab4/*ROM*/);
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg));
    self->done_flag = 0;
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(self->wake_flg), 0);
    rtos_task_alloc_and_create((RtosTask *)self->task_base, 0x10, 0x1000, 4);
  }
  return (int)self;
}

/* @k10d si_all_on_screen_delete @ 0x1048a7a2
 * name: verified (ROM-verified: SI_ALL_ON Superimpose Screen destructor, vtable 0x105b3a84)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Deleting destructor of class cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void si_all_on_screen_delete(SiAllOnScreen *self, uint flags)

{

  if (self != (SiAllOnScreen *)0x0) {
    self->vtable = ((uintptr_t)&DAT_105b3a84/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b3ab4/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg), 2);
    rtos_task_delete((RtosTask *)self->task_base, 0);
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d si_all_on_screen_get_instance @ 0x1048a800
 * name: verified (ROM-verified: cls_105b3a84, SI_ALL_ON Superimpose Screen singleton)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Returns the singleton instance of cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 * @end */
uint32_t si_all_on_screen_get_instance(void)

{
  if (_DAT_80048db4/*SDRAM*/ == 0) {
    _DAT_80048db4/*SDRAM*/ = 1;
     si_all_on_screen_new((SiAllOnScreen *)0x80048d48/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010414/*SDRAM*/);
  }
  return 0x80048d48/*SDRAM*/;
}

/* @k10d si_all_on_screen_on_event @ 0x1048a832
 * name: verified (ROM-verified: cls_105b3a84, vtable[2], mode change event handler)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Handles mode change events for the SI_ALL_ON Superimpose Screen.
 *   If param_2 is 2 and a specific byte at offset 0x1a is non-zero, returns NULL.
 *   If param_2 is 1, sets a byte at offset 0x31 to 1 and calls 0x10470040 with the object pointer.
 * @end */
SiAllOnScreen * si_all_on_screen_on_event(SiAllOnScreen *self, int event_type)

{

  if (event_type == 2) {
    if (self->done_flag != '\0') {
      self = (SiAllOnScreen *)0x0;
    }
  }
  else if (event_type == 1) {
    self->exit_flag = 1;
    svc_superimpose_test_cancel(self->svc_ctx);
  }
  return self;
}

/* @k10d si_all_on_screen_on_enter @ 0x1048a868
 * name: verified (ROM-verified: cls_105b3a84, vtable[3], enter handler)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Initializes the SI_ALL_ON Superimpose Screen on enter.
 *   Calls svc_screen_reset_repeat and svc_screen_enable_display, then zeros +0x68 and sets +0x60 flag.
 * @end */
SiAllOnScreen * si_all_on_screen_on_enter(SiAllOnScreen *self)

{

  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(self));
  self->done_flag = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->wake_flg), 0x1);
  return self;
}

/* @k10d si_all_on_screen_on_exit @ 0x1048a89c
 * name: verified (ROM-verified: cls_105b3a84, vtable[4], exit handler)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Handles exit for the SI_ALL_ON Superimpose Screen.
 *   Calls svc_screen_clear_osd and svc_screen_disable_display.
 * @end */
void si_all_on_screen_on_exit(SiAllOnScreen *self)

{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)self));
}

/* @k10d si_all_on_screen_task_loop @ 0x1048a8ba
 * name: verified (ROM-verified: cls_105b3a84, vtable[5], task loop)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Main task loop for the SI_ALL_ON Superimpose Screen.
 *   Loops until a polled bit is set, then calls si_all_on_screen_run_test and sets +0x1a = 1.
 * @end */
void si_all_on_screen_task_loop(SiAllOnScreen *self)

{
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->wake_flg), 1, (uint32_t *)(void *)(&wake_mask), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(self->wake_flg), wake_mask);
    } while ((wake_mask & 1) == 0);
    si_all_on_screen_run_test(self);
    self->done_flag = 1;
  } while (true);
}

/* @k10d si_all_on_screen_run_test @ 0x1048a904
 * name: verified (ROM-verified: cls_105b3a84, waits on volatile exit_flag at +0x31)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Runs the SI_ALL_ON test by waiting on the volatile exit_flag at offset +0x31.
 * @end */
uint32_t * si_all_on_screen_run_test(SiAllOnScreen *self)

{
  char exit_state;

  self->exit_flag = 0;
  svc_superimpose_all_on_test(self->svc_ctx);
  exit_state = self->exit_flag;
  while (exit_state == '\0') {
    exit_state = self->exit_flag;
  }
  return (uint32_t *)(void *)self;
}
