/* @k10d write_word_at_offset_0x24 @ 0x1043ed36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_word_at_offset_0x24(void *param_1,uint16_t param_2)

{
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r5, r0; sth r0, @r1) on MMIO 0x5c00301e.
   * Ghidra simplified `(*reg & 0) | param_2` to a plain store, dropping both volatile
   * and the bus read. Preserve the read+write transaction. */
  volatile uint16_t *reg = *(volatile uint16_t **)((int)param_1 + 0x24);
  (void)*reg;
  *reg = param_2;
  return;
}
