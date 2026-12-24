/* settings_ops_5.c - Companion Settings Part 5 (0xf66a6..0xf6f8a)
 * Consolidated from 31 single-function .c files in companion/src/999_unassigned/ and 998_table_handlers/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d divide_and_or_digits_to_globals @ 0x000f66a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) divide_and_or_digits_to_globals(void)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  
  bVar3 = IO8(0x3c4a5);
  if (99 < IO8(0x3c4a5)) {
    bVar3 = 99;
  }
  iVar1 = divide_two_integers(bVar3,10);
  iVar2 = compute_modulo(bVar3,10);
  or_bytes_into_four_globals_1(1,1,1,3);
  or_bytes_into_four_globals_1(4,4,0,4);
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faabe)[iVar1],((uint8_t *)&DAT_000faacd)[iVar1],((uint8_t *)&DAT_000faadc)[iVar1],
               ((uint8_t *)&DAT_000faaeb)[iVar1]);
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faa82)[iVar2],((uint8_t *)&DAT_000faa91)[iVar2],((uint8_t *)&DAT_000faaa0)[iVar2],
               ((uint8_t *)&DAT_000faaaf)[iVar2]);
  return;
}

/* @k10d clear_flag_and_call_two_routines @ 0x000f6722
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 3 of DAT_0003c4bf and calls or_bytes_into_four_globals_1 twice with
 *   fixed argument sets.
 * summary:
 *   The function performs a bitwise AND with 0xf7 on the global DAT_0003c4bf, clearing bit
 *   3. It then invokes or_bytes_into_four_globals_1 twice: first with arguments
 *   (0x10, 0x10, 0x20, 0x30) and second with (0xc0, 0xc0, 0, 0x40). The role of
 *   DAT_0003c4bf and or_bytes_into_four_globals_1 is not determinable from the
 *   provided context.
 * @end */
void __attribute__((noinline, noipa)) clear_flag_and_call_two_routines(void)

{
  BITS8(0x3c4bf).b3 = 0;
  or_bytes_into_four_globals_1(0x10,0x10,0x20,0x30);
  or_bytes_into_four_globals_1(0xc0,0xc0,0,0x40);
  return;
}

/* @k10d update_byte_flags_from_condition_bits @ 0x000f6742
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Modifies byte flags at 0x3c4b3-0x3c4bf based on condition bits in 0x3c003, 0x3c028, and
 *   0x3c02f.
 * summary:
 *   The function calls clear_state_flags_and_set_bit and clears bit 3 of DAT_0003c4bf. It
 *   branches on bit 3 of DAT_0003f326: if clear, it calls
 *   or_bytes_into_four_globals_1 three times; if set, it sets bit 7 of DAT_0003c4bf
 *   and potentially bits in DAT_0003c4be based on bits 0-1 of DAT_0003c028, then calls
 *   or_bytes_into_four_globals twice. Finally, if bit 4 of DAT_0003c003 is set, it
 *   performs bitwise AND/OR operations on DAT_0003c4b3, DAT_0003c4b7, and DAT_0003c4bf,
 *   conditioned on bits 0-2 of DAT_0003c02f and bits 0-1 of DAT_0003c028.
 * @end */
