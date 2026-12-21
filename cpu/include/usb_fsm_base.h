#ifndef K10D_USB_FSM_BASE_H
#define K10D_USB_FSM_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbFsmBase {
    int32_t active;  /* +0x00 */
    int32_t state;   /* +0x04 */
    uint32_t vtable; /* +0x08: 0x105b7da4 */
} UsbFsmBase;

_Static_assert(sizeof(UsbFsmBase) == 0x0c, "UsbFsmBase size");
_Static_assert(offsetof(UsbFsmBase, active) == 0x00, "UsbFsmBase.active");
_Static_assert(offsetof(UsbFsmBase, state) == 0x04, "UsbFsmBase.state");
_Static_assert(offsetof(UsbFsmBase, vtable) == 0x08, "UsbFsmBase.vtable");

void usb_fsm_base_new(UsbFsmBase *self);
void usb_fsm_base_delete(UsbFsmBase *self, uint param_2);
void usb_fsm_base_reset_and_start(UsbFsmBase *self);
bool usb_fsm_base_set_state(UsbFsmBase *self, int state);

#endif /* K10D_USB_FSM_BASE_H */
