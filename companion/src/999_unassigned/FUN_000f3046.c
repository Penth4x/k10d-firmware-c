/* @k10d FUN_000f3046 @ 0x000f3046
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f3046(uint32_t param_1)

{
  byte bVar1;
  
  FUN_000f3072();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 2;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  wait_and_write_byte_000e0fec(param_1);
  configure_two_parameter_state(0,1);
  return;
}