void __attribute__((noinline, noipa)) update_byte_flags_from_condition_bits(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  clear_state_flags_and_set_bit();
  IO8(0x3c4bf) = IO8(0x3c4bf) & 0xf7;
  if ((BITS8(0x3f326).b3 == 0)) {
    or_bytes_into_four_globals_1(4,4,0xc,0);
    or_bytes_into_four_globals_1(0,0x10,0,0x10);
    or_bytes_into_four_globals_1(0xc0,0x40,0,0);
  }
  else {
    if (((IO8(0x3c028) & 2) == 0) && ((IO8(0x3c028) & 1) == 0)) {
      IO8(0x3c4bf) = IO8(0x3c4bf) | 0x80;
    }
    else if (((IO8(0x3c028) & 2) == 0) && ((IO8(0x3c028) & 1) != 0)) {
      IO8(0x3c4bf) = IO8(0x3c4bf) | 0x80;
      BITS8(0x3c4be).b1 = 1;
    }
    else if (((IO8(0x3c028) & 2) != 0) && ((IO8(0x3c028) & 1) == 0)) {
      IO8(0x3c4bf) = IO8(0x3c4bf) | 0x80;
      IO8(0x3c4be) = IO8(0x3c4be) | 6;
    }
    or_bytes_into_four_globals(0x30,0,0x30,0x10);
    or_bytes_into_four_globals(0xc0,0xc0,0,0x40);
  }
  bVar1 = IO8(0x3c4b7);
  if ((BITS8(0x3c003).b4 != 0)) {
    bVar1 = IO8(0x3c4b3) | 1;
    bVar2 = IO8(0x3c4b7) | 5;
    bVar3 = IO8(0x3c4bf) | 1;
    if (((BITS8(0x3c02f).b2 != 0)) && (bVar1 = IO8(0x3c4b3) & 0xfe, (IO8(0x3c028) & 2) == 0)) {
      bVar2 = IO8(0x3c4b7) & 0xfa;
      bVar3 = IO8(0x3c4bf) & 0xfe;
    }
    IO8(0x3c4bf) = bVar3;
    IO8(0x3c4b7) = bVar2;
    IO8(0x3c4b3) = bVar1;
    bVar1 = IO8(0x3c4b7);
    if ((BITS8(0x3c02f).b1 != 0)) {
      IO8(0x3c4b3) = IO8(0x3c4b3) & 0xfe;
      bVar1 = IO8(0x3c4b7) & 0xfe;
      if ((IO8(0x3c028) & 1) == 0) {
        IO8(0x3c4bf) = IO8(0x3c4bf) & 0xfe;
        bVar1 = IO8(0x3c4b7) & 0xfa;
      }
    }
    IO8(0x3c4b7) = bVar1;
    bVar1 = IO8(0x3c4b7);
    if ((BITS8(0x3c02f).b0 != 0)) {
      IO8(0x3c4b3) = IO8(0x3c4b3) & 0xfe;
      bVar1 = IO8(0x3c4b7) & 0xfe;
      if ((IO8(0x3c028) & 1) == 0) {
        IO8(0x3c4bf) = IO8(0x3c4bf) & 0xfe;
        bVar1 = IO8(0x3c4b7) & 0xfa;
      }
    }
  }
  IO8(0x3c4b7) = bVar1;
  return;
}

/* @k10d update_flag_byte_from_state @ 0x000f6822
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads a state word and conditionally sets bits 4 and 7 in a flag byte.
 * summary:
 *   The function checks bits 2, 3, and 0 of the global word at DAT_0003c474. If bit 2 or
 *   bit 3 is set, it sets bit 4 (0x10) in the byte at DAT_0003c4b8. If bit 0 is also set,
 *   it additionally sets bit 7 (0x80). The result is written back to DAT_0003c4b8. No other
 *   side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) update_flag_byte_from_state(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c474).b2 != 0)) || (bVar1 = IO8(0x3c4b8), (BITS8(0x3c474).b3 != 0))) &&
     (bVar1 = IO8(0x3c4b8) | 0x10, (BITS8(0x3c474).b0 != 0))) {
    bVar1 = IO8(0x3c4b8) | 0x90;
  }
  IO8(0x3c4b8) = bVar1;
  return;
}

/* @k10d read_ram_byte_and_or_to_globals @ 0x000f683c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) read_ram_byte_and_or_to_globals(void)

{
  uint uVar1;
  
  BITS8(0x3c4b7).b1 = 1;
  BITS8(0x3c4b3).b1 = 1;
  uVar1 = (uint)IO8(0x3c49e);
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faa83)[uVar1],((uint8_t *)&DAT_000faa92)[uVar1],((uint8_t *)&DAT_000faaa1)[uVar1],
               ((uint8_t *)&DAT_000faab0)[uVar1]);
  or_bytes_into_four_globals_1(DAT_000fab08,DAT_000fab17,DAT_000fab26,DAT_000fab35);
  or_bytes_into_four_globals_1(DAT_000fab44,DAT_000fab53,DAT_000fab62,DAT_000fab71);
  return;
}

/* @k10d dispatch_nibble_table_entries @ 0x000f68a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads a 16-bit config word and a byte, then indexes four 16-entry tables to call two
 *   helper functions with the selected rows.
 * summary:
 *   The function splits _DAT_0003c4a0 into four 4-bit nibbles and uses each to index a set
 *   of four 16-byte tables (starting at 0x000fac72, 0x000facb2, 0x000facf2, 0x000fad32),
 *   passing the four selected bytes to or_bytes_into_four_globals_1. It then splits
 *   the byte at (uVar4 | 0x30000) into two nibbles to index another set of tables
 *   (0x000fad72, 0x000fadb2) and calls or_bytes_into_four_globals. Finally, if bit
 *   1 of DAT_0003c028 is clear, it calls mask_four_byte_globals with one of four constant
 *   patterns (0x3f, 0xcf, 0xf3, 0xfc) based on the value of DAT_0003c4a2.
 * @end */
