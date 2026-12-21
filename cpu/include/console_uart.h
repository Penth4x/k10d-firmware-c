#ifndef K10D_CONSOLE_UART_H
#define K10D_CONSOLE_UART_H

#include <stdint.h>

/*
 * ConsoleUart (flat C module, 7 functions) — UART console driver.
 * Consolidated from cpu/src/051_console_uart_driver/ (7 functions).
 */

void     uart_init(void);
void     console_putchar(uint8_t ch);
void     console_uart_init(void);
void     console_puts(char *str);
void     console_printf(void *fmt, ...);
uint32_t console_trace_enter_noop(uint32_t arg);
uint32_t console_trace_exit_noop(uint32_t arg);

#endif /* K10D_CONSOLE_UART_H */
