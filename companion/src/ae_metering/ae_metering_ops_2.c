/* ae_metering_ops_2.c - Consolidated from 32 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000c1a06..0x000c2c86. Arithmetic-focused names (soft-float, table math).
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6a. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d compute_adjusted_offset @ 0x000c1a06
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Returns a value derived from four integer parameters or a global, while updating a
 *   status flag.
 * summary:
 *   The function reads a global value into a local variable and sets bit 0 of DAT_0003c580.
 *   It then checks a combination of bits in DAT_0003c4d1 and DAT_0003c022. If the condition
 *   is met, it calculates (param_4 - param_2 + param_1 - param_3) and returns that result,
 *   also toggling bit 0 or bit 3 of DAT_0003c4d1 depending on its current state. Otherwise,
 *   it returns the initial global value. No callees are invoked.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_adjusted_offset(int param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  
  uVar1 = (uint)IO16(0x3c562);
  BITS8(0x3c580).b0 = 1;
  if ((((BITS8(0x3c4d1).b0 == 0)) || ((BITS8(0x3c4d1).b3 == 0))) || ((BITS8(0x3c022).b1 != 0))) {
    uVar1 = ((param_4 - param_2) + param_1) - param_3;
    if ((BITS8(0x3c4d1).b0 == 0)) {
      BITS8(0x3c4d1).b3 = 0;
    }
    else {
      BITS8(0x3c4d1).b3 = 1;
    }
  }
  return uVar1;
}

/* @k10d compute_value_from_flag_bits @ 0x000c1a3c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a short value from flag bits in DAT_0003c126/127 and lookup tables, storing it
 *   in DAT_0003c594.
 * summary:
 *   The function checks multiple bit flags in DAT_0003c126 and DAT_0003c127 to determine a
 *   code path. It uses indices from DAT_0003c12b and DAT_0003c12a to access lookup tables
 *   at 0x000f9230, 0x000f9130, and 0x000f911f. Depending on the ae_values found, it calls
 *   ae_map_index_to_byte_pair or ae_interpolate_table_values to obtain a result, or performs a bit-shift
 *   calculation on DAT_0003c3a4. The final result is stored in DAT_0003c594 and returned.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_value_from_flag_bits(void)

{
  uint uVar1;
  int iVar2;
  
  if (((((BITS8(0x3c127).b0 == 0)) && ((BITS8(0x3c127).b1 == 0))) && ((BITS8(0x3c127).b2 == 0))) &&
     (((BITS8(0x3c126).b1 == 0) && ((BITS8(0x3c126).b2 == 0))))) {
    ae_compute_signed_fixed_point_value();
    iVar2 = (int)IO16(0x3c592);
    if ((IO8(0x3c126) & 0x10) == 0) {
      if (((IO8(0x3c127) & 0x40) == 0) && (((IO8(0x3c127) & 0x20) == 0 || (IO8(0x3c12a) == 0)))) {
        if ((IO8(0x3c127) & 0x20) == 0) {
          if ((IO8(0x3c127) & 0x10) == 0) {
            if ((((IO8(0x3c127) & 8) != 0) && (IO8(0x3c12b) < 0x35)) &&
               (((uint8_t *)&DAT_000f9230)[IO8(0x3c12b)] != '0')) {
              if (((uint8_t *)&DAT_000f9230)[IO8(0x3c12b)] == '\x03') {
                iVar2 = ae_map_index_to_byte_pair(3);
              }
              else {
                iVar2 = ae_interpolate_table_values(__frv_reg_unset(4));
              }
            }
          }
          else {
            uVar1 = (uint)(byte)((uint8_t *)&DAT_000f9130)[IO8(0x3c113)];
            if (uVar1 != 0x30) {
              if (((uVar1 == 0) || (uVar1 == 1)) || (uVar1 == 2)) {
                iVar2 = ae_map_index_to_byte_pair(uVar1);
              }
              else {
                iVar2 = ae_interpolate_table_values(__frv_reg_unset(4));
              }
            }
          }
        }
        else if ((IO8(0x3c12b) < 0x11) && (((uint8_t *)&DAT_000f911f)[IO8(0x3c12b)] != '0')) {
          iVar2 = ae_interpolate_table_values(__frv_reg_unset(4));
        }
      }
      else if ((IO8(0x3c12a) < 0xf) && (s_00000_000f9110[IO8(0x3c12a)] != '0')) {
        iVar2 = ae_interpolate_table_values(__frv_reg_unset(4));
      }
    }
  }
  else {
    iVar2 = (uint)(IO8(0x3c3a4) >> 2) * 5 << ((IO8(0x3c3a4) & 3) << 1);
  }
  IO16(0x3c594) = (short)iVar2;
  return iVar2;
}

/* @k10d FUN_000c1b44 @ 0x000c1b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint __attribute__((noinline, noipa)) ae_interpolate_table_values(int param_1)

{
  signed char cVar1;
  signed char cVar2;
  signed char cVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  
  if (0x2f < param_1) {
    param_1 = 0x30;
  }
  iVar10 = (int)IO16(0x3c592);
  uVar8 = IO16(0x3c592) * 8;
  cVar1 = ((uint8_t *)&DAT_000f9eb6)[param_1];
  cVar2 = ((uint8_t *)&DAT_000f9f18)[param_1];
  cVar3 = ((uint8_t *)&DAT_000f9f49)[param_1];
  uVar7 = (uint)*(ushort *)(param_1 * 2 + 0xf9df2);
  uVar4 = (uint)*(ushort *)(param_1 * 2 + 0xf9e54);
  if (uVar4 == uVar7) {
    uVar4 = uVar4 + 4 >> 3;
  }
  else {
    uVar9 = uVar7;
    if (((int)uVar7 <= (int)uVar8) &&
       (uVar9 = uVar8, (int)uVar4 <= (int)uVar8 && uVar8 - uVar4 != 0)) {
      uVar9 = uVar4;
    }
    iVar5 = divide_two_integers(((int)(signed char)((uint8_t *)&DAT_000f9ee7)[param_1] - (int)cVar1) * (uVar9 - uVar7),
                         uVar4 - uVar7);
    iVar6 = divide_two_integers(((int)cVar3 - (int)cVar2) * (uVar9 - uVar7),uVar4 - uVar7);
    uVar4 = ae_clamp_offset_with_alignment(iVar10,cVar1 + iVar5,cVar2 + iVar6);
  }
  return uVar4;
}

/* @k10d map_index_to_byte_pair @ 0x000c1bec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Maps a 4-bit index and a lookup table value to two byte offsets and calls a helper with
 *   them.
 * summary:
 *   The function takes an index (param_1) clamped to 0-3 and a global value (DAT_0003c108).
 *   It uses a series of switch statements to map the global value to a small integer (0-15)
 *   based on the index. It then calculates an offset (index * 16) and reads two bytes from
 *   a global array (_DAT_0003c592) at positions offset+0xf9f7a and offset+0xf9fca. Finally,
 *   it calls ae_clamp_offset_with_alignment with the base address and these two byte ae_values.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_map_index_to_byte_pair(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (3 < param_1) {
    param_1 = 0x30;
  }
  if (param_1 == 0) {
    switch(IO8(0x3c108)) {
    case 0x46:
      iVar2 = 8;
      break;
    default:
      iVar2 = 0;
      break;
    case 0x4a:
      iVar2 = 9;
      break;
    case 0x52:
      iVar2 = 10;
      break;
    case 0x5a:
      iVar2 = 0xb;
      break;
    case 0x62:
      iVar2 = 0xc;
      break;
    case 0x6a:
      iVar2 = 0xd;
      break;
    case 0x72:
      iVar2 = 0xe;
      break;
    case 0x81:
      iVar2 = 0;
      break;
    case 0x82:
      iVar2 = 0xf;
      break;
    case 0x91:
      iVar2 = 1;
      break;
    case 0x9d:
      iVar2 = 2;
      break;
    case 0xad:
      iVar2 = 3;
      break;
    case 0xbd:
      iVar2 = 4;
      break;
    case 0xcd:
      iVar2 = 5;
      break;
    case 0xe1:
      iVar2 = 6;
      break;
    case 0xf5:
      iVar2 = 7;
    }
  }
  else if (param_1 == 1) {
    switch(IO8(0x3c108)) {
    case 0x46:
      iVar2 = 9;
      break;
    default:
      iVar2 = 0;
      break;
    case 0x4e:
      iVar2 = 10;
      break;
    case 0x52:
      iVar2 = 0xb;
      break;
    case 0x5a:
      iVar2 = 0xc;
      break;
    case 0x62:
      iVar2 = 0xd;
      break;
    case 0x6e:
      iVar2 = 0xe;
      break;
    case 0x79:
      iVar2 = 0;
      break;
    case 0x7a:
      iVar2 = 0xf;
      break;
    case 0x89:
      iVar2 = 1;
      break;
    case 0x95:
      iVar2 = 2;
      break;
    case 0xa1:
      iVar2 = 3;
      break;
    case 0xb1:
      iVar2 = 4;
      break;
    case 0xc1:
      iVar2 = 5;
      break;
    case 0xd1:
      iVar2 = 6;
      break;
    case 0xe5:
      iVar2 = 7;
      break;
    case 0xfd:
      iVar2 = 8;
    }
  }
  else if (param_1 == 2) {
    switch(IO8(0x3c108)) {
    case 0x42:
      iVar2 = 0xd;
      break;
    default:
      iVar2 = 0;
      break;
    case 0x4a:
      iVar2 = 0xe;
      break;
    case 0x51:
      iVar2 = 0;
      break;
    case 0x52:
      iVar2 = 0xf;
      break;
    case 0x5d:
      iVar2 = 1;
      break;
    case 0x65:
      iVar2 = 2;
      break;
    case 0x6d:
      iVar2 = 3;
      break;
    case 0x75:
      iVar2 = 4;
      break;
    case 0x81:
      iVar2 = 5;
      break;
    case 0x8d:
      iVar2 = 6;
      break;
    case 0x99:
      iVar2 = 7;
      break;
    case 0xa9:
      iVar2 = 8;
      break;
    case 0xb9:
      iVar2 = 9;
      break;
    case 0xc9:
      iVar2 = 10;
      break;
    case 0xdd:
      iVar2 = 0xb;
      break;
    case 0xf1:
      iVar2 = 0xc;
    }
  }
  else if (param_1 == 3) {
    if (IO8(0x3c108) == 0x89) {
      iVar2 = 8;
    }
    else {
      if (IO8(0x3c108) < 0x8a) {
        if (IO8(0x3c108) == 0x51) {
          iVar2 = 4;
          goto LAB_000c1dec;
        }
        if (IO8(0x3c108) == 0x52) {
          iVar2 = 0xe;
          goto LAB_000c1dec;
        }
        if (IO8(0x3c108) == 0x69) {
          iVar2 = 6;
          goto LAB_000c1dec;
        }
      }
      else {
        if (IO8(0x3c108) == 0xb4) {
          iVar2 = 0;
          goto LAB_000c1dec;
        }
        if (IO8(0x3c108) == 0xb5) {
          iVar2 = 10;
          goto LAB_000c1dec;
        }
        if (IO8(0x3c108) == 0xed) {
          iVar2 = 0xc;
          goto LAB_000c1dec;
        }
        if (IO8(0x3c108) == 0xf4) {
          iVar2 = 2;
          goto LAB_000c1dec;
        }
      }
      iVar2 = 0;
    }
  }
  else {
    iVar2 = 0;
  }
LAB_000c1dec:
  iVar2 = iVar2 + param_1 * 0x10;
  uVar1 = ae_clamp_offset_with_alignment((int)IO16(0x3c592),(int)*(signed char *)(iVar2 + 0xf9f7a),
                       (int)*(signed char *)(iVar2 + 0xf9fca));
  return uVar1;
}

/* @k10d clamp_offset_with_alignment @ 0x000c1e12
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a clamped offset by adding an alignment-adjusted size to a base value.
 * summary:
 *   Reads a byte from DAT_000f90e0 indexed by the low 3 bits of DAT_0003c102. If the value
 *   is less than 0x38, it calls divide_two_integers with a size derived from the difference
 *   to 0x38 and param_2, then adds the result to param_1 and param_3. The final result is
 *   clamped to be non-negative. The role of DAT_0003c102 and divide_two_integers is
 *   unknown.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_offset_with_alignment(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = (uint)(byte)((uint8_t *)&DAT_000f90e0)[IO8(0x3c102) & 7];
  if (uVar1 < 0x38) {
    if (uVar1 == 0) {
      iVar2 = ((IO8(0x3c102) & 0xf8) >> 1) - 0x28;
      if (iVar2 < -8) {
        iVar2 = divide_two_integers(((-8 - iVar2) / 2 + 0x38) * param_2,8);
      }
      else {
        iVar2 = divide_two_integers(param_2 * 0x38,8);
      }
      param_1 = iVar2 + param_1 + param_3;
    }
    else {
      iVar2 = divide_two_integers((0x38 - uVar1) * param_2,8);
      param_1 = iVar2 + param_1 + param_3;
    }
  }
  if (param_1 < 0) {
    param_1 = 0;
  }
  return param_1;
}

/* @k10d compute_and_store_offset_value @ 0x000c1ea0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a value from a 16-bit source and stores the result of a helper call into
 *   DAT_0003c574.
 * summary:
 *   Selects a 16-bit value from DAT_0003c565 or compute_signed_offset_value_000c66f6(1)
 *   based on bit 0 of DAT_0003c129. It then calls clamp_value_to_range_000d9ac0 with an
 *   arithmetic expression involving the selected value, DAT_0003c562, and DAT_0003c564, and
 *   stores the result in DAT_0003c574. The specific roles of the data globals and helper
 *   functions are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_and_store_offset_value(void)

{
  ushort uVar1;
  
  if ((BITS8(0x3c129).b0 == 0)) {
    uVar1 = (ushort)IO8(0x3c565);
  }
  else {
    uVar1 = compute_signed_offset_value_000c66f6(1);
  }
  IO8(0x3c574) = afs_clamp_value_to_range((int)(short)(((uVar1 + 0x40) - IO16(0x3c562)) + (ushort)IO8(0x3c564)),
                              0,0x80);
  return;
}

/* @k10d update_flag_based_on_state_000c1ee4 @ 0x000c1ee4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets DAT_0003c565 to either DAT_0003c576 or 0 based on the state of DAT_0003c129,
 *   DAT_0003c127, and DAT_0003c440.
 * summary:
 *   The function checks if bit 0 of DAT_0003c129 is set. If so, it evaluates a compound
 *   condition involving bits 0 and 1 of DAT_0003c127 and the value of DAT_0003c440. If the
 *   condition is true, DAT_0003c565 is assigned the value of DAT_0003c576; otherwise, it is
 *   set to 0. No other side effects or memory writes occur.
 * @end */