void __attribute__((noinline, noipa)) dispatch_nibble_table_entries(void)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar2 = IO16(0x3c4a0);
  uVar4 = (uint)IO16(0x3c4a0);
  bVar1 = *(byte *)(uVar4 | 0x30000);
  uVar3 = uVar4 & 0xf;
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000fac72)[uVar3],((uint8_t *)&DAT_000fac82)[uVar3],((uint8_t *)&DAT_000fac92)[uVar3],
               ((uint8_t *)&DAT_000faca2)[uVar3]);
  uVar3 = (uVar4 & 0xf0) >> 4;
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000facb2)[uVar3],((uint8_t *)&DAT_000facc2)[uVar3],((uint8_t *)&DAT_000facd2)[uVar3],
               ((uint8_t *)&DAT_000face2)[uVar3]);
  uVar3 = (uVar4 & 0xf00) >> 8;
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000facf2)[uVar3],((uint8_t *)&DAT_000fad02)[uVar3],((uint8_t *)&DAT_000fad12)[uVar3],
               ((uint8_t *)&DAT_000fad22)[uVar3]);
  uVar2 = uVar2 >> 0xc;
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000fad32)[uVar2],((uint8_t *)&DAT_000fad42)[uVar2],((uint8_t *)&DAT_000fad52)[uVar2],
               ((uint8_t *)&DAT_000fad62)[uVar2]);
  uVar3 = bVar1 & 0xf;
  or_bytes_into_four_globals(((uint8_t *)&DAT_000fad72)[uVar3],((uint8_t *)&DAT_000fad82)[uVar3],((uint8_t *)&DAT_000fad92)[uVar3],
               ((uint8_t *)&DAT_000fada2)[uVar3]);
  iVar5 = (int)(uint)bVar1 >> 4;
  or_bytes_into_four_globals(((uint8_t *)&DAT_000fadb2)[iVar5],((uint8_t *)&DAT_000fadc2)[iVar5],((uint8_t *)&DAT_000fadd2)[iVar5],
               ((uint8_t *)&DAT_000fade2)[iVar5]);
  if ((BITS8(0x3c028).b1 == 0)) {
    if (IO8(0x3c4a2) == '\0') {
      mask_four_byte_globals(0x3f,0x3f,0x3f,0x3f);
    }
    else if (IO8(0x3c4a2) == '\x01') {
      mask_four_byte_globals(0xcf,0xcf,0xcf,0xcf);
    }
    else if (IO8(0x3c4a2) == '\x02') {
      mask_four_byte_globals(0xf3,0xf3,0xf3,0xf3);
    }
    else if (IO8(0x3c4a2) == '\x03') {
      mask_four_byte_globals(0xfc,0xfc,0xfc,0xfc);
    }
  }
  return;
}

