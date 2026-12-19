/* @k10d cpucom_ring_test_cancel_key @ 0x104675b8
 * name: verified (renamed from call_helper_with_byte_and_ptr_104675b8)
 * unit: 146_firmware_update
 * purpose:
 *   Tests the cancel key bit in the CPUCOM key-state offset array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t cpucom_ring_test_cancel_key(uint32_t raw_self)

{
  uint32_t uval1;
  
  uval1 = test_bit_in_offset_array(raw_self,_DAT_105a7f68/*ROM*/ & 0xff,DAT_105a7f6c/*ROM*/);
  return uval1;
}