void __attribute__((noinline, noipa)) ae_update_flag_based_on_state(void)

{
  if ((BITS8(0x3c129).b0 != 0)) {
    if ((((BITS8(0x3c127).b1 == 0)) && ((BITS8(0x3c127).b0 == 0))) && (IO8(0x3c440) != '\x11')) {
      IO8(0x3c565) = IO8(0x3c576);
    }
    else {
      IO8(0x3c565) = 0;
    }
  }
  return;
}

/* @k10d compute_signed_byte_state @ 0x000c1f18
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a signed byte value into DAT_0003c579 based on several state flags and
 *   arithmetic on DAT_0003c560/0x561/0x565.
 * summary:
 *   The function branches on DAT_0003c129 bit 0. In the zero case it checks combinations of
 *   DAT_0003c440 (ae_values 2,4,8,7) against DAT_0003c480 and DAT_0003c565 relative to
 *   DAT_0003c576, often zeroing DAT_0003c579. Otherwise it computes iVar1 from
 *   DAT_0003f323, DAT_0003c565, DAT_0003c560, and DAT_0003c561, clamps a derived uVar2
 *   using DAT_000f9dde, and stores the sum as a char into DAT_0003c579. In the non-zero
 *   case it sets DAT_0003c579 to 0 or -1 based on DAT_0003c440==0x11 or DAT_0003c127 bit 0.
 *   No callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_signed_byte_state(void)

{
  int iVar1;
  uint uVar2;
  
  if ((BITS8(0x3c129).b0 == 0)) {
    if (((((IO8(0x3c440) == '\x02') || (IO8(0x3c440) == '\x04')) || (IO8(0x3c440) == '\b')) &&
         (IO8(0x3c480) == IO8(0x3c576))) ||
        (((IO8(0x3c440) == '\a') && (IO8(0x3c480) == IO8(0x3c576))) ||
         (IO8(0x3c565) == IO8(0x3c576)))) {
      IO8(0x3c579) = '\0';
    }
    else {
      iVar1 = ((IO8(0x3f323) + -0x4e + (uint)IO8(0x3c565)) - (int)IO8(0x3c560)) + (uint)IO8(0x3c561)
      ;
      if (iVar1 < 1) {
        IO8(0x3c579) = '\0';
      }
      else {
        if (iVar1 < 0x11) {
          uVar2 = 0x10U - iVar1 >> 1;
          if (DAT_000f9dde < uVar2) {
            uVar2 = (uint)DAT_000f9dde;
          }
        }
        else {
          uVar2 = 0;
        }
        IO8(0x3c579) = (signed char)iVar1 + (signed char)uVar2;
      }
    }
  }
  else {
    IO8(0x3c579) = '\0';
    if ((IO8(0x3c440) == '\x11') || ((BITS8(0x3c127).b0 != 0))) {
      IO8(0x3c579) = -1;
    }
  }
  return;
}

/* @k10d update_flag_bits_0x20_and_0x20 @ 0x000c1fda
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 5 of DAT_0003c581 and conditionally sets it based on DAT_0003c129 and
 *   DAT_0003c579.
 * summary:
 *   The function first clears bit 5 (0x20) of the global variable DAT_0003c581. It then
 *   checks if bit 0 of DAT_0003c129 is set, or if bit 0 is clear and DAT_0003c579 is less
 *   than 0xf. If either condition is true, it sets bit 5 of DAT_0003c581. No other side
 *   effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_update_flag_bits_0x20_and(void)

{
  BITS8(0x3c581).b5 = 0;
  if (((BITS8(0x3c129).b0 != 0)) || (((BITS8(0x3c129).b0 == 0) && (IO8(0x3c579) < 0xf)))) {
    BITS8(0x3c581).b5 = 1;
  }
  return;
}

/* @k10d toggle_flag_and_call_two_routines @ 0x000c1ffa
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   If a bit in DAT_0003c193 is set, sets bit 0 of DAT_0003c588, calls two routines, then
 *   clears bit 0 of DAT_0003c588.
 * summary:
 *   Checks bit 0 of DAT_0003c193. When set, it sets bit 0 of DAT_0003c588, invokes
 *   ae_reset_flag_after_call and ae_assemble_and_dispatch_status, then clears bit 0 of DAT_0003c588. The two
 *   callees have no verified names, so their specific roles are unknown. The function acts
 *   as a guarded wrapper around the two calls, using DAT_0003c588 bit 0 as a temporary
 *   flag.
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_flag_and_call_two_routines(void)

{
  if ((BITS8(0x3c193).b0 != 0)) {
    BITS8(0x3c588).b0 = 1;
    ae_reset_flag_after_call();
    ae_assemble_and_dispatch_status();
    IO8(0x3c588) = IO8(0x3c588) & 0xfe;
  }
  return;
}

/* @k10d reset_flag_after_call @ 0x000c2018
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls ae_clear_dat_0003c180_block and then clears the global DAT_0003c181 to zero.
 * summary:
 *   The function performs a single call to ae_clear_dat_0003c180_block and then writes 0 to
 *   the global variable DAT_0003c181. The role of DAT_0003c181 is not determinable from the
 *   provided pseudocode, as it is not a known status or control register. The function has
 *   no other side effects or arguments.
 * @end */
