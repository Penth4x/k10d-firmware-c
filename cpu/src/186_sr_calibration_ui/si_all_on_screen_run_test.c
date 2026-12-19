/* @k10d si_all_on_screen_run_test @ 0x1048a904
 * name: verified (ROM-verified: cls_105b3a84, waits on volatile exit_flag at +0x31)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Runs the SI_ALL_ON test by waiting on the volatile exit_flag at offset +0x31.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"
#include "lens_rom_ui.h"

uint32_t * si_all_on_screen_run_test(cls_105b3a84 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;
  char exit_state;

  self->exit_flag = 0;
  svc_superimpose_all_on_test((ServiceCtrl *)(uintptr_t)(self->svc_ctx));
  exit_state = self->exit_flag;
  while (exit_state == '\0') {
    exit_state = self->exit_flag;
  }
  return (uint32_t *)(void *)raw_self;
}
