#ifndef K10D_USB_MSC_BOT_CMD_OPS_H
#define K10D_USB_MSC_BOT_CMD_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * UsbMscBotCmdOps (6 flat C USB MSC BOT command dispatcher helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 * These are the USB MSC BOT Command Dispatcher functions called by usb_msc_bot_fsm.c.
 */

void usbot_dispatch_sysparam_record(int param_1);
int usbot_dispatch_cdb_command(uint32_t *param_1,int param_2);
uint32_t usbot_on_data_done(int param_1,int r5_in);
void usbot_store_and_dispatch_sysparam(int param_1);
void usbot_cleanup_cdb_objects(int param_1);
byte usbot_find_byte_in_buffer(void *param_1,uint param_2);

#endif /* K10D_USB_MSC_BOT_CMD_OPS_H */