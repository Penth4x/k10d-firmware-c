/* ---------------------------------------------------------------------------
 * sdhc_cmd_transfer.c — SdhcCmdTransfer (flat C module, 17 functions)
 * 0x10447ea4..0x104482da (Target #94 Phase B typed consolidation).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_csd_reg.h"
#include "sd_card_csd_base.h"
#include "sd_cid_reg.h"
#include "reload_timer_channel.h"
#include "sdhc_regs.h"
#include "sdhc_core_io.h"
#include "sdhc_cmd_transfer.h"
#include "sdhc_controller_driver.h"
#include "sdhc_init_xfer.h"
#include "sd_ocr_reg.h"

#define SD_CARD_STATUS_ERR_MASK 0xfdf90008U

static inline ReloadTimerChannel *sdhc_host_timer(void *host)
{
    return *(ReloadTimerChannel **)((uint8_t *)host + 0x10c);
}

static inline SdhcRegs *sdhc_host_regs(void *host)
{
    return *(SdhcRegs **)((uint8_t *)host + 0x110);
}

static inline uint8_t sdhc_host_dma_enabled(void *host)
{
    return *((uint8_t *)host + 0x160);
}

static inline uint32_t sdhc_host_resp0(void *host)
{
    return *(uint32_t *)((uint8_t *)host + 0x3b4);
}

static inline uint32_t sdhc_host_is_mmc(void *host)
{
    return *(uint32_t *)((uint8_t *)host + 0x3c4);
}

static inline uint32_t sdhc_host_card_status(void *host)
{
    return *(uint32_t *)((uint8_t *)host + 0x3c8);
}

static inline void sdhc_host_set_card_status(void *host, uint32_t status)
{
    *(uint32_t *)((uint8_t *)host + 0x3c8) = status;
}

static inline uint32_t timer_vcall_get_max_ms(ReloadTimerChannel *tmr, uint32_t ms)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)tmr->base.base.base.vtable;
    return (uint32_t)vt[13].fn((uint32_t)(uintptr_t)tmr + (uint32_t)(int32_t)vt[13].adj, ms);
}

static inline void timer_vcall_delay_us(ReloadTimerChannel *tmr, uint32_t us)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)tmr->base.base.base.vtable;
    vt[6].fn((uint32_t)(uintptr_t)tmr + (uint32_t)(int32_t)vt[6].adj, us);
}

static inline void timer_vcall_delay_ms(ReloadTimerChannel *tmr, uint32_t ms)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)tmr->base.base.base.vtable;
    vt[7].fn((uint32_t)(uintptr_t)tmr + (uint32_t)(int32_t)vt[7].adj, ms);
}

/* @k10d write_buffer_via_virtual_io @ 0x10447ea4
 * name: verified (SDHC chunked millisecond busy-wait via ReloadTimerChannel at host+0x10c)
 * unit: hardware
 * @end */
void sdhc_delay_ms(void *host, uint32_t ms)
{
    uint32_t max_ms = timer_vcall_get_max_ms(sdhc_host_timer(host), ms);
    uint32_t chunk;

    for (; ms != 0U; ms -= chunk) {
        chunk = sd_clamp_u32_max((uint32_t)ms, (uint32_t)max_ms);
        timer_vcall_delay_ms(sdhc_host_timer(host), chunk & 0xffffU);
    }
}

/* @k10d invoke_virtual_method_with_100 @ 0x10447efe
 * name: verified (SDHC 100us busy-wait via ReloadTimerChannel at host+0x10c)
 * unit: hardware
 * @end */
void sdhc_delay_100us(void *host)
{
    timer_vcall_delay_us(sdhc_host_timer(host), 100U);
}

/* @k10d layout_pump @ 0x10447f1e
 * name: verified (SDHC 10us busy-wait via ReloadTimerChannel at host+0x10c)
 * unit: hardware
 * @end */
void sdhc_delay_10us(void *host)
{
    timer_vcall_delay_us(sdhc_host_timer(host), 10U);
}

/* @k10d sdhc_send_command @ 0x10447f3e
 * name: verified (issue SDHCI command, wait CMD_COMPLETE, latch response, check errors)
 * unit: hardware
 * @end */
