#ifndef K10D_UI_CTX_OPS_C_H
#define K10D_UI_CTX_OPS_C_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * UiCtxOpsC (74 UI context helpers from 099_, VA 0x10422d4c..0x10424dfc)
 * Consolidated from 099_settings_menu_ui (74 functions).
 * VA range: 0x10422d4c..0x10424dfc.
 */

uint16_t FUN_10422d4c(int param_1);
uint16_t FUN_10422d52(int param_1);
uint16_t FUN_10422d58(int param_1);
uint16_t FUN_10422d5e(int param_1);
uint16_t FUN_10422d64(int param_1);
uint8_t FUN_10422d6a(int param_1);
uint16_t FUN_10422d70(int param_1);
uint16_t FUN_10422d76(int param_1);
uint16_t FUN_10422d7c(int param_1);
uint16_t FUN_10422d82(int param_1);
uint16_t FUN_10422d88(int param_1);
uint16_t FUN_10422d8e(int param_1);
uint8_t FUN_10422d94(int param_1);
uint16_t FUN_10422d9a(int param_1);
uint16_t FUN_10422da0(int param_1);
void * get_or_init_sram_object_10422da6(void);
void init_child_objects_and_register(cls_1059dc64 *param_1,uint32_t param_2,void *param_3,void *param_4);
void set_field_and_call_helper_10422ef4(cls_1059dc64 *param_1,uint16_t param_2);
void call_single_helper_10422f08(uint32_t, uint32_t);
uint32_t dispatch_two_virtual_calls_by_setting(cls_1059dc64 *param_1,int param_2);
uint32_t empty_stub_104230cc(uint32_t param_1);
uint32_t empty_stub_104230ce(uint32_t param_1);
uint32_t FUN_104230d0(int param_1);
uint8_t FUN_104230da(int param_1);
void FUN_104230e0(int param_1,uint8_t param_2);
void dispatch_on_value_0x11(uint32_t param_1,int param_2);
uint32_t empty_stub_104230fa(uint32_t param_1);
uint32_t empty_stub_104230fc(uint32_t param_1);
int cls_1059dc64_new(cls_1059dc64 *param_1,uint32_t param_2,void *r6_in,void *r7_in);
void cls_1059dc64_delete(cls_1059dc64 *param_1,uint param_2);
void * get_or_init_sram_object_104231ce(void);
void init_object_with_twenty_two_members(cls_1059dd24 *param_1,uint32_t param_2,void *param_3,void *param_4);
void set_field_and_call_helper_104236ec(cls_1059dd24 *param_1,uint16_t param_2);
void clear_flag_and_dispatch(cls_1059dd24 *param_1,uint32_t param_2);
uint32_t build_menu_with_three_items(cls_1059dd24 *param_1);
void FUN_10423996(int param_1,uint32_t param_2);
void FUN_1042399c(int param_1,uint32_t param_2);
uint32_t FUN_104239a2(int param_1);
uint8_t FUN_104239ac(int param_1);
void FUN_104239b2(int param_1,uint8_t param_2);
cls_1059dd24 * process_apex_mode_change(cls_1059dd24 *param_1,int param_2);
uint32_t empty_stub_10423d3c(uint32_t param_1);
uint32_t empty_stub_10423d3e(uint32_t param_1);
int cls_1059dd24_new(cls_1059dd24 *param_1,uint32_t param_2,void *r6_in,void *r7_in);
void cls_1059dd24_delete(cls_1059dd24 *param_1,uint param_2);
uint32_t get_or_init_sram_object_10423e2c(uint32_t param_x0);
void build_object_hierarchy_10423e64(cls_1059ddb0 *param_1,uint32_t param_2,void *param_3,void *param_4);
void set_field_and_call_helper_10424356(cls_1059ddb0 *param_1,uint16_t param_2);
void call_single_helper_1042436a(uint32_t, uint32_t);
uint32_t init_five_message_slots(cls_1059ddb0 *param_1);
void FUN_104244b8(int param_1,uint32_t param_2);
void FUN_104244be(int param_1,uint32_t param_2);
uint32_t FUN_104244c4(int param_1);
uint8_t FUN_104244ce(int param_1);
void FUN_104244d4(int param_1,uint8_t param_2);
cls_1059ddb0 * update_five_cyclic_counters(cls_1059ddb0 *param_1,int param_2);
uint32_t empty_stub_104247d4(uint32_t param_1);
uint32_t empty_stub_104247d6(uint32_t param_1);
int cls_1059ddb0_new(cls_1059ddb0 *param_1,uint32_t param_2,void *r6_in,void *r7_in);
void cls_1059ddb0_delete(cls_1059ddb0 *param_1,uint param_2);
void * get_or_init_sram_object_104248cc(void);
void build_linked_object_list_104248fe(cls_1059de3c *param_1,uint32_t param_2,void *param_3,void *param_4);
void set_field_and_call_helper_10424bde(cls_1059de3c *param_1,uint16_t param_2);
void call_single_helper_10424bf2(uint32_t, uint32_t);
uint32_t FUN_10424c00(int param_1);
void FUN_10424c30(int param_1,uint32_t param_2);
void FUN_10424c36(int param_1,uint32_t param_2);
uint8_t FUN_10424c3c(int param_1);
uint8_t FUN_10424c6e(int param_1);
void FUN_10424c74(int param_1,uint8_t param_2);
cls_1059de3c * dispatch_mode_transition_10424c7a(cls_1059de3c *param_1,int param_2);
uint32_t empty_stub_10424df8(uint32_t param_1);
uint32_t empty_stub_10424dfa(uint32_t param_1);
int cls_1059de3c_new(cls_1059de3c *param_1,uint32_t param_2,void *r6_in,void *r7_in);

#endif /* K10D_UI_CTX_OPS_C_H */