/* @k10d read_ram_and_modulo_or_to_globals @ 0x000f69ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) read_ram_and_modulo_or_to_globals(void)

{
  int iVar1;
  
  or_bytes_into_four_globals_1(1,1,1,3);
  or_bytes_into_four_globals_1(4,0,0xc,4);
  iVar1 = compute_modulo(IO8(0x3c49b) + 1,10);
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faa82)[iVar1],((uint8_t *)&DAT_000faa91)[iVar1],((uint8_t *)&DAT_000faaa0)[iVar1],
               ((uint8_t *)&DAT_000faaaf)[iVar1]);
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faabe)[iVar1],((uint8_t *)&DAT_000faacd)[iVar1],((uint8_t *)&DAT_000faadc)[iVar1],
               ((uint8_t *)&DAT_000faaeb)[iVar1]);
  iVar1 = (*(code *)TBL_000fc910[IO8(0x3c49b)])();
  or_bytes_into_four_globals(((uint8_t *)&DAT_000faa1a)[iVar1],((uint8_t *)&DAT_000faa27)[iVar1],((uint8_t *)&DAT_000faa34)[iVar1],
               ((uint8_t *)&DAT_000faa41)[iVar1]);
  return;
}

/* @k10d read_byte_from_ram @ 0x000f6a56
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
byte __attribute__((noinline, noipa)) read_byte_from_ram(void)
{
  return IO8(0x3c4dd) & 1;
}

/* @k10d read_int_from_ram @ 0x000f6a62
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
uint __attribute__((noinline, noipa)) read_int_from_ram(void)
{
  return (IO8(0x3c4dd) & 3) >> 1;
}

/* @k10d read_int_from_ram_1 @ 0x000f6a6e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
uint __attribute__((noinline, noipa)) read_int_from_ram_1(void)
{
  return (IO8(0x3c4dd) & 7) >> 2;
}

/* @k10d or_bytes_into_four_globals @ 0x000f6a7a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   ORs four byte parameters into four separate global byte variables.
 * summary:
 *   The function takes four byte arguments and performs a bitwise OR assignment on each
 *   with a distinct global variable (DAT_0003c4b2, DAT_0003c4b6, DAT_0003c4ba,
 *   DAT_0003c4be). It has no callees and no other side effects. The role of these globals
 *   is not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) or_bytes_into_four_globals(byte param_1,byte param_2,byte param_3,byte param_4)

{
  IO8(0x3c4b2) = IO8(0x3c4b2) | param_1;
  IO8(0x3c4b6) = IO8(0x3c4b6) | param_2;
  IO8(0x3c4ba) = IO8(0x3c4ba) | param_3;
  IO8(0x3c4be) = IO8(0x3c4be) | param_4;
  return;
}

/* @k10d set_four_flag_bytes @ 0x000f6aa8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   ORs four input bytes into four separate global byte variables.
 * summary:
 *   The function takes four byte parameters and performs a bitwise OR assignment on four
 *   distinct global variables (DAT_0003c4b3, DAT_0003c4b7, DAT_0003c4bb, DAT_0003c4bf). It
 *   has no callees and no other side effects. The role of these global variables is not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) set_four_flag_bytes(byte param_1,byte param_2,byte param_3,byte param_4)

{
  IO8(0x3c4b3) = IO8(0x3c4b3) | param_1;
  IO8(0x3c4b7) = IO8(0x3c4b7) | param_2;
  IO8(0x3c4bb) = IO8(0x3c4bb) | param_3;
  IO8(0x3c4bf) = IO8(0x3c4bf) | param_4;
  return;
}

/* @k10d or_bytes_into_four_globals_1 @ 0x000f6ad6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   ORs four byte parameters into four consecutive global byte variables.
 * summary:
 *   The function takes four byte arguments and performs a bitwise OR assignment on each
 *   with the global bytes at DAT_0003c4b0, DAT_0003c4b4, DAT_0003c4b8, and DAT_0003c4bc
 *   respectively. It has no callees and returns void. The role of the target globals is not
 *   determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) or_bytes_into_four_globals_1(byte param_1,byte param_2,byte param_3,byte param_4)

{
  IO8(0x3c4b0) = IO8(0x3c4b0) | param_1;
  IO8(0x3c4b4) = IO8(0x3c4b4) | param_2;
  IO8(0x3c4b8) = IO8(0x3c4b8) | param_3;
  IO8(0x3c4bc) = IO8(0x3c4bc) | param_4;
  return;
}

/* @k10d mask_four_byte_globals @ 0x000f6b04
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   ANDs four byte parameters into four consecutive global byte variables.
 * summary:
 *   The function takes four byte arguments and performs a bitwise AND with the globals at
 *   DAT_0003c4b0, DAT_0003c4b4, DAT_0003c4b8, and DAT_0003c4bc respectively. It has no
 *   callees and no other side effects. The role of these globals is not determinable from
 *   the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) mask_four_byte_globals(byte param_1,byte param_2,byte param_3,byte param_4)

{
  IO8(0x3c4b0) = IO8(0x3c4b0) & param_1;
  IO8(0x3c4b4) = IO8(0x3c4b4) & param_2;
  IO8(0x3c4b8) = IO8(0x3c4b8) & param_3;
  IO8(0x3c4bc) = IO8(0x3c4bc) & param_4;
  return;
}

/* @k10d update_four_byte_flags @ 0x000f6b32
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Masks and ORs four byte parameters into four global byte variables.
 * summary:
 *   The function takes four byte parameters and updates four global variables
 *   (DAT_0003c4b1, DAT_0003c4b5, DAT_0003c4b9, DAT_0003c4bd). For the first, second, and
 *   fourth variables, it clears bits 0-6 (mask 199/0xc7) and sets them to the corresponding
 *   parameter. For the third variable, it clears bits 0-5 (mask 0xc2) and sets them to the
 *   third parameter. No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) update_four_byte_flags(byte param_1,byte param_2,byte param_3,byte param_4)

{
  IO8(0x3c4b1) = IO8(0x3c4b1) & 199 | param_1;
  IO8(0x3c4b5) = IO8(0x3c4b5) & 199 | param_2;
  IO8(0x3c4b9) = IO8(0x3c4b9) & 0xc2 | param_3;
  IO8(0x3c4bd) = IO8(0x3c4bd) & 199 | param_4;
  return;
}

/* @k10d dispatch_mode_transition @ 0x000f6b70
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a state flag and dispatches to one of several handler functions based on a mode
 *   index.
 * summary:
 *   The function first checks bits in DAT_0003c066; if bit 0 is clear or bit 4 is set, it
 *   clears bit 1 of DAT_0003c41d and returns 0. Otherwise, it switches on the value of
 *   DAT_0003c3ef (0-3) to call either clear_state_flags_and_set_bit or
 *   fill_four_bytes_with_pattern with specific arguments, followed by
 *   compare_four_byte_blocks and dispatch_mode_transition_000dfc72(1,0), returning 1. For
 *   other values, it clears bit 1 of DAT_0003c41d and returns 0.
 * @end */
