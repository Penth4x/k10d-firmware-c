/* @k10d FUN_000f858e @ 0x000f858e
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * Written by hand from stock: Ghidra dropped the first unlock write (0xaa to 0xd5557).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define FLASH_CMD_5557 (*(volatile unsigned short *)0x000D5557)   /* stock: sth to 0xd5557 (the chip sees 0xd5556) */
#define FLASH_CMD_AAAB (*(volatile unsigned short *)0x000CAAAB)   /* stock: sth to 0xcaaab (the chip sees 0xcaaaa) */
void FUN_000f858e(volatile unsigned short *param_1,unsigned short param_2)
{
  /* program one halfword: AA 55 A0, then the data */
  FLASH_CMD_5557 = 0xaa;
  FLASH_CMD_AAAB = 0x55;
  FLASH_CMD_5557 = 0xa0;
  *param_1 = param_2;
}
