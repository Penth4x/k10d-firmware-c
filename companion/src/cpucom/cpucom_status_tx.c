/* cpucom_status_tx.c - Companion CPUCOM Status TX Builders (TBL_000fb50c)
 * Consolidated from 32 handlers (slots 0x40..0x5a ASCII @..Z, 0xc0..0xd6 status TX).
 * Names cross-referenced against main-CPU cpu/src/cpucom/ parsers.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "cpucom_companion.h"

/* @k10d FUN_000f0626 @ 0x000f0626
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_40_check_3c020_b0(void)
{
  byte bVar1;
  
  if ((BITS8(0x3c020).b0 == 0)) {
    if ((BITS8(0x3c020).b2 == 0)) {
      if ((BITS8(0x3c020).b3 == 0)) {
        if ((BITS8(0x3c020).b4 == 0)) {
          if ((BITS8(0x3c020).b5 == 0)) {
            if ((BITS8(0x3c020).b6 == 0)) {
              if ((BITS8(0x3c020).b7 != 0)) {
                IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 6;
              }
            }
            else {
              IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 5;
            }
          }
          else {
            IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 4;
          }
        }
        else {
          IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 3;
        }
      }
      else {
        IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 2;
      }
    }
    else {
      IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 1;
    }
  }
  else {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0;
  }
  if ((IO8(0x3c447) == '\x02') && ((BITS8(0x3c023).b0 != 0))) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 0xd;
  }
  if ((BITS8(0x3c021).b4 != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 0xe;
  }
  if ((BITS8(0x3c1eb).b5 != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 7;
  }
  if ((BITS8(0x3c02b).b4 != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 8;
  }
  if ((BITS8(0x3c193).b7 == 0)) {
    BITS8(0x3c06c).b4 = 0;
  }
  else {
    BITS8(0x3c06c).b4 = 1;
  }
  if ((BITS8(0x3ce00).b6 == 0)) {
    BITS8(0x3c06c).b5 = 0;
  }
  else {
    BITS8(0x3c06c).b5 = 1;
  }
  BITS8(0x3c06c).b6 = 0;
  bVar1 = IO8(0xb);
  if ((bVar1 & 4) != 0) {
    BITS8(0x3c06c).b6 = 1;
  }
  BITS8(0x3c06c).b7 = 0;
  if ((BITS8(0x3c022).b0 != 0)) {
    BITS8(0x3c06c).b7 = 1;
  }
  BITS8(0x3c06d).b0 = 0;
  if ((BITS8(0x3c000).b3 == 0)) {
    BITS8(0x3c06d).b0 = 1;
  }
  if ((BITS8(0x3c02f).b0 == 0)) {
    BITS8(0x3c06d).b1 = 0;
  }
  else {
    BITS8(0x3c06d).b1 = 1;
  }
  BITS8(0x3c06d).b2 = 0;
  if (((BITS8(0x3c07e).b6 != 0)) || ((BITS8(0x3c07f).b4 != 0))) {
    BITS8(0x3c06d).b2 = 1;
  }
  if ((BITS8(0x3c05d).b4 == 0)) {
    BITS8(0x3c06d).b3 = 0;
  }
  else {
    BITS8(0x3c06d).b3 = 1;
  }
  if ((BITS8(0x3c038).b5 == 0)) {
    BITS8(0x3c06d).b4 = 0;
  }
  else {
    BITS8(0x3c06d).b4 = 1;
  }
  if ((BITS8(0x3f55e).b4 == 0)) {
    BITS8(0x3c06d).b5 = 0;
  }
  else {
    BITS8(0x3c06d).b5 = 1;
  }
  BITS8(0x3c06e).b3 = 0;
  if ((BITS8(0x3c330).b1 != 0)) {
    BITS8(0x3c06e).b3 = 1;
  }
  if ((BITS8(0x3c022).b4 == 0)) {
    BITS8(0x3c06e).b4 = 0;
  }
  else {
    BITS8(0x3c06e).b4 = 1;
  }
  if ((BITS8(0x3c021).b1 == 0)) {
    BITS8(0x3c06e).b5 = 0;
  }
  else {
    BITS8(0x3c06e).b5 = 1;
  }
  BITS8(0x3c06e).b7 = 0;
  if ((BITS8(0x3c330).b4 != 0)) {
    BITS8(0x3c06e).b7 = 1;
  }
  IO8(0x3c2ca) = IO8(0x3c06c);
  IO8(0x3c2cb) = IO8(0x3c06d);
  IO8(0x3c2cc) = IO8(0x3c06e);
  IO8(0x3c2cd) = IO8(0x3c395);
  return;
}

/* @k10d FUN_000f0802 @ 0x000f0802
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_c4_check_3c022_b6(void)
{
  if ((BITS8(0x3c022).b6 != 0)) {
    BITS8(0x3c066).b2 = 0;
  }
  if ((BITS8(0x3c330).b1 != 0)) {
    BITS8(0x3c066).b3 = 0;
  }
  IO8(0x3c2ca) = IO8(0x3c030);
  IO8(0x3c2cb) = IO8(0x3c080) & 0xf | IO8(0x3c4a3) << 4;
  IO8(0x3c2cc) = IO8(0x3c000);
  IO8(0x3c2cd) = IO8(0x3c035);
  IO8(0x3c2ce) = IO8(0x3c036);
  IO8(0x3c2cf) = IO8(0x3c037);
  IO8(0x3c2d0) = IO8(0x3c003) & 0xf0 | (byte)(((IO8(0x3c066) & 0xf) >> 3) << 2) |
                 (byte)(((IO8(0x3c066) & 7) >> 2) << 1) | IO8(0x3c129) & 1;
  IO8(0x3c2d1) = IO8(0x3c070);
  IO8(0x3c2d2) = IO8(0x3c071);
  return;
}

/* @k10d FUN_000f08be @ 0x000f08be
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_42_copy_3c370_23b(void)
{
  IO8(0x3c2ca) = IO8(0x3c370);
  IO8(0x3c2cb) = IO8(0x3c371);
  IO8(0x3c2cc) = IO8(0x3c372);
  IO8(0x3c2cd) = IO8(0x3c373);
  IO16(0x3c2ce) = IO16(0x3c374);
  IO8(0x3c2d0) = IO8(0x3c483);
  IO8(0x3c2d1) = IO8(0x3c376);
  IO8(0x3c2d2) = IO8(0x3c452);
  IO8(0x3c2d3) = IO8(0x3c377);
  IO8(0x3c2d4) = IO8(0x3c378);
  IO8(0x3c2d5) = 0;
  IO8(0x3c2d6) = 0;
  IO8(0x3c2d7) = IO8(0x3c379);
  IO8(0x3c2d8) = IO8(0x3c37a);
  IO8(0x3c2d9) = IO8(0x3c37b);
  IO8(0x3c2da) = IO8(0x3c37c);
  IO8(0x3c2db) = IO8(0x3c37d);
  IO8(0x3c2dc) = IO8(0x3c47d);
  IO8(0x3c2dd) = IO8(0x3c480);
  IO8(0x3c2de) = IO8(0x3c487);
  IO8(0x3c2df) = IO8(0x3c48a);
  IO8(0x3c2e0) = IO8(0x3c37e);
  return;
}

/* @k10d FUN_000f0998 @ 0x000f0998
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_43_check_3c02b_b4(void)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if ((BITS8(0x3c02b).b4 == 0)) {
    uVar3 = 8;
    uVar2 = 0;
    do {
      uVar3 = uVar3 - 1 & 0xffff;
      iVar1 = uVar3 * 2;
      uVar2 = (uVar2 + ((uint)*(ushort *)(iVar1 + 0x3c720) - (uint)*(ushort *)(iVar1 + 0x3c700)) &
              0xffff) + ((uint)*(ushort *)(iVar1 + 0x3c730) - (uint)*(ushort *)(iVar1 + 0x3c710)) &
              0xffff;
    } while (uVar3 != 0);
    IO16(0x3c07c) = (ushort)(uVar2 >> 4);
    BITS8(0x3c383).b5 = 0;
    if (8 < IO16(0x3c07c)) {
      BITS8(0x3c383).b5 = 1;
    }
  }
  IO8(0x3c2ca) = IO8(0x3c564);
  IO8(0x3c2cb) = IO8(0x3c565);
  IO8(0x3c2cc) = IO8(0x3c566);
  IO8(0x3c2cd) = IO8(0x3c37f);
  IO8(0x3c2ce) = IO8(0x3c380);
  IO8(0x3c2cf) = IO8(0x3c381);
  IO8(0x3c2d0) = IO8(0x3c382);
  IO8(0x3c2d1) = IO8(0x3c383);
  IO8(0x3c2d2) = IO8(0x3c579);
  IO8(0x3c2d3) = IO8(0x3c575);
  IO8(0x3c2d4) = IO8(0x3c576);
  IO8(0x3c2d5) = IO8(0x3c577);
  IO8(0x3c2d6) = IO8(0x3c384);
  IO8(0x3c2d7) = IO8(0x3c385);
  IO8(0x3c2d8) = IO8(0x3c48d);
  IO8(0x3c2d9) = IO8(0x3c386);
  return;
}

/* @k10d FUN_000f0a9a @ 0x000f0a9a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_44_write_3c2d0(void)
{
  IO16(0x3c2ca) = IO16(0x3ce82);
  IO16(0x3ce84) = IO16(0x3ce86);
  IO16(0x3c2cc) = IO16(0x3ce86);
  IO16(0x3c2ce) = IO16(0x3cbf0);
  IO8(0x3c2d0) = IO8(0x3ce8c);
  IO8(0x3c2d1) = IO8(0x3ce8d);
  IO8(0x3c2d2) = IO8(0x3cb80);
  IO8(0x3c2d3) = IO8(0x3cb9b);
  IO8(0x3c2d4) = IO8(0x3cbd4);
  IO8(0x3c2d5) = IO8(0x3cc6e);
  return;
}

/* @k10d FUN_000f0b06 @ 0x000f0b06
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_50_build_6b_from_flags(void)
{
  IO8(0x3c2ca) = (byte)(((IO8(0x3c1ec) & 0x1f) >> 4) << 7) | IO8(0x3c060) & 0xf;
  IO8(0x3c2cb) = IO8(0x3c065) & 0xf | IO8(0x3c064) << 4;
  IO8(0x3c2cc) = IO8(0x3c076);
  IO8(0x3c2cd) = IO8(0x3c062);
  IO8(0x3c2ce) = IO8(0x3c077);
  IO8(0x3c2cf) = IO8(0x3c063);
  return;
}

/* @k10d FUN_000f0b68 @ 0x000f0b68
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_46_copy_3c388_16b(void)
{
  IO8(0x3c2ca) = IO8(0x3c388);
  IO8(0x3c2cb) = IO8(0x3c389);
  IO16(0x3c2cc) = IO16(0x3c38a);
  IO8(0x3c2ce) = IO8(0x3c129);
  IO8(0x3c2cf) = IO8(0x3c102);
  IO8(0x3c2d0) = IO8(0x3c108);
  IO8(0x3c2d1) = IO8(0x3c109);
  IO8(0x3c2d2) = IO8(0x3c10d);
  IO8(0x3c2d3) = IO8(0x3c118);
  IO8(0x3c2d4) = IO8(0x3c11e);
  return;
}

/* @k10d FUN_000f0bd2 @ 0x000f0bd2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_47_copy_3c38c_9b(void)
{
  IO8(0x3c2ca) = IO8(0x3c38c);
  IO8(0x3c2cb) = IO8(0x3c38d);
  IO8(0x3c2cc) = IO8(0x3c38e);
  IO8(0x3c2cd) = (signed char)IO16(0x3c6f0);
  IO16(0x3c2ce) = IO16(0x3c56c);
  IO16(0x3c2d0) = IO16(0x3c56e);
  IO8(0x3c2d2) = IO8(0x3c189);
  IO8(0x3c2d3) = IO8(0x3c18a);
  IO8(0x3c2d4) = IO8(0x3c191);
  return;
}

/* @k10d FUN_000f0c36 @ 0x000f0c36
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_c5_copy_3c388_80b(void)
{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0x20;
  uVar1 = 0x20;
  IO8(0x3c2ca) = IO8(0x3c388);
  IO8(0x3c2cb) = IO8(0x3c389);
  IO16(0x3c2cc) = IO16(0x3c38a);
  IO8(0x3c2ce) = IO8(0x3c129);
  do {
    uVar2 = uVar2 - 1 & 0xffff;
    (&DAT_0003c2cf)[uVar2] = (&DAT_0003c100)[uVar2];
  } while (uVar2 != 0);
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    *(undefined1 *)(uVar1 + 0x3c2ef) = (&DAT_0003c140)[uVar1];
  } while (uVar1 != 0);
  return;
}

/* @k10d FUN_000f0c94 @ 0x000f0c94
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_c6_copy_3c38c_31b(void)
{
  uint uVar1;
  
  uVar1 = 0x13;
  IO8(0x3c2ca) = IO8(0x3c38c);
  IO8(0x3c2cb) = IO8(0x3c38d);
  IO8(0x3c2cc) = IO8(0x3c38e);
  IO8(0x3c2cd) = (undefined1)IO16(0x3c6f0);
  IO16(0x3c2ce) = IO16(0x3c56c);
  IO16(0x3c2d0) = IO16(0x3c56e);
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2d2)[uVar1] = (&DAT_0003c180)[uVar1];
  } while (uVar1 != 0);
  return;
}

/* @k10d FUN_000f0cf2 @ 0x000f0cf2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_4a_copy_3c550_16b(void)
{
  uint uVar1;
  
  uVar1 = 0x10;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)(uVar1 + 0x3c550);
  } while (uVar1 != 0);
  return;
}

/* @k10d FUN_000f0d0a @ 0x000f0d0a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_4b_copy_3c6c0_16b(void)
{
  uint uVar1;
  
  uVar1 = 0x10;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)(uVar1 + 0x3c6c0);
  } while (uVar1 != 0);
  return;
}

/* @k10d FUN_000f0d22 @ 0x000f0d22
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_4c_copy_3c6d0_16b(void)
{
  uint uVar1;
  
  uVar1 = 0x10;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)(uVar1 + 0x3c6d0);
  } while (uVar1 != 0);
  return;
}

/* @k10d FUN_000f0d3a @ 0x000f0d3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_4d_build_8_word_deltas(void)
{
  int iVar1;
  uint uVar2;
  
  uVar2 = 8;
  do {
    uVar2 = uVar2 - 1 & 0xffff;
    iVar1 = uVar2 * 2;
    IO16(0x3c2ca + uVar2 * 4) =
         *(short *)(iVar1 + 0x3c720) - *(short *)(iVar1 + 0x3c700);
    IO16(0x3c2ca + (iVar1 + 1) * 2) =
         *(short *)(iVar1 + 0x3c730) - *(short *)(iVar1 + 0x3c710);
  } while (uVar2 != 0);
  return;
}

/* @k10d FUN_000f0d7a @ 0x000f0d7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_4e_write_3c2d1(void)
{
  uint uVar1;
  
  uVar1 = 8;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)((int)&DAT_000ffbf8 + uVar1);
  } while (uVar1 != 0);
  IO8(0x3c2d1) = IO8(0x3c018) & 0xf;
  return;
}

/* @k10d FUN_000f0da2 @ 0x000f0da2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_52_copy_3f3ec_2w(void)
{
  IO16(0x3c2ca) = IO16(0x3f3ec);
  IO16(0x3c2cc) = IO16(0x3f3ee);
  return;
}

/* @k10d FUN_000f0dba @ 0x000f0dba
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_53_call_clamped_offset(void)
{
  IO8(0x3c2ca) = sm_compute_clamped_offset_value_1();
  return;
}

/* @k10d FUN_000f0de8 @ 0x000f0de8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_55_copy_3f3fc_1b(void)
{
  IO8(0x3c2ca) = IO8(0x3f3fc);
  return;
}

/* @k10d FUN_000f0df6 @ 0x000f0df6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_56_copy_3f24c_2w(void)
{
  IO16(0x3c2ca) = IO16(0x3f24c);
  IO16(0x3c2cc) = sm_compute_signed_offset_value();
  return;
}

/* @k10d FUN_000f0e18 @ 0x000f0e18
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_57_copy_3f1be_1w(void)
{
  IO16(0x3c2ca) = IO16(0x3f1be);
  return;
}

/* @k10d FUN_000f0e28 @ 0x000f0e28
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_58_build_2b_zero_pad(void)
{
  IO8(0x3c2ca) = IO8(0x3c075);
  IO8(0x3c2cb) = IO8(0x3c081);
  IO8(0x3c2cc) = 0;
  IO8(0x3c2cd) = 0;
  IO8(0x3c2ce) = 0;
  return;
}

/* @k10d FUN_000f0e52 @ 0x000f0e52
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_59_check_3c037_b2(void)
{
  afs_update_status_byte_from_flags();
  IO8(0x3f569) = (BITS8(0x3c037).b2 == 0);
  IO8(0x3c2ca) = IO8(0x3f568);
  IO8(0x3c2cb) = IO8(0x3f569);
  IO8(0x3c2cc) = IO8(0x3f56a);
  IO8(0x3c2cd) = IO8(0x3f56b);
  return;
}

/* @k10d FUN_000f0e9e @ 0x000f0e9e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_5a_check_3c126_b5(void)
{
  IO8(0x3c2ca) = 0;
  IO8(0x3c2cb) = 0;
  IO8(0x3c2cc) = 0;
  IO8(0x3c2cd) = 0;
  IO8(0x3c2ce) = 0;
  IO8(0x3c2cf) = 0;
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    poll_input_and_fill_buffer(0x82,0x21,(volatile void *)&DAT_0003c160,6);
    IO8(0x3c2ca) = IO8(0x3c160);
    IO8(0x3c2cb) = IO8(0x3c161);
    IO8(0x3c2cc) = IO8(0x3c162);
    IO8(0x3c2cd) = IO8(0x3c163);
    IO8(0x3c2ce) = IO8(0x3c164) & 3;
    IO8(0x3c2cf) = IO8(0x3c165);
  }
  return;
}

/* @k10d FUN_000f0f2c @ 0x000f0f2c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_c0_copy_09c_16b(void)
{
  uint uVar1;
  
  uVar1 = 0x10;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)(uVar1 + 0x9c);
  } while (uVar1 != 0);
  return;
}

/* @k10d FUN_000f0f44 @ 0x000f0f44
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_c7_write_3c2ea(void)
{
  cc_copy_16_halfwords_from_0x3c500();
  IO8(0x3c2ea) = (signed char)((int)(uint)IO16(0x3c056) >> 2);
  IO8(0x3c2eb) = 0;
  return;
}

/* @k10d FUN_000f1404 @ 0x000f1404
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d0_copy_3c814_5w(void)
{
  IO16(0x3c2ca) = IO16(0x3c814);
  IO16(0x3c2cc) = IO16(0x3c816);
  IO16(0x3c2ce) = IO16(0x3c818);
  IO16(0x3c2d0) = IO16(0x3c810);
  IO16(0x3c2d2) = IO16(0x3c812);
  return;
}

/* @k10d FUN_000f1444 @ 0x000f1444
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d1_build_6_be_short_pairs(void)
{
  cc_write_big_endian_short_pair(IO32(0x3c820),(int)&DAT_0003c2ca,0);
  cc_write_big_endian_short_pair(IO32(0x3c824),(int)&DAT_0003c2ca,2);
  cc_write_big_endian_short_pair(IO32(0x3c844),(int)&DAT_0003c2ca,4);
  cc_write_big_endian_short_pair(IO32(0x3c84c),(int)&DAT_0003c2ca,6);
  cc_write_big_endian_short_pair(IO32(0x3c840),(int)&DAT_0003c2ca,8);
  cc_write_big_endian_short_pair(IO32(0x3c848),(int)&DAT_0003c2ca,10);
  return;
}

/* @k10d FUN_000f149a @ 0x000f149a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d2_copy_3c828_2w(void)
{
  cc_write_big_endian_short_pair(IO32(0x3c828),(int)&DAT_0003c2ca,0);
  cc_write_big_endian_short_pair(IO32(0x3c82c),(int)&DAT_0003c2ca,2);
  return;
}

/* @k10d FUN_000f14c0 @ 0x000f14c0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d3_build_7_be_short_pairs(void)
{
  cc_write_big_endian_short_pair(IO32(0x3c830),(int)&DAT_0003c2ca,0);
  cc_write_big_endian_short_pair(IO32(0x3c834),(int)&DAT_0003c2ca,2);
  cc_write_big_endian_short_pair(IO32(0x3c880),(int)&DAT_0003c2ca,4);
  cc_write_big_endian_short_pair(IO32(0x3c854),(int)&DAT_0003c2ca,6);
  cc_write_big_endian_short_pair(IO32(0x3c85c),(int)&DAT_0003c2ca,8);
  cc_write_big_endian_short_pair(IO32(0x3c850),(int)&DAT_0003c2ca,10);
  cc_write_big_endian_short_pair(IO32(0x3c858),(int)&DAT_0003c2ca,0xc);
  return;
}

/* @k10d FUN_000f1522 @ 0x000f1522
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d4_copy_3c860_2w(void)
{
  cc_write_big_endian_short_pair(IO32(0x3c860),(int)&DAT_0003c2ca,0);
  cc_write_big_endian_short_pair(IO32(0x3c864),(int)&DAT_0003c2ca,2);
  return;
}

/* @k10d FUN_000f1548 @ 0x000f1548
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d5_copy_3c8a0_1w(void)
{
  IO16(0x3c2ca) = IO16(0x3c8a0);
  return;
}

/* @k10d FUN_000f1556 @ 0x000f1556
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * consumer: none (factual action)
 * @end */
