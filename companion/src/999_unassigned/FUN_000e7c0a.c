/* @k10d FUN_000e7c0a @ 0x000e7c0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint8_t FUN_000e7c0a(void)

{
  int iVar1;
  
  IO8(0x3c06b) = 0;
  IO8(0x3c02f) = 0;
  BITS8(0x3c067).b1 = 0;
  compute_status_code_from_flags();
  if ((BITS8(0x3c003).b4 == 0)) {
    IO8(0x3c060) = 4;
    if ((((BITS8(0x3c00b).b3 == 0)) || ((BITS8(0x3c00b).b1 != 0))) || ((BITS8(0x3c00b).b2 != 0))) {
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  else {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
    }
    IO8(0x3c064) = reset_state_by_mode(IO8(0x3c061),0);
    IO8(0x3c065) = IO8(0x3c24e);
    if ((BITS8(0x3c066).b0 == 0)) {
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
    iVar1 = check_state_condition();
    if (iVar1 == 1) {
      IO8(0x3c060) = 3;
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
      if ((BITS8(0x3c000).b6 != 0)) {
        IO8(0x3c065) = 1;
      }
      IO8(0x3c06b) = IO8(0x3c065);
    }
    else {
      IO8(0x3c060) = 2;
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
      IO8(0x3c06b) = IO8(0x3c064);
    }
    if ((BITS8(0x3c00b).b3 != 0)) {
      BITS8(0x3c00b).b3 = 0;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    }
  }
  update_status_flags_from_code();
  return IO8(0x3c06b);
}
