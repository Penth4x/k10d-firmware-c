/* @k10d cpucom_svc_read_eeprom_chunk @ 0x10462342
 * name: verified (ROM-verified: chunked 64B EEPROM READ, dev=0 body 16-bit word-addressed 0x62, dev=1 lens byte-addressed 0x67, RTOS evt 0x1050003)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Reads EEPROM in 64-byte chunks via CPUCOM. Takes EepromTransferReq * with offset, size,
 *   and buffer. dev=0 reads body EEPROM (16-bit word-addressed, cmd 0x62), dev=1 reads lens
 *   EEPROM (byte-addressed, cmd 0x67). Uses RTOS event 0x1050003 for synchronization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"
#include "eeprom_io.h"

int cpucom_svc_read_eeprom_chunk(int *raw_self,void *arg2,uint *arg3,int arg4)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  int chunk_idx = 0;
  int ok = 0;
  
  bool bval7 = set_pointer_and_clear_flag(self->lock_obj, arg2);
  if (bval7) {
    const EepromTransferReq *req = (const EepromTransferReq *)arg3;
    int offset = req->offset;
    uint16_t remaining = req->size;
    uint8_t *dst = (uint8_t *)req->buffer;
    int total_chunks = (remaining + 63) / 64;
    if (total_chunks != 0) {
      do {
        /* dev=0: body EEPROM 16-bit word-addressed (shift by 1), dev=1: lens byte-addressed */
        bool is_body = arg4 == 0;
        int cmd_idx = is_body ? 2 : 7;
        int addr = (chunk_idx >> (uint)is_body) + (offset & 0xffff);
        uint16_t chunk_len = remaining;
        if (chunk_len > 63) {
          chunk_len = 64;
          remaining -= 64;
        }
        
        /* Build 4-byte CPUCOM header: addr (2B BE) + size (2B BE, word-shifted for body) */
        uint8_t hdr[4];
        hdr[0] = (uint8_t)((uint)addr >> 8);
        hdr[1] = (uint8_t)addr;
        hdr[2] = (uint8_t)(((int)chunk_len >> (uint)is_body) >> 8);
        hdr[3] = (uint8_t)((int)chunk_len >> (uint)is_body);
        
        cpucom_msg_set_bytes((CpucomSvcChannel *)(void *)raw_self, hdr, 4);
        void *tx_msg = self->tx_msg;
        cpucom_msg_set_cmd(tx_msg, DAT_105a72fc[cmd_idx * 2]);
        cpucom_resp_set_insize(tx_msg, (uint)(byte)DAT_105a72fd[cmd_idx * 2]);
        set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self));
        set_object_field_at_offset_0x14(tx_msg, self->reply_ctx);
        write_word_at_offset_16(tx_msg, 0x1050003);
        
        eventflag_clr_flg(self->event_flg, 3);
        ok = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
        if (ok == 0) break;
        twai_flg_obj(self->event_flg, 3, (void *)0x0, _DAT_105a2af0/*ROM*/);
        
        /* Copy chunk_len bytes from response to destination buffer */
        if (chunk_len != 0) {
          uint j;
          for (j = 0; j < chunk_len; j++) {
            dst[chunk_idx + j] = cpucom_resp_get_byte((CpucomSvcChannel *)(void *)raw_self, DAT_105a72fd[cmd_idx * 2] + j, 0xff);
          }
        }
        chunk_idx += 64;
      } while (chunk_idx < total_chunks * 64);
    }
    invoke_listener_slot_two(self->lock_obj, 0x01050003, ok != 0);
  }
  return ok;
}