void cpucom_tx_d6_copy_3c8a2_1w(void)
{
  IO16(0x3c2ca) = IO16(0x3c8a2);
  return;
}


/* W1-S4: Appended 15 status TX handlers (0x0F0xxx..0x0F1xxx) */
/* @k10d FUN_000f0f66 @ 0x000f0f66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write_3c072(void)
{
  IO8(0x3c072) = IO8(0x3c284);
  IO8(0x3c073) = IO8(0x3c285);
  IO8(0x3c074) = IO8(0x3c286);
  IO8(0x3c075) = IO8(0x3c287);
  cc_copy_bytes_and_update_flag();
  IO8(0x3c081) = 0;
  return;
}

/* @k10d FUN_000f1564 @ 0x000f1564
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write16_3c81a(void)
{
  IO16(0x3c81a) = IO16(0x3c284);
  IO16(0x3c81c) = IO16(0x3c286);
  IO16(0x3c81e) = IO16(0x3c288);
  return;
}

/* @k10d FUN_000f1586 @ 0x000f1586
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write_3c284(void)
{
  if (IO8(0x3c284) == '\0') {
    IO8(0x3f388) = IO8(0x3c285);
    IO8(0x3f38a) = IO8(0x3c286);
    IO8(0x3f38c) = IO8(0x3c287);
  }
  if (IO8(0x3c284) == '\x01') {
    IO8(0x3f389) = IO8(0x3c285);
    IO8(0x3f38b) = IO8(0x3c286);
    IO8(0x3f38d) = IO8(0x3c287);
  }
  return;
}

/* @k10d FUN_000f15d4 @ 0x000f15d4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write16_3c8c0(void)
{
  IO16(0x3c8c0) = IO16(0x3c284);
  return;
}

/* @k10d FUN_000f15e2 @ 0x000f15e2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_copy_3c284_pair_to_3c8c2(void)
{
  IO16(0x3c8c2) = IO16(0x3c284);
  IO16(0x3c8c4) = IO16(0x3c286);
  return;
}

/* @k10d FUN_000f15fa @ 0x000f15fa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_copy_3c284_triple_to_3c8c2(void)
{
  IO16(0x3c8c2) = IO16(0x3c284);
  IO16(0x3c8c4) = IO16(0x3c286);
  IO16(0x3c8c6) = IO16(0x3c288);
  return;
}

/* @k10d FUN_000f161c @ 0x000f161c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_copy_3c284_seven_to_3f382(void)
{
  IO16(0x3f382) = IO16(0x3c284);
  IO16(0x3f380) = IO16(0x3c286);
  IO16(0x3f386) = IO16(0x3c288);
  IO16(0x3f384) = IO16(0x3c28a);
  IO16(0x3c808) = IO16(0x3c28e);
  IO16(0x3f364) = IO16(0x3c290);
  IO16(0x3f366) = IO16(0x3c292);
  return;
}

/* @k10d FUN_000f1666 @ 0x000f1666
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write_3c8c8(void)
{
  IO8(0x3c8c8) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000f1674 @ 0x000f1674
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write16_3c80a(void)
{
  IO16(0x3c80a) = IO16(0x3c284);
  IO16(0x3f394) = IO16(0x3c288);
  IO16(0x3f392) = IO16(0x3c28a);
  IO16(0x3f390) = IO16(0x3c28c);
  IO16(0x3f39c) = IO16(0x3c28e);
  IO16(0x3f39a) = IO16(0x3c290);
  IO16(0x3f398) = IO16(0x3c292);
  IO16(0x3f396) = IO16(0x3c294);
  IO32(0x3c838) = (uint)IO16(0x3c296);
  IO32(0x3c83c) = (uint)IO16(0x3c298);
  IO16(0x3c810) = IO16(0x3c29a);
  IO16(0x3c812) = IO16(0x3c29c);
  IO32(0x3c844) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,0xf);
  IO32(0x3c84c) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,0x11);
  IO32(0x3c840) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,0x13);
  IO32(0x3c848) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,0x15);
  return;
}

/* @k10d FUN_000f172a @ 0x000f172a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_read_array_to_3c820_block(void)
{
  IO32(0x3c820) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,0);
  IO32(0x3c824) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,2);
  IO32(0x3c860) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,4);
  IO32(0x3c864) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,6);
  IO32(0x3c828) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,8);
  IO32(0x3c82c) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,10);
  IO16(0x3f382) = IO16(0x3c29c);
  IO16(0x3f380) = IO16(0x3c29e);
  IO16(0x3f386) = IO16(0x3c2a0);
  IO16(0x3f384) = IO16(0x3c2a2);
  return;
}

/* @k10d FUN_000f17aa @ 0x000f17aa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write16_3f39e(void)
{
  IO32(0x3c854) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,0);
  IO32(0x3c85c) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,2);
  IO32(0x3c828) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,4);
  IO32(0x3c82c) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,6);
  IO32(0x3c850) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,8);
  IO32(0x3c858) = cc_read_32bit_from_16bit_array((int)&DAT_0003c284,10);
  IO16(0x3f39e) = IO16(0x3c29c);
  return;
}

/* @k10d FUN_000f180c @ 0x000f180c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_copy_3c284_pair_to_3c8aa_plus_4words(void)
{
  IO8(0x3c8aa) = IO8(0x3c284);
  IO8(0x3c8ab) = IO8(0x3c285);
  IO16(0x3f544) = IO16(0x3c286);
  IO16(0x3f546) = IO16(0x3c286);
  IO16(0x3f364) = IO16(0x3c288);
  IO16(0x3f366) = IO16(0x3c28a);
  return;
}

/* @k10d FUN_000f1850 @ 0x000f1850
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_copy_3c284_byte_to_3c8aa(void)
{
  IO8(0x3c8aa) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000f185e @ 0x000f185e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write_3c8ab(void)
{
  IO8(0x3c8ab) = IO8(0x3c284);
  return;
}

/* @k10d FUN_000f186c @ 0x000f186c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void status_tx_write_3f548(void)
{
  IO8(0x3f548) = IO8(0x3c284);
  IO8(0x3f549) = IO8(0x3c285);
  IO8(0x3f54a) = IO8(0x3c286);
  return;
}
