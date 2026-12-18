/* @k10d conditional_copy_and_send_byte @ 0x000f6f24
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Copies a value from DAT_0003cd5f to DAT_0003c13c and passes it to
 *   send_two_byte_command_with_payload if specific flag and value conditions are met.
 * summary:
 *   Checks if bit 6 of DAT_0003c128 is set and if DAT_0003cd5f is not -1. If both are true,
 *   it stores DAT_0003cd5f into DAT_0003c13c and calls send_two_byte_command_with_payload
 *   with arguments 0x89, 0x10, a pointer to DAT_0003c13c, and 1. The role of the globals
 *   and the callee is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void conditional_copy_and_send_byte(void)

{
  if (((BITS8(0x3c128).b6 != 0)) && (IO8(0x3cd5f) != 0xff)) {
    IO8(0x3c13c) = IO8(0x3cd5f);
    send_two_byte_command_with_payload(0x89,0x10,(volatile void *)&DAT_0003c13c,1);
  }
  return;
}
