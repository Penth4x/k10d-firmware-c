/* @k10d init_state_and_wait_for_ready @ 0x100f0cd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t init_state_and_wait_for_ready(void)

{
  int zero_offset;
  int loop_count;
  uint32_t result;

  DAT_80048094/*SDRAM*/ = 1;
  _DAT_80048098/*SDRAM*/ = 0;
  _DAT_800480bc/*SDRAM*/ = 0;
  _DAT_800480c0/*SDRAM*/ = 0x200;
  DAT_800480cc/*SDRAM*/ = 0;
  DAT_800480cd/*SDRAM*/ = 1;
  _DAT_8004809c/*SDRAM*/ = 0;
  _DAT_800480ac/*SDRAM*/ = 0;
  _DAT_800480a0/*SDRAM*/ = 0;
  _DAT_800480b0/*SDRAM*/ = 0;
  _DAT_800480a4/*SDRAM*/ = 0;
  _DAT_800480b4/*SDRAM*/ = 0;
  _DAT_800480a8/*SDRAM*/ = 0;
  _DAT_800480b8/*SDRAM*/ = 0;
  _DAT_800480c4/*SDRAM*/ = 0;
  _DAT_800480c8/*SDRAM*/ = 0;

  zero_offset = 0;
  loop_count = 0x66;
  do {
    *(uint8_t *)(zero_offset + -0x7ffb7f32) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f31) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f30) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f2f) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f2e) = 0;
    loop_count = loop_count + -1;
    zero_offset = zero_offset + 5;
  } while (-1 < loop_count);

  zero_offset = test_bit_13_of_dat_800482d4();
  while (zero_offset == 0) {
    zero_offset = test_bit_13_of_dat_800482d4();
  }
  zero_offset = test_bit_16_of_status_word();
  if (zero_offset == 0) {
    set_status_code_based_on_checks(0);
    result = 0xffffffff;
  }
  else {
    result = run_sequential_init_checks();
  }
  set_bit_2_in_dat_800482d4_100f1d40(0);
  return result;
}
