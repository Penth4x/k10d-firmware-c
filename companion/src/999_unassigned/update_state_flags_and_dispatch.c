/* @k10d update_state_flags_and_dispatch @ 0x000e7e68
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a cluster of global state variables and flag bits, conditionally dispatching
 *   events via write_byte_to_ram_and_call_two_routines.
 * summary:
 *   The function manipulates several global variables (DAT_0003c0xx) and calls
 *   reset_state_by_mode to derive new values for them. It conditionally invokes
 *   write_byte_to_ram_and_call_two_routines with a constant first argument (10) and a
 *   modified flag byte, suggesting an event or notification mechanism. The function returns
 *   the updated value of DAT_0003c06b.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

byte update_state_flags_and_dispatch(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar1 = false;
  IO8(0x3c06b) = 0;
  IO8(0x3c02f) = 0;
  BITS8(0x3c067).b1 = 0;
  compute_status_code_from_flags();
  if ((BITS8(0x3c003).b4 == 0)) {
    if ((BITS8(0x3c086).b2 != 0)) {
      if ((BITS8(0x3c00f).b6 == 0)) {
        call_subroutine_with_arg_9();
      }
      IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),0);
      IO8(0x3c065) = IO8(0x3c24e);
      if ((IO8(0x3c066) & 1) == 0) {
        IO8(0x3c062) = IO8(0x3c244);
        IO8(0x3c076) = IO8(0x3c240);
        IO8(0x3c063) = IO8(0x3c245);
        IO8(0x3c077) = IO8(0x3c241);
      }
      else {
        IO8(0x3c062) = IO8(0x3c246);
        IO8(0x3c076) = IO8(0x3c242);
        IO8(0x3c063) = IO8(0x3c247);
        IO8(0x3c077) = IO8(0x3c243);
      }
    }
    IO8(0x3c060) = '\x04';
    if ((((BITS8(0x3c00b).b3 == 0)) || ((BITS8(0x3c00b).b1 != 0))) || ((BITS8(0x3c00b).b2 != 0))) {
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  else {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
    }
    bVar3 = IO8(0x3c065);
    bVar2 = IO8(0x3c064);
    if ((BITS8(0x3c086).b2 == 0)) {
      if ((BITS8(0x3c000).b6 == 0)) {
        if (IO8(0x3c060) == '\x02') {
          if ((BITS8(0x3c00b).b1 == 0)) {
            BITS8(0x3c00b).b3 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b2 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b1 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b3 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),1);
          if ((IO8(0x3c066) & 1) == 0) {
            IO8(0x3c062) = IO8(0x3c244);
            IO8(0x3c076) = IO8(0x3c240);
          }
          else {
            IO8(0x3c062) = IO8(0x3c246);
            IO8(0x3c076) = IO8(0x3c242);
          }
          IO8(0x3c06b) = IO8(0x3c064);
          if (IO8(0x3c064) < bVar2) {
            bVar1 = true;
          }
        }
        else {
          if ((BITS8(0x3c00b).b2 == 0)) {
            BITS8(0x3c00b).b3 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b1 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b2 = 1;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            BITS8(0x3c00b).b3 = 0;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          }
          IO8(0x3c065) = reset_state_by_mode(IO8(0x3c061),2);
          if ((IO8(0x3c066) & 1) == 0) {
            IO8(0x3c063) = IO8(0x3c245);
            IO8(0x3c077) = IO8(0x3c241);
          }
          else {
            IO8(0x3c063) = IO8(0x3c247);
            IO8(0x3c077) = IO8(0x3c243);
          }
          IO8(0x3c06b) = IO8(0x3c065);
          if (IO8(0x3c065) < bVar3) {
            bVar1 = true;
          }
        }
      }
      else {
        IO8(0x3c060) = '\x02';
        if ((BITS8(0x3c00b).b1 == 0)) {
          BITS8(0x3c00b).b3 = 1;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          BITS8(0x3c00b).b2 = 0;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          BITS8(0x3c00b).b1 = 1;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          BITS8(0x3c00b).b3 = 0;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
        }
        IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),1);
        IO8(0x3c06b) = IO8(0x3c064);
        if ((IO8(0x3c066) & 1) == 0) {
          IO8(0x3c062) = IO8(0x3c244);
          IO8(0x3c076) = IO8(0x3c240);
        }
        else {
          IO8(0x3c062) = IO8(0x3c246);
          IO8(0x3c076) = IO8(0x3c242);
        }
      }
    }
    else {
      bVar1 = true;
    }
    if ((BITS8(0x3c00b).b3 != 0)) {
      BITS8(0x3c00b).b3 = 0;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
    if ((bVar1) && ((BITS8(0x3c067).b6 == 0))) {
      FUN_000e7c0a();
    }
    else {
      update_status_flags_from_code();
    }
  }
  if ((IO8(0x3c066) & 0x40) == 0) {
    check_flag_and_call_subroutine_000f0594();
    write_conditional_byte_to_0x89();
  }
  if ((BITS8(0x3c02b).b7 != 0)) {
    if ((BITS8(0x3c003).b4 == 0)) {
      IO8(0x3c066) = IO8(0x3c066) & 0x7f;
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 0x80;
    }
    if ((BITS8(0x3c000).b6 == 0)) {
      BITS8(0x3c067).b3 = 0;
    }
    else {
      BITS8(0x3c067).b3 = 1;
    }
  }
  return IO8(0x3c06b);
}
