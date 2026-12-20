/* ---------------------------------------------------------------------------
 * af_pint_disp_screen.h — AfPintDispScreen (vtable 0x105b2ed8, 0x74 bytes, 8 methods)
 *
 * Factory AF_PINT_DISP screen (singleton at 0x80048940, guard _DAT_800489b4,
 * atexit 0x800102fc) running svc_af_pint_offset_monitor / cancel (Unit 180).
 * --------------------------------------------------------------------------- */
#ifndef AF_PINT_DISP_SCREEN_H
#define AF_PINT_DISP_SCREEN_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "svc_screen_base.h"

typedef struct AfPintDispScreen {
  SvcScreenBase base;         /* +0x00..+0x4b (vtable @ +0x48 = &DAT_105b2ed8) */
  cls_105a2c1c  task;         /* +0x4c..+0x5f (sub_vt @ +0x5c = &DAT_105b2f08) */
  cls_105a2af8  wake_flg;     /* +0x60..+0x67 */
  uint8_t       monitor_done; /* +0x68 */
  uint8_t       _pad_69[3];   /* +0x69..+0x6b */
  uint32_t      exit_mode;    /* +0x6c */
  uint32_t      next_screen;  /* +0x70 */
} AfPintDispScreen;

_Static_assert(offsetof(AfPintDispScreen, base)         == 0x00, "AfPintDispScreen.base");
_Static_assert(offsetof(AfPintDispScreen, task)         == 0x4c, "AfPintDispScreen.task");
_Static_assert(offsetof(AfPintDispScreen, wake_flg)     == 0x60, "AfPintDispScreen.wake_flg");
_Static_assert(offsetof(AfPintDispScreen, monitor_done) == 0x68, "AfPintDispScreen.monitor_done");
_Static_assert(offsetof(AfPintDispScreen, exit_mode)    == 0x6c, "AfPintDispScreen.exit_mode");
_Static_assert(offsetof(AfPintDispScreen, next_screen)  == 0x70, "AfPintDispScreen.next_screen");
_Static_assert(sizeof(AfPintDispScreen)                 == 0x74, "AfPintDispScreen size");

AfPintDispScreen *af_pint_disp_screen_new(AfPintDispScreen *self);
void              af_pint_disp_screen_delete(AfPintDispScreen *self, uint flags);
AfPintDispScreen *af_pint_disp_screen_get_instance(void);
AfPintDispScreen *af_pint_disp_screen_on_event(AfPintDispScreen *self, int event_type, int *key_rec);
AfPintDispScreen *af_pint_disp_screen_on_enter(AfPintDispScreen *self);
void              af_pint_disp_screen_on_exit(AfPintDispScreen *self);
void              af_pint_disp_screen_task_loop(AfPintDispScreen *self);
AfPintDispScreen *af_pint_disp_screen_run_monitor(AfPintDispScreen *self);

#endif /* AF_PINT_DISP_SCREEN_H */
