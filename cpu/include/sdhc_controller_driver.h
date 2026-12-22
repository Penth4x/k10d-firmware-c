#ifndef K10D_SDHC_CONTROLLER_DRIVER_H
#define K10D_SDHC_CONTROLLER_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"
#include "sdhc_regs.h"
#include "sd_activity_led_driver.h"
#include "sd_ocr_reg.h"
#include "sd_cid_reg.h"
#include "sd_scr_reg.h"
#include "sd_csd_reg.h"

/* SdhcSlotInitCfg (0x24 bytes): slot configuration passed to sdhc_ctrl_configure */
typedef struct SdhcSlotInitCfg {
    uint32_t     clock_div;    /* +0x00: 0xc15c */
    uint32_t     clock_khz;    /* +0x04: 66000 */
    uint16_t     flag_a;       /* +0x08: 1 */
    uint16_t     flag_b;       /* +0x0a: 1 */
    uint8_t      mode_a;       /* +0x0c: 1 */
    uint8_t      mode_b;       /* +0x0d: 1 (DMA enable) */
    uint8_t      _pad_0e[2];
    void        *gpio_pin;     /* +0x10: GpioPinDriver * */
    uint32_t     bus_reg;      /* +0x14: bus register service */
    ServiceBase *dma_helper_a; /* +0x18 */
    ServiceBase *dma_helper_b; /* +0x1c */
    void        *slot_lock;    /* +0x20: SdhcRegs * */
} SdhcSlotInitCfg;

_Static_assert(sizeof(SdhcSlotInitCfg) == 0x24, "SdhcSlotInitCfg size");
_Static_assert(offsetof(SdhcSlotInitCfg, flag_a)       == 0x08, "SdhcSlotInitCfg.flag_a");
_Static_assert(offsetof(SdhcSlotInitCfg, mode_a)       == 0x0c, "SdhcSlotInitCfg.mode_a");
_Static_assert(offsetof(SdhcSlotInitCfg, mode_b)       == 0x0d, "SdhcSlotInitCfg.mode_b");
_Static_assert(offsetof(SdhcSlotInitCfg, gpio_pin)     == 0x10, "SdhcSlotInitCfg.gpio_pin");
_Static_assert(offsetof(SdhcSlotInitCfg, dma_helper_a) == 0x18, "SdhcSlotInitCfg.dma_helper_a");
_Static_assert(offsetof(SdhcSlotInitCfg, slot_lock)    == 0x20, "SdhcSlotInitCfg.slot_lock");

