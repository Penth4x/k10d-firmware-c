/* @k10d lens_com_check_screen_run_test @ 0x104870fa
 * name: verified (ROM-verified: Lens Communication Check Screen helper — runs lens comm check and waits for exit flag)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears +0x31, calls svc_lens_comm_check, then polls +0x31 until non-zero (exit flag).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * lens_com_check_screen_run_test(cls_105b2f68 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  char cVar1;
  
  *(uint8_t *)((int)param_1 + 0x31) = 0;
  svc_lens_comm_check(*param_1);
  cVar1 = *(volatile char *)((int)param_1 + 0x31);
  while (cVar1 == '\0') {
    cVar1 = *(volatile char *)((int)param_1 + 0x31);
  }
  return param_1;
}
