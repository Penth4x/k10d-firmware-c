#ifndef K10D_EVENT_CONTEXT_OPS_H
#define K10D_EVENT_CONTEXT_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * EventContextOps (15 flat C event context read/write/dispatch helpers).
 * Consolidated from cpu/src/118_event_context_manager/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

void ec_call_two_helpers_on_struct_10433030(int param_1);
uint32_t ec_check_and_release_object(int param_1,void *param_2,int *param_3,int *param_4);
void ec_clear_struct_field_at_0x3c(void *param_1);
uint32_t ec_empty_stub_function_10433096(uint32_t param_x0, uint32_t param_x1);
void ec_evaluate_status_and_dispatch_result(void *param_1);
uint8_t ec_read_byte_at_offset_0x40(void *param_1);
uint32_t ec_read_first_word_10433098(uint32_t *param_1);
void ec_set_byte_at_offset_0xc(void *param_1,uint8_t param_2);
void ec_set_flag_at_offset_0x84_10433056(int param_1);
void ec_set_flag_at_offset_0x84_10433076(int param_1);
void ec_set_object_field_and_flag(int param_1,int param_2);
void ec_store_byte_at_offset_0x40(void *param_1,uint8_t param_2);
void ec_store_value_at_offset_eight_104330a6(void *param_1,uint32_t param_2);
void ec_store_value_to_pointer_1043309c(uint32_t *param_1,uint32_t param_2);
void ec_write_field_at_offset_four_104330a0(void *param_1,uint32_t param_2);

#endif /* K10D_EVENT_CONTEXT_OPS_H */