void __attribute__((noinline, noipa)) ae_reset_flag_after_call(void)

{
  ae_clear_dat_0003c180_block();
  IO8(0x3c181) = 0;
  return;
}

/* @k10d clear_dat_0003c180_block @ 0x000c2028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Masks specific bits in DAT_0003c180/181/186 and zeroes the remaining bytes in the
 *   0x0003c180-0x0003c18c range.
 * summary:
 *   The function performs bitwise AND operations on DAT_0003c180 (keeping bit 3),
 *   DAT_0003c181 (keeping bits 6-7), and DAT_0003c186 (keeping bits 6-7). It then sets
 *   DAT_0003c182 through DAT_0003c185 and DAT_0003c187 through DAT_0003c18c to zero. No
 *   callees are invoked, and the role of the DAT_0003c180 block is not determinable from
 *   the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_dat_0003c180_block(void)

{
  IO8(0x3c180) = IO8(0x3c180) & 8;
  IO8(0x3c181) = IO8(0x3c181) & 0xc0;
  IO8(0x3c186) = IO8(0x3c186) & 0xc0;
  IO8(0x3c182) = 0;
  IO8(0x3c183) = 0;
  IO8(0x3c184) = 0;
  IO8(0x3c185) = 0;
  IO8(0x3c187) = 0;
  IO8(0x3c188) = 0;
  IO8(0x3c189) = 0;
  IO8(0x3c18a) = 0;
  IO8(0x3c18b) = 0;
  IO8(0x3c18c) = 0;
  return;
}

/* @k10d FUN_000c209e @ 0x000c209e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_assemble_and_dispatch_status(void)

{
  ae_assemble_status_word();
  ae_dispatch_on_flag_and_index();
  return;
}

/* @k10d FUN_000c20ac @ 0x000c20ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_assemble_status_and_set_flags(void)

{
  ae_assemble_status_word();
  ae_set_two_flag_bits_if_enabled();
  return;
}

/* @k10d assemble_status_word @ 0x000c20ba
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Constructs a multi-byte status word by OR-ing flags from various DAT globals into
 *   DAT_0003c180.
 * summary:
 *   The function reads several byte-wide flags from DAT_0003c440, DAT_0003c181, and
 *   DAT_0003c58b to populate bits in DAT_0003c180. It also updates DAT_0003c181 with a
 *   shifted value from DAT_0003c483 and calls ae_map_raw_value_to_byte_level to set
 *   DAT_0003c182. Finally, it conditionally calls ae_compute_clamped_offset_high or
 *   ae_compute_clamped_offset_low to set DAT_0003c183 based on the value of DAT_0003c492
 *   and other flags.
 * @end */
