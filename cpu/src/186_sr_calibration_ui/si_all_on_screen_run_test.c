/* @k10d si_all_on_screen_run_test @ 0x1048a904
 * name: verified (ROM-verified: cls_105b3a84, waits on volatile exit_flag at +0x31)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Runs the SI_ALL_ON test by waiting on the volatile exit_flag at offset +0x31.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * si_all_on_screen_run_test(cls_105b3a84 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  char cVar1;
  
  *(uint8_t *)((int)param_1 + 0x31) = 0;
  svc_superimpose_all_on_test(*param_1);
  cVar1 = *(volatile char *)((int)param_1 + 0x31);
  while (cVar1 == '\0') {
    cVar1 = *(volatile char *)((int)param_1 + 0x31);
  }
  return param_1;
}
