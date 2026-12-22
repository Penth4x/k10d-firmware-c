/* Target #212 Phase B: ae_exposure_table_helper declarations moved verbatim from cpu/include/funcs.h. */
#ifndef K10D_AE_EXPOSURE_TABLE_HELPER_H
#define K10D_AE_EXPOSURE_TABLE_HELPER_H

#include "frv_intrinsics.h"

#include "structs.h"

/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
void heap_alloc_one_byte_1045a22e(int existing_block);
void free_heap_if_flag_set_1045a242(int param_1,uint param_2);
uint32_t get_or_init_heap_block(void);
uint32_t classify_heap_alloc_result(uint32_t param_x0, uint32_t param_x1);
int compute_exposure_compensation_value_1045a2a6(uint32_t param_1,uint param_2);
int compute_scaled_offset(uint32_t param_1,short param_2);
int compute_exposure_value_from_table(uint32_t param_1,int param_2,uint param_3,int param_4,short param_5);
uint call_kernel_with_two_params(uint32_t param_1,uint32_t param_2);
uint allocate_heap_block_and_mask_result(uint32_t param_1,uint32_t param_2);
uint16_t lookup_table_entry_by_index_1045a478(uint32_t param_1,int param_2,uint param_3,int param_4,byte param_5);
uint dispatch_rtos_call_with_conditional_args(uint32_t param_1,uint param_2,uint param_3,int param_4,byte param_5,byte param_6
                 ,uint8_t param_7,uint16_t param_8,byte param_9);
uint wrap_kernel_call_with_flag_override(uint32_t param_1,byte param_2,uint param_3,uint param_4,char param_5,
                 short param_6,byte param_7);
uint forward_five_args_to_helper_1045a57a(uint32_t r4_in,int r5_in,uint r6_in,int r7_in,byte param_5);
uint32_t validate_and_lookup_pair(uint32_t param_1,int param_2,uint param_3,int param_4,uint16_t *param_5,
            uint16_t *param_6,int *param_7);
uint16_t lookup_two_byte_table_entry_1045a690(uint32_t param_1,int param_2,int param_3,int param_4);
uint16_t lookup_two_byte_table_entry_1045a6c0(uint32_t param_1,int param_2,int param_3,int param_4,char param_5);
uint16_t lookup_two_byte_table_entry_1045a74a(uint32_t param_1,int param_2,int param_3,int param_4,char param_5);
void lookup_three_byte_table_entry_1045a78c(uint32_t param_1,int param_2,int param_3,int param_4,uint8_t *param_5,
                 uint8_t *param_6,uint8_t *param_7);
void lookup_three_byte_table_entry_1045a814(uint32_t param_1,int param_2,int param_3,int param_4,uint8_t *param_5,
                 uint8_t *param_6,uint8_t *param_7);
int lookup_two_byte_table_entry_1045a89c(uint32_t param_1,uint param_2,int param_3);

#endif /* K10D_AE_EXPOSURE_TABLE_HELPER_H */
