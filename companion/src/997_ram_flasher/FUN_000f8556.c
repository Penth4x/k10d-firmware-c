/* @k10d FUN_000f8556 @ 0x000f8556
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * Written by hand from stock: the decompile is right but the flash command address must be volatile and 16-bit (sth).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define FLASH_CMD_5556 (*(volatile unsigned short *)0x000D5556)   /* stock: sth to 0xd5557 (hardware masks bit 0 -> 0xd5556); aligned so gcc keeps sth */
#define FLASH_CMD_AAAA (*(volatile unsigned short *)0x000CAAAA)   /* stock: sth to 0xcaaab (hardware masks bit 0 -> 0xcaaaa); aligned so gcc keeps sth */
void FUN_000f8556(void)
{
  FLASH_CMD_5556 = 0xf0;   /* read/reset */
}