uint32_t __attribute__((noinline, noipa)) dispatch_mode_transition(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (!(((BITS8(0x3c066).b0 == 0)) || ((BITS8(0x3c066).b4 != 0))) && (IO8(0x3c3ef) == '\0')) {
    clear_state_flags_and_set_bit();
    BITS8(0x3c4bf).b3 = 0;
    sm_compare_four_byte_blocks();
    dispatch_mode_transition_000dfc72(1,0);
    uVar1 = 1;
  }
  else if (!(((BITS8(0x3c066).b0 == 0)) || ((BITS8(0x3c066).b4 != 0))) && (IO8(0x3c3ef) == '\x01')) {
    fill_four_bytes_with_pattern(0);
    sm_compare_four_byte_blocks();
    dispatch_mode_transition_000dfc72(1,0);
    uVar1 = 1;
  }
  else if (!(((BITS8(0x3c066).b0 == 0)) || ((BITS8(0x3c066).b4 != 0))) && (IO8(0x3c3ef) == '\x02')) {
    fill_four_bytes_with_pattern(1);
    sm_compare_four_byte_blocks();
    dispatch_mode_transition_000dfc72(1,0);
    uVar1 = 1;
  }
  else if (!(((BITS8(0x3c066).b0 == 0)) || ((BITS8(0x3c066).b4 != 0))) && (IO8(0x3c3ef) == '\x03')) {
    fill_four_bytes_with_pattern(2);
    sm_compare_four_byte_blocks();
    dispatch_mode_transition_000dfc72(1,0);
    uVar1 = 1;
  }
  else {
    BITS8(0x3c41d).b1 = 0;
  }
  return uVar1;
}

/* @k10d fill_four_bytes_with_pattern @ 0x000f6c12
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a 4-byte repeating pattern (0xff, 0xaa, 0x55, or 0x00) to four consecutive
 *   memory locations.
 * summary:
 *   The function selects a byte value based on param_1 (0->0xff, 1->0xaa, 2->0x55, else
 *   0x00) and writes that value to four distinct memory addresses: 0x0003c4b0, 0x0003c4b1,
 *   0x0003c4b2, and 0x0003c4b3. It uses a loop to perform the four writes. No callees are
 *   invoked.
 * @end */
void __attribute__((noinline, noipa)) fill_four_bytes_with_pattern(int param_1)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  
  if (param_1 == 0) {
    uVar2 = 0xff;
  }
  else if (param_1 == 1) {
    uVar2 = 0xaa;
  }
  else if (param_1 == 2) {
    uVar2 = 0x55;
  }
  else {
    uVar2 = 0;
  }
  iVar1 = 0;
  iVar3 = 4;
  do {
    (&DAT_0003c4b0)[iVar1] = uVar2;
    (&DAT_0003c4b1)[iVar1] = uVar2;
    (&DAT_0003c4b2)[iVar1] = uVar2;
    (&DAT_0003c4b3)[iVar1] = uVar2;
    iVar1 = iVar1 + 4;
    iVar3 = iVar3 + -1;
  } while (0 < iVar3);
  return;
}

