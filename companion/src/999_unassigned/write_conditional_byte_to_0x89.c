/* @k10d write_conditional_byte_to_0x89 @ 0x000f31bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally writes a single byte to address 0x89 based on flag checks and a selector
 *   value.
 * summary:
 *   Checks three global flags (DAT_0003c126, DAT_0003c143, DAT_00000008). If all are set,
 *   it determines a byte value for DAT_0003c13c based on DAT_0003c003 and DAT_0003c060,
 *   then calls send_two_byte_command_with_payload to write that byte to offset 0x89. The
 *   specific meaning of the flags and the target address 0x89 is not determinable from the
 *   provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void write_conditional_byte_to_0x89(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) &&
     (bVar1 = IO8(0x8), (bVar1 & 2) != 0)) {
    if ((BITS8(0x3c003).b4 == 0)) {
      IO8(0x3c13c) = 0x53;
    }
    else if (IO8(0x3c060) == '\x03') {
      IO8(0x3c13c) = IO8(0x3c1ef);
    }
    else if (IO8(0x3c060) == '\x02') {
      IO8(0x3c13c) = IO8(0x3c1ee);
    }
    else {
      IO8(0x3c13c) = 0x53;
    }
    send_two_byte_command_with_payload(0x89,0x24,(volatile void *)&DAT_0003c13c,1);
  }
  return;
}
