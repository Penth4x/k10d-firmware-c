/* lens_ops_4.c - Companion Lens Operations Part 4 (0x0e0a8a, 0x0e0d92)
 * Separated from lens_ops_2.c to prevent GCC optimization drift across
 * caller/callee boundaries.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d lens_update_state_machine_flags @ 0x000e0a8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Evaluates multiple status flags to set a state variable and calls associated handlers.
 * summary:
 *   The function branches on bit 7 of DAT_0003c004. In the else branch, it performs a
 *   complex series of checks on DAT_0003c100, DAT_0003c107, and DAT_0003f505 to determine a
 *   value for _DAT_0003c126 (ranging from 1 to 0x3018). It calls various subroutines (e.g.,
 *   lens_handler_0e0eb0, lens_handler_0e0edc) depending on the specific flag combinations. It concludes
 *   by calling lens_dispatch_state_machine.
 * @end */
void __attribute__((noinline, noipa)) lens_update_state_machine_flags(void)

{
  int iVar1;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  lens_update_status_flags_call();
  lens_reset_state_block(0);
  cc_busy_wait_on_mode_flag(10);
  if ((BITS8(0x3c004).b7 == 0)) {
    IO16(0x3c126) = 4;
    lens_read_3c008_2();
  }
  else {
    lens_reset_state_block(1);
    lens_initialize_system_state();
    lens_dispatch_on_status_flags();
    iVar1 = lens_subtract_popcount(IO8(0x3c100) >> 3,2);
    if ((iVar1 == 0) && (iVar1 = lens_subtract_popcount(IO8(0x3c10f) & 7,2), iVar1 == 0)) {
      if (((IO8(0x3c100) & 7) == 0) ||
         (((IO8(0x3c107) & 0x20) != 0 && ((IO8(0x3f505) & 0x10) != 0)))) {
        IO16(0x3c126) = 8;
      }
      else {
        IO16(0x3c126) = 0x28;
        lens_initialize_state_variables();
      }
      if ((IO8(0x3c107) & 0x20) != 0) {
        if (IO16(0x3c126) == 8) {
          lens_init_state_fill_buffer_3c113();
          if (((IO8(0x3c114) & 0x80) == 0) || ((IO8(0x3f505) & 4) != 0)) {
            if ((IO8(0x3c114) & 0x20) == 0) {
              IO16(0x3c126) = 0x18;
            }
            else {
              lens_init_state_and_fill_buffer();
              IO16(0x3c126) = 0x1018;
              if ((BITS8(0x3f3f2).b1 == 0)) {
                if ((BITS8(0x3c143).b6 != 0)) {
                  IO16(0x3c126) = 0x3018;
                }
              }
              else {
                IO8(0x3c128) = 0;
              }
            }
          }
          else {
            IO16(0x3c126) = 0x98;
          }
        }
        else if (((IO8(0x3f505) & 4) == 0) && ((IO8(0x3f505) & 8) == 0)) {
          lens_write_zero();
          lens_init_state_fill_buffer_3c100();
          IO16(0x3c126) = 0x198;
        }
      }
    }
    else {
      IO16(0x3c126) = 1;
    }
    lens_dispatch_on_flag_bits();
  }
  lens_dispatch_state_machine();
  companion_write_ps(uStack_18);
  return;
}

/* @k10d lens_dispatch_on_flag_bits @ 0x000e0d92
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Calls a setup routine then branches to one of three handlers based on bits in two flag
 *   bytes.
 * summary:
 *   First calls lens_set_ram_flags_counters unconditionally. Then inspects bit 7 of
 *   DAT_0003c127; if set, calls write_masked_field_and_call_two_routines(0x17,0xf0). If bit
 *   7 is clear, checks bit 5 of DAT_0003c127 and bit 5 of DAT_0003c126 plus bit 6 of
 *   DAT_0003c143 to select between lens_read_3c008 and lens_clear_set_flag_403_b4. The
 *   DAT globals are unknown flag/state bytes; no MMIO or known subsystem is touched
 *   directly.
 * @end */
void __attribute__((noinline, noipa)) lens_dispatch_on_flag_bits(void)

{
  lens_set_ram_flags_counters();
  if ((IO8(0x3c127) & 0x80) == 0) {
    if ((IO8(0x3c127) & 0x20) == 0) {
      if (((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) {
        lens_read_3c008();
      }
      else {
        lens_clear_set_flag_403_b4();
      }
    }
    else {
      lens_clear_set_flag_403_b4();
    }
  }
  else {
    write_masked_field_and_call_two_routines(0x17,0xf0);
  }
  return;
}
