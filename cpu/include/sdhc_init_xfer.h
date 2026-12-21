#ifndef K10D_SDHC_INIT_XFER_H
#define K10D_SDHC_INIT_XFER_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SdhcInitXfer (flat C module, 31 functions) — SDHCI buffer I/O, software
 * resets, clock/power/timeout control, card state reset, and the full SD card
 * initialization step-table sequence (CMD0, CMD8, ACMD41 SD1/SD2, CMD2/CID,
 * CMD3/RCA, CMD9/CSD, ACMD51/SCR, ACMD42, ACMD13, ACMD6 bus width, CMD6 HS).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x10449984..0x1044a4dc).
 * All take void *host (matching sdhc_core_io.h and sdhc_cmd_transfer.h).
 */

/* Buffer I/O & block/byte addressing (0x10449984..0x10449a62) */
uint32_t sdhc_dma_transfer_buffer(void *host, uint32_t buf_addr, uint32_t byte_len);
uint32_t sdhc_read_buffer(void *host, uint32_t *dst, uint32_t byte_len);
int32_t  sdhc_block_to_card_addr(void *host, int32_t block_addr);

/* SDHCI software resets (0x10449a70..0x10449af0) */
void     sdhc_reset_cmd_line(void *host);
void     sdhc_reset_dat_line(void *host);
void     sdhc_reset_all(void *host);

/* Clock, bus power, data timeout & CSD command class (0x10449b30..0x10449dc4) */
void     sdhc_set_bus_clock_khz(void *host, uint32_t target_khz);
uint32_t sdhc_calc_clock_divider(void *host, uint32_t target_khz);
void     sdhc_set_internal_clock(void *host, int32_t enable);
void     sdhc_set_sd_clock(void *host, int32_t enable);
uint32_t sdhc_set_bus_power_auto(void *host, int32_t enable);
uint32_t sdhc_set_data_timeout_ms(void *host, uint32_t timeout_ms);
uint32_t sdhc_supports_cmd_class(void *host, int32_t cmd_class);

/* Host & card init orchestration (0x10449e18..0x10449f7e) */
void     sdhc_host_hw_init(void *host);
void     sdhc_reset_card_state(void *host);
uint32_t sd_card_init_worker(void *host);
uint32_t sdhc_probe_cmd8_select_table(void *host);
uint32_t sdhc_run_sd_init_steps(void *host);

/* SD card initialization step-table methods & register parsers (0x10449fdc..0x1044a4dc) */
bool     sdhc_init_acmd41_sd1(void *host);
bool     sdhc_init_acmd41_sd2(void *host);
uint32_t sdhc_init_cmd2_read_cid(void *host);
bool     sd_cmd3_get_rca(void *host);
uint32_t sdhc_init_cmd9_read_csd(void *host);
uint32_t sdhc_init_acmd51_read_scr(void *host);
uint32_t sdhc_init_acmd42_set_cd(void *host);
int32_t  sdhc_init_acmd13_sd_status(void *host);
uint32_t sd_select_bus_width(void *host);
uint32_t sdhc_init_cmd6_high_speed(void *host);
uint32_t sdhc_parse_csd_capacity_clock(void *host);
uint32_t sdhc_parse_cid_fields(void *host);
uint32_t sdhc_reread_csd_deselect_reselect(void *host);

#endif /* K10D_SDHC_INIT_XFER_H */
