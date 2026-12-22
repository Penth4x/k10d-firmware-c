#ifndef K10D_CAPTURE_SEQ_OPS_H
#define K10D_CAPTURE_SEQ_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * CaptureSeqOps (34 capture sequence/display helpers from 097_/098_/100_)
 * Consolidated from 097_display_spi_state, 098_settings_manager, 100_settings_ui_manager (34 functions).
 * VA range: 0x1040e732..0x10425f3a.
 */

void populate_sixteen_byte_fields(int param_1,uint32_t param_2,uint32_t param_3,void *param_4);
void populate_sixteen_ui_fields(int param_1,uint32_t param_2,uint32_t param_3,void *param_4);
void build_and_register_menu_items(int param_1,uint32_t param_2,uint32_t param_3,void *param_4);
void populate_menu_item_strings(int param_1);
void populate_menu_with_eight_items(int param_1,uint32_t param_2,uint32_t param_3,void *param_4);
void cls_1059bcc8_delete(cls_1059e2e0 *param_1,uint param_2);
void free_object_if_flag_set_1040f668(int param_1,uint param_2);
void alloc_and_zero_struct_1040f68a(uint32_t *param_1);
void free_heap_if_flagged_1040f6ae(int param_1,uint param_2);
void init_three_field_struct(uint32_t *param_1,void *param_2,uint32_t param_3);
bool check_buffer_length_within_limit(int *param_1);
uint8_t fetch_and_increment_pointer(void *param_1);
void build_and_send_two_property_packets(void *param_1,int param_2,uint32_t *param_3);
void build_capture_status_packet_10420374(void *param_1,int param_2,int param_3);
void query_four_virtual_properties(void *param_1);
void init_capture_state_block(void *param_1,int param_2,void *param_3);
void configure_timer_channels(void *param_1);
void release_capture_resources(void *param_1);
void configure_sensor_readout_channels(int param_1,int param_2,int *param_3,uint8_t *param_4,char param_5);
void configure_timer_channel_pair(void *param_1,int param_2);
void populate_config_struct_from_object(cls_1059d1d8 *param_1,uint16_t *param_2,int param_3);
uint compute_scaled_value(void *param_1);
void dispatch_four_virtual_queries(int param_1);
void cls_1059de3c_delete(cls_1059de3c *param_1,uint param_2);
void * get_or_create_sram_object_10424eda(void);
void build_circular_node_list(cls_1059dec8 *param_1,uint32_t param_2,void *param_3,void *param_4);
void set_field_and_call_helper_10425ed6(cls_1059dec8 *param_1,uint16_t param_2);
void call_single_helper_10425eea(uint32_t, uint32_t);
uint32_t FUN_10425ef8(uint32_t param_1,int param_2);
void FUN_10425f1e(int param_1,uint32_t param_2);
void FUN_10425f24(int param_1,uint32_t param_2);
uint32_t FUN_10425f2a(int param_1);
uint8_t FUN_10425f34(int param_1);
void FUN_10425f3a(int param_1,uint8_t param_2);

#endif /* K10D_CAPTURE_SEQ_OPS_H */
