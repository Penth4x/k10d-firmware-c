/* @k10d console_printf @ 0x103b76a6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed print_formatted_message)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Formats up to four arguments into a 256-byte stack buffer and prints the result if the
 *   length is between 1 and 255.
 * summary:
 *   Calls format_string_to_buffer_1054542a to format param_1 (format string) with
 *   param_2..param_4 into auStack_118. If the returned length is in (0, 0x100), it null-
 *   terminates the buffer and passes it to console_puts for output. The callees' specific
 *   roles (e.g., vsprintf, console_puts) are not independently verified, so the function is
 *   described mechanically as a formatted-output helper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void console_printf(void *param_1,...)

{
  int iVar1;
  uint8_t auStack_118 [256];
  iVar1 = format_string_to_buffer_1054542a(auStack_118,param_1,(char *)&param_1 + 4);
  if ((0 < iVar1) && (iVar1 < 0x100)) {
    auStack_118[iVar1] = 0;
    console_puts(auStack_118);
  }
  return;
}
