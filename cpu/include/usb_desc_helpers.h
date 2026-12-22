#ifndef K10D_USB_DESC_HELPERS_H
#define K10D_USB_DESC_HELPERS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #214 UsbDescHelpers (38 USB descriptor/device helpers from 278_): clean Phase-A consolidation
 * Consolidated from 278_sr_calibration_ui (38 functions).
 * VA range: 0x1051ff84..0x1052081e.
 */

cls_105b7ee0 * cls_105d7078_new(cls_105d7078 *param_1);
void cls_105d7078_delete(cls_105d7078 *param_1,uint param_2);
void reset_field_and_call_helper_105200da(cls_105d7078 *param_1);
void dispatch_virtual_slot_3(cls_105d7078 *param_1,uint param_2,uint32_t param_3,uint param_4,
                 uint32_t param_5);
uint32_t reset_field_and_call_helper_10520170(cls_105d7078 *param_1,uint32_t param_2);
cls_105b7ee0 * cls_105d70a0_new(cls_105d70a0 *param_1);
void cls_105d70a0_delete(cls_105d70a0 *param_1,uint param_2);
void FUN_10520238(int param_1);
void invoke_virtual_method_on_object_10520240(cls_105d70a0 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
uint32_t FUN_10520286(int param_1,uint32_t param_2);
cls_105b7ee0 * cls_105d70c8_new(cls_105d70c8 *param_1);
void cls_105d70c8_delete(cls_105d70c8 *param_1,uint param_2);
void clear_member_at_offset_four(cls_105d70c8 *param_1);
void virtual_slot3_forward_1052030c(cls_105d70c8 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
uint32_t FUN_1052031a(int param_1,uint32_t param_2);
void invoke_virtual_slot_6_and_store_ref(int param_1,int *param_2);
cls_105b7ee0 * cls_105d70f0_new(cls_105d70f0 *param_1);
void cls_105d70f0_delete(cls_105d70f0 *param_1,uint param_2);
void clear_member_at_offset_4(cls_105d70f0 *param_1);
void virtual_slot3_forward_105203cc(cls_105d70f0 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
uint32_t FUN_105203da(int param_1,uint32_t param_2);
void invoke_virtual_slot_8_and_store_ref(int param_1,int *param_2);
cls_105b81b0 * cls_105d7118_new(cls_105d7118 *param_1,int param_2);
void cls_105d7118_delete(cls_105d7118 *param_1,uint param_2);
uint32_t return_1_stub_10520496(void);
uint32_t query_object_slot_three_1052049a(cls_105d7118 *param_1);
uint32_t empty_stub_105204c6(uint32_t param_1);
void FUN_105204c8(int param_1,uint32_t param_2);
void invoke_virtual_slot_and_branch_on_two(cls_105d7118 *param_1,uint32_t param_2,uint32_t param_3);
void invoke_virtual_slot_and_conditional_callback_105204fe(cls_105d7118 *param_1);
void invoke_virtual_slot_and_branch(cls_105d7118 *param_1,uint32_t param_2,uint32_t param_3);
void invoke_virtual_slot_and_conditional_callback_10520562(cls_105d7118 *param_1);
uint32_t dispatch_event_if_enabled(int param_1,uint32_t param_2);
uint32_t invoke_event_handler_if_masked(int param_1,uint32_t param_2);
uint32_t * allocate_pixel_buffer_struct(uint32_t *param_1,short param_2,ushort param_3,int param_4,uint16_t *param_5);
void destroy_object_members_10520720(int *param_1,uint param_2);
uint32_t FUN_105207b2(int *param_1,uint32_t param_2,int param_3,uint param_4);
uint32_t FUN_1052081e(int *param_1,uint param_2,uint param_3);

#endif /* K10D_USB_DESC_HELPERS_H */
