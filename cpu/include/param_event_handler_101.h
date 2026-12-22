/* Target #211 Phase B: param_event_handler_101 (cpu/src/common/param_event_handler_101.c) declarations.
 * 19 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_PARAM_EVENT_HANDLER_101_H
#define K10D_PARAM_EVENT_HANDLER_101_H

#include "frv_intrinsics.h"

#include "structs.h"

cls_1059dec8 * set_mode_and_timeout_value_10425f40(cls_1059dec8 *param_1,int param_2);
int cls_1059dec8_new(cls_1059dec8 *param_1,uint32_t param_2,void *r6_in,void *r7_in);
void cls_1059dec8_delete(cls_1059dec8 *param_1,uint param_2);
uint32_t * cls_1059df50_new(cls_1059df50 *param_1);
void cls_1059df50_delete(cls_1059df50 *param_1,uint param_2);
uint32_t init_object_with_two_helpers_1042619a(cls_1059df50 *param_1);
uint32_t return_true_constant_104261ca(void);
uint32_t dispatch_on_magic_id(cls_1059df50 *param_1,int param_2);
void dispatch_virtual_message_with_state(cls_1059df50 *param_1,int *param_2);
void init_object_with_two_flags_10426266(int param_1,uint16_t *param_2);
void copy_exposure_param_block(int param_1,uint16_t *param_2,uint8_t *param_3);
uint align_down_to_16_bytes(uint32_t param_1,int param_2);
uint32_t set_bitmask_from_index(int param_1,int param_2);
void set_flag_if_param_in_range(int param_1,int param_2);
void set_flag_bit_from_index(int param_1,int param_2);
void select_two_parameter_values_by_index(void *param_1,int param_2,uint16_t *param_3,uint16_t *param_4);
uint32_t empty_stub_10425fc8(uint32_t param_1);
uint32_t empty_stub_10425fca(uint32_t param_1);
uint32_t empty_stub_104261ce(uint32_t param_1);

#endif /* K10D_PARAM_EVENT_HANDLER_101_H */
