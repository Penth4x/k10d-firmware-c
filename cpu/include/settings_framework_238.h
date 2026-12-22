/* Target #208 Phase B: SettingsFramework238 (cpu/src/settings/settings_framework_238.c) declarations.
 * 23 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_FRAMEWORK_238_H
#define K10D_SETTINGS_FRAMEWORK_238_H

#include "frv_intrinsics.h"

#include "structs.h"

void cls_105b9664_new(cls_105b9664 *param_1,uint32_t param_2);
uint32_t * cls_105b9674_new(uint32_t *param_1);
void cls_105b9674_delete(cls_105b9674 *param_1,uint param_2);
bool init_and_check_subobject(cls_105b9674 *param_1);
uint32_t map_code_to_bitmask_and_call(cls_105b9674 *param_1,int param_2,int *param_3);
void allocate_and_init_event_struct_104ce86a(int param_1,uint32_t param_2,uint32_t param_3);
void release_object_reference(cls_105b9674 *param_1,int param_2);
void dispatch_virtual_method_on_allocated_object(int param_1);
bool query_flag_with_timeout(int param_1,uint param_2);
uint32_t build_and_pass_three_word_struct(int param_1);
void call_two_helpers_on_object_104cea32(int param_1);
uint32_t dispatch_event_with_payload_104cea58(int param_1);
uint32_t set_flag_if_param2_zero_or_one(int param_1, int *param_2, uint32_t param_x2);
uint32_t get_or_create_singleton_104ceb32(void);
void init_object_with_two_helpers_104ceb64(cls_105b96e4 *param_1);
void invoke_virtual_slot_two_on_two_objects_104cebdc(cls_105b96e4 *param_1);
void invoke_virtual_slot_3_on_two_objects(cls_105b96e4 *param_1);
void call_virtual_slot_4_and_helper(cls_105b96e4 *param_1);
int invoke_object_virtual_methods(int *param_1);
cls_1059e380 * cls_105b96e4_new(cls_105b96e4 *param_1);
void cls_105b96e4_delete(cls_105b96e4 *param_1,uint param_2);
uint32_t return_1_stub_104ce820(void);
uint32_t empty_stub_104ce824(uint32_t param_1);

#endif /* K10D_SETTINGS_FRAMEWORK_238_H */
