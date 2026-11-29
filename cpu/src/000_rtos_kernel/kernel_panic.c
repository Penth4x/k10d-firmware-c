/* @k10d kernel_panic @ 0x1000f460
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed report_rtos_error_and_hang)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Iterates over registered error handlers to report an error code, then enters an
 *   infinite loop.
 * summary:
 *   The function checks a count at DAT_10011d18 and, if non-zero, calls a series of
 *   function pointers from the table at PTR_DAT_10011cb8, passing 0x10, the two input
 *   parameters, and a value from the table. After the loop, it executes an infinite do-
 *   while loop, effectively halting the processor. This behavior is consistent with a
 *   kernel panic or fatal error handler in the RTOS kernel module.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void kernel_panic(uint32_t error_code, uint32_t error_detail)

{
  int handler_index;
  int entry_offset;

  handler_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    entry_offset = 0;
    do {
      /* handler fn is at table_base + entry_offset + 8 (12-byte stride);
         4th arg is the shared field at table_base + 4 */
      ((vtbl_entry*)((char*)PTR_DAT_10011cb8 + entry_offset))[1].fn
                (0x10, error_code, error_detail,
                 *(uint32_t *)((char*)PTR_DAT_10011cb8 + 4));
      handler_index = handler_index + 1;
      entry_offset = entry_offset + 0xc;
    } while (handler_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}
