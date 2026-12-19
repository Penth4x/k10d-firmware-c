/* @k10d si_all_on_screen_run_test @ 0x1048a904
 * name: verified (ROM-verified: cls_105b3a84, waits on volatile exit_flag at +0x31)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Runs the SI_ALL_ON test by waiting on the volatile exit_flag at offset +0x31.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

uint32_t * si_all_on_screen_run_test(cls_105b3a84 *_self_p1)

{
  uint32_t *obj = (uint32_t *)(void *)_self_p1;
  volatile uint8_t *exit_flag = si_all_on_screen_get_exit_flag((void *)obj);
  char cVar1;

  *exit_flag = 0;
  svc_superimpose_all_on_test(*obj);
  cVar1 = *exit_flag;
  while (cVar1 == '\0') {
    cVar1 = *exit_flag;
  }
  return obj;
}