void __attribute__((noinline, noipa)) ae_assemble_status_word(void)

{
  IO8(0x3c180) = IO8(0x3c180) | ((uint8_t *)&DAT_000f9ac8)[IO8(0x3c440)];
  if (((BITS8(0x3c181).b7 != 0)) || ((BITS8(0x3c181).b6 != 0))) {
    IO8(0x3c180) = IO8(0x3c180) | 6;
  }
  if ((BITS8(0x3c58b).b1 != 0)) {
    IO8(0x3c180) = IO8(0x3c180) | 1;
  }
  IO8(0x3c181) = (byte)(IO8(0x3c483) + 8 >> 1) | IO8(0x3c181);
  IO8(0x3c182) = ae_map_raw_value_to_byte_level();
  if ((((IO8(0x3c127) & 2) == 0) && ((IO8(0x3c127) & 1) == 0)) && ((BITS8(0x3c129).b0 == 0))) {
    if (((IO8(0x3c492) == '\x06') || (IO8(0x3c492) == '\r')) || (IO8(0x3c492) == '\x16')) {
      IO8(0x3c183) = ae_compute_clamped_offset_high(__frv_reg_unset(4));
    }
    else {
      IO8(0x3c183) = ae_compute_clamped_offset_low(IO8(0x3c565),0);
    }
  }
  return;
}

/* @k10d map_raw_value_to_byte_level @ 0x000c2154
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Maps a raw value from ae_compute_signed_fixed_point_value to a discrete 8-bit level based
 *   on threshold comparisons and modifier flags.
 * summary:
 *   The function initializes a return value from DAT_0003c182. If specific bits in
 *   DAT_0003c127 and DAT_0003c126 are set, it calls ae_compute_signed_fixed_point_value and
 *   maps the result to one of seven discrete ae_values (0x20 to 0xe0) using a series of
 *   threshold checks. It then ORs in a shifted value from DAT_0003c565 if that global is
 *   non-zero, and returns the result masked to 8 bits.
 * @end */
