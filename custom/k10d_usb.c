/*
 * Pentax K10D Native Dual-Mode USB 2.0 Driver for Fujitsu F_USB20HDC (0x68000000,
 * integrated in Milbeaut M-4 / MB91683 / Pentax PRIME SoC).
 *
 * Supports runtime-switchable:
 *   1. USB CDC-ACM Virtual Serial (/dev/ttyACM0, VID 0x0A17 / PID 0x006E):
 *      - Live interactive PUC Lua 5.4 REPL over USB Bulk OUT (EP2) / Bulk IN (EP1)
 *      - Built-in !info, !mode msc, !mode cdc commands
 *   2. USB Mass Storage Bulk-Only Transport (BOT + SCSI, VID 0x0A17 / PID 0x006D):
 *      - Raw 512-byte sector READ(10) / WRITE(10) / READ_CAPACITY(10) / INQUIRY
 *        backed directly by the K10D SD card media_drv (ServiceRegistry 0xA1)
 *        with real green SD activity LED feedback (ServiceRegistry 0xCD)
 *
 * Hardware register layout & bit semantics match stock cpu/src/usb/ + ROM tables
 * 0x105b8cac..0x105b8d34 & 0x105b6ed4..0x105b7198 (works on both real K10D hardware
 * and QEMU FRN_USB_SOCK). Connect/disconnect/speed/EP-reset delegate to stock's
 * initialized UsbHdcCtrl singleton (usb_hdc_mgr_get_instance() -> hdc_ctrl).
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "lua.h"
#include "lauxlib.h"
#include "k10d_usb.h"
#include "k10d_rtos_bridge.h"
#include "k10d_prime_media.h"
#include "k10d_photo_lab.h"
#include "k10d_k10f.h"

extern int      k10d_lua_pcall_guarded(lua_State *L, int nargs, int nresults, int instr_budget);

/* REALOS task creation & lock-free UI diagnostics (owned by k10d_lua_ui.c) */
extern void    *heap_alloc(void *size);
extern int      __trap_allocate_kernel_task_slot_1000dac0(void *tcb);
extern int      __trap_check_task_state_transition(int task_id, uint32_t exinf);
extern int      k10d_ui_get_tid(void);
extern int      k10d_ui_is_running(void);
extern const char *k10d_ui_stage_name(void);
extern void     k10d_sdfs_unmount_from_ui(void);
extern size_t   k10d_format_lockfree_diag(char *buf, size_t cap);
extern int      k10d_sdfs_put_begin(const char *path, uint32_t *out_handle);
extern int      k10d_sdfs_put_write(uint32_t handle, const void *buf, uint32_t len);
extern void     k10d_sdfs_put_end(uint32_t handle);

static uint8_t  g_cdc_put_chunk[16384]; /* SDRAM .bss: 16 KB streaming !put chunk buffer */

/* K10D cleaned hardware services */
extern uint32_t service_registry_get_instance(void);
extern uint32_t service_registry_lookup(void *reg, uint32_t svc_id);
extern void     sd_activity_led_driver_on(void *led);
extern void     sd_activity_led_driver_off(void *led);

/* Stock Fujitsu F_USB20HDC HAL (initialized in Stage 1 by app_main_boot_mgr.c) */
extern void    *usb_hdc_mgr_get_instance(void);
extern void    *usb_hdc_mgr_get_ctrl(void *mgr);
extern uint32_t usb_hdc_ctrl_enable_irqs(void *ctrl);
extern uint32_t usb_hdc_ctrl_disconnect(void *ctrl);
extern void     usb_hdc_ctrl_set_speed(void *ctrl, int speed);

typedef struct {
    int16_t adj;
    int16_t pad;
    int32_t (*fn)(void *, ...);
} usb_vtbl_entry_t;

/* ===== Fujitsu F_USB20HDC USB 2.0 MMIO Registers (0x68000000) ===== */
#define USB_REG32(off)  (*(volatile uint32_t *)(uintptr_t)(0x68000000u + (off)))
#define USB_REG8(off)   (*(volatile uint8_t  *)(uintptr_t)(0x68000000u + (off)))

#define USB_CONF        0x000u
#define USB_MODE        0x004u
#define USB_INTS        0x008u
#define USB_EPINTEN     0x00Cu
#define USB_EPINTS      0x010u
#define USB_EP0_CMD     0x070u
#define USB_EP1_CMD     0x078u
#define USB_EP2_CMD     0x080u
#define USB_EP3_CMD     0x088u
#define USB_F0_ADDR     0x0F0u
#define USB_EP0_CTRL    0x100u
#define USB_EP0_STAT    0x104u
#define USB_EP1_CTRL    0x108u
#define USB_EP1_STAT    0x10Cu
#define USB_EP2_CTRL    0x110u
#define USB_EP2_STAT    0x114u
#define USB_EP3_CTRL    0x118u
#define USB_EP3_STAT    0x11Cu
#define USB_EP0_IN_FIFO 0x180u
#define USB_EP1_IN_FIFO 0x184u
#define USB_EP3_IN_FIFO 0x18Cu
#define USB_EP0_OUT_FIFO 0x1C0u
#define USB_EP2_OUT_FIFO 0x1C8u
#define USB_EPBUF0      0x200u

/* Fujitsu F_USB20HDC EP CTRL/STAT bitmasks derived from stock ROM 0x105b6ed4..0x105b7198
 * (usb_ep_ctrl_reg.c @ 0x104aa8dc, usb_ep_status_reg.c @ 0x104aac3a,
 *  usb_rx_ep.c @ 0x104ac69a, usb_tx_ep.c @ 0x104ac132, cls_106210ec @ 0x10534d84). */
#define USB_EP0_CTRL_RSTVAL  0x00E70000u /* all EP0 sub-IRQs masked */
#define USB_EP1_CTRL_RSTVAL  0x00FF0000u /* all EP1 sub-IRQs masked */
#define USB_EP2_CTRL_RSTVAL  0x00FF6000u /* all EP2 sub-IRQs masked */
#define USB_EP3_CTRL_RSTVAL  0x00F70000u /* all EP3 sub-IRQs masked */
#define USB_EP0_CTRL_IN_RST  0x00000001u /* idx2 @ 0x105b6f1c bitmasks[0] */
#define USB_EP0_CTRL_OUT_RST 0x00000002u /* idx0 @ 0x105b6ed4 bitmasks[0] */
#define USB_EP0_CTRL_STALL   0x00000004u /* idx0/2 bitmasks[2] (ctrl[7]) */
#define USB_EPX_CTRL_RST     0x00000001u /* idx1/3/4 bitmasks[0] */
#define USB_EPX_CTRL_STALL   0x00000002u /* idx1/3/4 bitmasks[2] (ctrl[7]) */

#define USB_EP0_STAT_SETMASK 0x00E70000u /* idx0/2 W0C preserve mask */
#define USB_EP1_STAT_SETMASK 0x00FF0000u /* idx3   W0C preserve mask */
#define USB_EP2_STAT_SETMASK 0x00FF6000u /* idx1   W0C preserve mask */
#define USB_EP3_STAT_SETMASK 0x00FF0000u /* idx4   W0C preserve mask */
#define USB_EP0_STAT_IN_GO   0x00000008u /* idx2 @ 0x105b70dc status_masks[1] */
#define USB_EP0_STAT_OUT_RDY 0x00000010u /* idx0 @ 0x105b70ac status_masks[1] */
#define USB_EP1_STAT_IN_GO   0x00000004u /* idx3 @ 0x105b710c status_masks[1] */
#define USB_EP2_STAT_OUT_RDY 0x00000008u /* idx1 @ 0x105b713c status_masks[1] */

/* EPBUF speed tables (from stock ROM 0x105b71ac) */
static const uint32_t k_epbuf_fs[5] = {
    0x01200120u, 0x02000000u, 0x020000D1u, 0x020000C2u, 0x020000F3u
};
static const uint32_t k_epbuf_hs[5] = {
    0x01200120u, 0x02000000u, 0x100000D1u, 0x100000C2u, 0x020000F3u
};

/* ===== USB Standard Descriptors ===== */

/* --- CDC-ACM Device Descriptor (18 B) --- */
static const uint8_t k_cdc_dev_desc[18] = {
    18, 0x01,             /* bLength, DEVICE */
    0x00, 0x02,           /* bcdUSB 2.00 */
    0x02, 0x00, 0x00,     /* bDeviceClass=CDC (0x02), SubClass=0, Proto=0 */
    64,                   /* bMaxPacketSize0 */
    0x17, 0x0A,           /* idVendor  = 0x0A17 (Pentax) */
    0x6E, 0x00,           /* idProduct = 0x006E (PentH4X CDC-ACM) */
    0x00, 0x01,           /* bcdDevice = 1.00 */
    1, 2, 3,              /* iManufacturer, iProduct, iSerialNumber */
    1                     /* bNumConfigurations */
};

/* --- CDC-ACM Config Descriptor (67 B): IF0 Comm(EP3 Int IN 0x83) + IF1 Data(EP1 Bulk IN 0x81, EP2 Bulk OUT 0x02) --- */
static const uint8_t k_cdc_cfg_desc[67] = {
    /* Config (9) */
    9, 0x02, 67, 0, 2, 1, 0, 0xC0, 50,
    /* IF 0: CDC Comm (9) */
    9, 0x04, 0, 0, 1, 0x02, 0x02, 0x01, 0,
    /* CDC Header Functional (5) */
    5, 0x24, 0x00, 0x10, 0x01,
    /* CDC Call Management (5) */
    5, 0x24, 0x01, 0x00, 0x01,
    /* CDC ACM Functional (4) */
    4, 0x24, 0x02, 0x02,
    /* CDC Union Functional (5): Master IF0, Slave IF1 */
    5, 0x24, 0x06, 0x00, 0x01,
    /* EP3 Interrupt IN 0x83 (7) */
    7, 0x05, 0x83, 0x03, 64, 0, 16,
    /* IF 1: CDC Data (9) */
    9, 0x04, 1, 0, 2, 0x0A, 0x00, 0x00, 0,
    /* EP1 Bulk IN 0x81 (7) */
    7, 0x05, 0x81, 0x02, 0x00, 0x02, 0,
    /* EP2 Bulk OUT 0x02 (7) */
    7, 0x05, 0x02, 0x02, 0x00, 0x02, 0,
};

/* --- MSC BOT Device Descriptor (18 B) --- */
static const uint8_t k_msc_dev_desc[18] = {
    18, 0x01,
    0x00, 0x02,
    0x00, 0x00, 0x00,     /* Class per interface */
    64,
    0x17, 0x0A,           /* idVendor  = 0x0A17 (Pentax) */
    0x6D, 0x00,           /* idProduct = 0x006D (PentH4X Mass Storage) */
    0x00, 0x01,
    1, 2, 3,
    1
};

/* --- MSC BOT Config Descriptor (32 B): IF0 MSC/SCSI/BOT + EP1 Bulk IN 0x81 + EP2 Bulk OUT 0x02 --- */
static const uint8_t k_msc_cfg_desc[32] = {
    /* Config (9) */
    9, 0x02, 32, 0, 1, 1, 0, 0xC0, 50,
    /* IF 0: Mass Storage / SCSI transparent / Bulk-Only (9) */
    9, 0x04, 0, 0, 2, 0x08, 0x06, 0x50, 0,
    /* EP1 Bulk IN 0x81 (7) */
    7, 0x05, 0x81, 0x02, 0x00, 0x02, 0,
    /* EP2 Bulk OUT 0x02 (7) */
    7, 0x05, 0x02, 0x02, 0x00, 0x02, 0,
};

static const uint8_t k_dev_qual_desc[10] = {
    10, 0x06, 0x00, 0x02, 0x00, 0x00, 0x00, 64, 1, 0
};

/* ===== Driver State ===== */
typedef enum {
    MSC_STAGE_CBW = 0,
    MSC_STAGE_DATA_OUT = 1,
} msc_stage_t;

static struct {
    k10d_usb_mode_t mode;
    uint8_t  configured;
    uint8_t  vbus_ever_seen;
    uint8_t  vbus_lost_ticks;
    uint8_t  dev_addr;
    uint8_t  speed;           /* 1=FS, 2=HS */
    uint16_t bulk_mps;        /* 64 or 512 */

    /* EP0 OUT pending class data stage (e.g. CDC SET_LINE_CODING 7B) */
    uint8_t  ep0_expect_out;
    uint8_t  ep0_out_req;
    uint8_t  ep1_tx_pending;
    uint8_t  cdc_tx_aborted;
    uint8_t  cdc_line_coding[7];
    uint16_t cdc_ctrl_line_state;

    /* CDC-ACM line accumulator, raw !put uploader, & TX staging */
    char     cdc_rx_line[512];
    uint16_t cdc_rx_pos;
    char     cdc_tx_buf[2048];
    uint16_t cdc_tx_len;
    uint8_t  cdc_put_active;
    uint8_t  cdc_put_open;
    uint8_t  cdc_put_err;
    char     cdc_put_path[64];
    uint32_t cdc_put_total;
    uint32_t cdc_put_got;
    uint32_t cdc_put_last_ms;
    uint32_t cdc_put_handle;
    uint32_t cdc_put_buf_pos;
    uint8_t *cdc_put_stage;   /* Slice #58: 24 MB Pool 1 SDRAM staging buffer (NULL = direct 16 KB stream) */
    uint8_t  cdc_put_target;  /* 0=SD file, 1=ram:raw, 2=ram:k10 */
    uint8_t  cdc_fb_active;
    uint32_t cdc_fb_off;
    uint32_t cdc_fb_total;
    uint32_t cdc_fb_got;
    uint32_t cdc_fb_last_ms;
    uint8_t  cdc_pending_mode_switch;
    k10d_usb_mode_t cdc_next_mode;

    /* MSC BOT state */
    msc_stage_t msc_stage;
    uint32_t msc_tag;
    uint32_t msc_write_lba;
    uint32_t msc_write_blocks_rem;
    uint32_t msc_write_buf_pos;
    uint8_t  msc_sector_buf[512];
    uint8_t  msc_sense_key;
    uint8_t  msc_asc;
    uint8_t  msc_ascq;

    /* Counters */
    uint32_t rx_pkts;
    uint32_t tx_pkts;
    uint32_t msc_reads;
    uint32_t msc_writes;
    uint32_t cdc_cmds;
} g_u;

