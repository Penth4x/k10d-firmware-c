#ifndef K10D_AE_METERING_OPS_H
#define K10D_AE_METERING_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * AeMeteringOps (9 flat C AE metering/exposure evaluation helpers).
 * Consolidated from cpu/src/235_settings_menu/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

uint32_t am_build_and_send_command_packet_104ca462(int param_1,int param_2,int param_3,int param_4);
int am_build_and_send_event_packet_104c9df2(int param_1,int param_2,uint32_t *param_3,uint32_t param_4,uint16_t param_5,
                uint32_t param_6,uint32_t param_7);
void am_build_pair_comparison_record(int param_1,void *param_2,int param_3);
void am_compute_orientation_adjustment(int param_1);
uint32_t am_evaluate_exposure_conditions(int param_1);
int am_process_ae_metering_update(int param_1,void *param_2,int param_3,int param_4,int param_5);
int am_process_sensor_readout_request_104ca646(int param_1,void *param_2,int param_3,int param_4,int param_5);
uint32_t am_process_two_point_pair(int param_1,uint8_t *param_2,uint32_t *param_3,int param_4,int param_5);
uint32_t am_query_setting_status_code(int param_1,int param_2,int param_3,int param_4,int param_5);

#endif /* K10D_AE_METERING_OPS_H */