/* SdhcControllerDriver (cls_105a1a84, 0x3cc bytes): SD/MMC Host Controller Driver */
typedef struct SdhcControllerDriver {
    IrqSourceDriverBase base;            /* +0x00..+0x0f: vtables 0x105a1a84 / 0x105a1b04 */
    uint32_t            bus_id;          /* +0x10: cls_105a1798 base bus_id */
    uint32_t            capacity_blocks; /* +0x14: cls_105a1798 base block capacity */
    uint16_t            base_flag_18;    /* +0x18 */
    uint16_t            base_flag_1a;    /* +0x1a */
    uint32_t            init_steps[24][2]; /* +0x1c..+0xdb: 24x 8B ROM init-step pmfs */
    uint8_t             abort_flag;      /* +0xdc: set on card-remove IRQ (0x80) */
    uint8_t             card_initialized;/* +0xdd */
    uint8_t             field_0xde;      /* +0xde: init 1 */
    uint8_t             _pad_df;
    uint16_t            card_rca;        /* +0xe0 */
    uint8_t             _pad_e2[2];
    uint32_t            clock_div;       /* +0xe4 */
    uint32_t            clock_khz;       /* +0xe8 */
    uint32_t            bus_clock_khz;   /* +0xec */
    uint8_t             dma_enable;      /* +0xf0: init 1 */
    uint8_t             _pad_f1;
    uint16_t            cfg_flag_a;      /* +0xf2 */
    uint16_t            cfg_flag_b;      /* +0xf4 */
    uint8_t             field_0xf6;      /* +0xf6 */
    uint8_t             cfg_mode_a;      /* +0xf7 */
    uint8_t             high_speed_mode; /* +0xf8 */
    uint8_t             _pad_f9[3];
    uint32_t            bounce_buf;      /* +0xfc: 512B heap_alloc_2 buffer */
    uint16_t            irq_signal_mask; /* +0x100 */
    uint8_t             _pad_102[2];
    uint32_t            timeout_ms;      /* +0x104 */
    GpioPinDriver      *gpio_pin;        /* +0x108 */
    uint32_t            bus_reg;         /* +0x10c */
    SdhcRegs           *regs;            /* +0x110 */
    ServiceBase        *dma_helper_a;    /* +0x114 */
    ServiceBase        *dma_helper_b;    /* +0x118 */
    ServiceBase        *active_dma;      /* +0x11c */
    uint32_t            last_error;      /* +0x120 */
    SdActivityLedDriver activity_led;    /* +0x124..+0x137 */
    uint8_t             cmd_state_pairs[17][2]; /* +0x138..+0x159 */
    uint8_t             field_0x15a;     /* +0x15a */
    uint8_t             _pad_15b;
    uint32_t            field_0x15c;     /* +0x15c */
    uint8_t             card_type;       /* +0x160: init 1 */
    SdOcrReg            ocr;             /* +0x161..+0x164 */
    SdCidReg            cid;             /* +0x165..+0x174 */
    SdScrReg            scr;             /* +0x175..+0x17c */
    SdCsdReg            csd;             /* +0x17d..+0x18c */
    uint8_t             _pad_18d[3];
    uint32_t            sd_spec_obj;     /* +0x190 */
    uint8_t             mmc_cid_buf[16]; /* +0x194..+0x1a3 */
    uint8_t             mmc_csd_buf[16]; /* +0x1a4..+0x1b3 */
    uint8_t             sd_status_buf[512]; /* +0x1b4..+0x3b3 */
    uint32_t            resp_r0;         /* +0x3b4 */
    uint32_t            resp_r1;         /* +0x3b8 */
    uint32_t            resp_r2;         /* +0x3bc */
    uint32_t            resp_r3;         /* +0x3c0 */
    uint32_t            card_block_count;/* +0x3c4 */
    uint32_t            card_status;     /* +0x3c8 */
} SdhcControllerDriver;

_Static_assert(sizeof(SdhcControllerDriver) == 0x3cc, "SdhcControllerDriver size");
_Static_assert(offsetof(SdhcControllerDriver, bus_id)           == 0x010, "bus_id");
_Static_assert(offsetof(SdhcControllerDriver, init_steps)       == 0x01c, "init_steps");
_Static_assert(offsetof(SdhcControllerDriver, abort_flag)       == 0x0dc, "abort_flag");
_Static_assert(offsetof(SdhcControllerDriver, card_rca)         == 0x0e0, "card_rca");
_Static_assert(offsetof(SdhcControllerDriver, dma_enable)       == 0x0f0, "dma_enable");
_Static_assert(offsetof(SdhcControllerDriver, bounce_buf)       == 0x0fc, "bounce_buf");
_Static_assert(offsetof(SdhcControllerDriver, irq_signal_mask)  == 0x100, "irq_signal_mask");
_Static_assert(offsetof(SdhcControllerDriver, gpio_pin)         == 0x108, "gpio_pin");
_Static_assert(offsetof(SdhcControllerDriver, regs)             == 0x110, "regs");
_Static_assert(offsetof(SdhcControllerDriver, active_dma)       == 0x11c, "active_dma");
_Static_assert(offsetof(SdhcControllerDriver, activity_led)     == 0x124, "activity_led");
_Static_assert(offsetof(SdhcControllerDriver, cmd_state_pairs)  == 0x138, "cmd_state_pairs");
_Static_assert(offsetof(SdhcControllerDriver, field_0x15a)      == 0x15a, "field_0x15a");
_Static_assert(offsetof(SdhcControllerDriver, card_type)        == 0x160, "card_type");
_Static_assert(offsetof(SdhcControllerDriver, ocr)              == 0x161, "ocr");
_Static_assert(offsetof(SdhcControllerDriver, cid)              == 0x165, "cid");
_Static_assert(offsetof(SdhcControllerDriver, scr)              == 0x175, "scr");
_Static_assert(offsetof(SdhcControllerDriver, csd)              == 0x17d, "csd");
_Static_assert(offsetof(SdhcControllerDriver, sd_spec_obj)      == 0x190, "sd_spec_obj");
_Static_assert(offsetof(SdhcControllerDriver, mmc_cid_buf)      == 0x194, "mmc_cid_buf");
_Static_assert(offsetof(SdhcControllerDriver, mmc_csd_buf)      == 0x1a4, "mmc_csd_buf");
_Static_assert(offsetof(SdhcControllerDriver, sd_status_buf)    == 0x1b4, "sd_status_buf");
_Static_assert(offsetof(SdhcControllerDriver, resp_r0)          == 0x3b4, "resp_r0");
_Static_assert(offsetof(SdhcControllerDriver, card_status)      == 0x3c8, "card_status");