/* ===== Independent USB REALOS Task & Single-Owner Mailbox =====
 * Task separation invariant:
 *   - USB task (g_usb_tid) exclusively owns F_USB20HDC MMIO (0x68000000),
 *     enumeration, MSC BOT/SCSI, and zero-Lua CDC commands (!help/!info/!diag/!mode).
 *   - UI task (k10d_ui_get_tid()) exclusively owns LVGL, display, and lua_State *L.
 *   - Cross-task mode switches (UI -> USB) go through g_usb_ext_mode_req.
 *   - Lua REPL / SDFS commands (USB -> UI) go through g_rpc with dis_dsp/ena_dsp
 *     state transitions and a bounded 5s timeout so a wedged UI never hangs USB.
 */
#define K10D_USB_STACK_BYTES 16384u

static volatile int      g_usb_tid = 0;
static volatile uint32_t g_usb_heartbeat_ms = 0u;
static uint32_t         *g_usb_stack_base = NULL;
static k10d_usb_mode_t   g_usb_initial_mode; /* .bss in SDRAM (set in k10d_usb_start_task before task start) */
static volatile uint8_t  g_usb_ext_mode_req = 0u; /* 0=none, 1=OFF, 2=CDC, 3=MSC */
static char              g_usb_diag_buf[3072];

typedef enum {
    USB_RPC_IDLE    = 0,
    USB_RPC_PENDING = 1,
    USB_RPC_BUSY    = 2,
    USB_RPC_DONE    = 3,
} usb_rpc_state_t;

typedef enum {
    USB_RPC_KIND_LINE       = 1,
    USB_RPC_KIND_PUT        = 2,
    USB_RPC_KIND_SD_UNMOUNT = 3,
} usb_rpc_kind_t;

static struct {
    volatile uint32_t state;
    uint32_t          kind;
    uint8_t           abandoned;
    uint32_t          post_ms;
    char              line[512];
    char              put_path[64];
    uint8_t          *put_buf;
    uint32_t          put_total;
    char              reply[8192];
    uint32_t          reply_len;
} g_rpc;

static int usb_on_owner_task(void)
{
    return (g_usb_tid <= 0) || (call_kernel_with_zero_arg() == g_usb_tid);
}

/* ===== Low-Level Fujitsu F_USB20HDC FIFO & Endpoint Helpers ===== */

static void usb_fifo_write(uint32_t fifo_off, const uint8_t *buf, uint32_t len)
{
    uint32_t i = 0;
    while (i + 4u <= len) {
        uint32_t w = ((uint32_t)buf[i] << 24) | ((uint32_t)buf[i + 1] << 16) |
                     ((uint32_t)buf[i + 2] << 8) | (uint32_t)buf[i + 3];
        USB_REG32(fifo_off) = w;
        i += 4u;
    }
    while (i < len) {
        USB_REG8(fifo_off + (i & 3u)) = buf[i];
        i++;
    }
}

static void usb_fifo_read(uint32_t fifo_off, uint8_t *dst, uint32_t len)
{
    uint32_t i = 0;
    while (i + 4u <= len) {
        uint32_t w = USB_REG32(fifo_off);
        dst[i]     = (uint8_t)(w >> 24);
        dst[i + 1] = (uint8_t)(w >> 16);
        dst[i + 2] = (uint8_t)(w >> 8);
        dst[i + 3] = (uint8_t)(w & 0xFFu);
        i += 4u;
    }
    if (i < len) {
        uint32_t w = USB_REG32(fifo_off);
        uint32_t shift = 24;
        while (i < len) {
            dst[i++] = (uint8_t)((w >> shift) & 0xFFu);
            shift -= 8;
        }
    }
}

static int usb_wait_tx_done(uint32_t stat_off, uint32_t done_irq_mask, uint32_t max_ms)
{
    /* Exact stock Fujitsu F_USB20HDC TX-complete wait (usb_rx_ep_on_irq @ 0x104ac522):
     * wait for PIO_IRQ bit 16 (0x00010000) == 1 (never poll IN_GO bit 3/2 == 0, which
     * caused 100ms timeout -> EP0 STALL -32 on real K10D silicon!).
     * Abort immediately if a USB Bus Reset (INTS bit 28) arrives mid-wait. */
    for (uint32_t i = 0; i < 2048u; i++) {
        if ((USB_REG32(stat_off) & done_irq_mask) != 0u) return 1;
        if ((USB_REG32(USB_INTS) & 0x10000000u) != 0u) return 0;
    }
    if (!k10d_rtos_dispatch_legal()) {
        for (uint32_t i = 0; i < 40000u; i++) {
            if ((USB_REG32(stat_off) & done_irq_mask) != 0u) return 1;
            if ((USB_REG32(USB_INTS) & 0x10000000u) != 0u) return 0;
        }
        return 0;
    }
    for (uint32_t ms = 0; ms < max_ms; ms++) {
        check_kernel_call_success_10459fea(1u);
        if ((USB_REG32(stat_off) & done_irq_mask) != 0u) return 1;
        if ((USB_REG32(USB_INTS) & 0x10000000u) != 0u) return 0;
    }
    return 0;
}

static void usb_ep0_stall(void)
{
    USB_REG32(USB_EP0_CTRL) = USB_EP0_CTRL_RSTVAL | USB_EP0_CTRL_STALL;
}

static void usb_ep0_send(const uint8_t *data, uint32_t len, uint16_t wLength)
{
    uint32_t off = 0;
    if (len > wLength) len = wLength;
    if (len == 0u) {
        /* Exact stock usb_rx_ep_start_xfer (0x104ac69a): clear bit 16, commit ZLP via bit 3. */
        USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK & ~0x00010000u;
        USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK | USB_EP0_STAT_IN_GO;
        g_u.tx_pkts++;
        return;
    }
    while (off < len) {
        uint32_t chunk = len - off;
        if (chunk > 64u) chunk = 64u;
        if (off > 0u) {
            if (!usb_wait_tx_done(USB_EP0_STAT, 0x00010000u, 100u)) {
                return; /* host aborted or reset; never emit bogus STALL */
            }
        }
        USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK & ~0x00010000u;
        usb_fifo_write(USB_EP0_IN_FIFO, data + off, chunk);
        USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK | USB_EP0_STAT_IN_GO;
        g_u.tx_pkts++;
        off += chunk;
    }
    /* USB 2.0 section 8.5.3.2: terminate with ZLP when exact multiple of EP0 MPS (64B) < wLength */
    if (len < wLength && (len & 63u) == 0u) {
        if (usb_wait_tx_done(USB_EP0_STAT, 0x00010000u, 100u)) {
            USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK & ~0x00010000u;
            USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK | USB_EP0_STAT_IN_GO;
            g_u.tx_pkts++;
        }
    }
}

static int usb_ep1_send(const uint8_t *data, uint32_t len)
{
    uint32_t mps = g_u.bulk_mps ? g_u.bulk_mps : 512u;
    uint32_t off = 0;
    if (len == 0u) {
        if (g_u.ep1_tx_pending && !usb_wait_tx_done(USB_EP1_STAT, 0x00010000u, 250u)) {
            /* Keep ep1_tx_pending=1 so we NEVER overwrite the armed FIFO or desync
             * EP1 DATA0/DATA1 toggle with the host xHCI controller; abort the stream instead. */
            g_u.cdc_tx_aborted = 1u;
            return 0;
        }
        USB_REG32(USB_EP1_STAT) = USB_EP1_STAT_SETMASK & ~0x00010000u;
        USB_REG32(USB_EP1_STAT) = USB_EP1_STAT_SETMASK | USB_EP1_STAT_IN_GO;
        g_u.ep1_tx_pending = 1u;
        g_u.tx_pkts++;
        return 1;
    }
    while (off < len) {
        uint32_t chunk = len - off;
        if (chunk > mps) chunk = mps;
        if (g_u.ep1_tx_pending && !usb_wait_tx_done(USB_EP1_STAT, 0x00010000u, 250u)) {
            g_u.cdc_tx_aborted = 1u;
            return 0;
        }
        USB_REG32(USB_EP1_STAT) = USB_EP1_STAT_SETMASK & ~0x00010000u;
        usb_fifo_write(USB_EP1_IN_FIFO, data + off, chunk);
        USB_REG32(USB_EP1_STAT) = USB_EP1_STAT_SETMASK | USB_EP1_STAT_IN_GO;
        g_u.ep1_tx_pending = 1u;
        g_u.tx_pkts++;
        off += chunk;
    }
    return 1;
}

static void usb_reset_endpoints(int reset_ep0_out)
{
    /* Exact stock reset sequence (usb_rx_ep_reset @ 0x104ac4a0, usb_tx_ep_reset @ 0x104ac0b0,
     * reset_sysparam_store_state @ 0x10534cfe): pulse FIFO reset bitmasks[0], write reset_val,
     * clear EP0_CTRL bit 17 (stock cls_106210ec), then zero status_reg. */
    uint32_t ep0_rst = USB_EP0_CTRL_IN_RST | (reset_ep0_out ? USB_EP0_CTRL_OUT_RST : 0u);
    USB_REG32(USB_EP0_CTRL) = USB_EP0_CTRL_RSTVAL | ep0_rst;
    USB_REG32(USB_EP0_CTRL) = USB_EP0_CTRL_RSTVAL;
    if (reset_ep0_out) {
        USB_REG32(USB_EP0_STAT) = 0u;
    } else {
        USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK & ~0x00010000u; /* clear IN IRQ only */
    }
    USB_REG32(USB_EP1_CTRL) = USB_EP1_CTRL_RSTVAL | USB_EPX_CTRL_RST;
    USB_REG32(USB_EP1_CTRL) = USB_EP1_CTRL_RSTVAL;
    USB_REG32(USB_EP1_STAT) = 0u;
    USB_REG32(USB_EP2_CTRL) = USB_EP2_CTRL_RSTVAL | USB_EPX_CTRL_RST;
    USB_REG32(USB_EP2_CTRL) = USB_EP2_CTRL_RSTVAL;
    USB_REG32(USB_EP2_STAT) = 0u;
    USB_REG32(USB_EP3_CTRL) = USB_EP3_CTRL_RSTVAL | USB_EPX_CTRL_RST;
    USB_REG32(USB_EP3_CTRL) = USB_EP3_CTRL_RSTVAL;
    USB_REG32(USB_EP3_STAT) = 0u;
    g_u.ep1_tx_pending = 0u;
    g_u.cdc_tx_aborted = 0u;
}

static void usb_apply_epbuf(uint8_t speed)
{
    const uint32_t *tbl = (speed == 1u) ? k_epbuf_fs : k_epbuf_hs;
    USB_REG32(USB_CONF) = USB_REG32(USB_CONF) | 0x00010000u;
    for (int i = 0; i < 5; i++) {
        USB_REG32(USB_EPBUF0 + (uint32_t)(i * 4)) = tbl[i];
    }
    USB_REG32(USB_CONF) = USB_REG32(USB_CONF) & ~0x00010000u;
    g_u.speed = speed;
    g_u.bulk_mps = (speed == 1u) ? 64u : 512u;
}

static void *usb_get_stock_ctrl(void)
{
    void *mgr = usb_hdc_mgr_get_instance();
    if (!mgr) return NULL;
    return usb_hdc_mgr_get_ctrl(mgr);
}

static void usb_hdc_disconnect(void)
{
    void *ctrl = usb_get_stock_ctrl();
    if (ctrl) {
        /* Stock usb_hdc_ctrl_disconnect() (0x104ab68e) drops D+ pull-up (MODE|=0x20),
         * masks bus/EP IRQs via usb_hdc_ctrl_enable_irqs(), resets all 5 stock endpoint
         * objects + DMA channel, sleeps PHY (MODE|=0x4000), and zeroes ctrl->speed. */
        (void)usb_hdc_ctrl_disconnect(ctrl);
    }
    USB_REG32(USB_CONF) = USB_REG32(USB_CONF) & ~0x00000004u; /* disable HDC INT pin */
    USB_REG32(USB_MODE) = USB_REG32(USB_MODE) | 0x00004020u;  /* D+ pull-up OFF + PHY sleep */
    g_u.configured = 0;
    g_u.dev_addr = 0;
    g_u.ep0_expect_out = 0;
    g_u.ep1_tx_pending = 0;
    g_u.msc_stage = MSC_STAGE_CBW;
}

static void usb_wait_reg_clear(uint32_t reg_off, uint32_t mask, uint32_t max_ms)
{
    uint32_t start = k10d_uptime_ms_low();
    for (uint32_t tries = 0; tries < 200000u; tries++) {
        if ((USB_REG32(reg_off) & mask) == 0u) return;
        if ((tries & 0xffu) == 0xffu) {
            if ((uint32_t)(k10d_uptime_ms_low() - start) >= max_ms) return;
            if (k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1u);
            }
        }
    }
}