uint32_t sdhc_send_command(void *host, uint32_t cmd, uint32_t arg, uint32_t xfer_mode)
{
    uint32_t ok = 0U;

    if (sdhc_is_cmd_allowed(host, cmd) != 0U) {
        sdhc_write_argument(sdhc_host_regs(host), arg);
        sdhc_write_transfer_mode(sdhc_host_regs(host), (uint16_t)xfer_mode);
        sdhc_write_command(sdhc_host_regs(host), (uint16_t)cmd);
        if (sdhc_wait_int_status(host, 1U, 1) != 0U) {
            if (sdhc_command_response_bits(sdhc_host_regs(host)) != 0U) {
                sdhc_latch_response(host);
                sdhc_host_set_card_status(host, sdhc_host_resp0(host));
            }
            if (sdhc_error_interrupt_pending(sdhc_host_regs(host))) {
                sdhc_ctrl_handle_cmd_error(host);
                ok = 0U;
            } else {
                ok = 1U;
            }
        }
    }
    return ok;
}

/* @k10d check_sd_command_allowed @ 0x10447fee
 * name: verified (check SDHCI CMD/DAT inhibit lines before issuing command)
 * unit: hardware
 * @end */
uint32_t sdhc_is_cmd_allowed(void *host, uint32_t cmd)
{
    uint32_t allowed = 0U;

    if (sdhc_is_cmd_ready(sdhc_host_regs(host))) {
        if (((cmd & 3U) == 0U) || ((cmd & 0xc0U) != 0U)) {
            allowed = 1U;
        } else {
            allowed = (uint32_t)sdhc_is_dat_ready(sdhc_host_regs(host));
        }
    }
    return allowed;
}

/* @k10d sdhc_send_cmd0 @ 0x10448034
 * name: verified (SD CMD0 GO_IDLE_STATE)
 * unit: hardware
 * @end */
void sdhc_send_cmd0(void *host)
{
    (void)sdhc_send_command(host, 0U, 0U, 0U);
}

/* @k10d sdhc_send_command_209 @ 0x10448042
 * name: verified (SD CMD2 ALL_SEND_CID, 0x0209; copies 16B CID to host+0x165 SD / +0x194 MMC)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd2_all_send_cid(void *host)
{
    uint32_t ok = 0U;

    if (sdhc_send_command(host, 0x0209U, 0U, 0U) != 0U) {
        void *dst;
        if (sdhc_host_is_mmc(host) == 0U) {
            dst = (void *)(uintptr_t)sd_cid_raw_ptr((int)(uintptr_t)((uint8_t *)host + 0x165));
        } else {
            dst = (void *)(uintptr_t)mmc_cid_raw_ptr((uint32_t)(uintptr_t)((uint8_t *)host + 0x194));
        }
        sdhc_copy_response_bytes(host, dst);
        ok = 1U;
    }
    return ok;
}

/* @k10d sd_cmd12_stop_transfer @ 0x10448098
 * name: verified (SD CMD3 SEND_RELATIVE_ADDR, 0x031a)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd3_send_rca(void *host)
{
    return sdhc_send_command(host, 0x031aU, 0U, 0U);
}

/* @k10d sdhc_read_one_block @ 0x104480a8
 * name: verified (SD CMD6 SWITCH_FUNC, 0x063a, 64-byte status block read)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd6_switch_func(void *host, uint32_t arg, void *status_buf)
{
    uint32_t ok = 0U;

    sdhc_set_block_size(sdhc_host_regs(host), 0x40U);
    if ((sdhc_send_command(host, 0x063aU, arg, 0x10U) != 0U) &&
        !sdhc_error_interrupt_pending(sdhc_host_regs(host))) {
        sdhc_read_buffer(host, status_buf, 0x40U);
        if (sdhc_wait_data_ready(host, 100) != 0U) {
            ok = 1U;
        }
    }
    return ok;
}

/* @k10d sdhc_select_card @ 0x1044810e
 * name: verified (SD CMD7 SELECT/DESELECT_CARD, 0x0700 / 0x071b)
 * unit: hardware
 * @end */
uint32_t sdhc_select_card(void *host, int32_t rca)
{
    uint32_t cmd = (rca == 0) ? 0x0700U : 0x071bU;
    uint32_t ok = sdhc_send_command(host, cmd, (uint32_t)rca << 16, 0U);

    if (rca != 0) {
        ok = ((sdhc_host_card_status(host) & SD_CARD_STATUS_ERR_MASK) == 0U) ? 1U : 0U;
    }
    return ok;
}

/* @k10d sd_cmd8_send_if_cond @ 0x10448158
 * name: verified (SD CMD8 SEND_IF_COND, 0x0802, check pattern 0xAA)
 * unit: hardware
 * @end */
