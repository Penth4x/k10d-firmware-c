/* @k10d FUN_000e68ca @ 0x000e68ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: This function may have set the stack pointer */

uint32_t FUN_000e68ca(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = evaluate_state_gate_flags();
  if (iVar2 != 0) {
    iVar2 = check_two_flag_conditions_000e6ab2();
    if (iVar2 != 1) {
      clear_dat_0003c01e();
      clear_flag_bits_in_globals_000e5f86();
      __EI();
      BITS8(0xf6).b7 = 0;
      call_five_unnamed_functions();
      if (((IO8(0x3c440) != '\x11') || ((BITS8(0x3c4de).b0 != 0))) || ((BITS8(0x3c4df).b3 != 0))) {
        BITS8(0x3c1eb).b1 = 1;
        process_state_flags_and_dispatch_000cb0c6();
        dispatch_mode_transition_000dfc72(1,0);
      }
      FUN_000ea316();
      call_single_helper();
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 | 0x80;
      BITS8(0x3c023).b1 = 1;
      IO8(0x3c022) = IO8(0x3c022) & 0x5f;
      BITS8(0x3c410).b2 = 1;
      IO8(0x3c038) = IO8(0x3c038) & 0xdd;
      do {
        clear_dat_0003c01e();
        __EI();
        run_camera_state_loop_000e4eaa();
        do {
          FUN_000e52be();
          clear_dat_0003c01e();
          __EI();
          wait_for_state_flag_clear();
          iVar2 = FUN_000e4d52();
        } while (iVar2 != 1);
      } while( true );
    }
    if ((((BITS8(0x3c05d).b5 == 0)) &&
        ((((IO8(0x3c447) != '\x01' && ((IO8(0x3c44a) != '\x01' || (IO8(0x3c455) <= IO8(0x3c041)))))
          && (((BITS8(0x3c4d0).b5 == 0) || (IO8(0x3c455) <= IO8(0x3c041))))) ||
         (bVar1 = IO8(0x1), (bVar1 & 2) != 0)))) &&
       ((IO8(0x3c392) != '\x02' || ((BITS8(0x3c391).b3 != 0))))) {
      IO8(0x3c038) = IO8(0x3c038) | 0x20;
      evaluate_state_transition();
      IO8(0x3c038) = IO8(0x3c038) & 0xdf;
    }
  }
  return 0;
}
