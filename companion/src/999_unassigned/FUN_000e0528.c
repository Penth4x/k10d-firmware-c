/* @k10d FUN_000e0528 @ 0x000e0528
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e0528(void)

{
  if ((IO8(0x3c127) & 0x80) != 0) {
    IO8(0x3c130) = IO8(0x3c130) | 8;
    update_status_byte_and_send_000e1b62();
    check_key_enabled_and_dispatch(0xd2);
  }
  return;
}
