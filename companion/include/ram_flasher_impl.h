/* Companion RAM Flasher (stock 0x0F8274..0x0F890C, executed from SRAM 0x03EC00).
 *
 * Copied from flash (FLASHER_LOAD) to SRAM (FLASHER_RUN) by copy_1798_bytes_from_rodata
 * so the companion can erase and reprogram its own 256 KiB internal flash over UART3.
 *
 * The 83-byte stock data table at flash 0x0F897C..0x0F89CE is copied to SRAM 0x03F308
 * before entry (preserved byte-for-byte by scripts/inplace_companion_gnu.py):
 *   0x03F308 (20 B): uint32_t sector_base[5]  = {0xC0000, 0xE0000, 0xF0000, 0xF4000, 0xF8000}
 *   0x03F31C (20 B): uint32_t sector_words[5] = {0x10000, 0x8000, 0x2000, 0x2000, 0x4000}
 *   0x03F330 (10 B): uint8_t  lcd_sector_glyphs[5][2]
 *   0x03F33A (27 B): uint8_t  lcd_progress_bars[9][3]
 *   0x03F355 ( 6 B): uint8_t  lcd_error_digits[6]
 */
#ifndef RAM_FLASHER_IMPL_H
#define RAM_FLASHER_IMPL_H

#include <stdint.h>
#include "frv_intrinsics.h"

/* SRAM work areas used while RAM flasher is running */
#define FLASHER_CHUNK_BUF_ADDR   0x0003C100  /* 8 KiB (0x2000 B) UART3 receive buffer */
#define FLASHER_CHUNK_BYTES      0x2000
#define FLASHER_CHUNK_HALFWORDS  0x1000
#define FLASHER_PROGRESS_CNT     0x0003E100  /* uint32_t programmed 8 KiB chunk counter */

/* Preserved 83-byte flasher table copied to SRAM 0x03F308 */
#define FLASHER_NUM_SECTORS      5
#define FLASHER_TBL_SECTOR_BASE  0x0003F308  /* 5 x uint32_t flash sector start addresses */
#define FLASHER_TBL_SECTOR_SIZE  0x0003F31C  /* 5 x uint32_t sector halfword counts (>>12 = 8 KiB chunks) */
#define FLASHER_TBL_LCD_SECTOR   0x0003F330  /* 5 x 2 bytes top-LCD sector label */
#define FLASHER_TBL_LCD_PROG     0x0003F33A  /* 9 x 3 bytes top-LCD 3-digit progress bar */
#define FLASHER_TBL_LCD_ERR      0x0003F355  /* 6 bytes top-LCD error code digit */

/* Error codes returned across ram_flasher_* */
#define FLASHER_OK               0
#define FLASHER_ERR_ERASE        1
#define FLASHER_ERR_PROGRAM      2
#define FLASHER_ERR_BAD_SECTOR   4
#define FLASHER_ERR_SYNC         5

/* UART3 reflash link sync byte */
#define FLASHER_UART3_SYNC_BYTE  0xF0

/* ram_flasher_main.c (0x0F8274..0x0F8422) */
void ram_flasher_main(int show_lcd);
int ram_flasher_program_sector(uint sector_idx, int show_lcd);
undefined4 ram_flasher_verify_readback(int show_lcd);
undefined4 ram_flasher_wait_finish_cmd(void);

/* ram_flasher_flash.c (0x0F845C..0x0F85AA) */
void ram_flasher_enable_flash_write(void);
void ram_flasher_disable_flash_write(void);
undefined4 ram_flasher_erase_sector_pair(int sector_addr);
undefined4 ram_flasher_program_halfwords(int dst_addr, int src_addr, uint halfword_count);
void ram_flasher_cmd_reset(void);
void ram_flasher_cmd_sector_erase(volatile unsigned short *sector_ptr);
void ram_flasher_cmd_program_halfword(volatile unsigned short *dst_ptr, unsigned short value);
undefined4 ram_flasher_poll_dq7(volatile unsigned short *addr_ptr, unsigned short expected);

/* ram_flasher_lcd.c (0x0F85FE..0x0F871C) */
void ram_flasher_lcd_init(void);
void ram_flasher_lcd_show_start(void);
void ram_flasher_lcd_show_sector(int sector_idx);
void ram_flasher_lcd_show_erasing(void);
void ram_flasher_lcd_show_writing(void);
void ram_flasher_lcd_show_verifying(void);
void ram_flasher_lcd_step_progress(void);
void ram_flasher_lcd_show_done(void);
void ram_flasher_lcd_show_error(int err_code);

/* ram_flasher_uart3.c (0x0F8734..0x0F8832) */
void ram_flasher_uart3_init(void);
void ram_flasher_uart3_deinit(void);
undefined4 ram_flasher_uart3_recv_chunk(int dst_buf, uint byte_len);
undefined4 ram_flasher_uart3_send_flash(void);

/* ram_flasher_power.c (0x0F88A6..0x0F890C) */
void ram_flasher_wait_power_switch_off(void);
void ram_flasher_delay_rlt3(undefined2 reload_val);
void ram_flasher_asic_write_reg_a_hi(uint reg_val);

#endif /* RAM_FLASHER_IMPL_H */