SdhcControllerDriver *sdhc_ctrl_new(SdhcControllerDriver *self, uint32_t bus_id); /* 0x10447436 */
void sdhc_ctrl_delete(SdhcControllerDriver *self, uint32_t flags); /* 0x1044779e */
uint32_t sdhc_ctrl_configure(SdhcControllerDriver *self, const SdhcSlotInitCfg *cfg); /* 0x10447860 */
void sdhc_ctrl_init_media(SdhcControllerDriver *self); /* 0x104478de */
void sdhc_ctrl_free_bounce_buf(SdhcControllerDriver *self); /* 0x1044795a */
uint32_t sdhc_ctrl_irq_handler(SdhcControllerDriver *self); /* 0x1044796c */
void sdhc_ctrl_set_power(SdhcControllerDriver *self, int enable); /* 0x104479cc */
int sdhc_ctrl_write_blocks(SdhcControllerDriver *self, int lba, int count, uint32_t buf_addr); /* 0x104479fc */
int sdhc_ctrl_read_blocks(SdhcControllerDriver *self, int lba, uint32_t count, uint32_t buf_addr); /* 0x10447ac4 */
uint32_t sdhc_ctrl_vslot_ret_one(void); /* 0x10447b5c */
void sdhc_ctrl_check_card_inserted(SdhcControllerDriver *self); /* 0x10447b60 */
void sdhc_ctrl_check_write_protect(SdhcControllerDriver *self); /* 0x10447b9e */
void sdhc_ctrl_set_card_irq_enable(SdhcControllerDriver *self, int enable); /* 0x10447bdc */
uint32_t sdhc_ctrl_get_last_error(int param_1); /* 0x10447c2e */
uint32_t sdhc_ctrl_get_sector_size(void); /* 0x10447c36 */
uint32_t sdhc_ctrl_get_max_xfer_blocks(void); /* 0x10447c3c */
void sdhc_ctrl_clear_card_regs(uint8_t *param_1); /* 0x10447c42 */
int sdhc_ctrl_cmd_xfer_seq(void *param_1,int param_2,uint8_t *param_3,uint8_t *param_4); /* 0x10447c98 */
void sdhc_ctrl_toggle_power_199x(void *param_1); /* 0x10447db4 */
uint32_t sdhc_ctrl_send_cmd24_write_single(void *param_1,uint32_t param_2); /* 0x1044834e */
uint32_t sdhc_ctrl_send_cmd25_write_multi(void *param_1,uint32_t param_2,int param_3); /* 0x10448392 */
uint32_t sdhc_ctrl_init_card_hw(void *param_1); /* 0x10448406 */
bool sdhc_ctrl_send_cmd2_all_cid(void *param_1,uint32_t param_2); /* 0x1044863e */
uint32_t sdhc_ctrl_send_cmd7_select(void *param_1,int param_2); /* 0x1044866e */
uint32_t sdhc_ctrl_send_cmd6_switch(void *param_1,uint32_t param_2); /* 0x10448680 */
uint32_t sdhc_ctrl_read_512b_block(int param_1,uint32_t *param_2); /* 0x104486ba */
uint32_t sdhc_ctrl_read_block_retry(int param_1,uint32_t *param_2,uint32_t param_3); /* 0x10448732 */
uint32_t sdhc_ctrl_xfer_32b_pio(void *param_1,uint32_t *param_2); /* 0x104487d0 */
uint32_t sdhc_ctrl_send_cmd23_set_blk_cnt(void *param_1,uint32_t param_2); /* 0x1044886a */
uint32_t sdhc_ctrl_poll_cmd_dat_ready(void *param_1); /* 0x10448880 */
uint32_t sdhc_ctrl_poll_event_timeout(void *param_1,uint32_t param_2,int param_3); /* 0x10448ae8 */
uint32_t sdhc_ctrl_handle_cmd_error(void *param_1); /* 0x10448b44 */
uint32_t sdhc_ctrl_recover_xfer_error(void *param_1); /* 0x10448bfc */
uint32_t sdhc_ctrl_read_single_dispatch(int param_1,uint32_t param_2,uint32_t param_3); /* 0x10448cd4 */
int sdhc_ctrl_read_single_pio(void *param_1,int param_2,uint32_t param_3); /* 0x10448d0a */
int sdhc_ctrl_read_single_dma(void *param_1,int param_2,uint32_t param_3); /* 0x10448d7a */
int sdhc_ctrl_read_multi_dispatch(void *param_1,int param_2,uint32_t param_3,uint32_t param_4); /* 0x10448ddc */
int sdhc_ctrl_read_multi_pio_loop(void *param_1,int param_2,uint32_t param_3,int param_4,int param_5); /* 0x10448e8a */
int sdhc_ctrl_read_multi_dma_loop(void *param_1,int param_2,uint32_t param_3,uint32_t param_4,int param_5); /* 0x10448f52 */
int sdhc_ctrl_read_multi_pio(void *param_1,int param_2,uint32_t param_3,int param_4); /* 0x10449004 */
int sdhc_ctrl_read_multi_dma(void *param_1,int param_2,uint32_t param_3,uint32_t param_4); /* 0x104490c2 */
uint32_t sdhc_ctrl_read_dma_chunk(void *param_1,uint32_t param_2); /* 0x1044916e */
uint32_t sdhc_ctrl_dma_write_chunk(void *param_1,uint32_t param_2,uint32_t param_3); /* 0x10449252 */
uint32_t sdhc_ctrl_write_pio_buffer(void *param_1,uint32_t *param_2,uint32_t param_3); /* 0x10449298 */
uint32_t sdhc_ctrl_write_tail_two_phase(void *param_1,int param_2,int param_3,uint32_t param_4); /* 0x10449340 */
int sdhc_ctrl_write_single_dispatch(void *param_1,uint32_t param_2,uint32_t param_3); /* 0x1044938a */
int sdhc_ctrl_write_single_pio(void *param_1,int param_2,uint32_t param_3); /* 0x104493ec */
int sdhc_ctrl_write_single_dma(void *param_1,int param_2,uint32_t param_3); /* 0x10449462 */
int sdhc_ctrl_write_multi_dispatch(void *param_1,int param_2,uint32_t param_3,uint32_t param_4); /* 0x104494dc */
int sdhc_ctrl_write_multi_pio_loop(void *param_1,int param_2,uint32_t param_3,int param_4,int param_5); /* 0x1044958a */
int sdhc_ctrl_write_multi_dma_loop(void *param_1,int param_2,uint32_t param_3,uint32_t param_4,int param_5); /* 0x10449658 */
int sdhc_ctrl_write_multi_pio(void *param_1,int param_2,uint32_t param_3,int param_4); /* 0x10449710 */
int sdhc_ctrl_write_multi_dma(void *param_1,int param_2,uint32_t param_3,uint32_t param_4); /* 0x104497da */
uint32_t sdhc_ctrl_write_dma_chunk(void *param_1,uint32_t param_2); /* 0x10449890 */
int sdhc_ctrl_run_sd_init_path(int param_1); /* 0x1044a516 */
bool sdhc_ctrl_poll_cmd1_mmc_ready(void *param_1); /* 0x1044a574 */
uint32_t sdhc_ctrl_parse_mmc_cid(void *param_1); /* 0x1044a5ec */
bool sdhc_ctrl_set_mmc_rca(void *param_1); /* 0x1044a60e */
uint32_t sdhc_ctrl_parse_mmc_csd(void *param_1); /* 0x1044a638 */
int sdhc_ctrl_run_mmc_init_path(int param_1); /* 0x1044a65e */
uint32_t sdhc_ctrl_validate_csd(int param_1); /* 0x1044a6cc */
uint32_t sdhc_ctrl_select_and_set_bus(void *param_1); /* 0x1044a72c */
bool sdhc_ctrl_init_bus_width(void *param_1); /* 0x1044a788 */
uint32_t sdhc_ctrl_populate_capacity(void *param_1); /* 0x1044a7bc */
uint32_t sdhc_ctrl_noop_step_ret_one(uint32_t param_x0); /* 0x1044a7ee */
uint32_t sdhc_ctrl_check_card_lock_state(void *param_1); /* 0x1044a7f2 */
bool sdhc_ctrl_set_blklen_512(void *param_1); /* 0x1044a84a */
uint32_t sdhc_ctrl_apply_speed_and_clk(void *param_1); /* 0x1044a87e */
uint32_t sdhc_ctrl_wait_tran_state(void *param_1); /* 0x1044a8ae */
void sdhc_ctrl_compute_timeout_ms(void *param_1,int param_2,int param_3); /* 0x1044a8f6 */
void sdhc_slot_init_cfg_new(SdhcSlotInitCfg *self); /* 0x1044a940 */
void sdhc_slot_init_cfg_delete(SdhcSlotInitCfg *self, uint32_t flags); /* 0x1044a988 */
uint32_t sdhc_aux_singleton_get(void); /* 0x1044b676 */
void sdhc_aux_singleton_new(int param_1); /* 0x1044b6a8 */
void sdhc_aux_singleton_delete(int param_1,uint32_t param_2); /* 0x1044b6bc */
uint8_t sdhc_pstr_len(uint8_t *param_1); /* 0x1044bf22 */
int sdhc_pstr_data_ptr(int param_1); /* 0x1044bf26 */
void sdhc_pstr_clear(uint8_t *param_1); /* 0x1044bf2a */
uint32_t sdhc_pstr_build_concat_pkt(uint8_t *param_1,int param_2,uint8_t *param_3,uint8_t *param_4); /* 0x1044bf30 */
uint32_t sdhc_pstr_noop_ret_arg(uint32_t param_1); /* 0x1044bfc0 */
uint8_t sdhc_pstr_pkt_total_len(int param_1); /* 0x1044bfc2 */
uint32_t sdhc_state_check_transition(int *param_1,uint32_t param_2); /* 0x1044bfc8 */
void sdhc_state_set(uint32_t *param_1,uint32_t param_2); /* 0x1044c036 */
uint32_t sdhc_state_get(uint32_t *param_1); /* 0x1044c03a */
void sdhc_state_apply_cmd(uint32_t *param_1,int param_2); /* 0x1044c03e */

#endif /* K10D_SDHC_CONTROLLER_DRIVER_H */
