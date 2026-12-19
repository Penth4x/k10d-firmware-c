/* @k10d eeprom_svc_read_line @ 0x1046ee6c
 * name: verified (ROM-verified: CRLF line splitter)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Copies a line from source buffer to destination until CRLF is found.
 *   Returns byte count in *param_3, and 1 if line was terminated by CRLF.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t eeprom_svc_read_line(uint32_t param_1,char *src,int *len_out,void *dst)

{
  int pos = 0;
  uint32_t terminated = 0;

  if (*src != '\0') {
    do {
      if ((src[pos] == '\r') && (src[pos + 1] == '\n')) {
        *(uint8_t *)((int)dst + pos) = 0;
        pos += 2;
        terminated = 1;
        break;
      }
      *(char *)((int)dst + pos) = src[pos];
      pos++;
    } while (src[pos] != '\0');
  }
  *len_out = pos;
  return terminated;
}
