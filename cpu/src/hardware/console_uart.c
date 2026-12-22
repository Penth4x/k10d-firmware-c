/*
 * ConsoleUart (flat C module, 7 functions) — UART console driver.
 * Consolidated from cpu/src/051_console_uart_driver/ (7 functions).
 */
#include "console_uart.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_lib_ops.h"

/* @k10d uart_init @ 0x103b7608
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_config_bytes_to_ram_0x60)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed sequence of configuration values to RAM addresses 0x60 through 0x67.
 * summary:
 *   The function sets specific byte values at addresses 0x60-0x67, including 0x10 at 0x64,
 *   0x83 at 0x67, 0x30 at 0x63, and 0x13 at 0x62, while clearing bytes at 0x60, 0x61, and
 *   0x66. No callees are present, and the specific peripheral or subsystem these addresses
 *   control is not identified in the pseudocode or brief.
 * @end */
void uart_init(void)

{
  byte bVar2;

  (void)DAT_00000061;
  uRam00000062 = 0;
  uRam00000064 = 0x10;
  bRam00000066 = 0;
  uRam00000067 = 0;
  bVar2 = uRam00000067;
  uRam00000067 = bVar2 | 0x80;
  bVar2 = uRam00000067;
  uRam00000067 = bVar2 | 3;
  uRam00000063 = 0x30;
  uRam00000062 = 0x13;
  DAT_00000060 = 0;
  DAT_00000061 = 0;
  return;
}

/* @k10d console_putchar @ 0x103b764c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_tx_ready_write_byte)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Spins until bit 3 of DAT_00000060 is set, then writes param_1 to DAT_00000061.
 * summary:
 *   The function polls DAT_00000060 in a do-while loop until bit 3 (value 8) is set. It
 *   then stores the input byte param_1 into DAT_00000061. The globals DAT_00000060 and
 *   DAT_00000061 are not identified in the project brief, but the pattern of polling a
 *   status bit and writing a data byte is consistent with a UART or serial port transmit
 *   operation. No other callees are present.
 * @end */
void console_putchar(uint8_t param_1)

{
  do {
  } while ((DAT_00000060 & 8) == 0);
  DAT_00000061 = param_1;
  return;
}

/* @k10d call_subroutine_103b7608 @ 0x103b766c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Invokes the single callee uart_init and returns.
 * summary:
 *   This function is a one-line wrapper that calls uart_init with no arguments and returns
 *   void. It is invoked as virtual method slot 2 of class cls_105a020c. No other side
 *   effects or state changes are visible in the pseudocode.
 * @end */
void console_uart_init(void)

{
  uart_init();
  return;
}

/* @k10d console_puts @ 0x103b7674
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed print_string_with_crlf)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Prints a null-terminated string character-by-character, expanding CR to CRLF.
 * summary:
 *   Iterates over the input string until a null terminator. For each character, it calls
 *   console_putchar to output the byte; if the byte is a carriage return (0x0d), it also
 *   outputs a line feed (0x0a) immediately after. This is a standard console/UART string
 *   output routine with CRLF translation.
 * @end */
void console_puts(char *param_1)

{
  char cVar1;

  cVar1 = *param_1;
  while (cVar1 != '\0') {
    if ((cVar1 == '\r') || (cVar1 == '\n')) {
      console_putchar(0xd);
      console_putchar(10);
      cVar1 = param_1[1];
    }
    else {
      console_putchar(cVar1);
      cVar1 = param_1[1];
    }
    param_1 = param_1 + 1;
  }
  return;
}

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
void console_printf(void *param_1,...)

{
  int iVar1;
  uint8_t auStack_118 [256];
  iVar1 = rt_format_string_to_buffer_1054542a(auStack_118,param_1,(char *)&param_1 + 4);
  if ((0 < iVar1) && (iVar1 < 0x100)) {
    auStack_118[iVar1] = 0;
    console_puts((char *)auStack_118);
  }
  return;
}

/* @k10d empty_stub_function_103b76f0 @ 0x103b76f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
uint32_t console_trace_enter_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_noop_stub_103b76f2 @ 0x103b76f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
uint32_t console_trace_exit_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
