#ifndef K10D_SENSOR_PIPELINE_OPS_H
#define K10D_SENSOR_PIPELINE_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SensorPipelineOps (24 flat C three-channel AE/readout metrics, sensor buffer state machine,
 * polling/dispatch helpers). Consolidated from cpu/src/236_ae_settings_manager/.
 * Clears the entire directory. Zero vtables, zero inheritance, zero cpu/gen refs.
 */

void sp_check_and_set_flag_0x214_104cb468(int param_1);
void sp_check_and_set_flag_0x214_104cb49e(int param_1);
void sp_check_and_set_flag_0x214_104cb55e(int param_1);
void sp_check_flag_and_call_helper_104cb608(int param_1);
uint32_t sp_compute_three_channel_metric(int param_1,int param_2,int *param_3,int *param_4,int *param_5);
void sp_dispatch_mode_transition_handler_104cbb46(int param_1);
void sp_dispatch_state_machine_on_param(int param_1);
void sp_init_object_with_seven_allocs(int param_1);
void sp_poll_status_and_dispatch_event_104cbf40(int param_1);
void sp_poll_status_and_dispatch_event_104cc18c(int param_1);
void sp_poll_status_and_set_error_code_104cc064(int param_1);
void sp_poll_status_and_set_error_code_104cc298(int param_1);
void sp_process_buffer_state_transition_104cc440(int param_1);
void sp_process_sensor_readout_buffer_104cb0b2(int param_1);
void sp_process_sensor_readout_request_104cc5aa(int param_1);
int sp_process_sensor_readout_status(int param_1);
uint32_t sp_process_two_point_event(int param_1,uint32_t *param_2,uint8_t *param_3,void *param_4);
void sp_set_object_flags_and_call_helper(int param_1);
uint32_t sp_set_object_state_and_notify(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
void sp_set_status_code_and_flag(int param_1);
void sp_store_query_result_and_flag(int param_1);
void sp_store_value_and_constant_in_struct(int param_1);
void sp_store_value_at_offset_0x214(int param_1);
void sp_update_object_state_flags_104cb594(int param_1);

#endif /* K10D_SENSOR_PIPELINE_OPS_H */