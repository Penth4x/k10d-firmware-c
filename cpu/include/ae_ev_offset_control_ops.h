#ifndef K10D_AE_EV_OFFSET_CONTROL_OPS_H
#define K10D_AE_EV_OFFSET_CONTROL_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * AeEvOffsetControlOps (47 flat C AE/EV offset control helpers).
 * Consolidated from cpu/src/261_ae_ev_offset_control/. Clears the entire directory.
 */

void aeev_allocate_and_configure_buffer_regions(int param_1, int param_2, uint32_t param_x2);
void aeev_allocate_and_configure_three_buffers_104f7774(int param_1,int param_2,int param_3);
void aeev_allocate_and_init_buffer_struct_104f711e(int param_1, int param_2, uint32_t param_x2);
void aeev_build_and_send_event_packet_104f83ee(int param_1,uint32_t param_2,uint16_t param_3,uint16_t param_4,int param_5,
                 int param_6,uint32_t param_7);
void aeev_build_and_send_event_packet_104f87d0(int param_1,int param_2,void *param_3);
void aeev_build_and_send_param_block(int param_1,uint32_t *param_2);
void aeev_call_function_with_offset_0x10c(int param_1);
uint32_t aeev_call_helper_on_flagged_param(cls_105d40b0 *param_1,int param_2,uint param_3);
uint32_t aeev_call_helper_with_two_args_104f8d1a(void);
void aeev_cls_105d40b0_delete(cls_105d40b0 *param_1,uint param_2);
uint32_t * aeev_cls_105d40b0_new(uint32_t *param_1);
void aeev_cls_105d4108_delete(cls_105d4108 *param_1,uint param_2);
uint32_t * aeev_cls_105d4108_new(uint32_t *param_1);
void aeev_cls_105d4190_delete(cls_105d4190 *param_1,uint param_2);
uint32_t * aeev_cls_105d4190_new(uint32_t *param_1);
void aeev_copy_struct_and_dispatch(int param_1,int *param_2);
void aeev_copy_struct_and_dispatch_event(int param_1,int *param_2);
uint32_t aeev_deactivate_dual_object_pair(cls_105d4190 *param_1);
uint aeev_dispatch_imgp_irq_control(int param_1,uint32_t param_2);
void aeev_dispatch_three_event_types(cls_105d4108 *param_1,int *param_2);
void aeev_empty_stub_104f7eb4(void);
uint32_t aeev_empty_stub_104f8d36(uint32_t param_1);
uint32_t aeev_empty_stub_104f949e(uint32_t param_1);
void aeev_filter_3x3_pixels_by_threshold(uint32_t param_1,int param_2,int param_3,int param_4,short param_5);
uint32_t aeev_hw_irq_source_demux(cls_105d4190 *param_1,uint32_t param_2);
void aeev_init_and_start_image_pipeline(int param_1,uint32_t param_2,void *param_3,uint32_t param_4,uint16_t param_5
                 ,uint16_t param_6,uint16_t param_7,uint16_t param_8);
void aeev_init_event_queue_struct_104f84b4(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6,uint32_t param_7,ushort param_8,
                 uint16_t param_9,int param_10,int param_11,int param_12);
void aeev_init_event_queue_struct_104f8648(int param_1,void *param_2,void *param_3,void *param_4,uint32_t param_5, uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9, int param_10,int param_11,int param_12,uint16_t *param_13);
void aeev_init_event_struct_and_dispatch_104f827a(int param_1,void *param_2,void *param_3,uint16_t param_4,uint16_t param_5, uint32_t param_6);
void aeev_init_event_struct_and_dispatch_104f8314(int param_1,uint32_t param_2,void *param_3,uint16_t param_4,uint16_t param_5
                 ,uint32_t param_6,uint16_t param_7,uint16_t param_8,uint16_t param_9,
                 uint16_t param_10,char param_11,uint16_t param_12);
uint32_t aeev_init_object_from_config(cls_105d4190 *param_1);
void aeev_init_object_with_two_fields(int param_1,void *param_2);
uint32_t aeev_init_object_with_two_helpers_104f8cea(cls_105d4108 *param_1);
void aeev_init_object_with_two_ids_104f8bd4(int param_1);
uint32_t aeev_init_object_with_virtual_call_104f8afc(cls_105d40b0 *param_1);
void aeev_insertion_sort_bytes(uint32_t param_1,void *param_2,int param_3);
void aeev_invoke_virtual_slot_on_nested_object_104f8b58(cls_105d40b0 *param_1);
void aeev_issue_sequential_channel_commands(void *param_1,int param_2);
void aeev_process_sensor_buffer_blocks(int param_1, int param_2, uint32_t param_x2);
void aeev_register_event_handler_104f80dc(int param_1,void *param_2,uint32_t param_3,uint16_t param_4,uint16_t param_5
                 );
uint32_t aeev_return_1_stub_104f8b54(void);
void aeev_send_three_payload_blocks(int param_1,void *param_2,void *param_3,void *param_4,uint32_t param_5,
                 uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9);
void aeev_send_two_param_updates(int param_1,int *param_2,uint16_t param_3,uint16_t param_4);
uint32_t aeev_set_flag_on_two_event_codes(cls_105d4108 *param_1,int param_2);
void aeev_set_irq_enable_bit(int param_1,int param_2,uint param_3);
void aeev_set_irq_mask_by_channel(int param_1,int param_2,uint param_3);
void aeev_write_field_at_offset_0x10c(void *param_1,int param_2);

#endif /* K10D_AE_EV_OFFSET_CONTROL_OPS_H */