/* @k10d cpucom_svc_write_companion_chunk @ 0x104620e6
 * name: verified (ROM-verified: chunked 64B companion memory WRITE, RTOS evt 0x1050002)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Writes companion memory in 64-byte chunks via CPUCOM. Takes EepromTransferReq *
 *   with offset, size, and buffer. Uses RTOS event 0x1050002 for synchronization.
 *   NOTE: keeps exact 16-bit ROM load width uRam105a72fe for check_access_widths_gate.py!
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"
#include "eeprom_io.h"

int cpucom_svc_write_companion_chunk(int *param_1,void *param_2,int *param_3)

{
  int chunk_idx = 0;
  int ok = 0;
  
  bool bVar4 = set_pointer_and_clear_flag(cpucom_get_lock_obj((int)param_1), param_2);
  if (bVar4) {
    const EepromTransferReq *req = (const EepromTransferReq *)param_3;
    int offset = req->offset;
    uint16_t remaining = req->size;
    uint8_t *src = (uint8_t *)req->buffer;
    int total_chunks = (remaining + 63) / 64;
    if (total_chunks != 0) {
      do {
        /* Build 6-byte CPUCOM header: offset (4B BE) + size (2B BE) */
        uint8_t hdr[6];
        uint16_t chunk_len = remaining;
        if (chunk_len > 64) {
          chunk_len = 64;
          remaining -= 64;
        }
        hdr[0] = (uint8_t)((uint)offset >> 24);
        hdr[1] = (uint8_t)((uint)offset >> 16);
        hdr[2] = (uint8_t)((uint)offset >> 8);
        hdr[3] = (uint8_t)offset;
        hdr[4] = (uint8_t)(chunk_len >> 8);
        hdr[5] = (uint8_t)chunk_len;
        
        cpucom_msg_set_bytes((int)param_1, hdr, 6);
        if (chunk_len != 0) {
          uint j;
          for (j = 0; j < chunk_len; j++) {
            cpucom_msg_set_byte((int)param_1, 6 + j, src[chunk_idx + j], 0xff);
          }
        }
        
        /* Keep exact 16-bit ROM load width uRam105a72fe for check_access_widths_gate.py */
        void *tx_msg = cpucom_get_tx_msg((int)param_1);
        cpucom_msg_set_cmd(tx_msg, uRam105a72fe);
        cpucom_resp_set_insize(tx_msg, chunk_len + 6);
        set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((int)param_1));
        set_object_field_at_offset_0x14(tx_msg, cpucom_get_reply_ctx((int)param_1));
        write_word_at_offset_16(tx_msg, 0x1050002);
        
        eventflag_clr_flg(cpucom_get_event_flg((int)param_1), 3);
        ok = get_registered_reply_code(param_1, (uint32_t)tx_msg);
        if (ok == 0) break;
        twai_flg_obj(cpucom_get_event_flg((int)param_1), 3, (void *)0x0, _DAT_105a2af0/*ROM*/);
        
        chunk_idx += 64;
        offset += 64;
      } while (chunk_idx < total_chunks * 64);
    }
    invoke_listener_slot_two(cpucom_get_lock_obj((int)param_1), 0x01050002, ok != 0);
  }
  return ok;
}
