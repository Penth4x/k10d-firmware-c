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


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_or_init_sram_buffer_104af136(void);
void init_object_with_heap_buffer_104af168(int *param_1,uint32_t param_2);
void call_three_init_routines_104af1dc(uint32_t *param_1);
void release_three_object_handles(int *param_1);
void store_value_in_struct_field(void *param_1,uint32_t param_2);
void build_pointer_array_from_sources(int param_1,int param_2,int param_3,int param_4);
void call_handler_with_fetched_arg_104af30e(uint32_t param_1,uint32_t param_2);
void alloc_and_zero_small_struct_104af32c(uint32_t *param_1);
void free_heap_if_flag_set_104af35a(int param_1,uint param_2);

#endif /* K10D_USB_MSC_SESSION_H */
