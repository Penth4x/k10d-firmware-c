#ifndef K10D_CONSOLE_UART_DRIVER_OPS_H
#define K10D_CONSOLE_UART_DRIVER_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ConsoleUartDriverOps (48 flat C console UART driver helpers).
 * Consolidated from cpu/src/051_console_uart_driver/. Clears the entire directory.
 */

bool cuart_FUN_103b6408(int param_1);
uint32_t cuart_FUN_103b8a7a(int param_1,int param_2,uint32_t param_3);
void cuart_build_object_tree_with_18_nodes(cls_1056ac8c *param_1,uint32_t param_2,void *param_3,void *param_4);
void cuart_call_single_helper_103b692e(cls_10566724 *param_1,uint32_t param_2,uint32_t param_3);
void cuart_call_single_helper_103b7eb8(cls_1056ac8c *param_1);
uint32_t cuart_check_state_and_dispatch_event(cls_1056ac8c *param_1);
uint32_t cuart_clear_flag_and_invoke_virtual_103b7586(cls_10566724 *param_1,int param_2);
void cuart_clear_flag_and_invoke_virtual_slot(int param_1);
void cuart_cls_10566724_delete(cls_10566724 *param_1,uint param_2);
uint32_t * cuart_cls_10566724_new(cls_10566724 *_self_p1);
void cuart_cls_1056ac8c_delete(cls_1056ac8c *param_1,uint param_2);
cls_105643d0 * cuart_cls_1056ac8c_new(cls_1056ac8c *param_1);
void cuart_cls_1056b154_delete(cls_1056b154 *param_1,uint param_2);
cls_1056b154 * cuart_cls_1056b154_new(cls_1056b154 *param_1);
void cuart_cls_10594c54_delete(cls_10594c54 *param_1,uint param_2);
cls_1059e128 * cuart_cls_10594c54_new(cls_10594c54 *param_1);
uint32_t cuart_copy_word_from_helper(cls_10594c54 *param_1);
void cuart_create_and_register_ten_objects(cls_1056b154 *param_1,uint32_t param_2,void *param_3,void *param_4);
void cuart_dispatch_event_if_flag_clear_103b68e6(cls_10566724 *param_1,int param_2);
void cuart_dispatch_event_with_state_flag(cls_10566724 *param_1,uint param_2,uint32_t param_3);
void cuart_dispatch_event_with_status(int param_1,uint8_t param_2);
void cuart_dispatch_mode_change_event_103b65d0(cls_10566724 *param_1,uint32_t param_2);
void cuart_dispatch_mode_change_event_103b8432(cls_1056ac8c *param_1);
void cuart_dispatch_mode_event_by_state(cls_1056ac8c *param_1,uint param_2,uint32_t param_3);
void cuart_dispatch_state_event_by_id_103b84ce(cls_1056ac8c *param_1,int param_2);
uint32_t cuart_dispatch_state_transition_103b6492(cls_10566724 *param_1,int param_2);
void cuart_dispatch_viewfinder_update(int param_1,uint param_2);
void cuart_dispatch_virtual_event_with_flag(int param_1);
void cuart_dispatch_virtual_slot_two_103b6fe0(void *param_1);
void cuart_empty_noop_stub_103b88d2(void);
void cuart_empty_stub_103b67d0(void);
void cuart_empty_stub_103b842c(void);
uint32_t cuart_empty_stub_103b8a74(uint32_t param_1);
void cuart_init_object_and_call_helpers(cls_10566724 *param_1);
uint32_t cuart_init_object_subfields_103b8a18(cls_10594c54 *param_1);
void cuart_initialize_ui_menu_item(cls_10566724 *param_1,uint param_2);
void cuart_instantiate_object_graph(cls_10566724 *param_1,uint32_t param_2,uint32_t param_3,void *param_4);
void cuart_invoke_virtual_slot_two_103b70ce(void *param_1,int param_2);
void cuart_invoke_virtual_slot_two_with_flags(int param_1, int param_2);
uint32_t cuart_register_menu_item_if_enabled_103b69aa(int param_1);
void cuart_register_menu_item_with_label_103b85e0(void *param_1);
void cuart_render_dual_viewport_panels(void *param_1);
uint32_t cuart_return_1_stub_103b8a76(void);
uint32_t cuart_return_1_stub_103b8a8a(void);
void cuart_set_object_and_three_substates(void *param_1,int param_2);
void cuart_show_status_message(cls_1056ac8c *param_1,int param_2);
void cuart_store_pointer_at_offset_0x44(int param_1,void *param_2);
void cuart_toggle_object_state_flags(void *param_1,int param_2);

#endif /* K10D_CONSOLE_UART_DRIVER_OPS_H */