uint __attribute__((noinline, noipa)) ae_map_raw_value_to_byte_level(void)

{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c182);
  if (((BITS8(0x3c127).b3 != 0)) && ((BITS8(0x3c126).b3 == 0))) {
    uVar1 = ae_compute_signed_fixed_point_value();
    if (uVar1 < 0x92) {
      uVar1 = 0xe0;
    }
    else if (uVar1 < 0xab) {
      uVar1 = 0xc0;
    }
    else if (uVar1 < 0xfb) {
      uVar1 = 0xa0;
    }
    else if (uVar1 < 0x155) {
      uVar1 = 0x80;
    }
    else if (uVar1 < 0x1a5) {
      uVar1 = 0x60;
    }
    else if (uVar1 < 0x231) {
      uVar1 = 0x40;
    }
    else {
      uVar1 = 0x20;
    }
  }
  if (IO8(0x3c565) != 0) {
    uVar1 = uVar1 | IO8(0x3c565) - 0x43 >> 2;
  }
  return uVar1 & 0xff;
}

/* @k10d compute_clamped_offset_000c21d4 @ 0x000c21d4
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Returns a non-negative value derived from a callee result plus a mode-dependent
 *   constant minus an input offset.
 * summary:
 *   Calls ae_map_status_bits_to_code and, if the result is non-zero, adds either DAT_0003c568
 *   or DAT_0003c56a (selected by param_2 and the value of DAT_0003c492) then subtracts
 *   param_1. The result is clamped to zero if negative. The role of the DAT globals and the
 *   callee is not established, so the semantic meaning of the computed value is unknown.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_clamped_offset_low(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = ae_map_status_bits_to_code();
  if (iVar1 != 0) {
    if ((param_2 != 1) && (((IO8(0x3c492) == '\x01') || (IO8(0x3c492) == '\x02')) || (IO8(0x3c492) == '\x03'))) {
      iVar2 = (iVar1 + (uint)IO8(0x3c56a)) - param_1;
    }
    else {
      iVar2 = (iVar1 + (uint)IO8(0x3c568)) - param_1;
    }
    if (iVar2 < 0) {
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* @k10d compute_clamped_offset_000c2238 @ 0x000c2238
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a clamped offset by subtracting param_1 from a value derived from
 *   ae_map_status_bits_to_code and DAT_0003c568, bounded by a threshold from a lookup table.
 * summary:
 *   Calls ae_map_status_bits_to_code to get a base value. Reads a byte from a table indexed by
 *   DAT_0003c564 to determine a multiplier (uVar2). If the base value is non-zero, it
 *   calculates (base + DAT_0003c568 - param_1) and clamps the result to be at least
 *   2*uVar2, returning the adjusted value or 0 if the condition is not met. The role of
 *   DAT_0003c564, DAT_0003c568, and the table at PTR_caseD_9_000f9b7c is not determinable
 *   from the provided context.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_clamped_offset_high(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = ae_map_status_bits_to_code();
  if ((int)(-(uint)IO8(0x3c564) + 0xa4) < 0x24) {
    uVar2 = (uint)*(byte *)((int)&PTR_caseD_9_000f9b7c + -(uint)IO8(0x3c564) + 2);
  }
  else {
    uVar2 = 1;
  }
  if (iVar1 != 0) {
    param_1 = (iVar1 + (uint)IO8(0x3c568)) - param_1;
    if (param_1 < (int)(uVar2 * 2)) {
      iVar3 = 0;
    }
    else {
      iVar3 = param_1 + uVar2 * -2;
    }
  }
  return iVar3;
}

/* @k10d map_status_bits_to_code @ 0x000c2286
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns a small integer code (0x79-0x89 or 0) based on specific bit patterns in two
 *   global status bytes.
 * summary:
 *   The function checks bit 0 of DAT_0003c589. If clear, it inspects bits 1-5 of
 *   DAT_0003c18d to select a return value from a fixed set (0x79, 0x81, 0x84, 0x89). If bit
 *   0 is set, it checks bit 5 of DAT_0003c192 to return 0x81 or 0. No memory writes or
 *   function calls occur.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_map_status_bits_to_code(void)

{
  undefined4 uVar1;
  byte bVar2;
  
  if ((BITS8(0x3c589).b0 == 0)) {
    bVar2 = IO8(0x3c18d) & 0x3e;
    if (bVar2 == 4) {
      uVar1 = 0x79;
    }
    else if (bVar2 == 8) {
      uVar1 = 0x81;
    }
    else if (bVar2 == 0x10) {
      uVar1 = 0x84;
    }
    else if (bVar2 == 0x20) {
      uVar1 = 0x89;
    }
    else {
      uVar1 = 0;
    }
  }
  else if ((BITS8(0x3c192).b5 == 0)) {
    uVar1 = 0x81;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d adjust_clamped_offset_value_000c22d2 @ 0x000c22d2
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a delta based on a mode selector, adds it to a clamped offset variable, and
 *   derives three related ae_values.
 * summary:
 *   The function checks several status flags and a mode selector (DAT_0003c440). If
 *   conditions are met, it calls ae_compute_and_write_scaled_value to get a value, adjusts it,
 *   and computes a delta (cVar2) based on the current mode. It then updates DAT_0003c566
 *   (clamped between DAT_0003c3ad and DAT_0003c3ae) and derives DAT_0003c568, DAT_0003c56a,
 *   and DAT_0003c56b from this new offset. Finally, it clears a bit in DAT_0003c580 and
 *   calls three other functions (ae_clear_flag_and_conditional_call, ae_compute_buffer_status_value,
 *   ae_dispatch_state_handler).
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_clamped_offset_value(void)

{
  int iVar1;
  signed char cVar2;
  
  BITS8(0x3c581).b4 = 0;
  if (((((BITS8(0x3c410).b6 != 0)) && ((BITS8(0x3c4de).b1 == 0))) && ((BITS8(0x3c582).b2 == 0))) &&
     (IO8(0x3c440) != '\x06')) {
    iVar1 = ae_compute_and_write_scaled_value();
    iVar1 = iVar1 + -8;
    if (0x80 < iVar1) {
      iVar1 = 0x80;
    }
    switch(IO8(0x3c440)) {
    case '\0':
    case '\x01':
    case '\x02':
    case '\x04':
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case '\x0e':
    case '\x0f':
    case '\x10':
      if ((int)(uint)IO8(0x3c564) < iVar1) {
        cVar2 = (signed char)iVar1 - IO8(0x3c564);
        IO8(0x3c581) = IO8(0x3c581) | 0x10;
      }
      else {
        cVar2 = '\0';
      }
      break;
    case '\x03':
    case '\x05':
      if ((BITS8(0x3c58a).b2 == 0)) {
        cVar2 = '\0';
      }
      else {
        cVar2 = (IO8(0x3c564) + IO8(0x3c565)) - (signed char)IO16(0x3c562);
        IO8(0x3c581) = IO8(0x3c581) | 0x10;
      }
      break;
    default:
      cVar2 = '\0';
    }
    if ((IO8(0x3c581) & 0x10) != 0) {
      IO8(0x3c566) = IO8(0x3c566) + cVar2;
      if (IO8(0x3c3ae) < IO8(0x3c566)) {
        IO8(0x3c566) = IO8(0x3c3ae);
      }
      if (IO8(0x3c566) < IO8(0x3c3ad)) {
        IO8(0x3c566) = IO8(0x3c3ad);
      }
      if ((BITS8(0x3c4de).b5 == 0)) {
        IO8(0x3c568) = IO8(0x3c566) + IO8(0x3c48a);
        IO8(0x3c56a) = (IO8(0x3c566) + IO8(0x3c48a)) - IO8(0x3c48d);
        IO8(0x3c56b) = (IO8(0x3c566) + IO8(0x3c48a)) - IO8(0x3c48d);
        if ((BITS8(0x3c589).b0 != 0)) {
          IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
        }
      }
      else {
        IO8(0x3c568) = IO8(0x3c566) + 0x40;
        IO8(0x3c56a) = IO8(0x3c566) + 0x40;
        IO8(0x3c56b) = IO8(0x3c566) + 0x40;
      }
      IO8(0x3c580) = IO8(0x3c580) & 0xf3;
      ae_clear_flag_and_conditional_call();
      ae_compute_buffer_status_value();
      ae_dispatch_state_handler();
    }
  }
  return;
}

/* @k10d compute_clamped_offset_and_update_registers @ 0x000c2464
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clamps a computed value between two bounds, stores it, and updates three related offset
 *   registers based on a flag.
 * summary:
 *   The function checks three global flags (DAT_0003c410, DAT_0003c4de, DAT_0003c440)
 *   before proceeding. It calculates a value from _DAT_0003c5a0, clamps it between
 *   DAT_0003c3ad and DAT_0003c3ae, and stores the result in DAT_0003c566. It then calls
 *   ae_clear_flag_and_conditional_call and updates DAT_0003c568, DAT_0003c56a, and
 *   DAT_0003c56b using different formulas depending on bit 6 of DAT_0003c4de. Finally, it
 *   calls ae_compute_buffer_status_value and ae_dispatch_on_state_value.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_clamped_offset_and_update_registers(void)

{
  uint uVar1;
  signed char cVar2;
  
  if ((((BITS8(0x3c410).b6 != 0)) && ((BITS8(0x3c4de).b1 == 0))) && (IO8(0x3c440) != '\x06')) {
    uVar1 = 0x8a - ((int)(uint)IO16(0x3c5a0) >> 2);
    if ((int)uVar1 < (int)(uint)IO8(0x3c3ad)) {
      uVar1 = (uint)IO8(0x3c3ad);
    }
    if ((int)(uint)IO8(0x3c3ae) < (int)uVar1) {
      uVar1 = (uint)IO8(0x3c3ae);
    }
    cVar2 = (signed char)uVar1;
    IO8(0x3c566) = cVar2;
    ae_clear_flag_and_conditional_call();
    if ((BITS8(0x3c4de).b6 == 0)) {
      IO8(0x3c568) = IO8(0x3c48a) + cVar2 + IO8(0x3c569);
      IO8(0x3c56a) = (IO8(0x3c48a) + cVar2 + IO8(0x3c569)) - IO8(0x3c48d);
      IO8(0x3c56b) = (IO8(0x3c48a) + cVar2 + IO8(0x3c569)) - IO8(0x3c48d);
      if ((BITS8(0x3c589).b0 != 0)) {
        IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
      }
    }
    else {
      cVar2 = cVar2 + '@';
      IO8(0x3c568) = IO8(0x3c569) + cVar2;
      IO8(0x3c56a) = IO8(0x3c569) + cVar2;
      IO8(0x3c56b) = cVar2 + IO8(0x3c569);
    }
    ae_compute_buffer_status_value();
    ae_dispatch_on_state_value();
  }
  return;
}

/* @k10d adjust_clamped_value_and_notify @ 0x000c2564
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a clamped state variable based on a computed offset and calls two notification
 *   functions.
 * summary:
 *   The function checks two flag bits in DAT_0003c129 and DAT_0003c582. If clear, it calls
 *   ae_clamp_offset_to_range to get a value, computes a signed offset relative to 0x40, and
 *   clamps it against DAT_0003c3ad. It then updates DAT_0003c566 with this offset, clamping
 *   it between DAT_0003c3ad and DAT_0003c3ae, setting bits 2 or 3 in DAT_0003c581 if limits
 *   are hit. Finally, it updates several derived ae_values (DAT_0003c568, 0x56a, 0x56b) and
 *   calls ae_compute_buffer_status_value and ae_dispatch_state_handler.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_clamped_value_and_notify(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = false;
  if (((BITS8(0x3c129).b0 == 0)) && ((BITS8(0x3c582).b2 == 0))) {
    iVar2 = ae_clamp_offset_to_range(IO8(0x3c47d),IO8(0x3c480));
    iVar3 = 0;
    if (iVar2 != 0x40) {
      bVar1 = true;
      iVar3 = iVar2 + -0x40;
      if (iVar2 + -0x40 < (int)-(uint)IO8(0x3c3ad)) {
        iVar3 = -(uint)IO8(0x3c3ad);
      }
    }
    if ((BITS8(0x3c581).b6 == 0)) {
      if (bVar1) {
        IO8(0x3c566) = IO8(0x3c566) + (signed char)iVar3;
        if (IO8(0x3c3ae) < IO8(0x3c566)) {
          IO8(0x3c566) = IO8(0x3c3ae);
          BITS8(0x3c581).b2 = 1;
        }
        if (IO8(0x3c566) < IO8(0x3c3ad)) {
          IO8(0x3c566) = IO8(0x3c3ad);
          BITS8(0x3c581).b3 = 1;
        }
        if ((BITS8(0x3c4de).b5 == 0)) {
          IO8(0x3c568) = IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569);
          IO8(0x3c56a) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          IO8(0x3c56b) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          if ((BITS8(0x3c589).b0 != 0)) {
            IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
          }
        }
        else {
          IO8(0x3c568) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56a) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56b) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
        }
        IO8(0x3c580) = IO8(0x3c580) & 0xf3;
        ae_compute_buffer_status_value();
        ae_dispatch_state_handler();
      }
    }
    else {
      IO8(0x3c566) = IO8(0x3c57f);
      IO8(0x3c580) = IO8(0x3c580) & 0xf3;
      ae_compute_buffer_status_value();
      ae_dispatch_state_handler();
    }
  }
  return;
}

/* @k10d update_clamped_value_and_flags @ 0x000c26f8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a clamped value from two inputs, stores it and derived offsets, and clears
 *   specific bits in two flag words.
 * summary:
 *   The function checks a bit in DAT_0003c129 and a bit in DAT_0003c581. If conditions are
 *   met, it calculates a difference between DAT_0003c564 and DAT_0003c565, clamps it
 *   against limits in DAT_0003c3ad and DAT_0003c3ae, and stores the result in DAT_0003c566.
 *   It then computes three related ae_values (DAT_0003c568, DAT_0003c56a, DAT_0003c56b) based
 *   on DAT_0003c566 and other globals, clearing bits 4 and 5 in DAT_0003c580 and
 *   DAT_0003c581 before calling ae_compute_buffer_status_value and ae_dispatch_on_state_value.
 * @end */
