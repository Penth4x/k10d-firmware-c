/* @k10d lens_com_check_screen_run_test @ 0x104870fa
 * name: verified (ROM-verified: Lens Communication Check Screen helper — runs lens comm check and waits for exit flag)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears +0x31, calls svc_lens_comm_check, then polls +0x31 until non-zero (exit flag).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"
#include "lens_rom_ui.h"

uint32_t * lens_com_check_screen_run_test(cls_105b2f68 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;
  char exit_state;

  self->exit_flag = 0;
  svc_lens_comm_check((ServiceCtrl *)(uintptr_t)(self->svc_ctx));
  exit_state = self->exit_flag;
  while (exit_state == '\0') {
    exit_state = self->exit_flag;
  }
  return (uint32_t *)(void *)raw_self;
}
