/* cpucom_ctrl_cmds.c - Companion CPUCOM Control Command Handlers (0x70..0xDF)
 * Consolidated from TBL_000fbd0c (80 slots, 0x70..0xBF) + TBL_000fbe4c (32 slots, 0xC0..0xDF).
 * All handlers are void functions with no parameters.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "cpucom_companion.h"

/* @k10d FUN_000d6642 @ 0x000d6642
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6642(void)
{
  BITS8(0x3c331).b0 = 1;
  clear_two_flag_bits_and_call_helpers();
  BITS8(0x3c32c).b1 = 1;
  return;
}

/* @k10d FUN_000d665a @ 0x000d665a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d665a(void)
{
  byte bVar1;
  
  BITS8(0x3c331).b1 = 1;
  clear_two_flag_bits_and_call_helpers();
  dispatch_on_flag_bits_000e7846();
  bVar1 = IO8(0x481);
  IO8(0x481) = bVar1 & 0xef;
  return;
}

/* @k10d FUN_000d6678 @ 0x000d6678
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6678(void)
{
  BITS8(0x3c331).b2 = 1;
  toggle_bit3_with_callback();
  return;
}

/* @k10d FUN_000d668a @ 0x000d668a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d668a(void)
{
  BITS8(0x3c331).b3 = 1;
  FUN_000ca77e();
  return;
}

/* @k10d FUN_000d669c @ 0x000d669c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d669c(void)
{
  BITS8(0x3c331).b4 = 1;
  return;
}

/* @k10d FUN_000d66a4 @ 0x000d66a4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66a4(void)
{
  BITS8(0x3c331).b5 = 1;
  return;
}

/* @k10d FUN_000d66ac @ 0x000d66ac
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66ac(void)
{
  BITS8(0x3c331).b6 = 1;
  return;
}

/* @k10d FUN_000d66b4 @ 0x000d66b4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66b4(void)
{
  BITS8(0x3c331).b7 = 1;
  toggle_bit4_around_call();
  return;
}

/* @k10d FUN_000d66c6 @ 0x000d66c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66c6(void)
{
  BITS8(0x3c330).b0 = 1;
  return;
}

/* @k10d FUN_000d66ce @ 0x000d66ce
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66ce(void)
{
  BITS8(0x3c330).b1 = 1;
  IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
  return;
}

/* @k10d FUN_000d66dc @ 0x000d66dc
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66dc(void)
{
  BITS8(0x3c330).b2 = 1;
  IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
  return;
}

/* @k10d FUN_000d66ea @ 0x000d66ea
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66ea(void)
{
  BITS8(0x3c330).b3 = 1;
  toggle_bit5_of_dat_0003c410();
  return;
}

/* @k10d FUN_000d66fc @ 0x000d66fc
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d66fc(void)
{
  FUN_000d5b38(0x40);
  return;
}

/* @k10d FUN_000d670a @ 0x000d670a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d670a(void)
{
  BITS8(0x3c330).b6 = 1;
  return;
}

/* @k10d FUN_000d6712 @ 0x000d6712
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6712(void)
{
  BITS8(0x3c330).b7 = 1;
  return;
}

/* @k10d FUN_000d693a @ 0x000d693a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d693a(void)
{
  return;
}

/* @k10d FUN_000d693c @ 0x000d693c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d693c(void)
{
  BITS8(0x3c333).b0 = 1;
  return;
}

/* @k10d FUN_000d6944 @ 0x000d6944
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6944(void)
{
  BITS8(0x3c333).b1 = 1;
  return;
}

/* @k10d FUN_000d694c @ 0x000d694c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d694c(void)
{
  BITS8(0x3c333).b2 = 1;
  return;
}

/* @k10d FUN_000d6954 @ 0x000d6954
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6954(void)
{
  BITS8(0x3c333).b3 = 1;
  return;
}

/* @k10d FUN_000d695c @ 0x000d695c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d695c(void)
{
  BITS8(0x3c333).b4 = 1;
  return;
}

/* @k10d FUN_000d6964 @ 0x000d6964
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6964(void)
{
  BITS8(0x3c333).b5 = 1;
  return;
}

/* @k10d FUN_000d696c @ 0x000d696c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d696c(void)
{
  BITS8(0x3c333).b6 = 1;
  return;
}

/* @k10d FUN_000d6974 @ 0x000d6974
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6974(void)
{
  BITS8(0x3c333).b7 = 1;
  return;
}

/* @k10d FUN_000d697c @ 0x000d697c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d697c(void)
{
  BITS8(0x3c332).b0 = 1;
  return;
}

/* @k10d FUN_000d6984 @ 0x000d6984
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6984(void)
{
  BITS8(0x3c332).b1 = 1;
  process_camera_state_flags_000c4a56();
  return;
}

/* @k10d FUN_000d6996 @ 0x000d6996
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6996(void)
{
  BITS8(0x3c332).b2 = 1;
  return;
}

/* @k10d FUN_000d699e @ 0x000d699e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d699e(void)
{
  BITS8(0x3c332).b3 = 1;
  return;
}

/* @k10d FUN_000d69a6 @ 0x000d69a6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69a6(void)
{
  BITS8(0x3c332).b4 = 1;
  return;
}

/* @k10d FUN_000d69ae @ 0x000d69ae
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69ae(void)
{
  BITS8(0x3c332).b5 = 1;
  return;
}

/* @k10d FUN_000d69b6 @ 0x000d69b6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69b6(void)
{
  BITS8(0x3c332).b6 = 1;
  return;
}

/* @k10d FUN_000d69be @ 0x000d69be
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69be(void)
{
  BITS8(0x3c332).b7 = 1;
  return;
}

/* @k10d FUN_000d69c6 @ 0x000d69c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69c6(void)
{
  BITS8(0x3c335).b0 = 1;
  return;
}

/* @k10d FUN_000d69ce @ 0x000d69ce
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69ce(void)
{
  BITS8(0x3c335).b1 = 1;
  return;
}

/* @k10d FUN_000d69d6 @ 0x000d69d6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69d6(void)
{
  BITS8(0x3c335).b2 = 1;
  return;
}

/* @k10d FUN_000d69de @ 0x000d69de
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69de(void)
{
  BITS8(0x3c335).b3 = 1;
  return;
}

/* @k10d FUN_000d69e6 @ 0x000d69e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69e6(void)
{
  BITS8(0x3c335).b4 = 1;
  return;
}

/* @k10d FUN_000d69ee @ 0x000d69ee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69ee(void)
{
  BITS8(0x3c335).b5 = 1;
  return;
}

/* @k10d FUN_000d69f6 @ 0x000d69f6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69f6(void)
{
  BITS8(0x3c335).b6 = 1;
  return;
}

/* @k10d FUN_000d69fe @ 0x000d69fe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d69fe(void)
{
  BITS8(0x3c335).b7 = 1;
  return;
}

/* @k10d FUN_000d6a06 @ 0x000d6a06
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a06(void)
{
  BITS8(0x3c334).b0 = 1;
  return;
}

/* @k10d FUN_000d6a0e @ 0x000d6a0e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a0e(void)
{
  BITS8(0x3c334).b1 = 1;
  return;
}

/* @k10d FUN_000d6a16 @ 0x000d6a16
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a16(void)
{
  BITS8(0x3c334).b2 = 1;
  return;
}

/* @k10d FUN_000d6a1e @ 0x000d6a1e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a1e(void)
{
  BITS8(0x3c334).b3 = 1;
  return;
}

/* @k10d FUN_000d6a26 @ 0x000d6a26
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a26(void)
{
  BITS8(0x3c334).b4 = 1;
  return;
}

/* @k10d FUN_000d6a2e @ 0x000d6a2e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a2e(void)
{
  BITS8(0x3c334).b5 = 1;
  return;
}

/* @k10d FUN_000d6a36 @ 0x000d6a36
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a36(void)
{
  BITS8(0x3c334).b6 = 1;
  return;
}

/* @k10d FUN_000d6a3e @ 0x000d6a3e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a3e(void)
{
  BITS8(0x3c334).b7 = 1;
  return;
}

/* @k10d FUN_000d6a46 @ 0x000d6a46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a46(void)
{
  BITS8(0x3c337).b0 = 1;
  return;
}

/* @k10d FUN_000d6a4e @ 0x000d6a4e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a4e(void)
{
  BITS8(0x3c337).b1 = 1;
  return;
}

/* @k10d FUN_000d6a56 @ 0x000d6a56
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a56(void)
{
  BITS8(0x3c337).b2 = 1;
  return;
}

/* @k10d FUN_000d6a5e @ 0x000d6a5e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a5e(void)
{
  BITS8(0x3c337).b3 = 1;
  return;
}

/* @k10d FUN_000d6a66 @ 0x000d6a66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a66(void)
{
  BITS8(0x3c337).b4 = 1;
  IO8(0x3c340) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000d6a7a @ 0x000d6a7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a7a(void)
{
  BITS8(0x3c337).b5 = 1;
  return;
}

/* @k10d FUN_000d6a82 @ 0x000d6a82
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a82(void)
{
  BITS8(0x3c337).b6 = 1;
  return;
}

/* @k10d FUN_000d6a8a @ 0x000d6a8a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a8a(void)
{
  BITS8(0x3c337).b7 = 1;
  IO8(0x3c083) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000d6a9e @ 0x000d6a9e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6a9e(void)
{
  BITS8(0x3c336).b0 = 1;
  IO8(0x3c084) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000d6ab2 @ 0x000d6ab2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6ab2(void)
{
  BITS8(0x3c336).b1 = 1;
  return;
}

/* @k10d FUN_000d6aba @ 0x000d6aba
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6aba(void)
{
  BITS8(0x3c339).b0 = 1;
  return;
}

/* @k10d FUN_000d6ac2 @ 0x000d6ac2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6ac2(void)
{
  BITS8(0x3c339).b1 = 1;
  return;
}

/* @k10d FUN_000d6aca @ 0x000d6aca
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6aca(void)
{
  BITS8(0x3c339).b2 = 1;
  return;
}

/* @k10d FUN_000d6ad2 @ 0x000d6ad2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6ad2(void)
{
  BITS8(0x3c339).b3 = 1;
  return;
}

/* @k10d FUN_000d6ada @ 0x000d6ada
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6ada(void)
{
  BITS8(0x3c339).b4 = 1;
  return;
}

/* @k10d FUN_000d6ae2 @ 0x000d6ae2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6ae2(void)
{
  BITS8(0x3c339).b5 = 1;
  return;
}

/* @k10d FUN_000d6aea @ 0x000d6aea
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6aea(void)
{
  BITS8(0x3c339).b6 = 1;
  return;
}

/* @k10d FUN_000d6af2 @ 0x000d6af2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6af2(void)
{
  BITS8(0x3c339).b7 = 1;
  return;
}

/* @k10d FUN_000d6afa @ 0x000d6afa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6afa(void)
{
  BITS8(0x3c338).b0 = 1;
  return;
}

/* @k10d FUN_000d6b02 @ 0x000d6b02
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b02(void)
{
  BITS8(0x3c338).b1 = 1;
  return;
}

/* @k10d FUN_000d6b0a @ 0x000d6b0a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b0a(void)
{
  BITS8(0x3c338).b2 = 1;
  return;
}

/* @k10d FUN_000d6b12 @ 0x000d6b12
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b12(void)
{
  BITS8(0x3c338).b3 = 1;
  return;
}

/* @k10d FUN_000d6b1a @ 0x000d6b1a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b1a(void)
{
  BITS8(0x3c338).b4 = 1;
  return;
}

/* @k10d FUN_000d6b22 @ 0x000d6b22
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b22(void)
{
  BITS8(0x3c338).b5 = 1;
  return;
}

/* @k10d FUN_000d6b2a @ 0x000d6b2a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b2a(void)
{
  BITS8(0x3c338).b6 = 1;
  return;
}

/* @k10d FUN_000d6b32 @ 0x000d6b32
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b32(void)
{
  BITS8(0x3c338).b7 = 1;
  return;
}

/* @k10d FUN_000d6b3a @ 0x000d6b3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b3a(void)
{
  BITS8(0x3c33b).b0 = 1;
  return;
}

/* @k10d FUN_000d6b42 @ 0x000d6b42
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b42(void)
{
  BITS8(0x3c33b).b1 = 1;
  return;
}

/* @k10d FUN_000d6b4a @ 0x000d6b4a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b4a(void)
{
  BITS8(0x3c33b).b2 = 1;
  return;
}

/* @k10d FUN_000d6b52 @ 0x000d6b52
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b52(void)
{
  BITS8(0x3c33b).b3 = 1;
  return;
}

/* @k10d FUN_000d6b5a @ 0x000d6b5a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b5a(void)
{
  BITS8(0x3c33b).b4 = 1;
  return;
}

/* @k10d FUN_000d6b62 @ 0x000d6b62
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b62(void)
{
  BITS8(0x3c33b).b5 = 1;
  return;
}

/* @k10d FUN_000d6b6a @ 0x000d6b6a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b6a(void)
{
  BITS8(0x3c33b).b6 = 1;
  return;
}

/* @k10d FUN_000d6b72 @ 0x000d6b72
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b72(void)
{
  BITS8(0x3c33b).b7 = 1;
  return;
}

/* @k10d FUN_000d6b7a @ 0x000d6b7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b7a(void)
{
  BITS8(0x3c33a).b0 = 1;
  return;
}

/* @k10d FUN_000d6b82 @ 0x000d6b82
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b82(void)
{
  BITS8(0x3c33a).b1 = 1;
  return;
}

/* @k10d FUN_000d6b8a @ 0x000d6b8a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b8a(void)
{
  BITS8(0x3c33a).b2 = 1;
  return;
}

/* @k10d FUN_000d6b92 @ 0x000d6b92
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b92(void)
{
  BITS8(0x3c33a).b3 = 1;
  return;
}

/* @k10d FUN_000d6b9a @ 0x000d6b9a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6b9a(void)
{
  BITS8(0x3c33a).b4 = 1;
  return;
}

/* @k10d FUN_000d6ba2 @ 0x000d6ba2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6ba2(void)
{
  FUN_000d5b38(0xcf);
  return;
}

/* @k10d FUN_000d6bb0 @ 0x000d6bb0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6bb0(void)
{
  BITS8(0x3c33d).b0 = 1;
  return;
}

/* @k10d FUN_000d6bb8 @ 0x000d6bb8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6bb8(void)
{
  BITS8(0x3c33d).b1 = 1;
  return;
}

/* @k10d FUN_000d6bc0 @ 0x000d6bc0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6bc0(void)
{
  BITS8(0x3c33d).b2 = 1;
  return;
}

/* @k10d FUN_000d6bc8 @ 0x000d6bc8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6bc8(void)
{
  BITS8(0x3c33d).b3 = 1;
  return;
}

/* @k10d FUN_000d6bd0 @ 0x000d6bd0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6bd0(void)
{
  BITS8(0x3c33d).b4 = 1;
  return;
}

/* @k10d FUN_000d6bd8 @ 0x000d6bd8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6bd8(void)
{
  BITS8(0x3c33d).b5 = 1;
  return;
}

/* @k10d FUN_000d6be0 @ 0x000d6be0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6be0(void)
{
  BITS8(0x3c33d).b6 = 1;
  return;
}

/* @k10d FUN_000d6be8 @ 0x000d6be8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void FUN_000d6be8(void)
{
  BITS8(0x3c33d).b7 = 1;
  return;
}

