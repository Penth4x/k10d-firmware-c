#ifndef K10D_USB_MSC_SESSION_H
#define K10D_USB_MSC_SESSION_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_msc_block_dev.h"
#include "usb_msc_bot_fsm.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbMscSession {
    UsbMscBotFsm *bot_fsm;       /* +0x00 */
    void *cmd_dispatcher;        /* +0x04 */
    void *xfer_buf;              /* +0x08: 64 KB staging buffer */
    UsbMscBlockDev **luns;       /* +0x0c: LUN array */
    uint8_t lun_count;           /* +0x10 */
    uint8_t pad_11[3];           /* +0x11 */
} UsbMscSession;

_Static_assert(sizeof(UsbMscSession) == 0x14, "UsbMscSession size");
_Static_assert(offsetof(UsbMscSession, bot_fsm) == 0x00, "UsbMscSession.bot_fsm");
_Static_assert(offsetof(UsbMscSession, cmd_dispatcher) == 0x04, "UsbMscSession.cmd_dispatcher");
_Static_assert(offsetof(UsbMscSession, xfer_buf) == 0x08, "UsbMscSession.xfer_buf");
_Static_assert(offsetof(UsbMscSession, luns) == 0x0c, "UsbMscSession.luns");
_Static_assert(offsetof(UsbMscSession, lun_count) == 0x10, "UsbMscSession.lun_count");

UsbMscSession *usb_msc_session_get_instance(void);
void usb_msc_session_init(UsbMscSession *self, uint32_t cfg);
void usb_msc_session_start(UsbMscSession *self);
void usb_msc_session_teardown(UsbMscSession *self);
void usb_msc_session_set_transport(UsbMscSession *self, void *transport);
void usb_msc_session_init_luns(UsbMscSession *self, void **media_drvs, void **leds, int count);
void usb_msc_session_set_ext_arg(UsbMscSession *self, uint32_t arg);
void usb_msc_session_new(UsbMscSession *self);
void usb_msc_session_delete(UsbMscSession *self, uint param_2);

#endif /* K10D_USB_MSC_SESSION_H */
