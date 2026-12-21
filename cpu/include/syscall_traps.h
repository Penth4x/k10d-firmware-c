/* syscall_traps.h (generated) — thunks that re-trap kernel syscalls via int #0x40. */
#ifndef SYSCALL_TRAPS_H
#define SYSCALL_TRAPS_H
#include "stdint.h"
uint32_t __trap_call_kernel_service_with_param(void *service_arg);
uint32_t __trap_get_task_timeout_value(int task_id, short *timeout_out);
uint32_t __trap_cancel_timeout_queue_entry(int entry_index);
uint32_t __trap_terminate_task_by_id_100108f0(int task_id);
#endif
