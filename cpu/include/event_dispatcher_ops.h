#ifndef K10D_EVENT_DISPATCHER_OPS_H
#define K10D_EVENT_DISPATCHER_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * EventDispatcherOps (12 flat C event dispatcher / IRQ post helpers).
 * Consolidated from cpu/src/262_event_dispatcher/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

uint32_t edsp_call_helper_with_fixed_args_104fb03c(void *param_1);
uint32_t edsp_call_helper_with_fixed_args_104fb04c(void *param_1);
uint32_t edsp_check_and_acknowledge_irq_source_104fac34(void *param_1);
uint32_t edsp_clock_tick_post_a(void *param_1);
uint32_t edsp_clock_tick_post_c(void *param_1);
uint32_t edsp_event_dispatcher(cls_105d4190 *obj, int event_id, uint32_t event_data);
uint32_t edsp_imgp_irq_post(void *param_1);
void edsp_invoke_vtable_slot_by_flag_104fa86a(int param_1,int param_2);
void edsp_invoke_vtable_slot_by_flag_104fa8a0(int param_1,int param_2);
uint32_t edsp_poll_three_irq_status_words(void *param_1);
uint32_t edsp_rescon0_irq_post(void *param_1);
uint32_t edsp_rescon1_irq_post(void *param_1);

#endif /* K10D_EVENT_DISPATCHER_OPS_H */