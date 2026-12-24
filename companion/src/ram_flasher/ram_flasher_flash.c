/* Companion RAM Flasher — Internal Flash Controller & JEDEC Erase/Program (stock 0x0F845C..0x0F85AA). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "mb91f362_io.h"
#include "ram_flasher_impl.h"
#include "bits8.h"

/* @k10d FUN_000f845c @ 0x000f845c
 * name: ram_flasher_enable_flash_write
 * Written by hand from stock: the decompile lost the first write (3 to 0x7004) and the delays;
 * stock writes r11, which FUN_000f8274 holds at 0x482 (observed: the byte store writes 0x82).
 * @end */
void ram_flasher_enable_flash_write(void)
{
  FLASH_FMWT = 3;
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tMUL R2,R3");   /* stock: MUL used as a delay */
  FLASH_FMWT = 0x82;
  __asm("\tMUL R2,R3");
  __asm("\tNOP");
  FLASH_FMCS = 0x42;
}

/* @k10d FUN_000f8480 @ 0x000f8480
 * name: ram_flasher_disable_flash_write
 * Written by hand from stock: stock stores r11 through r12, both left by the caller: observed
 * in a stock update run, r12 = 0x7000 and r11 = 0x482, so the store is 0x82 to 0x7000.
 * @end */
void ram_flasher_disable_flash_write(void)
{
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tMUL R2,R3");   /* stock: MUL used as a delay */
  FLASH_FMCS = 0x82;
  __asm("\tMUL R2,R3");
  __asm("\tNOP");
  FLASH_FMCS = 0x40;
  FLASH_FMWT = 1;
}

/* @k10d FUN_000f84a4 @ 0x000f84a4
 * name: ram_flasher_erase_sector_pair (erase both interleaved halfword banks of a flash sector)
 * @end */
undefined4 ram_flasher_erase_sector_pair(int sector_addr)
{
  int ok;
  undefined4 status;

  status = FLASHER_OK;
  ram_flasher_cmd_sector_erase((volatile unsigned short *)(sector_addr));
  ok = ram_flasher_poll_dq7((volatile unsigned short *)(sector_addr), 0xffff);
  if (ok == 0) {
    status = FLASHER_ERR_ERASE;
  }
  else {
    ram_flasher_cmd_sector_erase((volatile unsigned short *)(sector_addr + 2));
    ok = ram_flasher_poll_dq7((volatile unsigned short *)(sector_addr + 2), 0xffff);
    if (ok == 0) {
      status = FLASHER_ERR_ERASE;
    }
  }
  return status;
}

/* @k10d FUN_000f84e2 @ 0x000f84e2
 * name: ram_flasher_program_halfwords (program halfword_count 16-bit words from SRAM to flash)
 * @end */
undefined4 ram_flasher_program_halfwords(int dst_addr, int src_addr, uint halfword_count)
{
  int ok;
  int byte_off;
  uint idx;

  idx = 0;
  if (halfword_count != 0) {
    byte_off = 0;
    do {
      ram_flasher_cmd_program_halfword(
          (volatile unsigned short *)(dst_addr + byte_off),
          *(undefined2 *)(byte_off + src_addr));
      ok = ram_flasher_poll_dq7(
          (volatile unsigned short *)(dst_addr + byte_off),
          *(undefined2 *)(byte_off + src_addr));
      if (ok == 0) {
        return FLASHER_ERR_PROGRAM;
      }
      idx = idx + 1;
      byte_off = byte_off + 2;
    } while (idx < halfword_count);
  }
  return FLASHER_OK;
}

/* @k10d FUN_000f8556 @ 0x000f8556
 * name: ram_flasher_cmd_reset
 * Written by hand from stock: the flash command address must be volatile and 16-bit (sth).
 * @end */
void ram_flasher_cmd_reset(void)
{
  FLASH_CMD_5556 = 0xf0;   /* read/reset */
}

/* @k10d FUN_000f8560 @ 0x000f8560
 * name: ram_flasher_cmd_sector_erase
 * Written by hand from stock: Ghidra merged the six unlock/erase writes into two.
 * @end */
void ram_flasher_cmd_sector_erase(volatile unsigned short *sector_ptr)
{
  /* sector erase: AA 55 80 AA 55, then 0x30 to the sector */
  FLASH_CMD_5556 = 0xaa;
  FLASH_CMD_AAAA = 0x55;
  FLASH_CMD_5556 = 0x80;
  FLASH_CMD_5556 = 0xaa;
  FLASH_CMD_AAAA = 0x55;
  *sector_ptr = 0x30;
}

/* @k10d FUN_000f858e @ 0x000f858e
 * name: ram_flasher_cmd_program_halfword
 * Written by hand from stock: Ghidra dropped the first unlock write (0xaa to 0xd5557).
 * @end */
void ram_flasher_cmd_program_halfword(volatile unsigned short *dst_ptr, unsigned short value)
{
  /* program one halfword: AA 55 A0, then the data */
  FLASH_CMD_5556 = 0xaa;
  FLASH_CMD_AAAA = 0x55;
  FLASH_CMD_5556 = 0xa0;
  *dst_ptr = value;
}

/* @k10d FUN_000f85aa @ 0x000f85aa
 * name: ram_flasher_poll_dq7 (JEDEC DQ7 data-polling / DQ5 timeout check; 1=OK, 0=fail)
 * @end */
undefined4 ram_flasher_poll_dq7(volatile unsigned short *addr_ptr, unsigned short expected)
{
  undefined4 ok;
  undefined2 status;

  ok = 1;
  do {
    status = *addr_ptr;
    if ((status & 0x80) == (expected & 0x80)) {
      status = 0;
      break;
    }
  } while ((status & 0x20) == 0);
  if (((status & 0x20) != 0) && ((*addr_ptr & 0x80) != (expected & 0x80))) {
    ram_flasher_cmd_reset();
    ok = 0;
  }
  return ok;
}
