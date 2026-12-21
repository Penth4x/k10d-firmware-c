#ifndef K10D_USB_DMA_CHANNEL_H
#define K10D_USB_DMA_CHANNEL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * usb_dma_channel_new(uint32_t *param_1,int param_2,int param_3);
void usb_dma_channel_delete(uint32_t *param_1,uint param_2);
uint32_t usb_dma_channel_reset_all(uint32_t *param_1);
void usb_dma_channel_start_tx(uint32_t *param_1,uint32_t param_2,uint32_t param_3,int param_4);
void usb_dma_channel_start_rx(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint param_4);
void usb_dma_channel_reset_tx(uint32_t *param_1);
void usb_dma_channel_reset_rx(uint32_t *param_1);
uint32_t usb_dma_channel_init_table(uint32_t param_1);

#endif /* K10D_USB_DMA_CHANNEL_H */
