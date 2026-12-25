#ifndef K10D_SENSOR_PIPELINE_OPS_H
#define K10D_SENSOR_PIPELINE_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SensorPipelineOps (24 flat C three-channel AE/readout metrics, sensor buffer state machine,
 * polling/dispatch helpers). Consolidated from cpu/src/236_ae_settings_manager/.
 * Clears the entire directory. Zero vtables, zero inheritance, zero cpu/gen refs.
 */

void sp_scan_media_mode_1(int param_1);
void sp_scan_media_mode_2(int param_1);
void sp_scan_media_mode_0(int param_1);
void sp_sync_catalog_and_set_result(int param_1);
uint32_t sp_compute_three_channel_metric(int param_1,int param_2,int *param_3,int *param_4,int *param_5);
void sp_dispatch_catalog_mode_query(int param_1);
void sp_dispatch_state_machine_on_param(int param_1);
void sp_init_object_with_seven_allocs(int param_1);
void sp_poll_catalog_dispatch_mode(int param_1);
void sp_poll_catalog_evt_loop(int param_1);
void sp_poll_catalog_dispatch_state(int param_1);
void sp_poll_catalog_dispatch_params(int param_1);
void sp_process_buffer_state_transition(int param_1);
void sp_process_sensor_readout_buffer(int param_1);
void sp_process_sensor_readout_request(int param_1);
int sp_process_sensor_readout_status(int param_1);
uint32_t sp_process_two_point_event(int param_1,uint32_t *param_2,uint8_t *param_3,void *param_4);
void sp_set_object_flags_and_call_helper(int param_1);
uint32_t sp_set_object_state_and_notify(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
void sp_set_status_code_and_flag(int param_1);
void sp_store_query_result_and_flag(int param_1);
void sp_store_value_and_constant_in_struct(int param_1);
void sp_store_value_at_offset_0x214(int param_1);
void sp_select_catalog_entry_and_flag(int param_1);

#endif /* K10D_SENSOR_PIPELINE_OPS_H */