static void usb_hdc_connect(void)
{
    /* Exact Fujitsu F_USB20HDC connect sequence from stock usb_hdc_ctrl_connect (0x104ab5c8):
     *   1. Wake PHY clock (clear MODE bit 14) and issue soft-reset (CONF bit 3).
     *   2. Wait time-bounded (up to 50 ms) for soft-reset completion (stock spins 0xffffffff).
     *   3. Clear MODE bit 14 AGAIN after soft-reset (silicon reset can re-assert PHY sleep).
     *   4. Wait time-bounded (up to 50 ms) for PHY 480 MHz PLL lock (INTS bit 15 == 0).
     *   5. Select HS-capable speed (clear MODE[1:0]), delegate IRQ-mask / W0C INTS clear /
     *      CONF b2 enable / ROM 0x105b71ac EPBUF load / 5-endpoint+DMA reset to stock's
     *      initialized UsbHdcCtrl singleton (usb_hdc_ctrl_enable_irqs + usb_hdc_ctrl_set_speed),
     *      re-lock polled IRQ masks (MODE[31:24]=0xFF, EPINTEN[3:0]=0xF, EP0_CTRL=RSTVAL),
     *      then assert D+ pull-up (clear MODE bit 5) LAST. */
    USB_REG32(USB_MODE) = USB_REG32(USB_MODE) & ~0x00004000u;
    USB_REG32(USB_CONF) = USB_REG32(USB_CONF) | 0x00000008u;
    usb_wait_reg_clear(USB_CONF, 0x00000008u, 50u);
    USB_REG32(USB_MODE) = USB_REG32(USB_MODE) & ~0x00004000u;
    usb_wait_reg_clear(USB_INTS, 0x00008000u, 50u);
    USB_REG32(USB_MODE) = USB_REG32(USB_MODE) & ~0x00000003u; /* HS capable */

    void *ctrl = usb_get_stock_ctrl();
    if (ctrl) {
        (void)usb_hdc_ctrl_enable_irqs(ctrl);
        usb_hdc_ctrl_set_speed(ctrl, 2); /* ctrl->speed==0 after disconnect -> loads ROM EPBUF + resets all 5 EPs */
        /* Re-assert polled masks (stock cls_106210ec reset clears EP0_CTRL bit 17) */
        USB_REG32(USB_MODE) = USB_REG32(USB_MODE) | 0xFF000000u;
        USB_REG32(USB_EPINTEN) = USB_REG32(USB_EPINTEN) | 0x0000000Fu;
        USB_REG32(USB_EP0_CTRL) = USB_EP0_CTRL_RSTVAL;
        g_u.speed = 2u;
        g_u.bulk_mps = 512u;
        g_u.ep1_tx_pending = 0u;
    } else {
        USB_REG32(USB_MODE) = USB_REG32(USB_MODE) | 0xFF000000u;
        USB_REG32(USB_INTS) = USB_REG32(USB_INTS) & 0x00FFFFFFu;
        USB_REG32(USB_EPINTEN) = USB_REG32(USB_EPINTEN) | 0x0000000Fu;
        USB_REG32(USB_CONF) = USB_REG32(USB_CONF) | 0x00000004u;
        usb_apply_epbuf(2u);
        usb_reset_endpoints(1);
    }
    USB_REG32(USB_MODE) = USB_REG32(USB_MODE) & ~0x00000020u; /* D+ pull-up ON */
}

/* ===== Raw SD Card Block Backend (ServiceRegistry 0xA1 / 0xCD) ===== */

static void *usb_get_media_drv(void)
{
    void *reg = (void *)(uintptr_t)service_registry_get_instance();
    if (!reg) return NULL;
    return (void *)(uintptr_t)service_registry_lookup(reg, 0xA1u);
}

static void *usb_get_sd_led(void)
{
    void *reg = (void *)(uintptr_t)service_registry_get_instance();
    if (!reg) return NULL;
    return (void *)(uintptr_t)service_registry_lookup(reg, 0xCDu);
}

static uint32_t usb_sd_sector_count(void)
{
    void *drv = usb_get_media_drv();
    if (!drv) return 0u;
    return *(const uint32_t *)((const uint8_t *)drv + 0x14);
}

static int usb_sd_read_sector(uint32_t lba, uint8_t *buf)
{
    void *drv = usb_get_media_drv();
    void *led = usb_get_sd_led();
    if (!drv) return 0;
    const usb_vtbl_entry_t *vt = *(const usb_vtbl_entry_t *const *)((const uint8_t *)drv + 4);
    if (led) sd_activity_led_driver_on(led);
    int ok = (int)vt[7].fn((uint8_t *)drv + vt[7].adj, lba, 1u, buf);
    if (led) sd_activity_led_driver_off(led);
    if (ok) g_u.msc_reads++;
    return ok;
}

static int usb_sd_write_sector(uint32_t lba, const uint8_t *buf)
{
    void *drv = usb_get_media_drv();
    void *led = usb_get_sd_led();
    if (!drv) return 0;
    const usb_vtbl_entry_t *vt = *(const usb_vtbl_entry_t *const *)((const uint8_t *)drv + 4);
    if (led) sd_activity_led_driver_on(led);
    int ok = (int)vt[6].fn((uint8_t *)drv + vt[6].adj, lba, 1u, (uint32_t)(uintptr_t)buf);
    if (led) sd_activity_led_driver_off(led);
    if (ok) g_u.msc_writes++;
    return ok;
}

/* ===== USB Standard & Class Control Request Handler (EP0) ===== */

static void usb_send_string_desc(uint8_t idx, uint16_t wlen)
{
    uint8_t buf[64];
    uint32_t len = 0;
    if (idx == 0u) {
        buf[0] = 4; buf[1] = 0x03; buf[2] = 0x09; buf[3] = 0x04;
        len = 4;
    } else {
        char ser_buf[20];
        const char *s = "PENTAX";
        if (idx == 1u) s = "PENTAX / PentH4X";
        else if (idx == 2u) s = (g_u.mode == K10D_USB_MODE_MSC)
                                ? "K10D PentH4X MSC"
                                : "K10D PentH4X CDC";
        else if (idx == 3u) {
            char bhex[9];
            k10d_body_id_hex(bhex);
            snprintf(ser_buf, sizeof(ser_buf), "K10D-%s", bhex);
            s = ser_buf;
        }
        uint32_t slen = (uint32_t)strlen(s);
        if (slen > 30u) slen = 30u;
        len = 2u + slen * 2u;
        buf[0] = (uint8_t)len;
        buf[1] = 0x03;
        for (uint32_t i = 0; i < slen; i++) {
            buf[2u + i * 2u]     = (uint8_t)s[i];
            buf[2u + i * 2u + 1] = 0x00;
        }
    }
    usb_ep0_send(buf, len, wlen);
}

static void usb_send_cfg_desc(uint8_t dtype, uint16_t wLength)
{
    /* Build speed-accurate CONFIGURATION (0x02) or OTHER_SPEED_CONFIGURATION (0x07)
     * on the stack: Full-Speed Bulk endpoints MUST declare wMaxPacketSize=64 (never 512)
     * or Linux/Windows/macOS reject enumeration on FS hubs/ports. */
    uint8_t buf[67];
    const uint8_t *src = (g_u.mode == K10D_USB_MODE_MSC) ? k_msc_cfg_desc : k_cdc_cfg_desc;
    uint32_t len = (g_u.mode == K10D_USB_MODE_MSC) ? sizeof(k_msc_cfg_desc) : sizeof(k_cdc_cfg_desc);
    memcpy(buf, src, len);
    buf[1] = dtype;

    int show_fs = (dtype == 0x07u) ? (g_u.speed != 1u) : (g_u.speed == 1u);
    uint8_t mps_lo = show_fs ? 0x40u : 0x00u;
    uint8_t mps_hi = show_fs ? 0x00u : 0x02u;
    uint32_t pos = 0u;
    while (pos + 2u <= len) {
        uint8_t dlen = buf[pos];
        if (dlen < 2u || pos + dlen > len) break;
        if (buf[pos + 1u] == 0x05u && dlen >= 7u && (buf[pos + 3u] & 0x03u) == 0x02u) {
            buf[pos + 4u] = mps_lo;
            buf[pos + 5u] = mps_hi;
        }
        pos += dlen;
    }
    usb_ep0_send(buf, len, wLength);
}

static int usb_ep_ctrl_for_windex(uint16_t wIndex, uint32_t *ctrl_off, uint32_t *rstval, uint32_t *stall_bit)
{
    uint8_t ep = (uint8_t)(wIndex & 0xFFu);
    if (ep == 0x81u) { *ctrl_off = USB_EP1_CTRL; *rstval = USB_EP1_CTRL_RSTVAL; *stall_bit = USB_EPX_CTRL_STALL; return 1; }
    if (ep == 0x02u) { *ctrl_off = USB_EP2_CTRL; *rstval = USB_EP2_CTRL_RSTVAL; *stall_bit = USB_EPX_CTRL_STALL; return 1; }
    if (ep == 0x83u) { *ctrl_off = USB_EP3_CTRL; *rstval = USB_EP3_CTRL_RSTVAL; *stall_bit = USB_EPX_CTRL_STALL; return 1; }
    if (ep == 0x00u || ep == 0x80u) { *ctrl_off = USB_EP0_CTRL; *rstval = USB_EP0_CTRL_RSTVAL; *stall_bit = USB_EP0_CTRL_STALL; return 0; }
    return -1;
}

static void usb_handle_setup(const uint8_t s[8])
{
    uint8_t  bmReqType = s[0];
    uint8_t  bRequest  = s[1];
    uint16_t wValue    = (uint16_t)s[2] | ((uint16_t)s[3] << 8);
    uint16_t wIndex    = (uint16_t)s[4] | ((uint16_t)s[5] << 8);
    uint16_t wLength   = (uint16_t)s[6] | ((uint16_t)s[7] << 8);
    uint8_t  reqType   = (bmReqType >> 5) & 0x03u;

    g_u.rx_pkts++;

    if (reqType == 0u) {
        /* Standard USB Device/Interface/Endpoint Requests */
        switch (bRequest) {
        case 0x00u: { /* GET_STATUS */
            uint8_t st[2] = { 0x00u, 0x00u };
            if (bmReqType == 0x80u) {
                st[0] = 0x01u; /* Self-powered */
            } else if (bmReqType == 0x82u) {
                uint32_t ctrl_off = 0u, rstval = 0u, stall_bit = 0u;
                if (usb_ep_ctrl_for_windex(wIndex, &ctrl_off, &rstval, &stall_bit) >= 0) {
                    st[0] = (USB_REG32(ctrl_off) & stall_bit) ? 0x01u : 0x00u;
                }
            }
            usb_ep0_send(st, 2u, wLength);
            return;
        }
        case 0x01u: { /* CLEAR_FEATURE */
            if (bmReqType == 0x02u && wValue == 0x0000u) { /* ENDPOINT_HALT (U3 silicon fix) */
                uint32_t ctrl_off = 0u, rstval = 0u, stall_bit = 0u;
                int kind = usb_ep_ctrl_for_windex(wIndex, &ctrl_off, &rstval, &stall_bit);
                if (kind == 1) {
                    /* Clear persistent F_USB20HDC bulk/int STALL + reset FIFO & DATA0 toggle */
                    USB_REG32(ctrl_off) = rstval | USB_EPX_CTRL_RST;
                    USB_REG32(ctrl_off) = rstval;
                    USB_REG32(ctrl_off + 4u) = 0u;
                    if (ctrl_off == USB_EP1_CTRL) {
                        g_u.ep1_tx_pending = 0u;
                        g_u.cdc_tx_aborted = 0u;
                    }
                } else if (kind == 0) {
                    USB_REG32(USB_EP0_CTRL) = USB_EP0_CTRL_RSTVAL;
                } else {
                    usb_ep0_stall();
                    return;
                }
            }
            usb_ep0_send(NULL, 0u, 0u);
            return;
        }
        case 0x03u: { /* SET_FEATURE */
            if (bmReqType == 0x02u && wValue == 0x0000u) { /* ENDPOINT_HALT */
                uint32_t ctrl_off = 0u, rstval = 0u, stall_bit = 0u;
                int kind = usb_ep_ctrl_for_windex(wIndex, &ctrl_off, &rstval, &stall_bit);
                if (kind >= 0) {
                    USB_REG32(ctrl_off) = rstval | stall_bit;
                } else {
                    usb_ep0_stall();
                    return;
                }
            }
            usb_ep0_send(NULL, 0u, 0u);
            return;
        }
        case 0x0Bu: /* SET_INTERFACE */
            usb_ep0_send(NULL, 0u, 0u);
            return;
        case 0x05u: /* SET_ADDRESS: F_USB20HDC hardware latches address; stock sends ZLP without writing +0xf0 */
            g_u.dev_addr = (uint8_t)(wValue & 0x7Fu);
            usb_ep0_send(NULL, 0u, 0u);
            return;
        case 0x06u: { /* GET_DESCRIPTOR */
            uint8_t dtype = (uint8_t)(wValue >> 8);
            uint8_t didx  = (uint8_t)(wValue & 0xFFu);
            if (dtype == 0x01u) {
                const uint8_t *d = (g_u.mode == K10D_USB_MODE_MSC) ? k_msc_dev_desc : k_cdc_dev_desc;
                usb_ep0_send(d, 18u, wLength);
                return;
            }
            if (dtype == 0x02u || dtype == 0x07u) {
                usb_send_cfg_desc(dtype, wLength);
                return;
            }
            if (dtype == 0x03u) {
                usb_send_string_desc(didx, wLength);
                return;
            }
            if (dtype == 0x06u) {
                usb_ep0_send(k_dev_qual_desc, sizeof(k_dev_qual_desc), wLength);
                return;
            }
            usb_ep0_stall();
            return;
        }
        case 0x08u: { /* GET_CONFIGURATION */
            uint8_t cfg = g_u.configured;
            usb_ep0_send(&cfg, 1u, wLength);
            return;
        }
        case 0x09u: /* SET_CONFIGURATION */
            g_u.configured = (uint8_t)(wValue & 0xFFu);
            g_u.ep1_tx_pending = 0u;
            g_u.cdc_tx_aborted = 0u;
            g_u.msc_stage = MSC_STAGE_CBW;
            usb_ep0_send(NULL, 0u, 0u);
            return;
        case 0x0Au: { /* GET_INTERFACE */
            uint8_t alt = 0;
            usb_ep0_send(&alt, 1u, wLength);
            return;
        }
        default:
            usb_ep0_stall();
            return;
        }
    } else if (reqType == 1u) {
        /* Class-Specific Requests (CDC-ACM or MSC BOT) — arriving after F_USB20HDC HW auto-configured */
        g_u.configured = 1u;
        if (g_u.mode == K10D_USB_MODE_CDC) {
            if (bRequest == 0x20u) { /* SET_LINE_CODING (7B OUT data stage) */
                if (wLength > 0u) {
                    g_u.ep0_expect_out = 1u;
                    g_u.ep0_out_req = 0x20u;
                } else {
                    usb_ep0_send(NULL, 0u, 0u);
                }
                return;
            }
            if (bRequest == 0x21u) { /* GET_LINE_CODING */
                usb_ep0_send(g_u.cdc_line_coding, 7u, wLength);
                return;
            }
            if (bRequest == 0x22u || bRequest == 0x23u) { /* SET_CONTROL_LINE_STATE / SEND_BREAK */
                if (bRequest == 0x22u) {
                    g_u.cdc_ctrl_line_state = wValue;
                    if ((wValue & 0x0001u) != 0u) {
                        g_u.cdc_tx_aborted = 0u;
                    }
                }
                usb_ep0_send(NULL, 0u, 0u);
                return;
            }
        } else if (g_u.mode == K10D_USB_MODE_MSC) {
            if (bRequest == 0xFFu) { /* BULK-ONLY MASS STORAGE RESET */
                g_u.msc_stage = MSC_STAGE_CBW;
                usb_ep0_send(NULL, 0u, 0u);
                return;
            }
            if (bRequest == 0xFEu) { /* GET_MAX_LUN -> 0 (1 LUN) */
                uint8_t max_lun = 0;
                usb_ep0_send(&max_lun, 1u, wLength);
                return;
            }
        }
        usb_ep0_stall();
    } else {
        usb_ep0_stall();
    }
}

