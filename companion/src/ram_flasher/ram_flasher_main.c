/* Companion RAM Flasher — Main Orchestration (stock 0x0F8274..0x0F8422).
 *
 * Linked first at FLASHER_RUN (0x0003EC00) so ram_flasher_main sits at exact entry offset 0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "mb91f362_io.h"
#include "ram_flasher_impl.h"
#include "bits8.h"

/* @k10d FUN_000f8274 @ 0x000f8274
 * name: ram_flasher_main (companion RAM flasher entry at 0x03EC00)
 * @end */
#ifdef __GNUC__
__attribute__((section(".text.entry")))
#endif
void ram_flasher_main(int show_lcd)
{
  byte bVar1;
  int status;
  uint sector;

  do {
    ram_flasher_lcd_init();
    if (show_lcd == 1) {
      ram_flasher_lcd_show_start();
    }
    ram_flasher_uart3_init();
    ram_flasher_enable_flash_write();
    ram_flasher_cmd_reset();
    sector = 0;
    do {
      status = ram_flasher_program_sector(sector, show_lcd);
      if (status != 0) break;
      sector = sector + 1;
    } while (sector < FLASHER_NUM_SECTORS);
    ram_flasher_cmd_reset();
    ram_flasher_disable_flash_write();
    ram_flasher_verify_readback(show_lcd);
    ram_flasher_uart3_deinit();
    if (status == 0) {
      if (show_lcd == 1) {
        ram_flasher_lcd_show_done();
      }
    }
    else {
      ram_flasher_lcd_show_error(status);
    }
    status = ram_flasher_wait_finish_cmd();
    if (status == 1) {
      ram_flasher_wait_power_switch_off();
      BITS8(PDRA).b1 = 0;
      ram_flasher_delay_rlt3(0x270);
      bVar1 = IO8(PDRA);
      IO8(PDRA) = bVar1 & 0xfb;
      ram_flasher_delay_rlt3(0x1869);
      BITS8(0x3c00b).b6 = 0;
      ram_flasher_asic_write_reg_a_hi(IO8(0x3c00b));
      ram_flasher_delay_rlt3(0x270);
      IO8(CLKR) = 0x78;
      IO8(TBCR) = 0x11;
      IO8(CTBR) = 0xa5;
      IO8(CTBR) = 0x5a;
      bVar1 = IO8(TBCR);
      while ((bVar1 & 0x80) == 0) {
        bVar1 = IO8(TBCR);
      }
      do {
        IO8(STCR) = 1;
        (void)IO8(STCR);
        (void)IO8(STCR);
      } while (true);
    }
  } while (true);
}

/* @k10d FUN_000f833a @ 0x000f833a
 * name: ram_flasher_program_sector (erase & stream-program one flash sector in 8 KiB chunks)
 * @end */
int ram_flasher_program_sector(uint sector_idx, int show_lcd)
{
  byte bVar1;
  int status;
  uint chunks_left;
  int flash_addr;

  if (sector_idx < FLASHER_NUM_SECTORS) {
    bVar1 = IO8(PDR5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(PDR5);
    }
    if (show_lcd == 1) {
      ram_flasher_lcd_show_sector(sector_idx);
      ram_flasher_lcd_show_erasing();
    }
    flash_addr = *(int *)(sector_idx * 4 + FLASHER_TBL_SECTOR_BASE);
    status = ram_flasher_erase_sector_pair(flash_addr);
    if (show_lcd == 1) {
      ram_flasher_lcd_show_writing();
    }
    chunks_left = *(uint *)(sector_idx * 4 + FLASHER_TBL_SECTOR_SIZE) >> 0xc;
    while ((chunks_left != 0 && (status == 0))) {
      chunks_left = chunks_left - 1;
      bVar1 = IO8(PDR5);
      while ((bVar1 & 2) == 0) {
        bVar1 = IO8(PDR5);
      }
      BITS8(PDRA).b7 = 1;
      status = ram_flasher_uart3_recv_chunk((int)&DAT_0003c100, FLASHER_CHUNK_BYTES);
      if (status == 0) {
        bVar1 = IO8(PDR5);
        while ((bVar1 & 2) != 0) {
          bVar1 = IO8(PDR5);
        }
        status = ram_flasher_program_halfwords(flash_addr, (int)&DAT_0003c100, FLASHER_CHUNK_HALFWORDS);
        if (status == 0) {
          if (show_lcd == 1) {
            ram_flasher_lcd_step_progress();
          }
          flash_addr = flash_addr + FLASHER_CHUNK_BYTES;
        }
      }
      bVar1 = IO8(PDRA);
      IO8(PDRA) = bVar1 & 0x7f;
    }
  }
  else {
    status = FLASHER_ERR_BAD_SECTOR;
  }
  return status;
}

/* @k10d FUN_000f83ee @ 0x000f83ee
 * name: ram_flasher_verify_readback (handshake and stream 256 KiB flash back to main CPU)
 * @end */
undefined4 ram_flasher_verify_readback(int show_lcd)
{
  byte bVar1;

  if (show_lcd == 1) {
    ram_flasher_lcd_show_verifying();
  }
  bVar1 = IO8(PDR5);
  while ((bVar1 & 2) == 0) {
    bVar1 = IO8(PDR5);
  }
  bVar1 = IO8(PDRA);
  IO8(PDRA) = bVar1 | 0x80;
  ram_flasher_uart3_send_flash();
  bVar1 = IO8(PDR5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(PDR5);
  }
  bVar1 = IO8(PDRA);
  IO8(PDRA) = bVar1 & 0x7f;
  return FLASHER_OK;
}

/* @k10d FUN_000f8422 @ 0x000f8422
 * name: ram_flasher_wait_finish_cmd (wait for main-CPU finish/retry handshake; 1=power-off, 0=retry)
 * @end */
undefined4 ram_flasher_wait_finish_cmd(void)
{
  byte bVar1;
  undefined4 do_poweroff;

  do_poweroff = 1;
  bVar1 = IO8(PDR5);
  while ((bVar1 & 2) == 0) {
    bVar1 = IO8(PDR5);
  }
  bVar1 = IO8(PDR5);
  if ((bVar1 & 1) != 0) {
    ram_flasher_lcd_init();
    bVar1 = IO8(PDR2);
    if ((bVar1 & 0x80) != 0) {
      do_poweroff = 0;
    }
  }
  bVar1 = IO8(PDRA);
  IO8(PDRA) = bVar1 | 0x80;
  bVar1 = IO8(PDR5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(PDR5);
  }
  bVar1 = IO8(PDRA);
  IO8(PDRA) = bVar1 & 0x7f;
  return do_poweroff;
}
