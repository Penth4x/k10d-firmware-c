#ifndef K10D_USB_MSC_BOT_CMD_OPS_H
#define K10D_USB_MSC_BOT_CMD_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * UsbMscBotCmdOps (6 flat C USB MSC BOT command dispatcher helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 * These are the USB MSC BOT Command Dispatcher functions called by usb_msc_bot_fsm.c.
 */

void usbot_invoke_virtual_update_callback(int param_1);
int usbot_select_lens_fw_update_entry(uint32_t *param_1,int param_2);
uint32_t usbot_call_helper_with_field8(int param_1,int r5_in);
void usbot_send_lens_fw_update_packet(int param_1);
void usbot_destroy_lens_update_objects(int param_1);
byte usbot_find_byte_in_buffer_105363a6(void *param_1,uint param_2);

#endif /* K10D_USB_MSC_BOT_CMD_OPS_H */