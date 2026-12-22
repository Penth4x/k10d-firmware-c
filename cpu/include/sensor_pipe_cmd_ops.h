#ifndef K10D_SENSOR_PIPE_CMD_OPS_H
#define K10D_SENSOR_PIPE_CMD_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #215 SensorPipeCmdOps (38 AE/sensor pipeline command helpers from 230_/231_): clean Phase-A consolidation
 * Consolidated from 230_menu_init_signal, 231_menu_state_manager (38 functions).
 * VA range: 0x104c2bda..0x104c406c.
 */

uint32_t compute_byte_mask_from_bit_count(uint param_1);
uint32_t get_or_init_singleton_object_104c2c1e(void);
uint32_t validate_id_and_set_flag_104c2c56(int param_1,int param_2);
uint32_t build_and_send_event_packet_104c2d7c(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
            uint32_t *param_5,uint32_t param_6,uint32_t param_7,uint16_t param_8,
            uint32_t param_9,uint32_t param_10,uint32_t *param_11);
bool build_and_send_command_packet_104c2df6(int param_1,uint32_t param_2,uint32_t param_3,uint32_t *param_4,
                 uint32_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,
                 uint32_t param_9);
uint32_t register_two_pointers_with_flags(int param_1,void *param_2,void *param_3);
uint32_t set_mode_flag_and_notify(int param_1,void *param_2,void *param_3,int param_4);
uint32_t forward_event_with_payload(int param_1,void *param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5);
bool init_struct_and_call_two_helpers(int param_1,uint32_t param_2,uint32_t param_3,void *param_4,
                 uint32_t *param_5);
uint32_t encode_mode_parameter_and_send(int param_1,void *param_2,int param_3,int param_4,int param_5);
uint32_t send_three_config_words(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,short param_6,uint16_t param_7);
uint32_t build_and_send_config_packet(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9,int param_10,
            int param_11,int param_12);
uint32_t build_and_send_two_param_blocks_104c319c(int param_1,void *param_2,void *param_3);
uint32_t build_exposure_param_block(int param_1,uint32_t param_2,uint32_t *param_3,void *param_4,uint16_t *param_5);
uint32_t build_and_send_command_packet_104c33c2(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9,int param_10,
            int param_11,int param_12);
uint32_t compute_six_fixed_point_values(int param_1,void *param_2,void *param_3,uint16_t param_4,uint16_t param_5,
            int *param_6,int *param_7,int *param_8,int *param_9,int *param_10,int *param_11,
            uint16_t param_12,uint16_t param_13,uint16_t param_14);
uint32_t initialize_event_queue_entry_104c35c4(int param_1,void *param_2,uint32_t param_3);
uint32_t send_two_word_message(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_event_queue_entry_104c36c4(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_event_queue_entry_104c3744(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_object_subsystem_104c37c4(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_object_with_size_0x1000(int param_1,void *param_2,uint32_t param_3);
uint32_t configure_buffer_and_dispatch_event(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_event_queue_entry_104c3956(int param_1,void *param_2,uint32_t param_3);
uint32_t dispatch_event_via_virtual_slot_104c39dc(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_event_queue_entry_104c3a5c(int param_1,void *param_2,uint32_t param_3);
uint32_t initialize_event_queue(int param_1,void *param_2,uint32_t param_3);
uint32_t init_object_with_two_ids_104c3b62(int param_1,void *param_2,uint32_t param_3);
uint32_t * cls_105b9410_new(uint32_t *param_1);
void cls_105b9410_delete(cls_105b9410 *param_1, uint param_2);
cls_105b9458 * cls_105b9458_new(cls_105b9458 *self);
void cls_105b9458_delete(cls_105b9458 *param_1,uint param_2);
uint32_t compute_buffer_size_and_init(void *param_1,uint32_t *param_2,int param_3);
void reset_object_fields_and_call_base(cls_105b9458 *param_1);
void write_two_words_to_struct_104c3ec4(int param_1,uint32_t *param_2);
void copy_two_words_from_param2(int param_1,int param_2);
uint32_t compute_and_store_interval_params(int param_1,uint32_t *param_2,int param_3);
uint32_t * cls_105b9574_new(uint32_t *param_1);

#endif /* K10D_SENSOR_PIPE_CMD_OPS_H */
