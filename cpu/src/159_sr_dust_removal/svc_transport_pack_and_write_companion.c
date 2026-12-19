/* @k10d svc_transport_pack_and_write_companion @ 0x1046f226
 * name: verified (ROM-verified: pack BE32 words & sync write companion memory)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Packs big-endian 32-bit words into a byte buffer and writes to companion memory.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int svc_transport_pack_and_write_companion(int param_1,uint32_t param_2,int byte_len,int in_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *in = (uint32_t *)in_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Pack BE32 words: MSB at +0 */
  for (i = 0; i < word_count; i++) {
    uint32_t w = in[i];
    buf[i * 4 + 0] = (uint8_t)(w >> 0x18);
    buf[i * 4 + 1] = (uint8_t)(w >> 0x10);
    buf[i * 4 + 2] = (uint8_t)(w >> 8);
    buf[i * 4 + 3] = (uint8_t)w;
  }

  cfg.offset = param_2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_transport_write_companion_chunk(param_1,&cfg);

  heap_free_2((void *)buf);
  return ok;
}
