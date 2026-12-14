/* @k10d reset_state_by_mode @ 0x000ecede
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Resets a block of state variables and calls mode-specific routines based on param_2.
 * summary:
 *   The function stores param_1 into DAT_0003c25a and checks a flag in DAT_0003f3f2. If the
 *   flag is clear, it resets counters DAT_0003c24c and DAT_0003c24e to 4, clears other
 *   state variables, and sets bit 7 of DAT_0003c00b. It branches on param_2 (0, 1, or 2) to
 *   call update_state_and_wait or wait_and_update_state_flags and sets DAT_0003c25b
 *   accordingly. It then adjusts offsets in DAT_0003c228-22a based on flags and calls
 *   select_value_by_index and select_index_from_flags. Finally, it clears bit 7 of
 *   DAT_0003c00b and calls write_masked_field_and_call_two_routines.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

int reset_state_by_mode(uint16_t param_1,int param_2)

{
  signed char cVar1;
  signed char cVar2;
  int iVar3;
  short sStack_1e;
  
  sStack_1e = 4;
  IO8(0x3c25a) = (undefined1)param_1;
  if ((IO8(0x3f3f2) & 1) == 0) {
    if ((param_2 == 0) || (param_2 == 1)) {
      IO8(0x3c24d) = IO8(0x3c24c);
      IO8(0x3c24c) = 4;
    }
    if ((param_2 == 0) || (param_2 == 2)) {
      IO8(0x3c24f) = IO8(0x3c24e);
      IO8(0x3c24e) = 4;
    }
    IO8(0x3c1ec) = IO8(0x3c1ec) & 0x1f;
    IO8(0x3c256) = 0;
    IO8(0x3c257) = 0;
    IO8(0x3c252) = '\0';
    IO8(0x3c253) = '\0';
    IO8(0x3c00b) = IO8(0x3c00b) | 0x80;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    if (param_2 == 0) {
      IO8(0x3c25b) = 0;
      update_state_and_wait();
      wait_and_update_state_flags();
    }
    else if (param_2 == 1) {
      IO8(0x3c25b) = 1;
      update_state_and_wait();
    }
    else {
      IO8(0x3c25b) = 2;
      wait_and_update_state_flags();
    }
    if ((IO8(0x3c02b) & 0x80) == 0) {
      dispatch_state_transition_000ed122(param_2);
      IO8(0x3c251) = IO8(0x3ce0a) - IO8(0x3c02d);
      if ((IO8(0x3c066) & 1) == 0) {
        IO8(0x3c252) = '\x02';
        IO8(0x3c253) = '\x02';
      }
      if ((((IO8(0x3c022) & 0x20) != 0) && ((IO8(0x3c036) & 1) == 0)) && ((IO8(0x3c066) & 1) == 0))
      {
        IO8(0x3c252) = IO8(0x3c252) + -1;
        IO8(0x3c253) = IO8(0x3c253) + -1;
      }
    }
    IO8(0x3c00b) = IO8(0x3c00b) & 0x7f;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    write_masked_field_and_call_two_routines(0xf,0);
    if ((param_2 == 0) || (param_2 == 2)) {
      IO8(0x3c25b) = 2;
      compute_sixteen_byte_table();
      select_value_by_index(param_1);
      cVar1 = IO8(0x3c228) + IO8(0x3c253);
      IO8(0x3c228) = cVar1 + -8;
      cVar2 = IO8(0x3c229) + IO8(0x3c253);
      IO8(0x3c229) = cVar2 + -8;
      IO8(0x3c22a) = IO8(0x3c22a) + IO8(0x3c253) + -8;
      if ((IO8(0x3c020) & 0x20) == 0) {
        IO8(0x3c228) = cVar1 + -0xb;
        IO8(0x3c229) = cVar2 + -0xb;
      }
      if ((IO8(0x3c1ec) & 2) != 0) {
        IO8(0x3c228) = IO8(0x3c228) + -2;
        IO8(0x3c229) = IO8(0x3c229) + -2;
      }
      sStack_1e = select_index_from_flags();
    }
    if ((param_2 == 0) || (param_2 == 1)) {
      IO8(0x3c25b) = 1;
      compute_sixteen_byte_table();
      select_value_by_index(param_1);
      cVar1 = IO8(0x3c228) + IO8(0x3c252);
      IO8(0x3c228) = cVar1 + -7;
      cVar2 = IO8(0x3c229) + IO8(0x3c252);
      IO8(0x3c229) = cVar2 + -7;
      IO8(0x3c22a) = IO8(0x3c22a) + IO8(0x3c252) + -7;
      if ((IO8(0x3c020) & 0x20) == 0) {
        IO8(0x3c228) = cVar1 + -10;
        IO8(0x3c229) = cVar2 + -10;
      }
      if ((IO8(0x3c1ec) & 2) != 0) {
        IO8(0x3c228) = IO8(0x3c228) + -2;
        IO8(0x3c229) = IO8(0x3c229) + -2;
      }
      sStack_1e = select_index_from_flags();
    }
    iVar3 = (int)sStack_1e;
  }
  else {
    IO8(0x3c24c) = 4;
    IO8(0x3c24e) = 4;
    iVar3 = 4;
  }
  return iVar3;
}
