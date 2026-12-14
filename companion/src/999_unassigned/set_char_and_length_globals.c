/* @k10d set_char_and_length_globals @ 0x000d585e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a character (derived from a mode flag) and a fixed length value to two global
 *   variables.
 * summary:
 *   Checks bits 0-1 of DAT_00000484; if equal to 2, sets DAT_00000050 to 0x27 (ASCII '('
 *   minus 1), otherwise sets it to 0x09 (newline minus 1). Always sets DAT_00000056 to
 *   0x13. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* the timer at 0x50/0x56: reload v-1, stop, start with ctl (stock's shared tail at 0xd5886) */
static void start_timer_000d5886(unsigned int v, unsigned short ctl)
{
  IO16(0x50) = (unsigned short)(v - 1);
  IO16(0x56) = 0;
  IO16(0x56) = ctl;
}

/* stock 0xd585e: compute_index_from_mode(20), falling into it */
void set_char_and_length_globals(void)
{
  compute_index_from_mode(0x14);
}
