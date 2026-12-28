#ifndef K10D_RTOS_BRIDGE_H
#define K10D_RTOS_BRIDGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* REALOS/uITRON kernel wrappers — exact signatures matching cpu/include/funcs.h:2630-2631
 * and cpu/src/rtos/rtos_kernel_misc.c:50. (funcs.h pulls in gnu-compat/frv_intrinsics.h
 * gnu89 typedefs that conflict with C99/LVGL/Lua headers, so custom/*.c share this single
 * bridge header instead of hand-declaring prototypes in each .c file.)
 */
extern int      call_kernel_with_zero_arg(void);
extern bool     check_kernel_call_success_10459fea(uint32_t timeout_val);
extern uint32_t __trap_call_kernel_service_at_0x1000d3ce(void);
extern uint32_t __trap_call_kernel_service_at_0x1000d3e8(void);

/* Shared custom/k10d_lua_ui.c RTOS dispatch-legality guard, uptime clock & anti-wedge supervisor */
extern int      k10d_rtos_dispatch_legal(void);
extern uint32_t k10d_uptime_ms_low(void);
extern void     k10d_ui_heartbeat(void);
extern void     k10d_ui_op_begin(const char *op_name, uint32_t deadline_ms);
extern void     k10d_ui_op_end(void);
extern int      k10d_ui_abort_requested(void);
extern void     k10d_ui_request_abort(void);
extern void     k10d_ui_supervisor_tick(void);
extern size_t   k10d_ui_format_uipc(char *buf, size_t cap);

#endif /* K10D_RTOS_BRIDGE_H */
