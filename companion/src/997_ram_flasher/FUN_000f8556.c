/* @k10d FUN_000f8556 @ 0x000f8556
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * Written by hand from stock: the decompile is right but the flash command address must be volatile and 16-bit (sth).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define FLASH_CMD_5557 (*(volatile unsigned short *)0x000D5557)   /* stock: sth to 0xd5557 (the chip sees 0xd5556) */
#define FLASH_CMD_AAAB (*(volatile unsigned short *)0x000CAAAB)   /* stock: sth to 0xcaaab (the chip sees 0xcaaaa) */
void FUN_000f8556(void)
{
  FLASH_CMD_5557 = 0xf0;   /* read/reset */
}
