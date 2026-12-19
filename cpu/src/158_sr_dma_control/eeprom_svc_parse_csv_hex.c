/* @k10d eeprom_svc_parse_csv_hex @ 0x1046ec2a
 * name: verified (ROM-verified: CSV hex parser)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Parses quoted hex tokens from CSV: ":XXXX" sets offset, 4-hex-digit token
 *   (vs "****") writes big-endian 16-bit body word, 2-hex-digit token (vs "**")
 *   writes 8-bit lens byte, "!"/";" = comment/terminator.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool eeprom_svc_parse_csv_hex(uint32_t raw_self,int out_base,int out_size,int csv_base)

{
  uint8_t *out = (uint8_t *)out_base;
  char *csv = (char *)csv_base;
  char *line_buf;
  char *tok_buf;
  int line_len = 0;
  int pos = 0;
  int addr = 0;
  int width_mode = 0;
  bool error = false;

  line_buf = (char *)heap_alloc_2(0x400);
  tok_buf = (char *)heap_alloc_2(0x80);
  do {
    if ((error) || (eeprom_svc_read_line(raw_self,csv,&line_len,line_buf) == 0)) {
      heap_free_2((void *)line_buf);
      heap_free_2((void *)tok_buf);
      return !error;
    }
    pos = 0;
    if (*line_buf != '\0') {
      do {
        if (line_buf[pos] == '"') {
          char c = line_buf[pos + 1];
          if ((c == ':') && (line_buf[pos + 6] == '"')) {
            /* ":XXXX" — set offset */
            tok_buf[0] = line_buf[pos + 2];
            tok_buf[1] = line_buf[pos + 3];
            tok_buf[2] = line_buf[pos + 4];
            tok_buf[3] = line_buf[pos + 5];
            tok_buf[4] = '\0';
            addr = (int)allocate_buffer_with_status(tok_buf,(uint32_t *)0x0,0x10) & 0xffff;
            pos += 6;
          }
          else if ((line_buf[pos + 5] == '"') && ((line_buf[pos + 3] != '"') && (width_mode != 2))) {
            /* 4-hex-digit token — write big-endian 16-bit body word */
            width_mode = 1;
            tok_buf[0] = c;
            tok_buf[1] = line_buf[pos + 2];
            tok_buf[2] = line_buf[pos + 3];
            tok_buf[3] = line_buf[pos + 4];
            tok_buf[4] = '\0';
            if (compare_null_terminated_strings(tok_buf,&DAT_105a95c0/*ROM: "****"*/) != 0) {
              if (((uint)(out_size / 2) & 0xffffU) <= (uint)addr) {
                error = true;
                break;
              }
              uint val = allocate_buffer_with_status(tok_buf,(uint32_t *)0x0,0x10);
              out[addr * 2] = (char)((val & 0xffff) >> 8);
              out[addr * 2 + 1] = (char)(val & 0xffff);
            }
            addr = (addr + 1) & 0xffff;
            pos += 5;
          }
          else if ((line_buf[pos + 3] == '"') && (width_mode != 1)) {
            /* 2-hex-digit token — write 8-bit lens byte */
            width_mode = 2;
            tok_buf[0] = c;
            tok_buf[1] = line_buf[pos + 2];
            tok_buf[2] = '\0';
            if (compare_null_terminated_strings(tok_buf,&DAT_105a95c8/*ROM: "**"*/) != 0) {
              if (out_size <= addr) {
                error = true;
                break;
              }
              int val = allocate_buffer_with_status(tok_buf,(uint32_t *)0x0,0x10);
              out[addr] = (char)val;
            }
            addr = (addr + 1) & 0xffff;
            pos += 3;
          }
          else if ((c == '!') || (c == ';')) break;
        }
        pos++;
      } while (line_buf[pos] != '\0');
    }
    csv += line_len;
  } while(true);
}
