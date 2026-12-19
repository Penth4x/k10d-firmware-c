/* @k10d lens_eeprom_wait_wip_clear @ 0x000f2856
 * Poll RDSR bit 0 (WIP) until clear.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

void lens_eeprom_wait_wip_clear(void)

{
  uint32_t status;

  /* Poll status register until WIP bit clears */
  status = lens_eeprom_read_status_reg();
  while ((status & SPI_EEPROM_WIP_BIT) != 0) {
    status = lens_eeprom_read_status_reg();
  }
}