/* ===== USB Mass Storage BOT + SCSI Engine ===== */

static void msc_send_csw(uint32_t tag, uint32_t residue, uint8_t status)
{
    uint8_t csw[13];
    csw[0] = 'U'; csw[1] = 'S'; csw[2] = 'B'; csw[3] = 'S';
    csw[4] = (uint8_t)(tag & 0xFFu);
    csw[5] = (uint8_t)((tag >> 8) & 0xFFu);
    csw[6] = (uint8_t)((tag >> 16) & 0xFFu);
    csw[7] = (uint8_t)((tag >> 24) & 0xFFu);
    csw[8]  = (uint8_t)(residue & 0xFFu);
    csw[9]  = (uint8_t)((residue >> 8) & 0xFFu);
    csw[10] = (uint8_t)((residue >> 16) & 0xFFu);
    csw[11] = (uint8_t)((residue >> 24) & 0xFFu);
    csw[12] = status;
    usb_ep1_send(csw, 13u);
}

static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static void msc_handle_bulk_out(const uint8_t *pkt, uint32_t len)
{
    if (g_u.msc_stage == MSC_STAGE_DATA_OUT) {
        uint32_t off = 0;
        while (off < len && g_u.msc_write_blocks_rem > 0u) {
            uint32_t take = 512u - g_u.msc_write_buf_pos;
            if (take > len - off) take = len - off;
            memcpy(g_u.msc_sector_buf + g_u.msc_write_buf_pos, pkt + off, take);
            g_u.msc_write_buf_pos += take;
            off += take;
            if (g_u.msc_write_buf_pos >= 512u) {
                int ok = usb_sd_write_sector(g_u.msc_write_lba, g_u.msc_sector_buf);
                g_u.msc_write_lba++;
                g_u.msc_write_blocks_rem--;
                g_u.msc_write_buf_pos = 0;
                if (!ok) {
                    g_u.msc_sense_key = 0x03u; /* MEDIUM ERROR */
                    g_u.msc_asc = 0x0Cu;
                    g_u.msc_stage = MSC_STAGE_CBW;
                    msc_send_csw(g_u.msc_tag, g_u.msc_write_blocks_rem * 512u, 1u);
                    return;
                }
            }
        }
        if (g_u.msc_write_blocks_rem == 0u) {
            g_u.msc_stage = MSC_STAGE_CBW;
            msc_send_csw(g_u.msc_tag, 0u, 0u);
        }
        return;
    }

    /* CBW stage: 31 bytes starting with "USBC" */
    if (len < 31u || pkt[0] != 'U' || pkt[1] != 'S' || pkt[2] != 'B' || pkt[3] != 'C') {
        USB_REG32(USB_EP1_CTRL) = USB_EP1_CTRL_RSTVAL | USB_EPX_CTRL_STALL;
        return;
    }
    uint32_t tag = (uint32_t)pkt[4] | ((uint32_t)pkt[5] << 8) |
                   ((uint32_t)pkt[6] << 16) | ((uint32_t)pkt[7] << 24);
    uint32_t data_len = (uint32_t)pkt[8] | ((uint32_t)pkt[9] << 8) |
                        ((uint32_t)pkt[10] << 16) | ((uint32_t)pkt[11] << 24);
    const uint8_t *cdb = pkt + 15;
    uint8_t op = cdb[0];

    g_u.msc_tag = tag;

    switch (op) {
    case 0x00u: /* TEST UNIT READY */
    case 0x1Eu: /* PREVENT ALLOW MEDIUM REMOVAL */
    case 0x2Fu: /* VERIFY (10) */
        if (usb_sd_sector_count() == 0u && op == 0x00u) {
            g_u.msc_sense_key = 0x02u; /* NOT READY */
            g_u.msc_asc = 0x3Au;       /* MEDIUM NOT PRESENT */
            msc_send_csw(tag, 0u, 1u);
        } else {
            g_u.msc_sense_key = 0x00u; g_u.msc_asc = 0x00u;
            msc_send_csw(tag, 0u, 0u);
        }
        return;

    case 0x03u: { /* REQUEST SENSE */
        uint8_t sense[18];
        memset(sense, 0, sizeof(sense));
        sense[0] = 0x70u;
        sense[2] = g_u.msc_sense_key;
        sense[7] = 10u;
        sense[12] = g_u.msc_asc;
        sense[13] = g_u.msc_ascq;
        uint32_t n = data_len < 18u ? data_len : 18u;
        usb_ep1_send(sense, n);
        msc_send_csw(tag, data_len - n, 0u);
        g_u.msc_sense_key = 0u; g_u.msc_asc = 0u; g_u.msc_ascq = 0u;
        return;
    }

    case 0x12u: { /* INQUIRY */
        static const uint8_t inq[36] = {
            0x00, 0x80, 0x02, 0x02, 31, 0, 0, 0,
            'P','E','N','T','A','X',' ',' ',
            'K','1','0','D',' ','P','e','n','t','H','4','X',' ',' ',' ',' ',
            '1','.','0','0'
        };
        uint32_t n = data_len < 36u ? data_len : 36u;
        usb_ep1_send(inq, n);
        msc_send_csw(tag, data_len - n, 0u);
        return;
    }

    case 0x1Au: { /* MODE SENSE (6) */
        uint8_t ms[4] = { 0x03u, 0x00u, 0x00u, 0x00u };
        uint32_t n = data_len < 4u ? data_len : 4u;
        usb_ep1_send(ms, n);
        msc_send_csw(tag, data_len - n, 0u);
        return;
    }

    case 0x5Au: { /* MODE SENSE (10) */
        uint8_t ms[8] = { 0x00u, 0x06u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u };
        uint32_t n = data_len < 8u ? data_len : 8u;
        usb_ep1_send(ms, n);
        msc_send_csw(tag, data_len - n, 0u);
        return;
    }

    case 0x23u: { /* READ FORMAT CAPACITIES */
        uint32_t cnt = usb_sd_sector_count();
        uint8_t cap[12] = {
            0, 0, 0, 8,
            (uint8_t)(cnt >> 24), (uint8_t)(cnt >> 16), (uint8_t)(cnt >> 8), (uint8_t)cnt,
            0x02, 0x00, 0x02, 0x00 /* formatted, 512 bytes/sector */
        };
        uint32_t n = data_len < 12u ? data_len : 12u;
        usb_ep1_send(cap, n);
        msc_send_csw(tag, data_len - n, 0u);
        return;
    }

    case 0x25u: { /* READ CAPACITY (10) */
        uint32_t cnt = usb_sd_sector_count();
        if (cnt == 0u) {
            g_u.msc_sense_key = 0x02u; /* NOT READY */
            g_u.msc_asc = 0x3Au;       /* MEDIUM NOT PRESENT */
            msc_send_csw(tag, data_len, 1u);
            return;
        }
        uint32_t last_lba = cnt - 1u;
        uint8_t cap[8] = {
            (uint8_t)(last_lba >> 24), (uint8_t)(last_lba >> 16),
            (uint8_t)(last_lba >> 8),  (uint8_t)last_lba,
            0x00, 0x00, 0x02, 0x00 /* 512 B block size */
        };
        uint32_t n = data_len < 8u ? data_len : 8u;
        usb_ep1_send(cap, n);
        msc_send_csw(tag, data_len - n, 0u);
        return;
    }

    case 0x28u: { /* READ (10) */
        uint32_t lba = be32(cdb + 2);
        uint32_t blocks = be16(cdb + 7);
        uint32_t total = usb_sd_sector_count();
        if (blocks == 0u) {
            msc_send_csw(tag, 0u, 0u);
            return;
        }
        if (total == 0u) {
            g_u.msc_sense_key = 0x02u; g_u.msc_asc = 0x3Au; /* MEDIUM NOT PRESENT */
            msc_send_csw(tag, data_len, 1u);
            return;
        }
        if (lba >= total || blocks > total - lba) {
            g_u.msc_sense_key = 0x05u; g_u.msc_asc = 0x21u; /* LBA OUT OF RANGE */
            msc_send_csw(tag, data_len, 1u);
            return;
        }
        for (uint32_t b = 0; b < blocks; b++) {
            if (!usb_sd_read_sector(lba + b, g_u.msc_sector_buf)) {
                g_u.msc_sense_key = 0x03u; g_u.msc_asc = 0x11u; /* UNRECOVERED READ ERROR */
                msc_send_csw(tag, (blocks - b) * 512u, 1u);
                return;
            }
            if (!usb_ep1_send(g_u.msc_sector_buf, 512u)) {
                return;
            }
            if ((b & 15u) == 15u) check_kernel_call_success_10459fea(1u);
        }
        msc_send_csw(tag, 0u, 0u);
        return;
    }

    case 0x2Au: { /* WRITE (10) */
        uint32_t lba = be32(cdb + 2);
        uint32_t blocks = be16(cdb + 7);
        uint32_t total = usb_sd_sector_count();
        if (blocks == 0u) {
            msc_send_csw(tag, 0u, 0u);
            return;
        }
        if (total == 0u) {
            g_u.msc_sense_key = 0x02u; g_u.msc_asc = 0x3Au; /* MEDIUM NOT PRESENT */
            msc_send_csw(tag, data_len, 1u);
            return;
        }
        if (lba >= total || blocks > total - lba) {
            g_u.msc_sense_key = 0x05u; g_u.msc_asc = 0x21u;
            msc_send_csw(tag, data_len, 1u);
            return;
        }
        g_u.msc_write_lba = lba;
        g_u.msc_write_blocks_rem = blocks;
        g_u.msc_write_buf_pos = 0;
        g_u.msc_stage = MSC_STAGE_DATA_OUT;
        return;
    }

    default:
        g_u.msc_sense_key = 0x05u; /* ILLEGAL REQUEST */
        g_u.msc_asc = 0x20u;       /* INVALID COMMAND */
        msc_send_csw(tag, data_len, 1u);
        return;
    }
}

/* ===== USB CDC-ACM Virtual Serial & Live Lua 5.4 REPL ===== */

static void cdc_flush_tx(void)
{
    if (g_u.cdc_tx_aborted) {
        g_u.cdc_tx_len = 0;
        return;
    }
    if (g_u.cdc_tx_len > 0u) {
        uint32_t n = g_u.cdc_tx_len;
        uint32_t mps = g_u.bulk_mps ? g_u.bulk_mps : 512u;
        int ok = usb_ep1_send((const uint8_t *)g_u.cdc_tx_buf, n);
        /* USB 2.0 Bulk IN short-packet termination: if exact multiple of MPS (64B FS or 512B HS),
         * emit a trailing ZLP so Linux cdc_acm / macOS / Windows delivers the message immediately. */
        if (ok && (n % mps) == 0u) {
            (void)usb_ep1_send(NULL, 0u);
        }
        g_u.cdc_tx_len = 0;
    }
}

int k10d_usb_cdc_tx_aborted(void)
{
    return (g_u.cdc_tx_aborted != 0u) ? 1 : 0;
}

void k10d_usb_cdc_write(const char *data, size_t len)
{
    if (!data || len == 0u) return;
    if (!usb_on_owner_task()) {
        /* UI task servicing an active USB->UI RPC writes strictly into g_rpc.reply;
         * it must NEVER touch F_USB20HDC MMIO (0x68000000). */
        if (g_rpc.state == USB_RPC_BUSY) {
            uint32_t cap = (uint32_t)sizeof(g_rpc.reply) - 1u;
            if (g_rpc.reply_len < cap) {
                uint32_t avail = cap - g_rpc.reply_len;
                uint32_t take = (len < avail) ? (uint32_t)len : avail;
                memcpy(g_rpc.reply + g_rpc.reply_len, data, take);
                g_rpc.reply_len += take;
                g_rpc.reply[g_rpc.reply_len] = '\0';
            }
        }
        return;
    }
    if (g_u.cdc_tx_aborted) return;
    while (len > 0u) {
        size_t space = sizeof(g_u.cdc_tx_buf) - 1u - g_u.cdc_tx_len;
        if (space == 0u) {
            cdc_flush_tx();
            if (g_u.cdc_tx_aborted) return;
            space = sizeof(g_u.cdc_tx_buf) - 1u;
        }
        size_t take = len < space ? len : space;
        memcpy(g_u.cdc_tx_buf + g_u.cdc_tx_len, data, take);
        g_u.cdc_tx_len += (uint16_t)take;
        data += take;
        len -= take;
    }
}

static void cdc_put_abort(void)
{
    if (g_u.cdc_put_open) {
        k10d_sdfs_put_end(g_u.cdc_put_handle);
        g_u.cdc_put_open = 0u;
    }
    g_u.cdc_put_active = 0u;
    g_u.cdc_put_err = 0u;
    g_u.cdc_put_total = 0u;
    g_u.cdc_put_got = 0u;
    g_u.cdc_put_buf_pos = 0u;
    g_u.cdc_put_stage = NULL;
    g_u.cdc_put_target = 0u;
    g_u.cdc_fb_active = 0u;
    g_u.cdc_fb_total = 0u;
    g_u.cdc_fb_got = 0u;
}

