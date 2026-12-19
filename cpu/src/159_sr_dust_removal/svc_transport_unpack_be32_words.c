/* @k10d svc_transport_unpack_be32_words @ 0x1046f06c
 * name: verified (ROM-verified: sync read companion memory & unpack BE32 words)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Reads companion memory via CPUCOM and unpacks bytes into big-endian 32-bit words.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int svc_transport_unpack_be32_words(int param_1,uint32_t param_2,int byte_len,int out_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *out = (uint32_t *)out_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  empty_stub_function_103b76f0(0);
  empty_noop_stub_103b76f2(0);
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Zero-initialize buffer */
  for (i = 0; i < word_count * 4; i++) {
    buf[i] = 0;
  }

  cfg.offset = param_2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_transport_read_companion_chunk(param_1,&cfg);

  if (word_count > 0) {
    /* Unpack BE32 words: MSB at +0 */
    for (i = 0; i < word_count; i++) {
      out[i] = ((uint32_t)buf[i * 4 + 0] << 0x18) |
               ((uint32_t)buf[i * 4 + 1] << 0x10) |
               ((uint32_t)buf[i * 4 + 2] << 8)    |
               ((uint32_t)buf[i * 4 + 3]);
    }
  }

  heap_free_2((void *)buf);
  return ok;
}
