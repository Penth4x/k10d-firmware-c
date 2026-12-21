#ifndef K10D_USB_FSM_BASE_H
#define K10D_USB_FSM_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void usb_fsm_base_new(cls_105b7da4 *param_1);
void usb_fsm_base_delete(int param_1,uint param_2);
void usb_fsm_base_reset_and_start(uint32_t *param_1);
bool usb_fsm_base_set_state(void *param_1,int param_2);

#endif /* K10D_USB_FSM_BASE_H */
