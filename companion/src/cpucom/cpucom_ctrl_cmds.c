/* cpucom_ctrl_cmds.c - Companion CPUCOM Control Command Handlers (0x70..0xDF)
 * Consolidated from TBL_000fbd0c (80 slots, 0x70..0xBF) + TBL_000fbe4c (32 slots, 0xC0..0xDF).
 * All handlers are void functions with no parameters.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "cpucom_companion.h"

/* @k10d cpucom_cmd_70_set_flag_3c331_b0_2flags @ 0x000d6642
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_70_set_flag_3c331_b0_2flags(void)
{
  BITS8(0x3c331).b0 = 1;
  clear_two_flag_bits_and_call_helpers();
  BITS8(0x3c32c).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_71_set_flag_3c331_b1 @ 0x000d665a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_71_set_flag_3c331_b1(void)
{
  byte bVar1;
  
  BITS8(0x3c331).b1 = 1;
  clear_two_flag_bits_and_call_helpers();
  pa_read_484();
  bVar1 = IO8(0x481);
  IO8(0x481) = bVar1 & 0xef;
  return;
}

/* @k10d cpucom_cmd_72_set_flag_3c331_b2 @ 0x000d6678
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_72_set_flag_3c331_b2(void)
{
  BITS8(0x3c331).b2 = 1;
  cc_toggle_bit3_with_callback();
  return;
}

/* @k10d cpucom_cmd_73_set_flag_3c331_b3 @ 0x000d668a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_73_set_flag_3c331_b3(void)
{
  BITS8(0x3c331).b3 = 1;
  cc_update_state_flag_bit2();
  return;
}

/* @k10d cpucom_cmd_74_set_flag_3c331_b4 @ 0x000d669c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_74_set_flag_3c331_b4(void)
{
  BITS8(0x3c331).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_75_set_flag_3c331_b5 @ 0x000d66a4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_75_set_flag_3c331_b5(void)
{
  BITS8(0x3c331).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_76_set_flag_3c331_b6 @ 0x000d66ac
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_76_set_flag_3c331_b6(void)
{
  BITS8(0x3c331).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_77_set_flag_3c331_b7 @ 0x000d66b4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_77_set_flag_3c331_b7(void)
{
  BITS8(0x3c331).b7 = 1;
  cc_toggle_bit4_around_call();
  return;
}

/* @k10d cpucom_cmd_78_set_flag_3c330_b0 @ 0x000d66c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_78_set_flag_3c330_b0(void)
{
  BITS8(0x3c330).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_79_set_flag_3c330_b1 @ 0x000d66ce
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_79_set_flag_3c330_b1(void)
{
  BITS8(0x3c330).b1 = 1;
  IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
  return;
}

/* @k10d cpucom_cmd_7a_set_flag_3c330_b2 @ 0x000d66dc
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_7a_set_flag_3c330_b2(void)
{
  BITS8(0x3c330).b2 = 1;
  IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
  return;
}

/* @k10d cpucom_cmd_7b_set_flag_3c330_b3_toggle_bit5_of_dat_0003c410 @ 0x000d66ea
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_7b_set_flag_3c330_b3_toggle_bit5_of_dat_0003c410(void)
{
  BITS8(0x3c330).b3 = 1;
  cc_toggle_bit5_of_dat();
  return;
}

/* @k10d cpucom_cmd_7d_call_d5b38_40 @ 0x000d66fc
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_7d_call_d5b38_40(void)
{
  cc_init_globals_and_dispatch_event(0x40);
  return;
}

/* @k10d cpucom_cmd_7e_set_flag_3c330_b6 @ 0x000d670a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_7e_set_flag_3c330_b6(void)
{
  BITS8(0x3c330).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_7f_set_flag_3c330_b7 @ 0x000d6712
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_7f_set_flag_3c330_b7(void)
{
  BITS8(0x3c330).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_noop_noop @ 0x000d693a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_noop_noop(void)
{
  return;
}

/* @k10d cpucom_cmd_80_set_flag_3c333_b0 @ 0x000d693c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_80_set_flag_3c333_b0(void)
{
  BITS8(0x3c333).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_81_set_flag_3c333_b1 @ 0x000d6944
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_81_set_flag_3c333_b1(void)
{
  BITS8(0x3c333).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_82_set_flag_3c333_b2 @ 0x000d694c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_82_set_flag_3c333_b2(void)
{
  BITS8(0x3c333).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_83_set_flag_3c333_b3 @ 0x000d6954
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_83_set_flag_3c333_b3(void)
{
  BITS8(0x3c333).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_84_set_flag_3c333_b4 @ 0x000d695c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_84_set_flag_3c333_b4(void)
{
  BITS8(0x3c333).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_85_set_flag_3c333_b5 @ 0x000d6964
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_85_set_flag_3c333_b5(void)
{
  BITS8(0x3c333).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_86_set_flag_3c333_b6 @ 0x000d696c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_86_set_flag_3c333_b6(void)
{
  BITS8(0x3c333).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_87_set_flag_3c333_b7 @ 0x000d6974
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_87_set_flag_3c333_b7(void)
{
  BITS8(0x3c333).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_88_set_flag_3c332_b0 @ 0x000d697c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_88_set_flag_3c332_b0(void)
{
  BITS8(0x3c332).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_89_set_flag_3c332_b1_process_camera_state @ 0x000d6984
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_89_set_flag_3c332_b1_process_camera_state(void)
{
  BITS8(0x3c332).b1 = 1;
  process_camera_state_flags_000c4a56();
  return;
}

/* @k10d cpucom_cmd_8a_set_flag_3c332_b2 @ 0x000d6996
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_8a_set_flag_3c332_b2(void)
{
  BITS8(0x3c332).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_8b_set_flag_3c332_b3 @ 0x000d699e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_8b_set_flag_3c332_b3(void)
{
  BITS8(0x3c332).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_8c_set_flag_3c332_b4 @ 0x000d69a6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_8c_set_flag_3c332_b4(void)
{
  BITS8(0x3c332).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_8d_set_flag_3c332_b5 @ 0x000d69ae
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_8d_set_flag_3c332_b5(void)
{
  BITS8(0x3c332).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_8e_set_flag_3c332_b6 @ 0x000d69b6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_8e_set_flag_3c332_b6(void)
{
  BITS8(0x3c332).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_8f_set_flag_3c332_b7 @ 0x000d69be
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_8f_set_flag_3c332_b7(void)
{
  BITS8(0x3c332).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_90_set_flag_3c335_b0 @ 0x000d69c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_90_set_flag_3c335_b0(void)
{
  BITS8(0x3c335).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_91_set_flag_3c335_b1 @ 0x000d69ce
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_91_set_flag_3c335_b1(void)
{
  BITS8(0x3c335).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_92_set_flag_3c335_b2 @ 0x000d69d6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_92_set_flag_3c335_b2(void)
{
  BITS8(0x3c335).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_93_set_flag_3c335_b3 @ 0x000d69de
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_93_set_flag_3c335_b3(void)
{
  BITS8(0x3c335).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_94_set_flag_3c335_b4 @ 0x000d69e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_94_set_flag_3c335_b4(void)
{
  BITS8(0x3c335).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_95_set_flag_3c335_b5 @ 0x000d69ee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_95_set_flag_3c335_b5(void)
{
  BITS8(0x3c335).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_96_set_flag_3c335_b6 @ 0x000d69f6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_96_set_flag_3c335_b6(void)
{
  BITS8(0x3c335).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_97_set_flag_3c335_b7 @ 0x000d69fe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_97_set_flag_3c335_b7(void)
{
  BITS8(0x3c335).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_98_set_flag_3c334_b0 @ 0x000d6a06
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_98_set_flag_3c334_b0(void)
{
  BITS8(0x3c334).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_99_set_flag_3c334_b1 @ 0x000d6a0e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_99_set_flag_3c334_b1(void)
{
  BITS8(0x3c334).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_9a_set_flag_3c334_b2 @ 0x000d6a16
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_9a_set_flag_3c334_b2(void)
{
  BITS8(0x3c334).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_9b_set_flag_3c334_b3 @ 0x000d6a1e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_9b_set_flag_3c334_b3(void)
{
  BITS8(0x3c334).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_9c_set_flag_3c334_b4 @ 0x000d6a26
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_9c_set_flag_3c334_b4(void)
{
  BITS8(0x3c334).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_9d_set_flag_3c334_b5 @ 0x000d6a2e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_9d_set_flag_3c334_b5(void)
{
  BITS8(0x3c334).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_9e_set_flag_3c334_b6 @ 0x000d6a36
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_9e_set_flag_3c334_b6(void)
{
  BITS8(0x3c334).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_9f_set_flag_3c334_b7 @ 0x000d6a3e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_9f_set_flag_3c334_b7(void)
{
  BITS8(0x3c334).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_a0_set_flag_3c337_b0 @ 0x000d6a46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a0_set_flag_3c337_b0(void)
{
  BITS8(0x3c337).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_a1_set_flag_3c337_b1 @ 0x000d6a4e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a1_set_flag_3c337_b1(void)
{
  BITS8(0x3c337).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_a2_set_flag_3c337_b2 @ 0x000d6a56
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a2_set_flag_3c337_b2(void)
{
  BITS8(0x3c337).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_a3_set_flag_3c337_b3 @ 0x000d6a5e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a3_set_flag_3c337_b3(void)
{
  BITS8(0x3c337).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_a4_set_flag_3c337_b4 @ 0x000d6a66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a4_set_flag_3c337_b4(void)
{
  BITS8(0x3c337).b4 = 1;
  IO8(0x3c340) = IO8(0x3c284);
  return;
}

/* @k10d cpucom_cmd_a5_set_flag_3c337_b5 @ 0x000d6a7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a5_set_flag_3c337_b5(void)
{
  BITS8(0x3c337).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_a6_set_flag_3c337_b6 @ 0x000d6a82
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a6_set_flag_3c337_b6(void)
{
  BITS8(0x3c337).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_a7_set_flag_3c337_b7 @ 0x000d6a8a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a7_set_flag_3c337_b7(void)
{
  BITS8(0x3c337).b7 = 1;
  IO8(0x3c083) = IO8(0x3c284);
  return;
}

/* @k10d cpucom_cmd_a8_set_flag_3c336_b0 @ 0x000d6a9e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a8_set_flag_3c336_b0(void)
{
  BITS8(0x3c336).b0 = 1;
  IO8(0x3c084) = IO8(0x3c284);
  return;
}

/* @k10d cpucom_cmd_a9_set_flag_3c336_b1 @ 0x000d6ab2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_a9_set_flag_3c336_b1(void)
{
  BITS8(0x3c336).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_b0_set_flag_3c339_b0 @ 0x000d6aba
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b0_set_flag_3c339_b0(void)
{
  BITS8(0x3c339).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_b1_set_flag_3c339_b1 @ 0x000d6ac2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b1_set_flag_3c339_b1(void)
{
  BITS8(0x3c339).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_b2_set_flag_3c339_b2 @ 0x000d6aca
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b2_set_flag_3c339_b2(void)
{
  BITS8(0x3c339).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_b3_set_flag_3c339_b3 @ 0x000d6ad2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b3_set_flag_3c339_b3(void)
{
  BITS8(0x3c339).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_b4_set_flag_3c339_b4 @ 0x000d6ada
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b4_set_flag_3c339_b4(void)
{
  BITS8(0x3c339).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_b5_set_flag_3c339_b5 @ 0x000d6ae2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b5_set_flag_3c339_b5(void)
{
  BITS8(0x3c339).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_b6_set_flag_3c339_b6 @ 0x000d6aea
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b6_set_flag_3c339_b6(void)
{
  BITS8(0x3c339).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_b7_set_flag_3c339_b7 @ 0x000d6af2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b7_set_flag_3c339_b7(void)
{
  BITS8(0x3c339).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_b8_set_flag_3c338_b0 @ 0x000d6afa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b8_set_flag_3c338_b0(void)
{
  BITS8(0x3c338).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_b9_set_flag_3c338_b1 @ 0x000d6b02
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_b9_set_flag_3c338_b1(void)
{
  BITS8(0x3c338).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_ba_set_flag_3c338_b2 @ 0x000d6b0a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_ba_set_flag_3c338_b2(void)
{
  BITS8(0x3c338).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_bb_set_flag_3c338_b3 @ 0x000d6b12
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_bb_set_flag_3c338_b3(void)
{
  BITS8(0x3c338).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_bc_set_flag_3c338_b4 @ 0x000d6b1a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_bc_set_flag_3c338_b4(void)
{
  BITS8(0x3c338).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_bd_set_flag_3c338_b5 @ 0x000d6b22
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_bd_set_flag_3c338_b5(void)
{
  BITS8(0x3c338).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_be_set_flag_3c338_b6 @ 0x000d6b2a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_be_set_flag_3c338_b6(void)
{
  BITS8(0x3c338).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_bf_set_flag_3c338_b7 @ 0x000d6b32
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_bf_set_flag_3c338_b7(void)
{
  BITS8(0x3c338).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_c0_set_flag_3c33b_b0 @ 0x000d6b3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c0_set_flag_3c33b_b0(void)
{
  BITS8(0x3c33b).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_c1_set_flag_3c33b_b1 @ 0x000d6b42
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c1_set_flag_3c33b_b1(void)
{
  BITS8(0x3c33b).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_c2_set_flag_3c33b_b2 @ 0x000d6b4a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c2_set_flag_3c33b_b2(void)
{
  BITS8(0x3c33b).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_c3_set_flag_3c33b_b3 @ 0x000d6b52
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c3_set_flag_3c33b_b3(void)
{
  BITS8(0x3c33b).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_c4_set_flag_3c33b_b4 @ 0x000d6b5a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c4_set_flag_3c33b_b4(void)
{
  BITS8(0x3c33b).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_c5_set_flag_3c33b_b5 @ 0x000d6b62
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c5_set_flag_3c33b_b5(void)
{
  BITS8(0x3c33b).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_c6_set_flag_3c33b_b6 @ 0x000d6b6a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c6_set_flag_3c33b_b6(void)
{
  BITS8(0x3c33b).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_c7_set_flag_3c33b_b7 @ 0x000d6b72
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c7_set_flag_3c33b_b7(void)
{
  BITS8(0x3c33b).b7 = 1;
  return;
}

/* @k10d cpucom_cmd_c8_set_flag_3c33a_b0 @ 0x000d6b7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c8_set_flag_3c33a_b0(void)
{
  BITS8(0x3c33a).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_c9_set_flag_3c33a_b1 @ 0x000d6b82
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_c9_set_flag_3c33a_b1(void)
{
  BITS8(0x3c33a).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_ca_set_flag_3c33a_b2 @ 0x000d6b8a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_ca_set_flag_3c33a_b2(void)
{
  BITS8(0x3c33a).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_cb_set_flag_3c33a_b3 @ 0x000d6b92
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_cb_set_flag_3c33a_b3(void)
{
  BITS8(0x3c33a).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_cc_set_flag_3c33a_b4 @ 0x000d6b9a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_cc_set_flag_3c33a_b4(void)
{
  BITS8(0x3c33a).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_cf_call_d5b38_50 @ 0x000d6ba2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_cf_call_d5b38_50(void)
{
  cc_init_globals_and_dispatch_event(0xcf);
  return;
}

/* @k10d cpucom_cmd_d0_set_flag_3c33d_b0 @ 0x000d6bb0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d0_set_flag_3c33d_b0(void)
{
  BITS8(0x3c33d).b0 = 1;
  return;
}

/* @k10d cpucom_cmd_d1_set_flag_3c33d_b1 @ 0x000d6bb8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d1_set_flag_3c33d_b1(void)
{
  BITS8(0x3c33d).b1 = 1;
  return;
}

/* @k10d cpucom_cmd_d2_set_flag_3c33d_b2 @ 0x000d6bc0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d2_set_flag_3c33d_b2(void)
{
  BITS8(0x3c33d).b2 = 1;
  return;
}

/* @k10d cpucom_cmd_d3_set_flag_3c33d_b3 @ 0x000d6bc8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d3_set_flag_3c33d_b3(void)
{
  BITS8(0x3c33d).b3 = 1;
  return;
}

/* @k10d cpucom_cmd_d4_set_flag_3c33d_b4 @ 0x000d6bd0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d4_set_flag_3c33d_b4(void)
{
  BITS8(0x3c33d).b4 = 1;
  return;
}

/* @k10d cpucom_cmd_d5_set_flag_3c33d_b5 @ 0x000d6bd8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d5_set_flag_3c33d_b5(void)
{
  BITS8(0x3c33d).b5 = 1;
  return;
}

/* @k10d cpucom_cmd_d6_set_flag_3c33d_b6 @ 0x000d6be0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d6_set_flag_3c33d_b6(void)
{
  BITS8(0x3c33d).b6 = 1;
  return;
}

/* @k10d cpucom_cmd_d7_set_flag_3c33d_b7 @ 0x000d6be8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void cpucom_cmd_d7_set_flag_3c33d_b7(void)
{
  BITS8(0x3c33d).b7 = 1;
  return;
}


/* W1-S4: Appended 8 ctrl cmd handlers (0x0D5xxx..0x0D6xxx) */
/* @k10d FUN_000d589c @ 0x000d589c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void ctrl_cmd_stub_1(void)
{
  return;
}

/* @k10d FUN_000d6544 @ 0x000d6544
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void ctrl_cmd_write_3c2ca(void)
{
  IO8(0x3c2ca) = IO8(0x3c3ca);
  return;
}

/* @k10d FUN_000d660c @ 0x000d660c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void ctrl_cmd_set_3c038_b2(void)
{
  if (IO8(0x3c284) == '\0') {
    BITS8(0x3c330).b4 = 0;
  }
  else {
    if ((BITS8(0x3c330).b4 == 0)) {
      BITS8(0x3c038).b2 = 1;
    }
    BITS8(0x3c330).b4 = 1;
  }
  return;
}

/* @k10d FUN_000d662c @ 0x000d662c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void ctrl_cmd_set_3c330_b5(void)
{
  if (IO8(0x3c284) == '\0') {
    BITS8(0x3c330).b5 = 0;
  }
  else {
    BITS8(0x3c330).b5 = 1;
  }
  return;
}

/* @k10d FUN_000d674a @ 0x000d674a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void ctrl_cmd_write16_3c328(void)
{
  IO32(0x3c324) = IO32(0x3c284);
  IO16(0x3c328) = IO16(0x3c288);
  return;
}

/* @k10d FUN_000d6762 @ 0x000d6762
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ctrl_cmd_write16_3c284_1(void)
{
  IO32(0x3c324) = (uint)IO16(0x3c284);
  IO16(0x3c328) = IO16(0x3c286);
  return;
}

/* @k10d FUN_000d677a @ 0x000d677a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ctrl_cmd_write16_3c284_2(void)
{
  IO32(0x3c324) = (uint)IO16(0x3c284);
  IO16(0x3c328) = IO16(0x3c286);
  return;
}

/* @k10d FUN_000d6bf0 @ 0x000d6bf0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void ctrl_cmd_stub_2(void)
{
  return;
}
