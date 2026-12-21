#ifndef K10D_USB_EVENT_TASK_H
#define K10D_USB_EVENT_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_event_task_new(uint32_t *param_1,uint8_t param_2);
void usb_event_task_delete(cls_105b7994 *param_1,uint param_2);
uint32_t usb_event_task_alloc_slots(cls_105b7994 *param_1);
uint32_t usb_event_task_start_all(cls_105b7994 *param_1);
void usb_event_task_teardown(cls_105b7994 *param_1);
uint32_t usb_event_task_register_mode(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void usb_event_task_sig_0001(cls_105b7994 *param_1);
void usb_event_task_sig_0002(cls_105b7994 *param_1);
void usb_event_task_sig_0004(cls_105b7994 *param_1,uint32_t param_2);
void usb_event_task_sig_0008(cls_105b7994 *param_1);
void usb_event_task_sig_0010(cls_105b7994 *param_1,uint32_t param_2);
void usb_event_task_sig_0020(cls_105b7994 *param_1,uint32_t param_2);
void usb_event_task_sig_0040(cls_105b7994 *param_1);
void usb_event_task_sig_0080(cls_105b7994 *param_1);
void usb_event_task_sig_0100(cls_105b7994 *param_1,uint32_t *param_2,uint32_t param_3);
void usb_event_task_sig_0200(cls_105b7994 *param_1,uint8_t param_2,uint32_t param_3);
void usb_event_task_sig_0400(cls_105b7994 *param_1,uint8_t param_2,uint32_t param_3);
void usb_event_task_sig_0800(cls_105b7994 *param_1,uint32_t *param_2,uint32_t param_3);
uint32_t usb_event_task_get_bus_state(int param_1);
uint32_t usb_event_task_stub_zero(void);
void usb_event_task_sig_1000(cls_105b7994 *param_1);
void usb_event_task_run(cls_105b7994 *param_1);
bool usb_event_task_wait_flags(int param_1,void *param_2,int param_3);
void usb_event_task_select_mode(int param_1,int param_2);

#endif /* K10D_USB_EVENT_TASK_H */