uint32_t sd_cmd8_send_if_cond(void *host, int32_t vhs, uint16_t *accepted_vhs_out)
{
    uint32_t ok = 0U;

    if (sdhc_send_command(host, 0x0802U, ((uint32_t)vhs << 8) | 0xaaU, 0U) != 0U) {
        uint32_t resp = sdhc_host_resp0(host);
        if ((resp & 0xffU) == 0xaaU) {
            uint8_t vhs_byte = (uint8_t)(resp >> 8);
            *accepted_vhs_out = (uint16_t)(vhs_byte & 0xfU);
            ok = 1U;
        }
    }
    return ok;
}

/* @k10d sdhc_send_command_0x909 @ 0x104481a0
 * name: verified (SD CMD9 SEND_CSD, 0x0909; copies 16B CSD to host+0x17d SD / +0x1a4 MMC)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd9_send_csd(void *host, int32_t rca)
{
    uint32_t ok = 0U;

    if (sdhc_send_command(host, 0x0909U, (uint32_t)rca << 16, 0U) != 0U) {
        void *dst;
        if (sdhc_host_is_mmc(host) == 0U) {
            dst = (void *)(uintptr_t)sd_csd_raw_ptr((int)(uintptr_t)((uint8_t *)host + 0x17d));
        } else {
            dst = (void *)(uintptr_t)mmc_csd_raw_ptr((uint32_t)(uintptr_t)((uint8_t *)host + 0x1a4));
        }
        sdhc_copy_response_bytes(host, dst);
        ok = 1U;
    }
    return ok;
}

/* @k10d check_sdhc_command_success @ 0x104481f2
 * name: verified (SD CMD12 STOP_TRANSMISSION, 0x0cdb)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd12_stop_tx(void *host)
{
    uint32_t ok = 0U;

    if ((sdhc_send_command(host, 0x0cdbU, 0U, 0U) != 0U) &&
        ((sdhc_host_card_status(host) & SD_CARD_STATUS_ERR_MASK) == 0U)) {
        ok = 1U;
    }
    return ok;
}

/* @k10d sdhc_send_cmd_0xd1a @ 0x10448226
 * name: verified (SD CMD13 SEND_STATUS, 0x0d1a)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd13_send_status(void *host, int32_t rca)
{
    uint32_t ok = 0U;

    if ((sdhc_send_command(host, 0x0d1aU, (uint32_t)rca << 16, 0U) != 0U) &&
        ((sdhc_host_card_status(host) & SD_CARD_STATUS_ERR_MASK) == 0U)) {
        ok = 1U;
    }
    return ok;
}

/* @k10d sdhc_send_command_check_status @ 0x1044825c
 * name: verified (SD CMD16 SET_BLOCKLEN, 0x101a)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd16_set_blklen(void *host, uint32_t blklen)
{
    uint32_t ok = 0U;

    if ((sdhc_send_command(host, 0x101aU, blklen, 0U) != 0U) &&
        ((sdhc_host_card_status(host) & SD_CARD_STATUS_ERR_MASK) == 0U)) {
        ok = 1U;
    }
    return ok;
}

/* @k10d sdhc_send_command_with_flag_10448290 @ 0x10448290
 * name: verified (SD CMD17 READ_SINGLE_BLOCK, 0x113a)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd17_read_single(void *host, uint32_t addr)
{
    uint32_t ok = 0U;
    uint32_t xfer_mode = (uint32_t)(sdhc_host_dma_enabled(host) != 0U) | 0x10U;

    if ((sdhc_send_command(host, 0x113aU, addr, xfer_mode) != 0U) &&
        ((sdhc_host_card_status(host) & SD_CARD_STATUS_ERR_MASK) == 0U)) {
        ok = 1U;
    }
    return ok;
}

/* @k10d sdhc_send_cmd_123a @ 0x104482da
 * name: verified (SD CMD18 READ_MULTIPLE_BLOCK, 0x123a)
 * unit: hardware
 * @end */
uint32_t sdhc_send_cmd18_read_multi(void *host, uint32_t addr, int32_t no_auto_cmd12)
{
    uint16_t base_mode = (no_auto_cmd12 == 0) ? 0x36U : 0x32U;
    uint32_t ok = 0U;

    if (iRam8002efdc == 0) {
        iRam8002efdc = 1;
        uRam8002efd8 = base_mode;
    }
    if ((sdhc_send_command(host, 0x123aU, addr,
                           (uint32_t)(uint16_t)(uRam8002efd8 | (uint16_t)(sdhc_host_dma_enabled(host) != 0U))) != 0U) &&
        ((sdhc_host_card_status(host) & SD_CARD_STATUS_ERR_MASK) == 0U)) {
        ok = 1U;
    }
    return ok;
}