void __attribute__((noinline, noipa)) ae_update_clamped_value_and_flags(void)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  if ((BITS8(0x3c129).b0 == 0)) {
    iVar2 = ((uint)IO8(0x3c564) + (uint)IO8(0x3c565)) - (uint)IO16(0x3c562);
    if ((uint)IO8(0x3c564) + (uint)IO8(0x3c565) != (uint)IO16(0x3c562)) {
      bVar1 = true;
      if (iVar2 < (int)-(uint)IO8(0x3c3ad)) {
        iVar2 = -(uint)IO8(0x3c3ad);
      }
    }
    if ((IO8(0x3c581) & 0x40) == 0) {
      if (bVar1) {
        IO8(0x3c566) = (signed char)iVar2 + IO8(0x3c566);
        if (IO8(0x3c3ae) < IO8(0x3c566)) {
          IO8(0x3c566) = IO8(0x3c3ae);
        }
        if (IO8(0x3c566) < IO8(0x3c3ad)) {
          IO8(0x3c566) = IO8(0x3c3ad);
        }
        if ((BITS8(0x3c4de).b5 == 0)) {
          IO8(0x3c568) = IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569);
          IO8(0x3c56a) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          IO8(0x3c56b) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          if ((BITS8(0x3c589).b0 != 0)) {
            IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
          }
        }
        else {
          IO8(0x3c568) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56a) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56b) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
        }
        IO8(0x3c580) = IO8(0x3c580) & 0xf3;
        IO8(0x3c581) = IO8(0x3c581) & 0xf3;
        ae_compute_buffer_status_value();
        ae_dispatch_on_state_value();
      }
    }
    else {
      IO8(0x3c566) = IO8(0x3c57f);
      IO8(0x3c580) = IO8(0x3c580) & 0xf3;
      ae_compute_buffer_status_value();
      ae_dispatch_on_state_value();
    }
  }
  return;
}

