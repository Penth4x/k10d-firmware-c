/* @k10d compute_state_word_and_lookup_values @ 0x000cf204
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Derives a 16-bit state word from global flags and populates associated lookup-table
 *   values.
 * summary:
 *   The function reads multiple global flag bytes to compute a 16-bit value stored in
 *   DAT_0003cf0e. It uses the low byte of this value as an index into a table at 0xfaf00 to
 *   populate DAT_0003cf0c and DAT_0003cf0d. It also computes additional values stored in
 *   _DAT_0003cf04 and _DAT_0003cfa0/_DAT_0003cfa4 using tables at 0xfafa8 and 0xfaf18,
 *   masked by _DAT_0003f2bc. Finally, it calls mask_value_by_flag_table with the low byte
 *   of the state word and update_status_flags_000cf38e.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_state_word_and_lookup_values(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = 0;
  uVar3 = 0;
  if ((IO8(0x3f282) & 0x80) == 0) {
    bVar1 = IO8(0x3f2ad);
    if (IO8(0x3f2ad) == 0) {
      bVar1 = IO8(0x3c467);
    }
    uVar2 = (uint)bVar1;
    if (((((IO8(0x3f286) & 0x20) == 0) || ((IO8(0x3c4dd) & 1) != 0)) || ((IO8(0x3cbef) & 0x20) != 0)
        ) || ((((IO8(0x3c127) & 8) != 0 &&
               (((((IO8(0x3c127) & 0x10) == 0 && ((IO8(0x3c127) & 0x40) == 0)) &&
                 ((IO8(0x3c127) & 0x80) == 0)) || ((IO8(0x3c114) & 1) != 0)))) &&
              (((IO8(0x3f282) & 4) == 0 || (IO8(0x3ce2f) != '\x06')))))) {
      if ((IO8(0x3ce07) & 8) == 0) {
        if (uVar2 == 0) {
          if (((IO8(0x3f287) & 2) != 0) && (((IO8(0x3cb80) & 1) != 0 || (IO8(0x3ce2f) != '\0')))) {
            uVar2 = 0x8000;
            uVar3 = 2;
          }
        }
        else if (((IO8(0x3f287) & 1) == 0) &&
                (((IO8(0x3c3b1) != '\x01' || ((IO8(0x3f286) & 0x10) == 0)) &&
                 ((IO8(0x3cbef) & 0x20) == 0)))) {
          uVar3 = 0;
        }
        else {
          uVar3 = 1;
        }
      }
      else {
        uVar2 = uVar2 | 0x8000;
      }
    }
    else {
      uVar2 = 6;
    }
  }
  IO8(0x3cf0e) = (undefined1)uVar2;
  uVar4 = uVar2 & 0xff;
  IO8(0x3cf0c) = ((uint8_t *)&DAT_000faf00)[uVar4 * 2];
  IO8(0x3cf0d) = ((uint8_t *)&DAT_000faf01)[uVar4 * 2];
  if ((short)uVar2 < 0) {
    uVar4 = IO8(0x3cbef) & 0xf;
  }
  IO32(0x3cf04) = *(uint *)(((uint8_t *)&DAT_000faf18) + uVar4 * 0xc + uVar3 * 4) & IO32(0x3f2bc);
  if (1 < uVar3) {
    uVar3 = 1;
  }
  IO32(0x3cfa4) =
       (IO32(0x3f2bc) & 0xfff80000 | (IO32(0x3f2bc) & 0xfff8) << 3) &
       *(uint *)(uVar3 * 4 + uVar4 * 8 + 0xfafa8);
  IO32(0x3cfa4) =
       (IO32(0x3cf04) & 0xfff80000 | (IO32(0x3cf04) & 0xfff8) << 3 | IO32(0x3cfa4)) & IO32(0x3cfa4);
  IO32(0x3cfa0) = IO32(0x3cfa4) & *(uint *)(uVar4 * 8 + 0xfafa8);
  mask_value_by_flag_table(uVar2 & 0xff);
  update_status_flags_000cf38e();
  return;
}