static void cdc_cmd_ls(lua_State *L, const char *dir)
{
    if (!L) {
        k10d_usb_cdc_write("ERR: Lua state not ready\r\n", 26u);
        return;
    }
    if (!dir || *dir == '\0') dir = "C:\\";
    lua_getglobal(L, "cam");
    if (!lua_istable(L, -1)) { lua_pop(L, 1); k10d_usb_cdc_write("ERR: no cam\r\n", 13u); return; }
    lua_getfield(L, -1, "list_dir");
    lua_pushstring(L, dir);
    lua_pushstring(L, "*.*");
    lua_pushboolean(L, 0);
    if (lua_pcall(L, 3, 1, 0) != LUA_OK) {
        const char *e = lua_tostring(L, -1);
        k10d_usb_cdc_write("ERR: ", 5u);
        if (e) k10d_usb_cdc_write(e, strlen(e));
        k10d_usb_cdc_write("\r\n", 2u);
        lua_pop(L, 2);
        return;
    }
    int n = (int)lua_rawlen(L, -1);
    char line[128];
    int hdr = snprintf(line, sizeof(line), "OK %d %s\r\n", n, dir);
    if (hdr > 0) k10d_usb_cdc_write(line, (size_t)hdr);
    for (int i = 1; i <= n; i++) {
        lua_rawgeti(L, -1, i);
        lua_getfield(L, -1, "name");
        const char *nm = lua_tostring(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, -1, "size");
        long sz = (long)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, -1, "is_dir");
        int isd = lua_toboolean(L, -1);
        lua_pop(L, 2);
        int m = isd ? snprintf(line, sizeof(line), "<DIR>   %s\r\n", nm ? nm : "")
                    : snprintf(line, sizeof(line), "%7ld %s\r\n", sz, nm ? nm : "");
        if (m > 0) k10d_usb_cdc_write(line, (size_t)m);
    }
    k10d_usb_cdc_write("END\r\n", 5u);
    lua_pop(L, 2);
}

static void cdc_cmd_cat(lua_State *L, const char *path)
{
    if (!L || !path || *path == '\0') {
        k10d_usb_cdc_write("ERR: usage !cat <path>\r\n", 24u);
        return;
    }
    lua_getglobal(L, "cam");
    lua_getfield(L, -1, "read_sd_file");
    lua_pushstring(L, path);
    if (lua_pcall(L, 1, 1, 0) != LUA_OK) {
        const char *e = lua_tostring(L, -1);
        k10d_usb_cdc_write("ERR: ", 5u);
        if (e) k10d_usb_cdc_write(e, strlen(e));
        k10d_usb_cdc_write("\r\n", 2u);
        lua_pop(L, 2);
        return;
    }
    if (lua_isnil(L, -1)) {
        k10d_usb_cdc_write("ERR: not found\r\n", 16u);
        lua_pop(L, 2);
        return;
    }
    size_t len = 0;
    const char *data = lua_tolstring(L, -1, &len);
    char hdr[64];
    int n = snprintf(hdr, sizeof(hdr), "OK %u\r\n", (unsigned)len);
    if (n > 0) k10d_usb_cdc_write(hdr, (size_t)n);
    if (data && len > 0u) k10d_usb_cdc_write(data, len);
    k10d_usb_cdc_write("\r\nEND\r\n", 7u);
    lua_pop(L, 2);
}

static void cdc_cmd_run(lua_State *L, const char *path)
{
    if (!L || !path || *path == '\0') {
        k10d_usb_cdc_write("ERR: usage !run <path>\r\n", 24u);
        return;
    }
    lua_getglobal(L, "cam");
    lua_getfield(L, -1, "run_sd_script");
    lua_pushstring(L, path);
    if (lua_pcall(L, 1, 2, 0) != LUA_OK) {
        const char *e = lua_tostring(L, -1);
        k10d_usb_cdc_write("ERR: ", 5u);
        if (e) k10d_usb_cdc_write(e, strlen(e));
        k10d_usb_cdc_write("\r\n", 2u);
        lua_pop(L, 2);
        return;
    }
    int ok = lua_toboolean(L, -2);
    if (ok) {
        char buf[96];
        int n = snprintf(buf, sizeof(buf), "OK: ran %s\r\n", path);
        if (n > 0) k10d_usb_cdc_write(buf, (size_t)n);
    } else {
        const char *e = lua_tostring(L, -1);
        k10d_usb_cdc_write("ERR: ", 5u);
        if (e) k10d_usb_cdc_write(e, strlen(e));
        k10d_usb_cdc_write("\r\n", 2u);
    }
    lua_pop(L, 3);
}

static void cdc_cmd_reload(lua_State *L)
{
    if (!L) {
        k10d_usb_cdc_write("ERR: Lua state not ready\r\n", 26u);
        return;
    }
    static const char *const paths[2] = { "C:\\LUA\\MENU.LUA", "C:\\MENU.LUA" };
    for (int i = 0; i < 2; i++) {
        lua_getglobal(L, "cam");
        lua_getfield(L, -1, "run_sd_script");
        lua_pushstring(L, paths[i]);
        if (lua_pcall(L, 1, 2, 0) == LUA_OK && lua_toboolean(L, -2)) {
            char buf[96];
            int n = snprintf(buf, sizeof(buf), "OK: reloaded %s\r\n", paths[i]);
            if (n > 0) k10d_usb_cdc_write(buf, (size_t)n);
            lua_pop(L, 3);
            return;
        }
        lua_pop(L, 3);
    }
    lua_getglobal(L, "cam");
    lua_getfield(L, -1, "reload_default_ui");
    if (lua_pcall(L, 0, 2, 0) == LUA_OK && lua_toboolean(L, -2)) {
        k10d_usb_cdc_write("OK: reloaded ROM default UI\r\n", 29u);
    } else {
        const char *e = lua_tostring(L, -1);
        k10d_usb_cdc_write("ERR: ", 5u);
        if (e) k10d_usb_cdc_write(e, strlen(e));
        k10d_usb_cdc_write("\r\n", 2u);
    }
    lua_pop(L, 3);
}

static void cdc_finish_put_on_ui(lua_State *L, const char *path,
                                 const uint8_t *put_buf, uint32_t put_total)
{
    int ok = 0;
    if (L && put_buf && path && *path != '\0') {
        lua_getglobal(L, "cam");
        lua_getfield(L, -1, "write_sd_file");
        lua_pushstring(L, path);
        lua_pushlstring(L, (const char *)put_buf, put_total);
        if (lua_pcall(L, 2, 1, 0) == LUA_OK) {
            ok = lua_toboolean(L, -1);
        }
        lua_pop(L, 2);
    }
    char buf[128];
    int n = ok
        ? snprintf(buf, sizeof(buf), "OK: wrote %u B -> %s\r\n",
                   (unsigned)put_total, path ? path : "")
        : snprintf(buf, sizeof(buf), "ERR: write failed -> %s\r\n", path ? path : "");
    if (n > 0) k10d_usb_cdc_write(buf, (size_t)n);
}

static int l_usb_cdc_print(lua_State *L)
{
    int n = lua_gettop(L);
    for (int i = 1; i <= n; i++) {
        size_t slen = 0;
        const char *s = luaL_tolstring(L, i, &slen);
        if (i > 1) k10d_usb_cdc_write("\t", 1u);
        if (s && slen > 0u) k10d_usb_cdc_write(s, slen);
        lua_pop(L, 1);
    }
    k10d_usb_cdc_write("\r\n", 2u);
    return 0;
}

/* Executes Lua-backed CDC commands exclusively on the UI task (single owner of lua_State *L). */
static void cdc_exec_lua_line_on_ui(lua_State *L, const char *line)
{
    if (!L) {
        k10d_usb_cdc_write("ERR: Lua state not ready\r\n", 26u);
        return;
    }
    if (strcmp(line, "!mem") == 0) {
        lua_getglobal(L, "cam");
        lua_getfield(L, -1, "mem_info");
        if (lua_pcall(L, 0, 1, 0) == LUA_OK && lua_istable(L, -1)) {
            lua_getfield(L, -1, "lua_kb");           unsigned lua_kb    = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "heap_cur");         unsigned h_cur     = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "heap_peak");        unsigned h_peak    = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "heap_allocs");      unsigned h_allocs  = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "heap_frees");       unsigned h_frees   = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "custom_bss");       unsigned bss_b     = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "rtos_pools");       unsigned r_pools   = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "sys_heap_bytes");   unsigned sys_hb    = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            lua_getfield(L, -1, "rtos_total_bytes"); unsigned r_bytes   = (unsigned)lua_tointeger(L, -1); lua_pop(L, 1);
            char buf[256];
            int n = snprintf(buf, sizeof(buf),
                             "MEM: Lua=%uKB | Heap=%u/%uKB (peak=%uKB, live=%u blks) | BSS=%uB | RTOS=%u pools (%uKB)\r\n",
                             lua_kb, h_cur / 1024u, sys_hb / 1024u, h_peak / 1024u,
                             (h_allocs >= h_frees) ? (h_allocs - h_frees) : 0u,
                             bss_b, r_pools, r_bytes / 1024u);
            if (n > 0) k10d_usb_cdc_write(buf, (size_t)n);
        } else {
            k10d_usb_cdc_write("ERR: cam.mem_info failed\r\n", 26u);
        }
        lua_pop(L, 2);
        return;
    }
    if (strcmp(line, "!ls") == 0 || strncmp(line, "!ls ", 4) == 0) {
        const char *arg = (line[3] == ' ') ? line + 4 : "C:\\";
        while (*arg == ' ') arg++;
        cdc_cmd_ls(L, arg);
        return;
    }
    if (strncmp(line, "!cat ", 5) == 0) {
        const char *arg = line + 5;
        while (*arg == ' ') arg++;
        cdc_cmd_cat(L, arg);
        return;
    }
    if (strncmp(line, "!run ", 5) == 0) {
        const char *arg = line + 5;
        while (*arg == ' ') arg++;
        cdc_cmd_run(L, arg);
        return;
    }
    if (strcmp(line, "!reload") == 0) {
        cdc_cmd_reload(L);
        return;
    }

    /* Temporarily route global print() to USB CDC output */
    lua_getglobal(L, "print");
    int saved_print_idx = lua_gettop(L);
    lua_pushcfunction(L, l_usb_cdc_print);
    lua_setglobal(L, "print");

    /* Support '=expr' expression shorthand as well as arbitrary Lua chunks */
    char expr_buf[544];
    const char *chunk = line;
    if (line[0] == '=') {
        snprintf(expr_buf, sizeof(expr_buf), "return %s", line + 1);
        chunk = expr_buf;
    }

    int top_before = lua_gettop(L);
    uint32_t reply_before = g_rpc.reply_len;
    int rc = luaL_loadbuffer(L, chunk, strlen(chunk), "=usb_repl");
    if (rc == LUA_OK) {
        rc = k10d_lua_pcall_guarded(L, 0, LUA_MULTRET, 150000);
    }
    if (rc != LUA_OK) {
        const char *err = lua_tostring(L, -1);
        k10d_usb_cdc_write("ERR: ", 5u);
        if (err) k10d_usb_cdc_write(err, strlen(err));
        k10d_usb_cdc_write("\r\n", 2u);
        lua_pop(L, 1);
    } else {
        int nret = lua_gettop(L) - top_before;
        if (nret > 0) {
            for (int i = 1; i <= nret; i++) {
                size_t slen = 0;
                const char *s = luaL_tolstring(L, top_before + i, &slen);
                if (i > 1) k10d_usb_cdc_write("\t", 1u);
                if (s && slen > 0u) k10d_usb_cdc_write(s, slen);
                lua_pop(L, 1);
            }
            k10d_usb_cdc_write("\r\n", 2u);
            lua_settop(L, top_before);
        } else if (g_rpc.reply_len == reply_before && g_u.cdc_tx_len == 0u) {
            k10d_usb_cdc_write("OK\r\n", 4u);
        }
    }

    /* Restore original print() */
    lua_pushvalue(L, saved_print_idx);
    lua_setglobal(L, "print");
    lua_settop(L, saved_print_idx - 1);
}

static void usb_reap_abandoned_rpc(void)
{
    if (g_rpc.state != USB_RPC_DONE) return;
    uint8_t *old_put = NULL;
    int send_done = 0;
    uint32_t rlen = 0u;
    uint32_t rkind = 0u;
    __trap_call_kernel_service_at_0x1000d3ce();
    if (g_rpc.state == USB_RPC_DONE) {
        old_put = g_rpc.put_buf;
        g_rpc.put_buf = NULL;
        g_rpc.put_total = 0u;
        if (!g_rpc.abandoned && g_rpc.kind != USB_RPC_KIND_SD_UNMOUNT) {
            send_done = 1;
            rlen = g_rpc.reply_len;
            rkind = g_rpc.kind;
        } else {
            g_rpc.abandoned = 0u;
            g_rpc.reply_len = 0u;
            g_rpc.state = USB_RPC_IDLE;
        }
    }
    __trap_call_kernel_service_at_0x1000d3e8();
    if (send_done) {
        (void)rkind;
        if (rlen > 0u) {
            k10d_usb_cdc_write(g_rpc.reply, rlen);
        }
        __trap_call_kernel_service_at_0x1000d3ce();
        g_rpc.reply_len = 0u;
        g_rpc.abandoned = 0u;
        g_rpc.state = USB_RPC_IDLE;
        __trap_call_kernel_service_at_0x1000d3e8();
        cdc_flush_tx();
    }
    if (old_put) free(old_put);
}

/* Slice #61: Post a non-blocking async request to the UI task mailbox for Lua lines so
 * USB_TID=23 NEVER blocks while UI_TID=24 executes a long op (wait_ccd, capture, Film Lab)!
 * Lock-free supervisor commands (!uipc, !abort, !info, !diag, !peek, !mode msc) stay 0ms-live
 * and k10d_ui_supervisor_tick() runs every 5ms continuously! */