/* @k10d sd_cmd55_app_cmd @ 0x10448490
 * name: verified (structural evidence: decomp: command word 0x371a (index 0x37 = 55), arg param_2<<16; callers pass host+0xe0 (RCA))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   SD CMD55 APP_CMD with the card's RCA in the upper 16 bits of the argument (prefix for
 *   the following ACMD).
 * summary:
 *   VERIFIED: decomp: command word 0x371a (index 0x37 = 55), arg param_2<<16; callers pass
 *   host+0xe0 (RCA)
 * @end */

uint32_t sd_cmd55_app_cmd(void *param_1,int32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = sdhc_send_command(param_1,0x371a,param_2 << 0x10,0);
  return uVar1;
}

/* @k10d sd_acmd6_set_bus_width @ 0x104484a2
 * name: verified (structural evidence: decomp: command word 0x61a, R1 status host+0x3c8 & 0xfdf90008 == 0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   SD ACMD6 SET_BUS_WIDTH (argument 0 = 1-bit, 2 = 4-bit); succeeds when the R1 card
 *   status has no error bits (mask 0xfdf90008).
 * summary:
 *   VERIFIED: decomp: command word 0x61a, R1 status host+0x3c8 & 0xfdf90008 == 0
 * @end */

uint32_t sd_acmd6_set_bus_width(void *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0x61a,param_2,0);
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sdhc_read_single_block @ 0x104484d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sd_acmd13_read_sd_status(void *param_1,uint32_t *param_2)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x40);
  iVar1 = sdhc_send_command(param_1,0xd3a,0,0x10);
  uVar3 = 0;
  if (((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
     (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar2)) {
    sdhc_read_buffer(param_1,param_2,0x40);
    iVar1 = sdhc_wait_data_ready(param_1,100);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d p67_query_check @ 0x10448546
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed send_sdhc_command_0x2902)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues SDHCI command 0x2902 with a 32-bit argument from param_2 and latches the
 *   response on failure.
 * summary:
 *   Packs the four bytes of param_2 into a big-endian 32-bit argument and calls
 *   sdhc_send_command with command code 0x2902 and transfer mode 0. If sdhc_send_command
 *   returns non-zero (error), it calls copy_four_bytes with host offsets 0x161 and 0x3b4,
 *   likely to latch or clear the response/error state. Returns the success/failure status
 *   from sdhc_send_command.
 * @end */

bool sd_acmd41_send_op_cond(void *param_1,const uint8_t *param_2)

{
  int iVar1;
  
  iVar1 = sdhc_send_command(param_1,0x2902,
                       (uint)*param_2 << 0x18 | (uint)param_2[1] << 0x10 | (uint)param_2[2] << 8 |
                       (uint)param_2[3],0);
  if (iVar1 != 0) {
    sd_ocr_copy((char *)((int)param_1 + 0x161),(char *)((int)param_1 + 0x3b4));
  }
  return iVar1 != 0;
}

/* @k10d sdhc_check_card_present @ 0x10448592
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends an SDHC command and checks a host status flag to determine if a card is present.
 * summary:
 *   Calls sdhc_send_command with a specific command code (0x2a1a) and a flag derived from
 *   param_2. It then checks a specific bit in the host status register at offset 0x3c8.
 *   Returns 1 if the command succeeded and the status bit is clear, otherwise 0.
 * @end */

uint32_t sd_acmd42_set_clr_cd(void *param_1,int32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = sdhc_send_command(param_1,0x2a1a,(uint)(param_2 != 0),0);
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sd_acmd51_read_scr @ 0x104485ce
 * name: verified (structural evidence: decomp: block size 8 (+0x04), command word 0x333a (index 0x33 = 51), sdhc_read_buffer(…, 8), wait transfer-complete)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   SD ACMD51 SEND_SCR: sets block size 8, issues the command and reads the 8-byte SCR
 *   register from the buffer data port into param_2 (host+0x175).
 * summary:
 *   VERIFIED: decomp: block size 8 (+0x04), command word 0x333a (index 0x33 = 51),
 *   sdhc_read_buffer(…, 8), wait transfer-complete
 * @end */

uint32_t sd_acmd51_read_scr(void *param_1,uint32_t *param_2)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),8);
  iVar1 = sdhc_send_command(param_1,0x333a,0,0x10);
  uVar3 = 0;
  if (((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
     (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar2)) {
    sdhc_read_buffer(param_1,param_2,8);
    iVar1 = sdhc_wait_data_ready(param_1,100);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  return uVar3;
}