/* @k10d clear_flag_if_bit6_set @ 0x000f6c5a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears DAT_0003ce1c and calls poll_keypad_with_retry(0x80,0x20) if bit 6 of
 *   DAT_0003c128 is set.
 * summary:
 *   Checks bit 6 (0x40) of the global DAT_0003c128. If set, it zeroes DAT_0003ce1c and
 *   invokes poll_keypad_with_retry with arguments 0x80 and 0x20. The roles of the globals
 *   and the callee are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) clear_flag_if_bit6_set(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    IO16(0x3ce1c) = 0;
    poll_keypad_with_retry(0x80,0x20);
  }
  return;
}

/* @k10d increment_counter_if_flag_set @ 0x000f6c7a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Increments a global counter if a specific bit in a status word is set and a parameter
 *   matches a global value.
 * summary:
 *   Checks if bit 6 (0x40) of DAT_0003c128 is set. If so, and if param_1 does not equal
 *   _DAT_0003cf00, it calls poll_keypad_with_retry(0x80, 0x22) and increments the global
 *   counter _DAT_0003ce1c. Returns the updated counter value.
 * @end */
uint __attribute__((noinline, noipa)) increment_counter_if_flag_set(int param_1,uint param_2)

{
  if (((BITS8(0x3c128).b6 != 0)) && (param_2 = (uint)IO16(0x3ce1c), param_1 != (int)IO32(0x3cf00))) {
    poll_keypad_with_retry(0x80,0x22);
    param_2 = param_2 + 1;
    IO16(0x3ce1c) = (ushort)param_2;
  }
  return param_2;
}

/* @k10d check_flag_and_call_helper @ 0x000f6cb2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests bit 6 of DAT_0003c128 and calls poll_keypad_with_retry with arguments 0x80 and
 *   0x24 if set.
 * summary:
 *   The function reads the global DAT_0003c128 and checks if bit 6 (0x40) is set. If the
 *   condition is true, it invokes poll_keypad_with_retry with the constant arguments 0x80
 *   and 0x24. The role of DAT_0003c128 and poll_keypad_with_retry is not determinable from
 *   the provided context.
 * @end */
void __attribute__((noinline, noipa)) check_flag_and_call_helper(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_keypad_with_retry(0x80,0x24);
  }
  return;
}

/* @k10d process_status_update @ 0x000f6cca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a global flag, calls a status handler, and writes a 2- or 3-byte status word to
 *   an unknown destination.
 * summary:
 *   The function first checks bit 6 of DAT_0003c128 and returns 0 if clear. It calls
 *   call_with_low_two_bits(0) and, if non-zero, calls build_and_send_status_byte. Depending
 *   on param_1, it constructs a 2-byte or 3-byte value in DAT_0003c13c using various global
 *   flags and calls send_two_byte_command_with_payload to transmit it. The specific meaning
 *   of the status bits and the destination of send_two_byte_command_with_payload are not
 *   determinable from the provided context.
 * @end */
uint32_t __attribute__((noinline, noipa)) process_status_update(int param_1)

{
  bool bVar1;
  int iVar2;
  
  if ((BITS8(0x3c128).b6 == 0)) {
    return 0;
  }
  iVar2 = call_with_low_two_bits();
  if (iVar2 != 0) {
    build_and_send_status_byte();
    if (((BITS8(0x3ce05).b0 != 0)) && ((BITS8(0x3ce01).b0 == 0))) {
      clamp_products_and_send_command();
    }
    if (param_1 == 0) {
      IO8(0x3c13c) = IO16(0x3cc6a) & 0x7fff;
      if ((BITS8(0x3ce02).b2 == 0)) {
        IO8(0x3c13c) = IO8(0x3c13c) | 0x8000;
      }
      send_two_byte_command_with_payload(0x89,0,(volatile void *)&DAT_0003c13c,2);
    }
    else {
      IO8(0x3c13c) = CONCAT11((signed char)IO16(0x3ce1c),(signed char)((ushort)IO16(0x3cc30) >> 8)) & 0xff3f;
      if ((BITS8(0x3ce02).b2 == 0)) {
        IO8(0x3c13c) = IO8(0x3c13c) | 0x80;
      }
      if ((BITS8(0x3ce05).b1 == 0)) {
        IO8(0x3c13e) = (undefined1)IO16(0x3cc30);
      }
      else {
        IO8(0x3c13c) = IO8(0x3c13c) & 0xff80;
        IO8(0x3c13e) = 0;
      }
      check_and_update_byte_flag();
      if ((BITS8(0x3ce06).b2 != 0)) {
        bVar1 = false;
        if (((BITS8(0x3c12e).b4 != 0)) || ((IO8(0x3c12e) & 0xc) == 0)) {
          bVar1 = true;
        }
        if (bVar1) {
          return 1;
        }
      }
      send_two_byte_command_with_payload(0x89,0x12,(volatile void *)&DAT_0003c13c,3);
    }
  }
  return 1;
}