static void usb_dispatch_ui_rpc(usb_rpc_kind_t kind, const char *line,
                                const char *put_path, uint8_t *put_buf, uint32_t put_total)
{
    usb_reap_abandoned_rpc();
    k10d_ui_supervisor_tick();

    if (!k10d_ui_is_running()) {
        if (put_buf) free(put_buf);
        char msg[144];
        int n = snprintf(msg, sizeof(msg),
                         "ERR: UI not ready (stage=%s) -- !uipc, !abort, !info, !diag, !mode msc work\r\n",
                         k10d_ui_stage_name());
        if (n > 0) k10d_usb_cdc_write(msg, (size_t)n);
        cdc_flush_tx();
        return;
    }

    __trap_call_kernel_service_at_0x1000d3ce();
    if (g_rpc.state != USB_RPC_IDLE) {
        __trap_call_kernel_service_at_0x1000d3e8();
        if (put_buf) free(put_buf);
        char msg[144];
        int n = snprintf(msg, sizeof(msg),
                         "ERR: UI task busy (stage=%s) -- !uipc, !abort, !info, !diag, !mode msc work\r\n",
                         k10d_ui_stage_name());
        if (n > 0) k10d_usb_cdc_write(msg, (size_t)n);
        cdc_flush_tx();
        return;
    }
    g_rpc.kind = (uint32_t)kind;
    g_rpc.abandoned = 0u;
    g_rpc.post_ms = k10d_uptime_ms_low();
    g_rpc.reply_len = 0u;
    g_rpc.reply[0] = '\0';
    if (kind == USB_RPC_KIND_LINE) {
        size_t l = line ? strlen(line) : 0u;
        if (l >= sizeof(g_rpc.line)) l = sizeof(g_rpc.line) - 1u;
        if (l > 0u) memcpy(g_rpc.line, line, l);
        g_rpc.line[l] = '\0';
        g_rpc.put_buf = NULL;
        g_rpc.put_total = 0u;
    } else {
        size_t pl = put_path ? strlen(put_path) : 0u;
        if (pl >= sizeof(g_rpc.put_path)) pl = sizeof(g_rpc.put_path) - 1u;
        if (pl > 0u) memcpy(g_rpc.put_path, put_path, pl);
        g_rpc.put_path[pl] = '\0';
        g_rpc.put_buf = put_buf;
        g_rpc.put_total = put_total;
    }
    g_rpc.state = USB_RPC_PENDING;
    __trap_call_kernel_service_at_0x1000d3e8();

    /* For Lua lines, return IMMEDIATELY so USB_TID=23 stays 100% responsive for !uipc/!abort/!diag!
     * usb_reap_abandoned_rpc() flushes g_rpc.reply on the next 5ms poll as soon as UI finishes! */
    if (kind == USB_RPC_KIND_LINE) {
        return;
    }

    for (uint32_t ms = 0u; ms < 2000u; ms += 5u) {
        if (g_rpc.state == USB_RPC_DONE) break;
        k10d_ui_supervisor_tick();
        if (k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(5u);
        }
    }

    uint8_t *free_put = NULL;
    int got_done = 0;
    uint32_t rlen = 0u;
    __trap_call_kernel_service_at_0x1000d3ce();
    if (g_rpc.state == USB_RPC_DONE) {
        got_done = 1;
        rlen = g_rpc.reply_len;
        free_put = g_rpc.put_buf;
        g_rpc.put_buf = NULL;
        g_rpc.put_total = 0u;
    } else if (g_rpc.state == USB_RPC_PENDING) {
        free_put = g_rpc.put_buf;
        g_rpc.put_buf = NULL;
        g_rpc.put_total = 0u;
        g_rpc.state = USB_RPC_IDLE;
    } else {
        g_rpc.abandoned = 1u;
    }
    __trap_call_kernel_service_at_0x1000d3e8();

    if (got_done) {
        if (rlen > 0u && kind != USB_RPC_KIND_SD_UNMOUNT) {
            k10d_usb_cdc_write(g_rpc.reply, rlen);
        }
        __trap_call_kernel_service_at_0x1000d3ce();
        g_rpc.reply_len = 0u;
        g_rpc.state = USB_RPC_IDLE;
        __trap_call_kernel_service_at_0x1000d3e8();
        if (free_put) free(free_put);
        if (kind != USB_RPC_KIND_SD_UNMOUNT) {
            cdc_flush_tx();
        }
    } else {
        if (free_put) free(free_put);
        if (kind != USB_RPC_KIND_SD_UNMOUNT) {
            char msg[144];
            int n = snprintf(msg, sizeof(msg),
                             "ERR: UI task unresponsive (stage=%s) -- !uipc, !abort, !info, !diag work\r\n",
                             k10d_ui_stage_name());
            if (n > 0) k10d_usb_cdc_write(msg, (size_t)n);
            cdc_flush_tx();
        }
    }
}

void k10d_usb_service_ui_rpc(void *lua_state)
{
    if (g_rpc.state != USB_RPC_PENDING) return;
    __trap_call_kernel_service_at_0x1000d3ce();
    if (g_rpc.state != USB_RPC_PENDING) {
        __trap_call_kernel_service_at_0x1000d3e8();
        return;
    }
    g_rpc.state = USB_RPC_BUSY;
    __trap_call_kernel_service_at_0x1000d3e8();

    lua_State *L = (lua_State *)lua_state;
    if (g_rpc.kind == USB_RPC_KIND_LINE) {
        cdc_exec_lua_line_on_ui(L, g_rpc.line);
    } else if (g_rpc.kind == USB_RPC_KIND_PUT) {
        cdc_finish_put_on_ui(L, g_rpc.put_path, g_rpc.put_buf, g_rpc.put_total);
    } else if (g_rpc.kind == USB_RPC_KIND_SD_UNMOUNT) {
        k10d_sdfs_unmount_from_ui();
    }

    __trap_call_kernel_service_at_0x1000d3ce();
    g_rpc.state = USB_RPC_DONE;
    __trap_call_kernel_service_at_0x1000d3e8();
}

static void cdc_exec_line(lua_State *L, const char *line)
{
    g_u.cdc_cmds++;
    g_u.cdc_tx_aborted = 0u;
    while (*line == ' ' || *line == '\t') line++;
    if (*line == '\0') {
        k10d_usb_cdc_write("lua> ", 5u);
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!help") == 0) {
        static const char k_help[] =
            "K10D PentH4X USB CDC-ACM Commands:\r\n"
            "  !info | !diag | !tcb  Device/HW/RTOS telemetry (lock-free)\r\n"
            "  !uipc | !abort        Live UI Task PC/TCB & anti-wedge abort (lock-free)\r\n"
            "  !mem  | !mode <cdc|msc> Heap or switch USB class live\r\n"
            "  !ls [dir] | !cat <p>  List or read SD files\r\n"
            "  !pull <p> | !pullrange <p> <off> <n>  Pull full/partial SD file\r\n"
            "  !put <path> <bytes>   Upload raw bytes to SD\r\n"
            "  !fb <off> <bytes>     Stream YCbCr420 -> Layer A\r\n"
            "  !peek <hex> [n]       Read SDRAM/ROM (1..16 words)\r\n"
            "  !run <p> | !reload    Run SD Lua or hot-reload UI\r\n"
            "  =<expr> | <lua>       Evaluate Lua 5.4 live\r\n";
        k10d_usb_cdc_write(k_help, sizeof(k_help) - 1u);
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!info") == 0) {
        char buf[240];
        char bhex[9];
        k10d_body_id_hex(bhex);
        int n = snprintf(buf, sizeof(buf),
                         "PENTAX K10D PentH4X | body=%s | USB=CDC-ACM | SD=%u sectors (%u MB) | rx=%u tx=%u cmds=%u | usb_tid=%d ui_tid=%d ui_stage=%s\r\n",
                         bhex,
                         (unsigned)usb_sd_sector_count(),
                         (unsigned)(usb_sd_sector_count() / 2048u),
                         (unsigned)g_u.rx_pkts, (unsigned)g_u.tx_pkts, (unsigned)g_u.cdc_cmds,
                         g_usb_tid, k10d_ui_get_tid(), k10d_ui_stage_name());
        if (n > 0) k10d_usb_cdc_write(buf, (size_t)n);
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!diag") == 0) {
        size_t n = k10d_format_lockfree_diag(g_usb_diag_buf, sizeof(g_usb_diag_buf));
        if (n > 0u) k10d_usb_cdc_write(g_usb_diag_buf, n);
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!tcb") == 0) {
        char buf[224];
        int n = snprintf(buf, sizeof(buf),
                         "TCB: usb_tid=%d ui_tid=%d stage=%s rpc_state=%u rpc_kind=%u abandoned=%u up_ms=%u\r\n",
                         g_usb_tid, k10d_ui_get_tid(), k10d_ui_stage_name(),
                         (unsigned)g_rpc.state, (unsigned)g_rpc.kind, (unsigned)g_rpc.abandoned,
                         (unsigned)k10d_uptime_ms_low());
        if (n > 0) k10d_usb_cdc_write(buf, (size_t)n);
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!uipc") == 0) {
        char buf[288];
        size_t n = k10d_ui_format_uipc(buf, sizeof(buf));
        if (n > 0u) k10d_usb_cdc_write(buf, n);
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!abort") == 0) {
        k10d_ui_request_abort();
        { void *led = usb_get_sd_led(); if (led) sd_activity_led_driver_off(led); }
        char buf[288];
        size_t n = k10d_ui_format_uipc(buf, sizeof(buf));
        k10d_usb_cdc_write("OK: abort signaled -> ", 22u);
        if (n > 0u) k10d_usb_cdc_write(buf, n);
        cdc_flush_tx();
        return;
    }
    if (strncmp(line, "!pullrange ", 11) == 0) {
        extern int k10d_sdfs_stream_range_to_cdc(const char *path, uint32_t offset, uint32_t max_len);
        const char *p = line + 11;
        while (*p == ' ') p++;
        const char *sp1 = strchr(p, ' ');
        if (!sp1 || sp1 == p) {
            k10d_usb_cdc_write("ERR: usage !pullrange <path> <off> <len>\r\n", 42u);
            cdc_flush_tx();
            return;
        }
        char path_buf[64];
        size_t plen = (size_t)(sp1 - p);
        if (plen >= sizeof(path_buf)) plen = sizeof(path_buf) - 1u;
        memcpy(path_buf, p, plen);
        path_buf[plen] = '\0';
        const char *q = sp1;
        while (*q == ' ') q++;
        if (*q < '0' || *q > '9') {
            k10d_usb_cdc_write("ERR: usage !pullrange <path> <off> <len>\r\n", 42u);
            cdc_flush_tx();
            return;
        }
        uint32_t off = 0u;
        while (*q >= '0' && *q <= '9') {
            off = off * 10u + (uint32_t)(*q - '0');
            q++;
        }
        while (*q == ' ') q++;
        if (*q < '0' || *q > '9') {
            k10d_usb_cdc_write("ERR: usage !pullrange <path> <off> <len>\r\n", 42u);
            cdc_flush_tx();
            return;
        }
        uint32_t nbytes = 0u;
        while (*q >= '0' && *q <= '9') {
            nbytes = nbytes * 10u + (uint32_t)(*q - '0');
            q++;
        }
        k10d_sdfs_stream_range_to_cdc(path_buf, off, nbytes);
        cdc_flush_tx();
        return;
    }
    if (strncmp(line, "!pull ", 6) == 0 || strncmp(line, "!cat ", 5) == 0) {
        extern int k10d_sdfs_stream_to_cdc(const char *path);
        const char *arg = (line[1] == 'p') ? (line + 6) : (line + 5);
        while (*arg == ' ') arg++;
        k10d_sdfs_stream_to_cdc(arg);
        cdc_flush_tx();
        return;
    }
    if (strncmp(line, "!put ", 5) == 0) {
        const char *p = line + 5;
        while (*p == ' ') p++;
        const char *sp = strchr(p, ' ');
        if (!sp || sp == p) {
            k10d_usb_cdc_write("ERR: usage !put <path> <bytes>\r\n", 32u);
            cdc_flush_tx();
            return;
        }
        size_t plen = (size_t)(sp - p);
        if (plen >= sizeof(g_u.cdc_put_path)) plen = sizeof(g_u.cdc_put_path) - 1u;
        while (*sp == ' ') sp++;
        unsigned long nbytes = 0;
        while (*sp >= '0' && *sp <= '9') {
            nbytes = nbytes * 10ul + (unsigned long)(*sp - '0');
            if (nbytes > 33554432ul) break;
            sp++;
        }
        if (nbytes == 0ul || nbytes > 33554432ul) {
            k10d_usb_cdc_write("ERR: size must be 1..33554432\r\n", 31u);
            cdc_flush_tx();
            return;
        }
        cdc_put_abort();
        memcpy(g_u.cdc_put_path, p, plen);
        g_u.cdc_put_path[plen] = '\0';

        uint8_t target = 0u;
        if (strcmp(g_u.cdc_put_path, "ram:raw") == 0 || strcmp(g_u.cdc_put_path, "RAM:RAW") == 0) {
            target = 1u;
        } else if (strcmp(g_u.cdc_put_path, "ram:k10") == 0 || strcmp(g_u.cdc_put_path, "RAM:K10") == 0) {
            target = 2u;
        }

        uint32_t stage_cap = 0u;
        uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_cap);
        if (target == 1u) {
            if (!stage || nbytes < 15492096ul || nbytes > (unsigned long)stage_cap) {
                k10d_usb_cdc_write("ERR: ram:raw requires 15492096..25165824 B\r\n", 44u);
                cdc_flush_tx();
                return;
            }
            g_u.cdc_put_stage = stage;
        } else if (target == 2u) {
            if (!stage || nbytes < 64ul || nbytes > 65536ul) {
                k10d_usb_cdc_write("ERR: ram:k10 requires 64..65536 B\r\n", 35u);
                cdc_flush_tx();
                return;
            }
            g_u.cdc_put_stage = stage;
        } else if (stage && nbytes <= (unsigned long)stage_cap) {
            /* Slice #58: Stage up to 24 MB in SDRAM at full USB 2.0 Bulk speed, then flush to SD in 256 KB bursts! */
            g_u.cdc_put_stage = stage;
        } else {
            if (!k10d_sdfs_put_begin(g_u.cdc_put_path, &g_u.cdc_put_handle)) {
                k10d_usb_cdc_write("ERR: cannot open for write\r\n", 28u);
                cdc_flush_tx();
                return;
            }
            g_u.cdc_put_open = 1u;
            g_u.cdc_put_stage = NULL;
        }
        g_u.cdc_put_target = target;
        g_u.cdc_put_err = 0u;
        g_u.cdc_put_total = (uint32_t)nbytes;
        g_u.cdc_put_got = 0u;
        g_u.cdc_put_buf_pos = 0u;
        g_u.cdc_put_last_ms = k10d_uptime_ms_low();
        g_u.cdc_put_active = 1u;
        char rdy[64];
        int n = snprintf(rdy, sizeof(rdy), "READY %u\r\n", (unsigned)nbytes);
        if (n > 0) k10d_usb_cdc_write(rdy, (size_t)n);
        cdc_flush_tx();
        return;
    }
    if (strncmp(line, "!fb ", 4) == 0) {
        extern uint32_t k10d_lvgl_get_layer_a_fb(void);
        const char *p = line + 4;
        while (*p == ' ') p++;
        unsigned long off = 0, nbytes = 0;
        if (*p < '0' || *p > '9') {
            k10d_usb_cdc_write("ERR: usage !fb <offset> <bytes>\r\n", 33u);
            cdc_flush_tx();
            return;
        }
        while (*p >= '0' && *p <= '9') {
            off = off * 10ul + (unsigned long)(*p - '0');
            if (off > 0x70800ul) break;
            p++;
        }
        while (*p == ' ') p++;
        if (*p < '0' || *p > '9') {
            k10d_usb_cdc_write("ERR: usage !fb <offset> <bytes>\r\n", 33u);
            cdc_flush_tx();
            return;
        }
        while (*p >= '0' && *p <= '9') {
            nbytes = nbytes * 10ul + (unsigned long)(*p - '0');
            if (nbytes > 0x70800ul) break;
            p++;
        }
        if (nbytes == 0ul || off > 0x70800ul || nbytes > (0x70800ul - off)) {
            k10d_usb_cdc_write("ERR: fb range must fit in 0..460800\r\n", 37u);
            cdc_flush_tx();
            return;
        }
        uint32_t fb_a = k10d_lvgl_get_layer_a_fb();
        if (fb_a < 0x80100000u || fb_a > 0x8ff00000u) {
            k10d_usb_cdc_write("ERR: layer A base invalid\r\n", 27u);
            cdc_flush_tx();
            return;
        }
        cdc_put_abort();
        g_u.cdc_fb_off = (uint32_t)off;
        g_u.cdc_fb_total = (uint32_t)nbytes;
        g_u.cdc_fb_got = 0u;
        g_u.cdc_fb_last_ms = k10d_uptime_ms_low();
        g_u.cdc_fb_active = 1u;
        char rdy[64];
        int n = snprintf(rdy, sizeof(rdy), "READY %u\r\n", (unsigned)nbytes);
        if (n > 0) k10d_usb_cdc_write(rdy, (size_t)n);
        cdc_flush_tx();
        return;
    }
    if (strncmp(line, "!peek ", 6) == 0) {
        const char *p = line + 6;
        while (*p == ' ') p++;
        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
        uint32_t addr = 0u;
        int digits = 0;
        while ((*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'f') || (*p >= 'A' && *p <= 'F')) {
            uint32_t d = (*p <= '9') ? (uint32_t)(*p - '0') :
                         ((*p >= 'a') ? (uint32_t)(*p - 'a' + 10) : (uint32_t)(*p - 'A' + 10));
            addr = (addr << 4) | d;
            digits++;
            p++;
        }
        while (*p == ' ') p++;
        uint32_t cnt = 1u;
        if (*p >= '0' && *p <= '9') {
            cnt = 0u;
            while (*p >= '0' && *p <= '9') {
                cnt = cnt * 10u + (uint32_t)(*p - '0');
                if (cnt > 16u) { cnt = 16u; break; }
                p++;
            }
            if (cnt == 0u) cnt = 1u;
        }
        uint32_t end = addr + cnt * 4u;
        int ok_sdram = (addr >= 0x80000000u && end <= 0x90000000u && end > addr);
        int ok_rom   = (addr >= 0x10000000u && end <= 0x10800000u && end > addr);
        int ok_sram  = (addr >= 0x6a000000u && end <= 0x6a008000u && end > addr);
        if (digits == 0 || (addr & 3u) != 0u || (!ok_sdram && !ok_rom && !ok_sram)) {
            k10d_usb_cdc_write("ERR: !peek <aligned SDRAM/ROM/SRAM hex> [1..16]\r\n", 49u);
            cdc_flush_tx();
            return;
        }
        char out[256];
        int pos = snprintf(out, sizeof(out), "PEEK %08X:", (unsigned)addr);
        for (uint32_t j = 0u; j < cnt && pos > 0 && (size_t)pos + 12u < sizeof(out); j++) {
            uint32_t v = *(const volatile uint32_t *)(uintptr_t)(addr + j * 4u);
            pos += snprintf(out + pos, sizeof(out) - (size_t)pos, " %08X", (unsigned)v);
        }
        if (pos > 0 && (size_t)pos + 3u < sizeof(out)) {
            out[pos++] = '\r'; out[pos++] = '\n';
            k10d_usb_cdc_write(out, (size_t)pos);
        }
        cdc_flush_tx();
        return;
    }
    if (strcmp(line, "!mode msc") == 0) {
        /* Wave 4 W4-3: Silently unmount SDFS on UI task BEFORE handing raw SD block I/O to USB MSC! */
        if (g_usb_tid > 0 && k10d_ui_is_running()) {
            usb_dispatch_ui_rpc(USB_RPC_KIND_SD_UNMOUNT, NULL, NULL, NULL, 0u);
        }
        k10d_usb_cdc_write("OK: switching USB to MSC\r\n", 26u);
        cdc_flush_tx();
        g_u.cdc_pending_mode_switch = 1u;
        g_u.cdc_next_mode = K10D_USB_MODE_MSC;
        return;
    }
    if (strcmp(line, "!mode cdc") == 0) {
        k10d_usb_cdc_write("OK: USB mode is CDC\r\n", 21u);
        cdc_flush_tx();
        return;
    }

    /* All Lua/SDFS-backed commands (!mem, !ls, !cat, !run, !reload, =expr, <lua>):
     * if running in the dedicated USB task, forward safely via mailbox to the UI task;
     * otherwise (legacy/direct call with non-NULL L) run inline. */
    if (g_usb_tid > 0) {
        usb_dispatch_ui_rpc(USB_RPC_KIND_LINE, line, NULL, NULL, 0u);
    } else {
        cdc_exec_lua_line_on_ui(L, line);
        cdc_flush_tx();
    }
}

