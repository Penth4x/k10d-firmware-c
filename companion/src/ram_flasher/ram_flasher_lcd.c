/* Companion RAM Flasher — On-Chip Top LCD Status Display (stock 0x0F85FE..0x0F871C). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "mb91f362_io.h"
#include "ram_flasher_impl.h"
#include "bits8.h"

/* @k10d FUN_000f85fe @ 0x000f85fe
 * name: ram_flasher_lcd_init (clear 16-byte LCD VRAM 0x9C..0xAB and enable LCD controller)
 * @end */
void ram_flasher_lcd_init(void)
{
  int off;
  int count;

  off = 0;
  count = 4;
  do {
    *(undefined1 *)(off + LCDC_VRAM_BASE) = 0;
    *(undefined1 *)(off + LCDC_VRAM_BASE + 1) = 0;
    *(undefined1 *)(off + LCDC_VRAM_BASE + 2) = 0;
    *(undefined1 *)(off + LCDC_VRAM_BASE + 3) = 0;
    off = off + 4;
    count = count + -1;
  } while (0 < count);
  IO8(LCDC_CFG0) = 0x4f;
  IO8(LCDC_CFG1) = 0xff;
  IO8(LCDC_CTRL) = 0xf;
  return;
}

/* @k10d FUN_000f8646 @ 0x000f8646
 * name: ram_flasher_lcd_show_start (reset chunk counter and display initial progress bars)
 * @end */
void ram_flasher_lcd_show_start(void)
{
  IO32(FLASHER_PROGRESS_CNT) = 0;
  IO8(LCDC_VRAM_DIG2) = 0x29;
  IO8(LCDC_VRAM_DIG1) = 0x29;
  IO8(LCDC_VRAM_DIG0) = 0x29;
  IO8(LCDC_VRAM_OP) = 0;
  IO8(LCDC_VRAM_SEC_H) = 0;
  IO8(LCDC_VRAM_SEC_L) = 0;
  return;
}

/* @k10d FUN_000f867a @ 0x000f867a
 * name: ram_flasher_lcd_show_sector (show sector 0..4 indicator from 0x03F330 table)
 * @end */
void ram_flasher_lcd_show_sector(int sector_idx)
{
  IO8(LCDC_VRAM_SEC_H) = *(undefined1 *)(sector_idx * 2 + FLASHER_TBL_LCD_SECTOR);
  IO8(LCDC_VRAM_SEC_L) = *(undefined1 *)(sector_idx * 2 + FLASHER_TBL_LCD_SECTOR + 1);
  return;
}

/* @k10d FUN_000f8694 @ 0x000f8694
 * name: ram_flasher_lcd_show_erasing (show erase glyph 0xE9 on top LCD)
 * @end */
void ram_flasher_lcd_show_erasing(void)
{
  IO8(LCDC_VRAM_OP) = 0xe9;
  return;
}

/* @k10d FUN_000f869c @ 0x000f869c
 * name: ram_flasher_lcd_show_writing (show program glyph 0xEC on top LCD)
 * @end */
void ram_flasher_lcd_show_writing(void)
{
  IO8(LCDC_VRAM_OP) = 0xec;
  return;
}

/* @k10d FUN_000f86a4 @ 0x000f86a4
 * name: ram_flasher_lcd_show_verifying (show verify glyphs on top LCD)
 * @end */
void ram_flasher_lcd_show_verifying(void)
{
  IO8(LCDC_VRAM_OP) = 0xa7;
  IO8(LCDC_VRAM_SEC_H) = 0xee;
  IO8(LCDC_VRAM_SEC_L) = 0x6a;
  return;
}

/* @k10d FUN_000f86b8 @ 0x000f86b8
 * name: ram_flasher_lcd_step_progress (advance 3-digit progress bar from 0x03F33A table)
 * @end */
void ram_flasher_lcd_step_progress(void)
{
  int idx;

  idx = (IO32(FLASHER_PROGRESS_CNT) >> 2) * 3;
  IO8(LCDC_VRAM_DIG2) = *(undefined1 *)(idx + FLASHER_TBL_LCD_PROG);
  IO8(LCDC_VRAM_DIG1) = *(undefined1 *)(idx + FLASHER_TBL_LCD_PROG + 1);
  IO8(LCDC_VRAM_DIG0) = *(undefined1 *)(idx + FLASHER_TBL_LCD_PROG + 2);
  IO32(FLASHER_PROGRESS_CNT) = IO32(FLASHER_PROGRESS_CNT) + 1;
  return;
}

/* @k10d FUN_000f86f6 @ 0x000f86f6
 * name: ram_flasher_lcd_show_done (display "End" on top LCD)
 * @end */
void ram_flasher_lcd_show_done(void)
{
  IO8(LCDC_VRAM_DIG2) = 0x79;
  IO8(LCDC_VRAM_DIG1) = 100;
  IO8(LCDC_VRAM_DIG0) = 0x6e;
  IO8(LCDC_VRAM_OP) = 0;
  IO8(LCDC_VRAM_SEC_H) = 0;
  IO8(LCDC_VRAM_SEC_L) = 0;
  return;
}

/* @k10d FUN_000f871c @ 0x000f871c
 * name: ram_flasher_lcd_show_error (display "Er<err_code>" from 0x03F355 table)
 * @end */
void ram_flasher_lcd_show_error(int err_code)
{
  IO8(LCDC_VRAM_DIG2) = 0x79;
  IO8(LCDC_VRAM_DIG1) = 0x5f;
  IO8(LCDC_VRAM_DIG0) = *(undefined1 *)(err_code + FLASHER_TBL_LCD_ERR);
  return;
}
