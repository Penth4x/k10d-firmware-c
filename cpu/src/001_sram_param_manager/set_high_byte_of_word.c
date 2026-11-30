/* @k10d set_high_byte_of_word @ 0x100f1db6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_high_byte_of_word(short high_byte)

{
  uint32_t base = *(uint32_t *)_DAT_800482d4/*SDRAM*/;  /* ld @r12,r1 : pointer word */
  ushort *reg = (ushort *)(base + 0x2c);                /* lduh/sth @(r13,r1) */
  *reg = *reg & 0xff | high_byte << 8;
  return;
}