static void cdc_handle_bulk_out(lua_State *L, const uint8_t *pkt, uint32_t len)
{
    uint32_t i = 0;
    while (i < len) {
        if (g_u.cdc_fb_active) {
            extern uint32_t k10d_lvgl_get_layer_a_fb(void);
            uint32_t rem = g_u.cdc_fb_total - g_u.cdc_fb_got;
            uint32_t take = (len - i) < rem ? (len - i) : rem;
            uint8_t *dst = (uint8_t *)(uintptr_t)(k10d_lvgl_get_layer_a_fb() + g_u.cdc_fb_off + g_u.cdc_fb_got);
            memcpy(dst, pkt + i, take);
            g_u.cdc_fb_got += take;
            g_u.cdc_fb_last_ms = k10d_uptime_ms_low();
            i += take;
            if (g_u.cdc_fb_got >= g_u.cdc_fb_total) {
                char okm[64];
                int n = snprintf(okm, sizeof(okm), "OK: fb %u %u\r\n",
                                 (unsigned)g_u.cdc_fb_off, (unsigned)g_u.cdc_fb_total);
                g_u.cdc_fb_active = 0u;
                g_u.cdc_fb_total = 0u;
                g_u.cdc_fb_got = 0u;
                if (n > 0) k10d_usb_cdc_write(okm, (size_t)n);
                cdc_flush_tx();
            }
            continue;
        }
        if (g_u.cdc_put_active) {
            uint32_t rem = g_u.cdc_put_total - g_u.cdc_put_got;
            uint32_t avail = len - i;
            uint32_t take = avail < rem ? avail : rem;
            if (g_u.cdc_put_stage != NULL) {
                /* Zero-SD-stall SDRAM staging: pure memcpy at full USB 2.0 Bulk speed! */
                memcpy(g_u.cdc_put_stage + g_u.cdc_put_got, pkt + i, take);
                g_u.cdc_put_got += take;
                g_u.cdc_put_last_ms = k10d_uptime_ms_low();
                i += take;
            } else {
                uint32_t space = (uint32_t)sizeof(g_cdc_put_chunk) - g_u.cdc_put_buf_pos;
                if (take > space) take = space;
                memcpy(g_cdc_put_chunk + g_u.cdc_put_buf_pos, pkt + i, take);
                g_u.cdc_put_buf_pos += take;
                g_u.cdc_put_got += take;
                g_u.cdc_put_last_ms = k10d_uptime_ms_low();
                i += take;
                if (g_u.cdc_put_buf_pos >= (uint32_t)sizeof(g_cdc_put_chunk) ||
                    g_u.cdc_put_got >= g_u.cdc_put_total) {
                    if (!g_u.cdc_put_err && g_u.cdc_put_buf_pos > 0u) {
                        if (!k10d_sdfs_put_write(g_u.cdc_put_handle, g_cdc_put_chunk, g_u.cdc_put_buf_pos)) {
                            g_u.cdc_put_err = 1u;
                        }
                    }
                    g_u.cdc_put_buf_pos = 0u;
                }
            }
            if (g_u.cdc_put_got >= g_u.cdc_put_total) {
                uint32_t ptot = g_u.cdc_put_total;
                uint8_t  perr = g_u.cdc_put_err;
                uint8_t  ptgt = g_u.cdc_put_target;
                uint8_t *pstage = g_u.cdc_put_stage;
                char ppath[64];
                memcpy(ppath, g_u.cdc_put_path, sizeof(ppath));
                g_u.cdc_put_active = 0u;
                g_u.cdc_put_err = 0u;
                g_u.cdc_put_total = 0u;
                g_u.cdc_put_got = 0u;
                g_u.cdc_put_buf_pos = 0u;
                g_u.cdc_put_stage = NULL;
                g_u.cdc_put_target = 0u;

                char okm[128];
                int n = 0;
                if (pstage != NULL && ptgt == 1u) {
                    /* Direct ram:raw target (zero SD write! Supports both raw 12-bit Bayer & DNG/PEF) */
                    uint32_t raw_len = 0u;
                    uint8_t *raw_dst = k10d_prime_get_raw_buf_mut(&raw_len);
                    uint32_t strip_off = 0u, strip_len = 0u;
                    uint16_t wbr = 0u, wbb = 0u;
                    if (ptot >= 16u &&
                        ((pstage[0] == 'M' && pstage[1] == 'M' && pstage[2] == 0u && pstage[3] == 0x2au) ||
                         (pstage[0] == 'I' && pstage[1] == 'I' && pstage[2] == 0x2au && pstage[3] == 0u))) {
                        uint32_t hlen = (ptot < 131072u) ? ptot : 131072u;
                        (void)k10d_tiff_find_raw_strip(pstage, hlen, &strip_off, &strip_len);
                        k10d_exif_info_t ex;
                        k10d_tiff_parse_exif(pstage, (ptot < 4096u) ? ptot : 4096u, &ex);
                        wbr = ex.as_shot_wb_r;
                        wbb = ex.as_shot_wb_b;
                    }
                    if (raw_dst && raw_len >= 15492096u && strip_off + 15492096u <= ptot) {
                        memcpy(raw_dst, pstage + strip_off, 15492096u);
                        k10d_lab_set_as_shot_wb(wbr, wbb);
                        n = snprintf(okm, sizeof(okm), "OK: loaded %u B -> ram:raw (off=%u wb=%u/%u)\r\n",
                                     (unsigned)ptot, (unsigned)strip_off, (unsigned)wbr, (unsigned)wbb);
                    } else {
                        n = snprintf(okm, sizeof(okm), "ERR: ram:raw invalid size/strip\r\n");
                    }
                } else if (pstage != NULL && ptgt == 2u) {
                    /* Direct ram:k10 target (zero SD write! Loads K10F v3 straight into RAM) */
                    if (k10d_k10f_load_buf(pstage, ptot, "RAM.K10")) {
                        n = snprintf(okm, sizeof(okm), "OK: loaded %u B -> ram:k10\r\n", (unsigned)ptot);
                    } else {
                        n = snprintf(okm, sizeof(okm), "ERR: malformed K10F v3 -> ram:k10\r\n");
                    }
                } else if (pstage != NULL) {
                    /* Flush SDRAM-staged file to SD in large 256 KB contiguous bursts! */
                    uint32_t fh = 0u;
                    if (!k10d_sdfs_put_begin(ppath, &fh)) {
                        perr = 1u;
                    } else {
                        uint32_t off = 0u;
                        while (off < ptot) {
                            uint32_t ch = ptot - off;
                            if (ch > 262144u) ch = 262144u;
                            if (!k10d_sdfs_put_write(fh, pstage + off, ch)) {
                                perr = 1u;
                                break;
                            }
                            off += ch;
                        }
                        k10d_sdfs_put_end(fh);
                    }
                    n = (!perr)
                        ? snprintf(okm, sizeof(okm), "OK: wrote %u B -> %s\r\n", (unsigned)ptot, ppath)
                        : snprintf(okm, sizeof(okm), "ERR: write failed -> %s\r\n", ppath);
                } else {
                    if (g_u.cdc_put_open) {
                        k10d_sdfs_put_end(g_u.cdc_put_handle);
                        g_u.cdc_put_open = 0u;
                    }
                    n = (!perr)
                        ? snprintf(okm, sizeof(okm), "OK: wrote %u B -> %s\r\n", (unsigned)ptot, ppath)
                        : snprintf(okm, sizeof(okm), "ERR: write failed -> %s\r\n", ppath);
                }
                if (n > 0) k10d_usb_cdc_write(okm, (size_t)n);
                cdc_flush_tx();
            }
            continue;
        }
        char c = (char)pkt[i++];
        if (c == '\r' || c == '\n') {
            if (g_u.cdc_rx_pos > 0u) {
                g_u.cdc_rx_line[g_u.cdc_rx_pos] = '\0';
                g_u.cdc_rx_pos = 0;
                cdc_exec_line(L, g_u.cdc_rx_line);
            }
        } else if (g_u.cdc_rx_pos + 1u < sizeof(g_u.cdc_rx_line)) {
            g_u.cdc_rx_line[g_u.cdc_rx_pos++] = c;
        }
    }
}

/* ===== Public API ===== */

