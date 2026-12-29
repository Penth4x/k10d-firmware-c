#ifndef K10D_CUSTOM_USB_H
#define K10D_CUSTOM_USB_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    K10D_USB_MODE_OFF = 0,
    K10D_USB_MODE_CDC = 1,   /* USB CDC-ACM Virtual Serial + Live Lua 5.4 REPL */
    K10D_USB_MODE_MSC = 2,   /* USB Mass Storage (BOT + SCSI over real SD card) */
} k10d_usb_mode_t;

void            k10d_usb_start_task(k10d_usb_mode_t initial_mode);
int             k10d_usb_get_tid(void);
uint32_t        k10d_usb_get_heartbeat_ms(void);
uint32_t        k10d_usb_get_stack_used(int *watermark_ok);
void            k10d_usb_service_ui_rpc(void *lua_state);
void            k10d_usb_init(k10d_usb_mode_t initial_mode);
void            k10d_usb_set_mode(k10d_usb_mode_t mode);
k10d_usb_mode_t k10d_usb_get_mode(void);
int             k10d_usb_is_configured(void);
void            k10d_usb_poll(void *lua_state);
void            k10d_usb_cdc_write(const char *data, size_t len);
int             k10d_usb_cdc_tx_aborted(void);
void            k10d_usb_get_stats(uint32_t *rx_pkts, uint32_t *tx_pkts,
                                   uint32_t *msc_reads, uint32_t *msc_writes,
                                   uint32_t *cdc_cmds);

#endif /* K10D_CUSTOM_USB_H */
