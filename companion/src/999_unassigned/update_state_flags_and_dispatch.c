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
  IO8(0x3c067) = IO8(0x3c067) & 0xfd;
  compute_status_code_from_flags();
  if ((IO8(0x3c003) & 0x10) == 0) {
    if ((IO8(0x3c086) & 4) != 0) {
      if ((IO8(0x3c00f) & 0x40) == 0) {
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
    if ((((IO8(0x3c00b) & 8) == 0) || ((IO8(0x3c00b) & 2) != 0)) || ((IO8(0x3c00b) & 4) != 0)) {
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  else {
    if ((IO8(0x3c00f) & 0x40) == 0) {
      call_subroutine_with_arg_9();
    }
    bVar3 = IO8(0x3c065);
    bVar2 = IO8(0x3c064);
    if ((IO8(0x3c086) & 4) == 0) {
      if ((IO8(0x3c000) & 0x40) == 0) {
        if (IO8(0x3c060) == '\x02') {
          if ((IO8(0x3c00b) & 2) == 0) {
            IO8(0x3c00b) = IO8(0x3c00b) | 8;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            IO8(0x3c00b) = IO8(0x3c00b) & 0xfb;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            IO8(0x3c00b) = IO8(0x3c00b) | 2;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            IO8(0x3c00b) = IO8(0x3c00b) & 0xf7;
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
          if ((IO8(0x3c00b) & 4) == 0) {
            IO8(0x3c00b) = IO8(0x3c00b) | 8;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            IO8(0x3c00b) = IO8(0x3c00b) & 0xfd;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            IO8(0x3c00b) = IO8(0x3c00b) | 4;
            write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
            IO8(0x3c00b) = IO8(0x3c00b) & 0xf7;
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
        if ((IO8(0x3c00b) & 2) == 0) {
          IO8(0x3c00b) = IO8(0x3c00b) | 8;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          IO8(0x3c00b) = IO8(0x3c00b) & 0xfb;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          IO8(0x3c00b) = IO8(0x3c00b) | 2;
          write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
          IO8(0x3c00b) = IO8(0x3c00b) & 0xf7;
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
    if ((IO8(0x3c00b) & 8) != 0) {
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf7;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
    if ((bVar1) && ((IO8(0x3c067) & 0x40) == 0)) {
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
  if ((IO8(0x3c02b) & 0x80) != 0) {
    if ((IO8(0x3c003) & 0x10) == 0) {
      IO8(0x3c066) = IO8(0x3c066) & 0x7f;
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 0x80;
    }
    if ((IO8(0x3c000) & 0x40) == 0) {
      IO8(0x3c067) = IO8(0x3c067) & 0xf7;
    }
    else {
      IO8(0x3c067) = IO8(0x3c067) | 8;
    }
  }
  return IO8(0x3c06b);
}
