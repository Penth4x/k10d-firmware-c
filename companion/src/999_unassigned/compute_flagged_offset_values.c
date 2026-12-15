/* @k10d compute_flagged_offset_values @ 0x000c2a06
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes integer offsets and character values from configuration bytes and stores them
 *   in global variables.
 * summary:
 *   The function reads multiple bytes from the 0x0003c1xx range and performs arithmetic to
 *   derive values stored in globals 0x0003f580-0x0003f588 and 0x0003c575-0x0003c577. It
 *   conditionally calls set_flag_from_state_byte and compute_char_from_flag_bits based on
 *   bits in DAT_0003c126 and DAT_0003c127. The specific meaning of the computed values is
 *   not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_flagged_offset_values(void)

{
  uint uVar1;
  uint uVar2;
  signed char cVar3;
  uint uVar4;
  int iStack_20;
  uint uStack_1c;
  
  uVar2 = (IO8(0x3c129) & 7) >> 1;
  uStack_1c = 0;
  iStack_20 = 0;
  uVar4 = 0;
  IO8(0x3c582) = IO8(0x3c582) & 0xfc;
  if (((BITS8(0x3c127).b3 == 0)) || (IO8(0x3c440) == '\x11')) {
    IO32(0x3f588) = 0;
    cVar3 = ((uint8_t *)&DAT_000f9b50)[uVar2];
    IO32(0x3f580) = ((IO8(0x3c129) & 0x7f) >> 4) * 4 + (int)(signed char)((uint8_t *)&DAT_000f9b54)[uVar2];
    if (0x30 < (int)IO32(0x3f580)) {
      IO32(0x3f580) = 4;
    }
    uVar2 = IO32(0x3f580) << 1;
    IO32(0x3f584) = uVar2;
  }
  else {
    uVar4 = (IO8(0x3c10b) & 3) * 2;
    uVar2 = IO8(0x3c10d) & 0x7f;
    uStack_1c = IO8(0x3c112) & 0x7f;
    uVar1 = (uint)IO8(0x3c111);
    iStack_20 = (uVar1 & 0x1f) * 2;
    IO32(0x3f580) = uVar2 + uVar4 >> 1;
    cVar3 = (IO8(0x3c109) & 0xf) * '\x04' + '(';
    IO32(0x3f588) = uVar2 + ((IO8(0x3c10c) & 0x7c) >> 1);
    IO32(0x3f584) = uVar2;
    set_flag_from_state_byte();
    if ((BITS8(0x3c126).b3 != 0)) {
      IO32(0x3f584) = iStack_20 + uVar2;
      cVar3 = cVar3 + (signed char)(uVar1 & 0x1f);
      if (uVar2 < uStack_1c) {
        IO32(0x3f580) = uStack_1c + iStack_20 >> 1;
      }
      else {
        IO32(0x3f580) = IO32(0x3f584) >> 1;
      }
    }
  }
  if ((BITS8(0x3c126).b1 != 0)) {
    IO32(0x3f584) = uVar2 + ((IO8(0x3c10c) & 0x7c) >> 1);
    if (uVar2 < (IO8(0x3c10d) & 0x7f)) {
      uVar4 = (IO8(0x3c10d) & 0x7f) - uVar2;
    }
    else {
      uVar4 = 0;
    }
    IO32(0x3f588) = IO32(0x3f584) + uVar4;
    IO32(0x3f580) = IO32(0x3f588) >> 1;
    cVar3 = cVar3 + (signed char)((IO8(0x3c10c) & 0x7c) >> 2);
  }
  IO8(0x3c577) = cVar3 + 'D';
  IO8(0x3c575) = (signed char)IO32(0x3f580) + 'D';
  IO8(0x3c576) = IO8(0x3c575);
  if ((((BITS8(0x3c127).b3 != 0)) && (IO8(0x3c440) != '\x11')) &&
     (compute_char_from_flag_bits(), (BITS8(0x3c126).b3 != 0))) {
    if (uVar2 < uStack_1c) {
      IO8(0x3c575) = (signed char)((iStack_20 + uStack_1c + 4 & 0xfff8) >> 1) + 'D';
    }
    else {
      IO8(0x3c575) = (signed char)((iStack_20 + 4U & 0xf8) >> 1) + IO8(0x3c575);
    }
  }
  IO8(0x3c561) = (signed char)(uVar4 >> 1);
  return;
}
