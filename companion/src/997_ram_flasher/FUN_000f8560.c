/* @k10d FUN_000f8560 @ 0x000f8560
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * Written by hand from stock: Ghidra merged the six unlock/erase writes into two (the flash addresses were not volatile to it).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define FLASH_CMD_5556 (*(volatile unsigned short *)0x000D5556)   /* stock: sth to 0xd5557 (hardware masks bit 0 -> 0xd5556); aligned so gcc keeps sth */
#define FLASH_CMD_AAAA (*(volatile unsigned short *)0x000CAAAA)   /* stock: sth to 0xcaaab (hardware masks bit 0 -> 0xcaaaa); aligned so gcc keeps sth */
void FUN_000f8560(volatile unsigned short *param_1)
{
  /* sector erase: AA 55 80 AA 55, then 0x30 to the sector */
  FLASH_CMD_5556 = 0xaa;
  FLASH_CMD_AAAA = 0x55;
  FLASH_CMD_5556 = 0x80;
  FLASH_CMD_5556 = 0xaa;
  FLASH_CMD_AAAA = 0x55;
  *param_1 = 0x30;
}
