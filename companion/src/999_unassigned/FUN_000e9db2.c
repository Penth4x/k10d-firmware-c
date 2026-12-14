/* @k10d FUN_000e9db2 @ 0x000e9db2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e9db2(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x80;
  wait_if_flag_is_two();
  IO8(0x3c217) = 10;
  FUN_000e9c7a();
  IO8(0x3c217) = IO8(0x3c21f);
  FUN_000e9c7a();
  IO8(0x3c217) = IO8(0x3c21e);
  FUN_000e9c7a();
  wait_if_flag_is_two();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0x7f;
  wait_if_flag_is_two();
  return;
}
