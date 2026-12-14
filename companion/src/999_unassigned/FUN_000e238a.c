/* @k10d FUN_000e238a @ 0x000e238a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e238a(void)

{
  configure_timer_channels();
  check_key_enabled_and_dispatch(0xd2);
  (*(code *)TBL_000fc580[IO8(0x3c219) & 0xf])();
  return;
}
