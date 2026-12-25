/* cpucom_rx_subcmds.c - Companion CPUCOM RX Subcommand Handlers
 * Consolidated from TBL_000fa200 (62 slots) + TBL_000fa2f8 (22 slots) + TBL_000fb90c
 * RX handlers in 0x0C95E6..0x0CAB28.
 * Names are factual: concrete actions (RAM addresses + bit operations), no domain guessing.
 * consumer: none (factual action) in each @k10d comment.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* @k10d FUN_000c9d46 @ 0x000c9d46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c412_b0(void)
{
  IO8(0x3c3a2) = IO8(0x3c285);
  BITS8(0x3c412).b0 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9d64 @ 0x000c9d64
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_copy_3c285_to_3c442_set_b1(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c442) = IO8(0x3c285);
    BITS8(0x3c412).b1 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000c9d8e @ 0x000c9d8e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_copy_3c285_to_3c486_clamp_3c485(void)
{
  byte bVar1;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    bVar1 = 0x40;
  }
  else {
    bVar1 = 0x48;
  }
  IO8(0x3c486) = IO8(0x3c285);
  if (IO8(0x3c285) == 0xff) {
    IO8(0x3c485) = IO8(0x3c3ad);
    BITS8(0x3c410).b6 = 1;
    BITS8(0x3c4db).b4 = 1;
  }
  else {
    if (IO8(0x3c285) < 0x20) {
      IO8(0x3c485) = 0x20;
    }
    else {
      IO8(0x3c485) = IO8(0x3c285);
    }
    if (bVar1 < IO8(0x3c485)) {
      IO8(0x3c485) = bVar1;
    }
    BITS8(0x3c410).b6 = 0;
    BITS8(0x3c4db).b4 = 0;
  }
  BITS8(0x3c412).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9dfe @ 0x000c9dfe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c412_b3(void)
{
  IO8(0x3c46e) = IO8(0x3c285);
  BITS8(0x3c412).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9e1c @ 0x000c9e1c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c412_b4(void)
{
  IO8(0x3c48f) = IO8(0x3c285);
  BITS8(0x3c412).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9e3a @ 0x000c9e3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c412_b5(void)
{
  IO8(0x3c46c) = IO8(0x3c285);
  BITS8(0x3c412).b5 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9e58 @ 0x000c9e58
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c412_b6(void)
{
  IO8(0x3c3a3) = IO8(0x3c285);
  BITS8(0x3c412).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9e76 @ 0x000c9e76
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c412_b7(void)
{
  IO8(0x3c3a4) = IO8(0x3c285);
  BITS8(0x3c412).b7 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9e94 @ 0x000c9e94
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b0(void)
{
  IO8(0x3c3a5) = IO8(0x3c285);
  BITS8(0x3c413).b0 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9eb2 @ 0x000c9eb2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b1(void)
{
  IO8(0x3c3a6) = IO8(0x3c285);
  BITS8(0x3c413).b1 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9ed0 @ 0x000c9ed0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b2(void)
{
  IO8(0x3c3a7) = IO8(0x3c285);
  BITS8(0x3c413).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9eee @ 0x000c9eee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b3(void)
{
  IO8(0x3c3a8) = IO8(0x3c285);
  BITS8(0x3c413).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9f0c @ 0x000c9f0c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b4(void)
{
  IO8(0x3c3a9) = IO8(0x3c285);
  BITS8(0x3c413).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9f2a @ 0x000c9f2a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b5(void)
{
  IO8(0x3c3aa) = IO8(0x3c285);
  BITS8(0x3c413).b5 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9f48 @ 0x000c9f48
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b6(void)
{
  IO8(0x3c3ab) = IO8(0x3c285);
  BITS8(0x3c413).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9f66 @ 0x000c9f66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c413_b7(void)
{
  IO8(0x3c3ac) = IO8(0x3c285);
  BITS8(0x3c413).b7 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9f84 @ 0x000c9f84
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b0(void)
{
  IO8(0x3c3ad) = IO8(0x3c285);
  BITS8(0x3c414).b0 = 1;
  if (IO8(0x3c486) == 0xff) {
    IO8(0x3c485) = IO8(0x3c285);
    BITS8(0x3c410).b6 = 1;
    BITS8(0x3c4db).b4 = 1;
  }
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9fc2 @ 0x000c9fc2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b1(void)
{
  IO8(0x3c3ae) = IO8(0x3c285);
  BITS8(0x3c414).b1 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9fe0 @ 0x000c9fe0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b2(void)
{
  IO8(0x3c3af) = IO8(0x3c285);
  BITS8(0x3c414).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9ffe @ 0x000c9ffe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b3(void)
{
  IO8(0x3c3b0) = IO8(0x3c285);
  BITS8(0x3c414).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca01c @ 0x000ca01c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b4(void)
{
  IO8(0x3c3b1) = IO8(0x3c285);
  BITS8(0x3c414).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca03a @ 0x000ca03a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b5(void)
{
  IO8(0x3c3b2) = IO8(0x3c285);
  BITS8(0x3c414).b5 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca058 @ 0x000ca058
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b6(void)
{
  IO8(0x3c3b3) = IO8(0x3c285);
  BITS8(0x3c414).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca076 @ 0x000ca076
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c414_b7(void)
{
  IO8(0x3c3b4) = IO8(0x3c285);
  BITS8(0x3c414).b7 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca094 @ 0x000ca094
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b0(void)
{
  IO8(0x3c3b5) = IO8(0x3c285);
  BITS8(0x3c415).b0 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca0b2 @ 0x000ca0b2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b1(void)
{
  IO8(0x3c3b6) = IO8(0x3c285);
  BITS8(0x3c415).b1 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca0d0 @ 0x000ca0d0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b2(void)
{
  IO8(0x3c3b7) = IO8(0x3c285);
  BITS8(0x3c415).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca0ee @ 0x000ca0ee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b3(void)
{
  IO8(0x3c3b8) = IO8(0x3c285);
  BITS8(0x3c415).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca10c @ 0x000ca10c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b4(void)
{
  IO8(0x3c3b9) = IO8(0x3c285);
  BITS8(0x3c415).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca12a @ 0x000ca12a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b5(void)
{
  IO8(0x3c3ba) = IO8(0x3c285);
  BITS8(0x3c415).b5 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca148 @ 0x000ca148
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b6(void)
{
  IO8(0x3c3bb) = IO8(0x3c285);
  IO8(0x3c4a4) = IO8(0x3c285);
  BITS8(0x3c415).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca16e @ 0x000ca16e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c415_b7(void)
{
  IO8(0x3c3bc) = IO8(0x3c285);
  BITS8(0x3c415).b7 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca18c @ 0x000ca18c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b0(void)
{
  IO8(0x3c3bd) = IO8(0x3c285);
  BITS8(0x3c416).b0 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca1aa @ 0x000ca1aa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b1(void)
{
  IO8(0x3c3be) = IO8(0x3c285);
  BITS8(0x3c416).b1 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca1c8 @ 0x000ca1c8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b2(void)
{
  IO8(0x3c3c0) = IO8(0x3c285);
  BITS8(0x3c416).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca1e6 @ 0x000ca1e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b3(void)
{
  IO8(0x3c3bf) = IO8(0x3c285);
  BITS8(0x3c416).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca204 @ 0x000ca204
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b4(void)
{
  IO8(0x3c3c1) = IO8(0x3c285);
  BITS8(0x3c416).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca222 @ 0x000ca222
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b5(void)
{
  IO8(0x3c3c2) = IO8(0x3c285);
  BITS8(0x3c416).b5 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca240 @ 0x000ca240
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b6(void)
{
  IO8(0x3c3c3) = IO8(0x3c285);
  BITS8(0x3c416).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca25e @ 0x000ca25e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c416_b7(void)
{
  IO8(0x3c3c4) = IO8(0x3c285);
  BITS8(0x3c416).b7 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca27c @ 0x000ca27c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b0(void)
{
  IO8(0x3c3c5) = IO8(0x3c285);
  BITS8(0x3c417).b0 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca29a @ 0x000ca29a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b1(void)
{
  IO8(0x3c3c6) = IO8(0x3c285);
  BITS8(0x3c417).b1 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca2b8 @ 0x000ca2b8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b2(void)
{
  IO8(0x3c449) = IO8(0x3c285) == '\x01';
  BITS8(0x3c417).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca2e2 @ 0x000ca2e2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b3(void)
{
  if (IO8(0x3c285) == '\x01') {
    IO8(0x3c449) = 2;
  }
  else if (IO8(0x3c285) == '\x02') {
    IO8(0x3c449) = 3;
  }
  else {
    IO8(0x3c449) = 0;
  }
  BITS8(0x3c417).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca31c @ 0x000ca31c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b4(void)
{
  if (IO8(0x3c285) == '\x02') {
    IO8(0x3c449) = 4;
  }
  else if (IO8(0x3c285) == '\x01') {
    IO8(0x3c449) = 5;
  }
  else {
    IO8(0x3c449) = 0;
  }
  BITS8(0x3c417).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca356 @ 0x000ca356
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b5(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c44d) = IO8(0x3c285);
    BITS8(0x3c417).b5 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca380 @ 0x000ca380
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b6(void)
{
  IO8(0x3c454) = IO8(0x3c285);
  BITS8(0x3c417).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca39e @ 0x000ca39e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c417_b7(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c458) = IO8(0x3c285);
    BITS8(0x3c417).b7 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca3c8 @ 0x000ca3c8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b0(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c45c) = IO8(0x3c285);
    BITS8(0x3c418).b0 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca3f2 @ 0x000ca3f2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b1(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c460) = IO8(0x3c285);
    BITS8(0x3c418).b1 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca41c @ 0x000ca41c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_stub_slot_fa200_52(void)
{
  return;
}

/* @k10d FUN_000ca41e @ 0x000ca41e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b2(void)
{
  IO8(0x3c476) = IO8(0x3c285);
  BITS8(0x3c418).b2 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca43c @ 0x000ca43c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_stub_slot_fa200_54(void)
{
  return;
}

/* @k10d FUN_000ca43e @ 0x000ca43e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b3(void)
{
  IO8(0x3c479) = IO8(0x3c285);
  BITS8(0x3c418).b3 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca45c @ 0x000ca45c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_stub_slot_fa200_56(void)
{
  return;
}

/* @k10d FUN_000ca45e @ 0x000ca45e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b4(void)
{
  IO8(0x3c47c) = IO8(0x3c285);
  BITS8(0x3c418).b4 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca47c @ 0x000ca47c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b5(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c489) = IO8(0x3c285);
    BITS8(0x3c418).b5 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca4a6 @ 0x000ca4a6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b6(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c48c) = IO8(0x3c285);
    BITS8(0x3c418).b6 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca4d0 @ 0x000ca4d0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c418_b7(void)
{
  IO8(0x3c4a5) = IO8(0x3c285);
  BITS8(0x3c418).b7 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca4ee @ 0x000ca4ee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c419_b0(void)
{
  IO8(0x3c3c7) = IO8(0x3c285);
  BITS8(0x3c419).b0 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca50c @ 0x000ca50c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c419_b1(void)
{
  IO8(0x3c3c8) = IO8(0x3c285);
  BITS8(0x3c419).b1 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000ca52a @ 0x000ca52a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c41a_b2(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c47f) = IO8(0x3c285);
    BITS8(0x3c41a).b2 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca554 @ 0x000ca554
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c41a_b3(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c482) = IO8(0x3c285);
    IO8(0x3c490) = IO8(0x3c286);
    BITS8(0x3c41a).b3 = 1;
    cc_update_camera_state_flags();
  }
  return;
}

/* @k10d FUN_000ca588 @ 0x000ca588
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c41b_b6(void)
{
  ushort uVar1;
  
  uVar1 = CONCAT11(IO8(0x3c285),IO8(0x3c286));
  if (uVar1 == 0x20) {
    IO8(0x3c469) = 6;
    goto LAB_000ca642;
  }
  if (uVar1 < 0x21) {
    if (uVar1 == 4) {
      IO8(0x3c469) = 3;
      goto LAB_000ca642;
    }
    if (uVar1 < 5) {
      if (uVar1 == 1) {
        IO8(0x3c469) = 1;
        goto LAB_000ca642;
      }
      if (uVar1 == 2) {
        IO8(0x3c469) = 2;
        goto LAB_000ca642;
      }
    }
    else {
      if (uVar1 == 8) {
        IO8(0x3c469) = 4;
        goto LAB_000ca642;
      }
      if (uVar1 == 0x10) {
        IO8(0x3c469) = 5;
        goto LAB_000ca642;
      }
    }
  }
  else {
    if (uVar1 == 0x100) {
      IO8(0x3c469) = 9;
      goto LAB_000ca642;
    }
    if (uVar1 < 0x101) {
      if (uVar1 == 0x40) {
        IO8(0x3c469) = 7;
        goto LAB_000ca642;
      }
      if (uVar1 == 0x80) {
        IO8(0x3c469) = 8;
        goto LAB_000ca642;
      }
    }
    else {
      if (uVar1 == 0x200) {
        IO8(0x3c469) = 10;
        goto LAB_000ca642;
      }
      if (uVar1 == 0x400) {
        IO8(0x3c469) = 0xb;
        goto LAB_000ca642;
      }
    }
  }
  IO8(0x3c469) = 6;
LAB_000ca642:
  BITS8(0x3c41b).b6 = 1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c95e6 @ 0x000c95e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_write_3c38f(void)
{
  IO8(0x3c38f) = 0;
  IO8(0x3c2ca) = 0;
  return;
}

/* @k10d FUN_000c96da @ 0x000c96da
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c4dd_b7(void)
{
  IO8(0x3c390) = IO8(0x3c284);
  IO8(0x3c391) = IO8(0x3c285);
  IO8(0x3c392) = IO8(0x3c286);
  IO8(0x3c393) = IO8(0x3c287);
  IO8(0x3c394) = IO8(0x3c288);
  if ((IO8(0x3c287) & 0x20) == 0) {
    BITS8(0x3c4dd).b7 = 0;
  }
  else {
    BITS8(0x3c4dd).b7 = 1;
  }
  return;
}

/* @k10d FUN_000c9722 @ 0x000c9722
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c4dd_b2(void)
{
  IO8(0x3c395) = IO8(0x3c284);
  IO8(0x3c396) = IO8(0x3c285);
  if ((IO8(0x3c285) & 0x40) != 0) {
    BITS8(0x3c4dd).b2 = 1;
  }
  return;
}

/* @k10d FUN_000c9748 @ 0x000c9748
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_set_3c410_b0(void)
{
  BITS8(0x3c410).b0 = 1;
  IO8(0x3c398) = IO8(0x3c287);
  IO8(0x3c399) = IO8(0x3c288);
  IO8(0x3c39b) = IO8(0x3c28a);
  return;
}

/* @k10d FUN_000c9772 @ 0x000c9772
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_write_3c39c(void)
{
  IO8(0x3c39c) = IO8(0x3c284);
  IO8(0x3c39d) = IO8(0x3c285);
  IO8(0x3c39e) = IO8(0x3c286);
  IO8(0x3c39f) = IO8(0x3c287);
  IO8(0x3c3a0) = IO8(0x3c288);
  return;
}

/* @k10d FUN_000c97a8 @ 0x000c97a8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_copy_3c284_block_set_3c412_bits(void)
{
  byte bVar1;
  byte bVar2;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    bVar2 = 0x40;
  }
  else {
    bVar2 = 0x48;
  }
  IO8(0x3c3a2) = IO8(0x3c284);
  bVar1 = IO8(0x3c412) | 1;
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c442) = IO8(0x3c285);
    bVar1 = IO8(0x3c412) | 3;
  }
  IO8(0x3c412) = bVar1;
  IO8(0x3c486) = IO8(0x3c286);
  IO8(0x3c46e) = IO8(0x3c287);
  IO8(0x3c48f) = IO8(0x3c288);
  IO8(0x3c46c) = IO8(0x3c289);
  IO8(0x3c3a3) = IO8(0x3c28a);
  IO8(0x3c3a4) = IO8(0x3c28b);
  IO8(0x3c412) = IO8(0x3c412) | 0xfc;
  IO8(0x3c3a5) = IO8(0x3c28c);
  IO8(0x3c3a6) = IO8(0x3c28d);
  IO8(0x3c3a7) = IO8(0x3c28e);
  IO8(0x3c3a8) = IO8(0x3c28f);
  IO8(0x3c3a9) = IO8(0x3c290);
  IO8(0x3c3aa) = IO8(0x3c291);
  IO8(0x3c3ab) = IO8(0x3c292);
  IO8(0x3c3ac) = IO8(0x3c293);
  IO8(0x3c413) = 0xff;
  IO8(0x3c3ad) = IO8(0x3c294);
  IO8(0x3c3ae) = IO8(0x3c295);
  if (IO8(0x3c286) == 0xff) {
    IO8(0x3c485) = IO8(0x3c294);
    BITS8(0x3c410).b6 = 1;
    BITS8(0x3c4db).b4 = 1;
  }
  else {
    if (IO8(0x3c286) < 0x20) {
      IO8(0x3c485) = 0x20;
    }
    else {
      IO8(0x3c485) = IO8(0x3c286);
    }
    if (bVar2 < IO8(0x3c485)) {
      IO8(0x3c485) = bVar2;
    }
    BITS8(0x3c410).b6 = 0;
    BITS8(0x3c4db).b4 = 0;
  }
  IO8(0x3c3af) = IO8(0x3c296);
  IO8(0x3c3b0) = IO8(0x3c297);
  IO8(0x3c3b1) = IO8(0x3c298);
  IO8(0x3c3b2) = IO8(0x3c299);
  IO8(0x3c3b3) = IO8(0x3c29a);
  IO8(0x3c3b4) = IO8(0x3c29b);
  IO8(0x3c414) = 0xff;
  IO8(0x3c3b5) = IO8(0x3c29c);
  IO8(0x3c3b6) = IO8(0x3c29d);
  IO8(0x3c3b7) = IO8(0x3c29e);
  IO8(0x3c3b8) = IO8(0x3c29f);
  IO8(0x3c3b9) = IO8(0x3c2a0);
  IO8(0x3c3ba) = IO8(0x3c2a1);
  IO8(0x3c3bb) = IO8(0x3c2a2);
  IO8(0x3c4a4) = IO8(0x3c2a2);
  IO8(0x3c3bc) = IO8(0x3c2a3);
  IO8(0x3c415) = 0xff;
  IO8(0x3c3bd) = IO8(0x3c2a4);
  IO8(0x3c3be) = IO8(0x3c2a5);
  IO8(0x3c3c0) = IO8(0x3c2a6);
  IO8(0x3c3bf) = IO8(0x3c2a7);
  IO8(0x3c3c1) = IO8(0x3c2a8);
  IO8(0x3c3c2) = IO8(0x3c2a9);
  IO8(0x3c3c3) = IO8(0x3c2aa);
  IO8(0x3c3c4) = IO8(0x3c2ab);
  IO8(0x3c416) = 0xff;
  IO8(0x3c3c5) = IO8(0x3c2ac);
  IO8(0x3c3c6) = IO8(0x3c2ad);
  if (IO8(0x3c2ae) == '\x01') {
    IO8(0x3c449) = 1;
    IO8(0x3c417) = IO8(0x3c417) | 5;
  }
  else if (IO8(0x3c2af) == '\x01') {
    IO8(0x3c449) = 2;
    IO8(0x3c417) = IO8(0x3c417) | 9;
  }
  else if (IO8(0x3c2af) == '\x02') {
    IO8(0x3c449) = 3;
    IO8(0x3c417) = IO8(0x3c417) | 9;
  }
  else if (IO8(0x3c2b0) == '\x01') {
    IO8(0x3c449) = 5;
    IO8(0x3c417) = IO8(0x3c417) | 0x11;
  }
  else if (IO8(0x3c2b0) == '\x02') {
    IO8(0x3c449) = 4;
    IO8(0x3c417) = IO8(0x3c417) | 0x11;
  }
  else {
    IO8(0x3c449) = 0;
    IO8(0x3c417) = IO8(0x3c417) | 5;
  }
  if (IO8(0x3c2b1) != 0xff) {
    IO8(0x3c44d) = IO8(0x3c2b1);
    BITS8(0x3c417).b5 = 1;
  }
  IO8(0x3c454) = IO8(0x3c2b2);
  bVar2 = IO8(0x3c417) | 0x40;
  if (IO8(0x3c2b3) != 0xff) {
    IO8(0x3c458) = IO8(0x3c2b3);
    bVar2 = IO8(0x3c417) | 0xc0;
  }
  IO8(0x3c417) = bVar2;
  if (IO8(0x3c2b4) != 0xff) {
    IO8(0x3c45c) = IO8(0x3c2b4);
    BITS8(0x3c418).b0 = 1;
  }
  if (IO8(0x3c2b5) != 0xff) {
    IO8(0x3c460) = IO8(0x3c2b5);
    BITS8(0x3c418).b1 = 1;
  }
  IO8(0x3c476) = IO8(0x3c2b7);
  IO8(0x3c479) = IO8(0x3c2b9);
  IO8(0x3c47c) = IO8(0x3c2bb);
  bVar2 = IO8(0x3c418) | 0x1c;
  if (IO8(0x3c2bc) != 0xff) {
    IO8(0x3c489) = IO8(0x3c2bc);
    bVar2 = IO8(0x3c418) | 0x3c;
  }
  IO8(0x3c418) = bVar2;
  if (IO8(0x3c2bd) != 0xff) {
    IO8(0x3c48c) = IO8(0x3c2bd);
    BITS8(0x3c418).b6 = 1;
  }
  IO8(0x3c4a5) = IO8(0x3c2be);
  BITS8(0x3c418).b7 = 1;
  IO8(0x3c3c7) = IO8(0x3c2bf);
  IO8(0x3c3c8) = IO8(0x3c2c0);
  IO8(0x3c419) = IO8(0x3c419) | 3;
  IO8(0x3c410) = IO8(0x3c410) | 0x82;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9bb8 @ 0x000c9bb8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_check_3c284_and_3c285_set_b1(void)
{
  byte bVar1;
  
  if (IO8(0x3c284) != 0xff) {
    IO8(0x3c442) = IO8(0x3c284);
    BITS8(0x3c412).b1 = 1;
  }
  if (IO8(0x3c285) == 0xff) {
    if (IO8(0x3c47f) == '\0') {
      IO8(0x3c47f) = '|';
      BITS8(0x3c41a).b2 = 1;
    }
  }
  else {
    IO8(0x3c47f) = IO8(0x3c285);
    BITS8(0x3c41a).b2 = 1;
  }
  if (IO8(0x3c286) == 0xff) {
    if (IO8(0x3c482) == '\0') {
      IO8(0x3c482) = 't';
      BITS8(0x3c41a).b3 = 1;
    }
  }
  else {
    IO8(0x3c482) = IO8(0x3c286);
    IO8(0x3c490) = IO8(0x3c287);
    BITS8(0x3c41a).b3 = 1;
  }
  if (IO8(0x3c288) != 0xff) {
    IO8(0x3c48c) = IO8(0x3c288);
    BITS8(0x3c418).b6 = 1;
  }
  if (IO8(0x3c289) != 0xff) {
    IO8(0x3c489) = IO8(0x3c289);
    BITS8(0x3c418).b5 = 1;
  }
  if (IO8(0x3c28a) != 0xff) {
    IO8(0x3c44d) = IO8(0x3c28a);
    BITS8(0x3c417).b5 = 1;
  }
  IO8(0x3c454) = IO8(0x3c28b);
  bVar1 = IO8(0x3c417) | 0x40;
  if (IO8(0x3c28c) != 0xff) {
    IO8(0x3c458) = IO8(0x3c28c);
    bVar1 = IO8(0x3c417) | 0xc0;
  }
  IO8(0x3c417) = bVar1;
  cc_update_camera_state_flags();
  return;
}

/* @k10d FUN_000c9ca4 @ 0x000c9ca4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_stub_slot_fb90c_7(void)
{
  return;
}

/* @k10d FUN_000c9d28 @ 0x000c9d28
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void rx_subcmd_read_3c284(void)
{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c284);
  if (0x14 < uVar1) {
    uVar1 = 0x15;
  }
  (*(code *)TBL_000fa2f8[uVar1])();
  return;
}