static void usb_apply_mode_internal(k10d_usb_mode_t mode)
{
    cdc_put_abort();
    usb_hdc_disconnect();
    g_u.mode = mode;
    g_u.cdc_rx_pos = 0;
    g_u.cdc_tx_len = 0;
    g_u.cdc_pending_mode_switch = 0;
    if (mode != K10D_USB_MODE_OFF) {
        usb_hdc_connect();
    }
}

void k10d_usb_init(k10d_usb_mode_t initial_mode)
{
    /* Take exclusive polled ownership of Fujitsu F_USB20HDC (0x68000000) from stock usb_hdc_ctrl:
     *   1. Disable HDC external INT pin (USB_CONF bit 2 = 0).
     *   2. Mask FR30 hardware ICR 0x00000460 = 0x1f (vector 48 = irq_index 0x1D, verified
     *      from stock 1.31 TBR 0x10003f3c -> 0x104912ce -> irq_dispatch_single(0x1D) and
     *      intc_init() DAT_00000460=0x18) so real silicon can NEVER take a level-triggered
     *      IRQ 48 storm when the software handler slot is unbound!
     *   3. Unbind stock IRQ 0x1D slot in the global IRQ table (0x8001de28 + 0x1D*4). */
    USB_REG32(USB_CONF) = USB_REG32(USB_CONF) & ~0x00000004u;
    *(volatile uint8_t *)(uintptr_t)0x00000460u = 0x1fu;
    *(volatile uint32_t *)(uintptr_t)(0x8001DE28u + 0x1Du * 4u) = 0u;

    memset(&g_u, 0, sizeof(g_u));
    /* Default CDC line coding: 115200 8N1 */
    g_u.cdc_line_coding[0] = 0x00;
    g_u.cdc_line_coding[1] = 0xC2;
    g_u.cdc_line_coding[2] = 0x01;
    g_u.cdc_line_coding[3] = 0x00;
    g_u.cdc_line_coding[4] = 0x00; /* 1 stop bit */
    g_u.cdc_line_coding[5] = 0x00; /* No parity */
    g_u.cdc_line_coding[6] = 0x08; /* 8 data bits */
    usb_apply_mode_internal(initial_mode);
}

void k10d_usb_set_mode(k10d_usb_mode_t mode)
{
    if (usb_on_owner_task()) {
        usb_apply_mode_internal(mode);
        return;
    }
    /* Cross-task request (e.g. UI menu or power-off): hand off to USB owner task
     * so ONLY g_usb_tid ever writes F_USB20HDC MMIO (0x68000000). */
    g_usb_ext_mode_req = (uint8_t)((unsigned)mode + 1u);
    if (k10d_rtos_dispatch_legal()) {
        for (uint32_t ms = 0u; ms < 200u && g_usb_ext_mode_req != 0u; ms += 2u) {
            check_kernel_call_success_10459fea(2u);
        }
    }
}

int k10d_usb_get_tid(void)
{
    return (int)g_usb_tid;
}

uint32_t k10d_usb_get_heartbeat_ms(void)
{
    return g_usb_heartbeat_ms;
}

uint32_t k10d_usb_get_stack_used(int *watermark_ok)
{
    if (watermark_ok) {
        *watermark_ok = (g_usb_stack_base && *g_usb_stack_base == 0x5aa55aa5u) ? 1 : 0;
    }
    if (!g_usb_stack_base) return 0u;
    const uint32_t words = K10D_USB_STACK_BYTES >> 2;
    uint32_t first_used = words;
    for (uint32_t i = 0u; i < words; i++) {
        if (g_usb_stack_base[i] != 0x5aa55aa5u) {
            first_used = i;
            break;
        }
    }
    return (words - first_used) << 2;
}

static void k10d_usb_task_entry(uint32_t exinf)
{
    (void)exinf;
    k10d_usb_init(g_usb_initial_mode);
    for (;;) {
        check_kernel_call_success_10459fea(5u);
        k10d_usb_poll(NULL);
    }
}

void k10d_usb_start_task(k10d_usb_mode_t initial_mode)
{
    if (g_usb_tid > 0) return;
    g_usb_initial_mode = initial_mode;
    memset(&g_rpc, 0, sizeof(g_rpc));

    uint32_t *stk = (uint32_t *)heap_alloc((void *)(uintptr_t)K10D_USB_STACK_BYTES);
    if (!stk) return;
    for (uint32_t i = 0u; i < (K10D_USB_STACK_BYTES >> 2); i++) {
        stk[i] = 0x5aa55aa5u;
    }
    g_usb_stack_base = stk;

    struct {
        uint32_t attr;
        uint32_t exinf;
        uint32_t task_fn;
        uint32_t prio_hi16;
        uint32_t stksz;
        uint32_t stk;
    } tcb;

    tcb.attr      = 0u;
    tcb.exinf     = 0u;
    tcb.task_fn   = (uint32_t)(uintptr_t)k10d_usb_task_entry;
    tcb.prio_hi16 = 19u << 16; /* Matches stock usb_device_task (0x13): below CPUCOM (7/8), strictly above UI (24) so a wedged UI can never starve USB */
    tcb.stksz     = K10D_USB_STACK_BYTES;
    tcb.stk       = (uint32_t)(uintptr_t)stk;

    int tid = __trap_allocate_kernel_task_slot_1000dac0(&tcb.attr);
    if (tid > 0) {
        g_usb_tid = tid;
        __trap_check_task_state_transition((int)(short)tid, 0u);
    }
}

k10d_usb_mode_t k10d_usb_get_mode(void)
{
    return g_u.mode;
}

int k10d_usb_is_configured(void)
{
    if (g_u.mode == K10D_USB_MODE_OFF) return 0;
    /* Real Fujitsu F_USB20HDC silicon auto-handles SET_ADDRESS (0x05) and SET_CONFIGURATION
     * (0x09) in hardware without raising SETUP_INT (verified from stock usb_device_mgr.c @
     * 0x104b1fec). Report configured strictly from observed post-configuration class requests
     * or EP2 Bulk OUT traffic (no unverified +0xf0 readback, since stock never reads +0xf0). */
    return (g_u.configured != 0u) ? 1 : 0;
}

void k10d_usb_get_stats(uint32_t *rx_pkts, uint32_t *tx_pkts,
                        uint32_t *msc_reads, uint32_t *msc_writes,
                        uint32_t *cdc_cmds)
{
    if (rx_pkts)    *rx_pkts    = g_u.rx_pkts;
    if (tx_pkts)    *tx_pkts    = g_u.tx_pkts;
    if (msc_reads)  *msc_reads  = g_u.msc_reads;
    if (msc_writes) *msc_writes = g_u.msc_writes;
    if (cdc_cmds)   *cdc_cmds   = g_u.cdc_cmds;
}

/* Task-context-only poller (invoked exclusively from k10d_usb_task_entry).
 * Do NOT call from a USB ISR or from the UI task; usb_wait_in_ready still guards dly_tsk defensively. */
void k10d_usb_poll(void *lua_state)
{
    g_usb_heartbeat_ms = k10d_uptime_ms_low();
    /* Apply any cross-task mode-switch request first (even while currently OFF!) */
    uint8_t ext_req = g_usb_ext_mode_req;
    if (ext_req != 0u) {
        g_usb_ext_mode_req = 0u;
        usb_apply_mode_internal((k10d_usb_mode_t)(ext_req - 1u));
    }

    usb_reap_abandoned_rpc();
    k10d_ui_supervisor_tick();

    if (g_u.mode == K10D_USB_MODE_OFF) return;

    /* Real-silicon USB cable unplug detection (GPIO 0x50000107 bit 7: 0=VBUS +5V present, 1=unplugged).
     * Unplugging USB never generates a Bus Reset IRQ on F_USB20HDC, which previously left
     * g_u.configured == 1 forever and permanently suppressed Stage-2 Auto-Power-Off after unplugging!
     * Guard with vbus_ever_seen so QEMU (where GPIO107 defaults to 0x80 without VBUS) is unaffected. */
    if (((*(const volatile uint8_t *)(uintptr_t)0x50000107U) & 0x80U) == 0U) {
        g_u.vbus_ever_seen = 1u;
        g_u.vbus_lost_ticks = 0u;
    } else if (g_u.vbus_ever_seen) {
        if (g_u.vbus_lost_ticks < 20u) {
            g_u.vbus_lost_ticks++;
        }
        if (g_u.vbus_lost_ticks >= 20u &&
            (g_u.configured || g_u.cdc_fb_active || g_u.cdc_put_active)) {
            g_u.configured = 0u;
            g_u.dev_addr = 0u;
            g_u.ep0_expect_out = 0u;
            g_u.ep1_tx_pending = 0u;
            g_u.cdc_tx_aborted = 0u;
            g_u.msc_stage = MSC_STAGE_CBW;
            g_u.cdc_fb_active = 0u;
            g_u.cdc_fb_total = 0u;
            g_u.cdc_fb_got = 0u;
            cdc_put_abort();
        }
    }

    /* Auto-abort a stalled !fb or !put upload if USB cable was yanked mid-transfer (10s timeout) */
    if (g_u.cdc_fb_active) {
        uint32_t now = k10d_uptime_ms_low();
        if ((uint32_t)(now - g_u.cdc_fb_last_ms) > 10000u) {
            g_u.cdc_fb_active = 0u;
            g_u.cdc_fb_total = 0u;
            g_u.cdc_fb_got = 0u;
        }
    }
    if (g_u.cdc_put_active) {
        uint32_t now = k10d_uptime_ms_low();
        if ((uint32_t)(now - g_u.cdc_put_last_ms) > 10000u) {
            cdc_put_abort();
        }
    }

    lua_State *L = (lua_State *)lua_state;

    /* Process up to 16 pending USB events per tick for snappy MSC/REPL throughput */
    for (int iter = 0; iter < 16; iter++) {
        uint32_t ints = USB_REG32(USB_INTS);
        int did_work = 0;

        /* 1. Bus Reset (INTS bit 28, W0C: clear ONLY bit 28 via 0xEF000000) */
        if (ints & 0x10000000u) {
            USB_REG32(USB_INTS) = 0xEF000000u;
            uint8_t sp = ((ints & 0x00030000u) == 0x00010000u) ? 1u : 2u;
            usb_apply_epbuf(sp);
            usb_reset_endpoints((ints & 0x08000000u) == 0u);
            cdc_put_abort();
            g_u.configured = 0;
            g_u.dev_addr = 0;
            g_u.ep0_expect_out = 0;
            g_u.ep1_tx_pending = 0;
            g_u.cdc_tx_aborted = 0;
            g_u.msc_stage = MSC_STAGE_CBW;
            did_work = 1;
        }

        /* 2. SETUP packet arrived on EP0 (INTS bit 27, or EP0 OUT PIO_IRQ+OUT_RDY when !expect_out) */
        uint32_t ep0_st_pre = USB_REG32(USB_EP0_STAT);
        if ((ints & 0x08000000u) ||
            (!g_u.ep0_expect_out && ((ep0_st_pre & 0x00020010u) == 0x00020010u))) {
            if (ints & 0x08000000u) {
                USB_REG32(USB_INTS) = 0xF7000000u; /* W0C: clear ONLY bit 27 */
            }
            uint32_t ep0_st = USB_REG32(USB_EP0_STAT);
            if (ep0_st & USB_EP0_STAT_OUT_RDY) {
                uint8_t setup[8];
                uint32_t n = USB_REG32(USB_EP0_CMD) & 0x7Fu;
                if (n > 8u) n = 8u;
                memset(setup, 0, sizeof(setup));
                USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK & ~0x00020000u;
                usb_fifo_read(USB_EP0_OUT_FIFO, setup, n);
                USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK | USB_EP0_STAT_OUT_RDY; /* release EP0 OUT */
                usb_handle_setup(setup);
            }
            did_work = 1;
        }

        /* 3. EP0 OUT data stage (e.g. CDC SET_LINE_CODING 7B) */
        uint32_t ep0_st = USB_REG32(USB_EP0_STAT);
        if ((ep0_st & USB_EP0_STAT_OUT_RDY) && g_u.ep0_expect_out) {
            uint8_t buf[64];
            uint32_t n = USB_REG32(USB_EP0_CMD) & 0x7Fu;
            if (n > sizeof(buf)) n = sizeof(buf);
            USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK & ~0x00020000u;
            usb_fifo_read(USB_EP0_OUT_FIFO, buf, n);
            USB_REG32(USB_EP0_STAT) = USB_EP0_STAT_SETMASK | USB_EP0_STAT_OUT_RDY;
            if (g_u.ep0_out_req == 0x20u && n >= 7u) {
                memcpy(g_u.cdc_line_coding, buf, 7u);
            }
            g_u.ep0_expect_out = 0;
            usb_ep0_send(NULL, 0u, 0u); /* Status Stage ZLP */
            did_work = 1;
        }

        /* 4. EP2 Bulk OUT packet (host -> device: MSC CBW/DATA or CDC REPL input) */
        uint32_t ep2_st = USB_REG32(USB_EP2_STAT);
        if (ep2_st & USB_EP2_STAT_OUT_RDY) {
            uint8_t pkt[512];
            uint32_t n = USB_REG32(USB_EP2_CMD) & 0x7FFu;
            if (n > sizeof(pkt)) n = sizeof(pkt);
            /* Real F_USB20HDC silicon W0C clear of EP2 PIO_IRQ (bit 16) before FIFO read */
            USB_REG32(USB_EP2_STAT) = USB_EP2_STAT_SETMASK & ~0x00010000u;
            usb_fifo_read(USB_EP2_OUT_FIFO, pkt, n);
            USB_REG32(USB_EP2_STAT) = USB_EP2_STAT_SETMASK | USB_EP2_STAT_OUT_RDY; /* release EP2 OUT */
            g_u.configured = 1u;
            g_u.rx_pkts++;
            if (g_u.mode == K10D_USB_MODE_MSC) {
                msc_handle_bulk_out(pkt, n);
            } else if (g_u.mode == K10D_USB_MODE_CDC) {
                cdc_handle_bulk_out(L, pkt, n);
            }
            did_work = 1;
        }

        if (g_u.cdc_pending_mode_switch) {
            k10d_usb_mode_t nxt = g_u.cdc_next_mode;
            g_u.cdc_pending_mode_switch = 0;
            usb_apply_mode_internal(nxt);
            break;
        }

        if (!did_work) break;
    }
}
