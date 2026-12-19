/* @k10d lens_com_check_screen_run_test @ 0x104870fa
 * name: verified (ROM-verified: Lens Communication Check Screen helper — runs lens comm check and waits for exit flag)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears +0x31, calls svc_lens_comm_check, then polls +0x31 until non-zero (exit flag).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

uint32_t * lens_com_check_screen_run_test(cls_105b2f68 *_self_p1)

{
  uint32_t *obj = (uint32_t *)(void *)_self_p1;
  volatile uint8_t *exit_flag = si_all_on_screen_get_exit_flag((void *)obj);
  char cVar1;

  *exit_flag = 0;
  svc_lens_comm_check(*obj);
  cVar1 = *exit_flag;
  while (cVar1 == '\0') {
    cVar1 = *exit_flag;
  }
  return obj;
}
