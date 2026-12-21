#ifndef K10D_SDHC_CMD_TRANSFER_H
#define K10D_SDHC_CMD_TRANSFER_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SdhcCmdTransfer (flat C module, 23 functions) — SD/SDHCI command dispatch,
 * delay helpers (via ReloadTimerChannel at host+0x10c), and standard SD commands
 * CMD0, CMD2, CMD3, CMD6, CMD7, CMD8, CMD9, CMD12, CMD13, CMD16, CMD17, CMD18.
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x10447ea4..0x104482da).
 * All take void *host (matching sdhc_core_io.h until the full host struct is typed).
 */

/* ReloadTimerChannel-backed SDHC bus delays (0x10447ea4..0x10447f1e) */
void     sdhc_delay_ms(void *host, uint32_t ms);
void     sdhc_delay_100us(void *host);
void     sdhc_delay_10us(void *host);

/* Core SDHCI command execution & readiness check (0x10447f3e..0x10447fee) */
uint32_t sdhc_send_command(void *host, uint32_t cmd, uint32_t arg, uint32_t xfer_mode);
uint32_t sdhc_is_cmd_allowed(void *host, uint32_t cmd);

/* Standard SD commands CMD0..CMD18 (0x10448034..0x104482da) */
void     sdhc_send_cmd0(void *host);
uint32_t sdhc_send_cmd2_all_send_cid(void *host);
uint32_t sdhc_send_cmd3_send_rca(void *host);
uint32_t sdhc_send_cmd6_switch_func(void *host, uint32_t arg, void *status_buf);
uint32_t sdhc_select_card(void *host, int32_t rca);
uint32_t sd_cmd8_send_if_cond(void *host, int32_t vhs, uint16_t *accepted_vhs_out);
uint32_t sdhc_send_cmd9_send_csd(void *host, int32_t rca);
uint32_t sdhc_send_cmd12_stop_tx(void *host);
uint32_t sdhc_send_cmd13_send_status(void *host, int32_t rca);
uint32_t sdhc_send_cmd16_set_blklen(void *host, uint32_t blklen);
uint32_t sdhc_send_cmd17_read_single(void *host, uint32_t addr);
uint32_t sdhc_send_cmd18_read_multi(void *host, uint32_t addr, int32_t no_auto_cmd12);

/* SD Application Commands CMD55 + ACMD6/13/41/42/51 (0x10448490..0x104485ce) */
uint32_t sd_cmd55_app_cmd(void *host, int32_t rca);
uint32_t sd_acmd6_set_bus_width(void *host, uint32_t width_code);
uint32_t sd_acmd13_read_sd_status(void *host, uint32_t *dst);
bool     sd_acmd41_send_op_cond(void *host, const uint8_t *ocr_arg);
uint32_t sd_acmd42_set_clr_cd(void *host, int32_t set_cd);
uint32_t sd_acmd51_read_scr(void *host, uint32_t *dst);

#endif /* K10D_SDHC_CMD_TRANSFER_H */