/* @k10d clamp_offset_to_range @ 0x000c2864
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a clamped value from param_1 and a global offset, returning a result in [0,
 *   0x80].
 * summary:
 *   Optionally adjusts param_2 via compute_signed_offset_value_000c66f6 if bit 0 of
 *   DAT_0003c129 is set. Computes (0x40 - param_1 + _DAT_0003c562 - param_2), then clamps
 *   the result: if below 0x81 it becomes 0x80 - value, otherwise 0; finally caps at 0x80.
 *   Returns the clamped value in r4.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_offset_to_range(int param_1,int param_2)

{
  if ((BITS8(0x3c129).b0 != 0)) {
    param_2 = compute_signed_offset_value_000c66f6(1);
  }
  param_2 = ((0x40 - param_1) + (uint)IO16(0x3c562)) - param_2;
  if (param_2 < 0x81) {
    param_2 = 0x80 - param_2;
  }
  else {
    param_2 = 0;
  }
  if (0x80 < param_2) {
    param_2 = 0x80;
  }
  return param_2;
}

/* @k10d clamp_and_scale_byte @ 0x000c28b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps input to 0-255 and applies a piecewise linear scaling transformation.
 * summary:
 *   The function takes an unsigned integer, clamps negative ae_values to 0 and ae_values >= 0x3f9
 *   to 0xff. For ae_values in [0x80, 0x3f9), it performs a right shift by 3, left shift by 1,
 *   and OR with 1, then masks to 8 bits. For ae_values in [0, 0x80), it left shifts by 1 and
 *   masks to 8 bits. No callees are invoked.
 * @end */
uint __attribute__((noinline, noipa)) ae_clamp_and_scale_byte(uint param_1)

