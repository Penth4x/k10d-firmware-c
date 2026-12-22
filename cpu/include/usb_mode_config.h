#ifndef K10D_USB_MODE_CONFIG_H
#define K10D_USB_MODE_CONFIG_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbModeConfig {
    uint8_t ep0_count;            /* +0x00 */
    uint8_t msc_count;            /* +0x01 */
    uint8_t ptp_count;            /* +0x02 */
    uint8_t pad_03;               /* +0x03 */
    UsbEp0Pipe *ep0_pipe;         /* +0x04 */
    UsbMscDataPipe *msc_pipe;     /* +0x08 */
    UsbPtpDataPipe *ptp_pipe;     /* +0x0c */
    void **ep0_eps;               /* +0x10 */
    void **msc_eps;               /* +0x14 */
    void **ptp_eps;               /* +0x18 */
} UsbModeConfig;

_Static_assert(sizeof(UsbModeConfig) == 0x1c, "UsbModeConfig size");
_Static_assert(offsetof(UsbModeConfig, ep0_count) == 0x00, "UsbModeConfig.ep0_count");
_Static_assert(offsetof(UsbModeConfig, msc_count) == 0x01, "UsbModeConfig.msc_count");
_Static_assert(offsetof(UsbModeConfig, ptp_count) == 0x02, "UsbModeConfig.ptp_count");
_Static_assert(offsetof(UsbModeConfig, ep0_pipe) == 0x04, "UsbModeConfig.ep0_pipe");
_Static_assert(offsetof(UsbModeConfig, msc_pipe) == 0x08, "UsbModeConfig.msc_pipe");
_Static_assert(offsetof(UsbModeConfig, ptp_pipe) == 0x0c, "UsbModeConfig.ptp_pipe");
_Static_assert(offsetof(UsbModeConfig, ep0_eps) == 0x10, "UsbModeConfig.ep0_eps");
_Static_assert(offsetof(UsbModeConfig, msc_eps) == 0x14, "UsbModeConfig.msc_eps");
_Static_assert(offsetof(UsbModeConfig, ptp_eps) == 0x18, "UsbModeConfig.ptp_eps");

UsbModeConfig *usb_mode_config_new(UsbModeConfig *self, uint8_t ep0_count, uint8_t msc_count, uint8_t ptp_count);
void usb_mode_config_delete(UsbModeConfig *self, uint param_2);
uint32_t usb_mode_config_alloc(UsbModeConfig *self);
void usb_mode_config_teardown(UsbModeConfig *self);
uint32_t usb_mode_config_set_ep0_pipe(UsbModeConfig *self, UsbEp0Pipe *pipe);
uint32_t usb_mode_config_set_msc_pipe(UsbModeConfig *self, UsbMscDataPipe *pipe);
uint32_t usb_mode_config_set_ptp_pipe(UsbModeConfig *self, UsbPtpDataPipe *pipe);
uint32_t usb_mode_config_set_ep0_ep(UsbModeConfig *self, uint32_t idx, void *ep);
uint32_t usb_mode_config_set_msc_ep(UsbModeConfig *self, uint32_t idx, void *ep);
uint32_t usb_mode_config_set_ptp_ep(UsbModeConfig *self, uint32_t idx, void *ep);
uint32_t usb_mode_config_activate(UsbModeConfig *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint8_t * alloc_and_init_28_byte_struct(uint8_t *param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4);
void free_heap_if_flag_set_104b3eda(int param_1,uint param_2);
uint32_t allocate_struct_buffers(byte *param_1);
void release_three_pointers(int param_1);

#endif /* K10D_USB_MODE_CONFIG_H */
