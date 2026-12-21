#ifndef K10D_USB_DMA_CHANNEL_H
#define K10D_USB_DMA_CHANNEL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDmaChannel {
    uint32_t reg_dma_ctrl;      /* +0x00 (0x68000014) */
    uint32_t reg_04;            /* +0x04 (0x68000018) */
    uint32_t reg_08;            /* +0x08 (0x68000020) */
    uint32_t reg_rx_len;        /* +0x0c (0x68000024) */
    uint32_t reg_tx_len;        /* +0x10 (0x68000028) */
    uint32_t reg_rx_aligned;    /* +0x14 (0x68000400) */
    uint32_t reg_18;            /* +0x18 (0x68000404) */
    uint32_t tx_dmac[9];        /* +0x1c..+0x3f (DMAC TX channel MMIO addrs) */
    uint32_t rx_dmac[9];        /* +0x40..+0x63 (DMAC RX channel MMIO addrs) */
} UsbDmaChannel;

_Static_assert(sizeof(UsbDmaChannel) == 0x64, "UsbDmaChannel size");
_Static_assert(offsetof(UsbDmaChannel, reg_rx_len) == 0x0c, "UsbDmaChannel.reg_rx_len");
_Static_assert(offsetof(UsbDmaChannel, tx_dmac) == 0x1c, "UsbDmaChannel.tx_dmac");
_Static_assert(offsetof(UsbDmaChannel, rx_dmac) == 0x40, "UsbDmaChannel.rx_dmac");

UsbDmaChannel *usb_dma_channel_new(UsbDmaChannel *self, int param_2, int param_3);
void usb_dma_channel_delete(UsbDmaChannel *self, uint param_2);
uint32_t usb_dma_channel_reset_all(UsbDmaChannel *self);
void usb_dma_channel_start_tx(UsbDmaChannel *self, uint32_t param_2, uint32_t param_3, int param_4);
void usb_dma_channel_start_rx(UsbDmaChannel *self, uint32_t param_2, uint32_t param_3, uint param_4);
void usb_dma_channel_reset_tx(UsbDmaChannel *self);
void usb_dma_channel_reset_rx(UsbDmaChannel *self);
uint32_t usb_dma_channel_init_table(uint32_t param_1);

#endif /* K10D_USB_DMA_CHANNEL_H */