/* @k10d check_flag_and_copy_word @ 0x000f6dc0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Tests bit 6 of a global flag and conditionally calls a helper, then copies a 32-bit
 *   value to another global.
 * summary:
 *   The function checks if bit 6 (0x40) is set in DAT_0003c128. If set, it calls
 *   poll_input_and_fill_buffer with arguments 0x82, 9, a pointer to DAT_0003c13c, and 2.
 *   Regardless of the flag state, it copies the value from DAT_0003c13c to DAT_0003c134.
 *   The role of the globals and the callee is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) check_flag_and_copy_word(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_input_and_fill_buffer(0x82,9,(volatile void *)&DAT_0003c13c,2);
  }
  IO16(0x3c134) = IO16(0x3c13c);
  return;
}

/* @k10d check_flag_and_call_helper_1 @ 0x000f6dea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests bit 6 of DAT_0003c128 and calls send_two_byte_command_with_payload with fixed
 *   arguments if set.
 * summary:
 *   The function checks if bit 6 (0x40) of the global DAT_0003c128 is set. If it is, it
 *   invokes send_two_byte_command_with_payload with arguments 0x89, 0x22, a pointer to
 *   DAT_0003c141, and 1. The role of DAT_0003c128 and send_two_byte_command_with_payload is
 *   not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) check_flag_and_call_helper_1(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    send_two_byte_command_with_payload(0x89,0x22,(volatile void *)&DAT_0003c141,1);
  }
  return;
}

/* @k10d read_and_clear_flag_pair @ 0x000f6e2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the value of bits 6-7 of DAT_0003c128 and conditionally calls
 *   poll_keypad_with_retry if bit 6 is set.
 * summary:
 *   Checks bit 6 (0x40) of the global DAT_0003c128. If set, it invokes
 *   poll_keypad_with_retry with arguments 0x80 and 0x10. It then returns the value of bits
 *   6 and 7 (masked with 0x7f and shifted right by 6) from the same global. The role of
 *   DAT_0003c128 and poll_keypad_with_retry is not determinable from the provided context.
 * @end */
uint __attribute__((noinline, noipa)) read_and_clear_flag_pair(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_keypad_with_retry(0x80,0x10);
  }
  return (IO8(0x3c128) & 0x7f) >> 6;
}

/* @k10d poll_keypad_and_return_status @ 0x000f6e4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint __attribute__((noinline, noipa)) poll_keypad_and_return_status(void)

{
  if (((BITS8(0x3c128).b6 != 0)) && ((BITS8(0x3ce01).b0 != 0))) {
    poll_keypad_with_retry(0x80,0x12);
  }
  return (IO8(0x3c128) & 0x7f) >> 6;
}

/* @k10d check_flag_and_call_subroutine @ 0x000f6eac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks bit 6 of DAT_0003c128 and calls poll_keypad_with_retry with arguments 0x80 and
 *   0x16 if set.
 * summary:
 *   The function tests bit 6 (0x40) of the global variable DAT_0003c128. If the bit is set,
 *   it invokes poll_keypad_with_retry with the constant arguments 0x80 and 0x16. The role
 *   of DAT_0003c128 and poll_keypad_with_retry is not determinable from the provided
 *   context.
 * @end */
void __attribute__((noinline, noipa)) check_flag_and_call_subroutine(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_keypad_with_retry(0x80,0x16);
  }
  return;
}