{
  if ((int)param_1 < 0) {
    param_1 = 0;
  }
  else if ((int)param_1 < 0x3f9) {
    if (param_1 < 0x80) {
      param_1 = param_1 << 1;
    }
    else {
      param_1 = (param_1 >> 3) << 1 | 1;
    }
    param_1 = param_1 & 0xff;
  }
  else {
    param_1 = 0xff;
  }
  return param_1;
}

/* @k10d FUN_000c28e2 @ 0x000c28e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint __attribute__((noinline, noipa)) ae_scale_table_value_by_shift(uint param_1)

{
  int iVar1;
  
  iVar1 = ae_multiply_two_integers(((uint8_t *)&DAT_000f9b03)[param_1 & 7],1 << ((byte)((int)param_1 >> 3) & 0xf));
  return iVar1 + 0x40U >> 7;
}

/* @k10d compute_bit_index_and_offset @ 0x000c296c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes a 16-bit value encoding the position of the highest set bit and the lower 3
 *   bits of the input.
 * summary:
 *   The function first counts how many times the input can be right-shifted before it drops
 *   below 16, effectively finding the index of the most significant set bit. It then packs
 *   this count (masked to 13 bits) into the upper bits of a 16-bit result and places the
 *   lower 3 bits of the original input into the lower 3 bits. If the lower 3 bits are non-
 *   zero, it increments the result by 1. No memory accesses or external calls are made.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_bit_index_and_offset(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  for (; 0xf < param_1; param_1 = param_1 >> 1) {
    uVar1 = uVar1 + 1;
  }
  uVar1 = (uVar1 & 0x1fff) << 3 | param_1 & 7;
  if ((param_1 & 7) != 0) {
    uVar1 = uVar1 + 1 & 0xffff;
  }
  return uVar1;
}

/* @k10d multiply_two_integers @ 0x000c2994
 * name: model (proposed by the local model from the decompile, confidence 0.99)
 * purpose:
 *   Returns the product of two integer parameters.
 * summary:
 *   The function takes two integer arguments and returns their product. No memory accesses,
 *   MMIO operations, or kernel calls are present. It is called by ae_scale_table_value_by_shift.
 * @end */
int __attribute__((noinline, noipa)) ae_multiply_two_integers(int param_1,int param_2)

{
  return param_1 * param_2;
}

/* @k10d compute_flagged_offset_values @ 0x000c2a06
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes integer offsets and character ae_values from configuration bytes and stores them
 *   in global variables.
 * summary:
 *   The function reads multiple bytes from the 0x0003c1xx range and performs arithmetic to
 *   derive ae_values stored in globals 0x0003f580-0x0003f588 and 0x0003c575-0x0003c577. It
 *   conditionally calls ae_set_flag_from_state_byte and ae_compute_char_from_flag_bits based on
 *   bits in DAT_0003c126 and DAT_0003c127. The specific meaning of the computed ae_values is
 *   not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_flagged_offset_values(void)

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
    ae_set_flag_from_state_byte();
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
     (ae_compute_char_from_flag_bits(), (BITS8(0x3c126).b3 != 0))) {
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

/* @k10d split_and_store_value @ 0x000c2bea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Splits a 32-bit value into high and low 3-bit fields and stores them in two globals.
 * summary:
 *   Calls ae_compute_flagged_offset_values, then reads DAT_0003c10a. It stores the value
 *   right-shifted by 3 into _DAT_0003f58c and the lower 3 bits into _DAT_0003f590. Finally,
 *   it calls ae_compute_signed_offset_value and ae_write_four_bytes_to_0x3c540. The
 *   specific meaning of the data fields is unknown.
 * @end */
void __attribute__((noinline, noipa)) ae_split_and_store_value(void)

{
  ae_compute_flagged_offset_values();
  IO32(0x3f58c) = (uint)(IO8(0x3c10a) >> 3);
  IO32(0x3f590) = IO8(0x3c10a) & 7;
  ae_compute_signed_offset_value();
  ae_write_four_bytes_to_0x3c540();
  return;
}

/* @k10d compute_char_from_flag_bits @ 0x000c2c14
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a single character in DAT_0003c575 from bit fields in DAT_0003c109,
 *   DAT_0003c118, DAT_0003c11e, and DAT_0003c582.
 * summary:
 *   The function initializes DAT_0003c575 with the upper nibble of DAT_0003c109 shifted
 *   right by 2 plus the ASCII code for 'D'. It then adds or subtracts a value derived from
 *   DAT_0003c11e based on bits 4 and 5 of DAT_0003c118. If bit 5 of DAT_0003c118 is clear,
 *   it overwrites the result with 'R' or 'S' based on bits 0 and 1 of DAT_0003c582. No
 *   callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_char_from_flag_bits(void)

{
  IO8(0x3c575) = (signed char)((IO8(0x3c109) & 0xf0) >> 2) + 'D';
  if ((IO8(0x3c118) & 0x20) == 0x20) {
    if ((IO8(0x3c118) & 0x10) == 0x10) {
      IO8(0x3c575) = IO8(0x3c575) - (signed char)((IO8(0x3c11e) & 0x30) >> 4);
    }
    else {
      IO8(0x3c575) = (signed char)((IO8(0x3c11e) & 0x30) >> 4) + IO8(0x3c575);
    }
  }
  else if ((BITS8(0x3c582).b0 == 0)) {
    if ((BITS8(0x3c582).b1 != 0)) {
      IO8(0x3c575) = 'R';
    }
  }
  else {
    IO8(0x3c575) = 'S';
  }
  return;
}

/* @k10d set_flag_from_state_byte @ 0x000c2c86
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 0 or bit 1 of a flag byte based on the value of a state byte.
 * summary:
 *   Checks the byte at DAT_0003c113. If it equals 0x03, it sets bit 0 of DAT_0003c582. If
 *   it equals 0x18, it sets bit 1 of DAT_0003c582. No other actions are taken.
 * @end */
void __attribute__((noinline, noipa)) ae_set_flag_from_state_byte(void)

{
  if (IO8(0x3c113) == '\x03') {
    BITS8(0x3c582).b0 = 1;
  }
  if (IO8(0x3c113) == '\x18') {
    BITS8(0x3c582).b1 = 1;
  }
  return;
}
