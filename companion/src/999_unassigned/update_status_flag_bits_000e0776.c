/* @k10d update_status_flag_bits_000e0776 @ 0x000e0776
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates specific bits in DAT_0003c123 based on conditions in other status bytes and
 *   returns a bit from DAT_0003c133.
 * summary:
 *   The function checks bit 7 of DAT_0003c127 and bit 0 of DAT_0003c02f to determine which
 *   branch to take. It conditionally calls clear_flag_and_call_handler_000e0812 or
 *   check_and_set_flag_pair and then sets or clears bits 7 and 5 of DAT_0003c123 based on
 *   values in DAT_0003c12d, DAT_0003f283, and DAT_0003c128. Finally, it returns bit 0 of
 *   DAT_0003c133.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

byte update_status_flag_bits_000e0776(void)

{
  if ((IO8(0x3c127) & 0x80) != 0) {
    if ((IO8(0x3c02f) & 1) == 0) {
      if ((IO8(0x3c128) & 0x80) != 0) {
        clear_flag_and_call_handler_000e0812();
        if ((IO8(0x3c12d) & 0x10) == 0) {
          IO8(0x3c123) = IO8(0x3c123) & 0x7f;
        }
        else {
          IO8(0x3c123) = IO8(0x3c123) | 0x80;
        }
      }
      if ((IO8(0x3f283) & 8) == 0) {
        IO8(0x3c123) = IO8(0x3c123) & 0xdf;
      }
      else if ((IO8(0x3c12d) & 8) == 0) {
        IO8(0x3c123) = IO8(0x3c123) & 0xdf;
      }
      else {
        IO8(0x3c123) = IO8(0x3c123) | 0x20;
      }
    }
    else {
      if ((IO8(0x3c128) & 0x80) != 0) {
        check_and_set_flag_pair();
        IO8(0x3c123) = IO8(0x3c123) & 0x7f;
      }
      IO8(0x3c123) = IO8(0x3c123) & 0xdf;
    }
  }
  return IO8(0x3c133) & 1;
}