/* @k10d build_and_send_status_byte @ 0x000f6ec4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Conditionally assembles a status byte from flag bits and sends it via
 *   send_two_byte_command_with_payload.
 * summary:
 *   Checks bit 6 of DAT_0003c128; if set, constructs a byte in DAT_0003c131 by combining
 *   bits from DAT_0003ce06, DAT_0003ce05, and DAT_0003cb80. If DAT_0003ce00 bit 6 is set,
 *   ORs in either 0x40 or 0x80 based on bit 3 of DAT_0003ce08. Finally calls
 *   send_two_byte_command_with_payload with parameters 0x89, 0x20, pointer to DAT_0003c131,
 *   and length 1, likely transmitting the assembled byte.
 * @end */
void __attribute__((noinline, noipa)) build_and_send_status_byte(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c128).b6 != 0)) {
    IO8(0x3c131) = IO8(0x3ce06) & 0x3c | (IO8(0x3ce05) & 1) << 1 | IO8(0x3cb80) & 1;
    if ((BITS8(0x3ce00).b6 != 0)) {
      if ((BITS8(0x3ce08).b3 == 0)) {
        bVar1 = 0x40;
      }
      else {
        bVar1 = 0x80;
      }
      IO8(0x3c131) = IO8(0x3c131) | bVar1;
    }
    send_two_byte_command_with_payload(0x89,0x20,(volatile void *)&DAT_0003c131,1);
  }
  return;
}

/* @k10d conditional_copy_and_send_byte @ 0x000f6f24
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Copies a value from DAT_0003cd5f to DAT_0003c13c and passes it to
 *   send_two_byte_command_with_payload if specific flag and value conditions are met.
 * summary:
 *   Checks if bit 6 of DAT_0003c128 is set and if DAT_0003cd5f is not -1. If both are true,
 *   it stores DAT_0003cd5f into DAT_0003c13c and calls send_two_byte_command_with_payload
 *   with arguments 0x89, 0x10, a pointer to DAT_0003c13c, and 1. The role of the globals
 *   and the callee is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) conditional_copy_and_send_byte(void)

{
  if (((BITS8(0x3c128).b6 != 0)) && (IO8(0x3cd5f) != 0xff)) {
    IO8(0x3c13c) = IO8(0x3cd5f);
    send_two_byte_command_with_payload(0x89,0x10,(volatile void *)&DAT_0003c13c,1);
  }
  return;
}

/* @k10d check_flag_and_call_helper_2 @ 0x000f6f56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests bit 6 of DAT_0003c128 and calls poll_input_and_fill_buffer with fixed arguments
 *   if set.
 * summary:
 *   The function checks if bit 6 (0x40) of the global DAT_0003c128 is set. If the condition
 *   is true, it invokes poll_input_and_fill_buffer with arguments 0x82, 1, a pointer to
 *   DAT_0003c12d, and 1. No other side effects or state changes are visible in the
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) check_flag_and_call_helper_2(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_input_and_fill_buffer(0x82,1,(volatile void *)&DAT_0003c12d,1);
  }
  return;
}

/* @k10d check_byte_flag_condition @ 0x000f6f74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
bool __attribute__((noinline, noipa)) check_byte_flag_condition(uint32_t param_x0)

{
  check_and_update_byte_flag();
  return (BITS8(0x3c12e).b4 == 0);
}

/* @k10d check_and_update_byte_flag @ 0x000f6f8a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads a byte at DAT_0003c12e, conditionally calls poll_input_and_fill_buffer if bit 6
 *   of DAT_0003c128 is set, and restores the byte if bits 2-3 are both set.
 * summary:
 *   The function saves the current value of DAT_0003c12e. If bit 6 (0x40) of DAT_0003c128
 *   is set, it calls poll_input_and_fill_buffer with arguments 0x82, 3, a pointer to
 *   DAT_0003c12e, and 1. After the call, if bits 2 and 3 of DAT_0003c12e are both set
 *   (value 0xc), it restores the original saved value. The role of DAT_0003c128 and
 *   DAT_0003c12e is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) check_and_update_byte_flag(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3c12e);
  IO8(0x3c12e) = bVar1;
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_input_and_fill_buffer(0x82,3,(volatile void *)&DAT_0003c12e,1);
    if ((IO8(0x3c12e) & 0xc) == 0xc) {
      IO8(0x3c12e) = bVar1;
    }
  }
  return;
}
