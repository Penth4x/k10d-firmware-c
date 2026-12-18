/* @k10d adjust_char_based_on_state @ 0x000d2f86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Modifies a character variable based on the values of two adjacent state bytes.
 * summary:
 *   The function initializes several global variables, including a pointer to DAT_000fb0d4
 *   and a value of 0x16. It calls lookup_next_byte_in_table to update DAT_0003c12b.
 *   Subsequently, it applies conditional logic to modify DAT_0003c12b if it matches
 *   specific ASCII characters (' ', '&') and DAT_0003c109 matches '8' or 'j'.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void adjust_char_based_on_state(void)

{
  IO8(0x3cd63) = IO8(0x3c108);
  IO8(0x3cd62) = 0x16;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb0d4);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if (IO8(0x3c12b) == ' ') {
    if (IO8(0x3c109) == '8') {
      IO8(0x3c12b) = '!';
    }
    else if (IO8(0x3c109) == 'j') {
      IO8(0x3c12b) = ')';
    }
  }
  else if ((IO8(0x3c12b) == '&') && (IO8(0x3c109) == 'j')) {
    IO8(0x3c12b) = '*';
  }
  return;
}
