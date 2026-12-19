/* lens_rom_ui.h — Shared service-menu input/task-screen definitions (Units 181/185/186/278) */
#ifndef LENS_ROM_UI_H
#define LENS_ROM_UI_H

#include <stdint.h>
#include <stddef.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "service_ctrl.h"

/* Key/dial input event codes (vtable[4] keys, vtable[7] dial) */
#define KEY_OK       0x15
#define KEY_MENU     0x17
#define DIAL_MAIN    0x29

/* SvcTaskScreen — shared exact 0x6c layout for LensComCheckScreen (cls_105b2f68),
 * SiAllOnScreen (cls_105b3a84), and base of ReleaseAgingScreen (cls_105b3928). */
typedef struct SvcTaskScreen {
  ServiceCtrl     *svc_ctx;         /* +0x00 */
  uint8_t          _pad_04[0x2d];   /* +0x04..+0x30 */
  volatile uint8_t exit_flag;       /* +0x31 */
  uint8_t          _pad_32[0x16];   /* +0x32..+0x47 */
  uint32_t         vtable;          /* +0x48 */
  uint8_t          task_base[0x10]; /* +0x4c..+0x5b */
  uint32_t         task_vtable;     /* +0x5c */
  uint32_t         wake_flg[2];     /* +0x60..+0x67 */
  uint8_t          done_flag;       /* +0x68 */
  uint8_t          _pad_69[3];      /* +0x69..+0x6b */
} SvcTaskScreen;

_Static_assert(offsetof(SvcTaskScreen, svc_ctx) == 0x00, "SvcTaskScreen.svc_ctx offset");
_Static_assert(offsetof(SvcTaskScreen, exit_flag) == 0x31, "SvcTaskScreen.exit_flag offset");
_Static_assert(offsetof(SvcTaskScreen, vtable) == 0x48, "SvcTaskScreen.vtable offset");
_Static_assert(offsetof(SvcTaskScreen, task_base) == 0x4c, "SvcTaskScreen.task_base offset");
_Static_assert(offsetof(SvcTaskScreen, task_vtable) == 0x5c, "SvcTaskScreen.task_vtable offset");
_Static_assert(offsetof(SvcTaskScreen, wake_flg) == 0x60, "SvcTaskScreen.wake_flg offset");
_Static_assert(offsetof(SvcTaskScreen, done_flag) == 0x68, "SvcTaskScreen.done_flag offset");
_Static_assert(sizeof(SvcTaskScreen) == 0x6c, "SvcTaskScreen sizeof");

/* Typed input-event vtable helpers (vtable[4] = key pressed, vtable[7] = dial delta) */
static inline int input_evt_key_pressed(int *evt, int key)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)evt;
  return vt[4].fn((uint8_t *)evt + vt[4].adj, key);
}

static inline int input_evt_dial_delta(int *evt, int dial)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)evt;
  return vt[7].fn((uint8_t *)evt + vt[7].adj, dial);
}

#endif /* LENS_ROM_UI_H */
