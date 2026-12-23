#ifndef K10D_RTOS_BRIDGE_H
#define K10D_RTOS_BRIDGE_H

#include <stdbool.h>
#include <stdint.h>

/* REALOS/uITRON kernel wrappers — exact signatures matching cpu/include/funcs.h
 * and cpu/src/rtos/rtos_kernel_misc.c:
 *   call_kernel_with_zero_arg()          -> REALOS get_tid() (0 outside task ctx)
 *   check_kernel_call_success_10459fea() -> REALOS dly_tsk(ms) == E_OK (bool)
 */
extern int      call_kernel_with_zero_arg(void);
extern bool     check_kernel_call_success_10459fea(uint32_t timeout_val);

/* Shared custom/k10d_lua_ui.c RTOS dispatch-legality guard & uptime clock */
extern int      k10d_rtos_dispatch_legal(void);
extern uint32_t k10d_uptime_ms_low(void);

#endif /* K10D_RTOS_BRIDGE_H */
