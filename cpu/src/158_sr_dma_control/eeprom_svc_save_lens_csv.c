/* @k10d eeprom_svc_save_lens_csv @ 0x1046e46e
 * name: verified (ROM-verified: LENS 8-bit EEPROM save to CSV, SPI 0x67)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Reads the lens 8-bit EEPROM via CPUCOM SPI 0x67, formats as CSV hex
 *   ("; 00 01...", "%02X"), and writes to the SD card file.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Instruction at (ram,0x1046e4f2) overlaps instruction at (ram,0x1046e4f0)
    */

int eeprom_svc_save_lens_csv(int param_1,void *param_2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  char *line_buf;
  uint8_t *cell_buf;
  uint8_t *eeprom_buf;
  int eeprom_size = 0x800;
  uint32_t handle = 0;
  int ok;
  char *addr_str;
  uint row_count;
  uint row;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  line_buf = (char *)heap_alloc_2(0x400);
  cell_buf = (uint8_t *)heap_alloc_2(0x200);
  sd_fs = sdfs_from_camera();
  call_with_offset_lock_10480e32(sd_fs,param_2);
  ok = sdfs_open(sd_fs, param_2, 0, &handle);
  if (ok != 0) {
    eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
    cfg.offset = 0;
    cfg.size = (uint16_t)eeprom_size;
    cfg.buffer = eeprom_buf;
    reset_subobject_at_offset_0x2c_104706a0(param_1);
    addr_str = (char *)0x1;
    call_subroutine_and_flag_on_error(param_1,&cfg,1);
    reset_subobject_at_offset_0x2c_104706b2(param_1);
    row_count = (uint)(eeprom_size / 16);
    if (0 < row_count) {
      for (row = 0; row < row_count; row++) {
        /* Every 16th row: write header line */
        if ((row & 0xf) == 0) {
          format_string_to_buffer_10545140(line_buf,(char *)0x105a93b0/*ROM*/,addr_str,&handle);
          format_string_to_buffer_10545140(cell_buf,(char *)0x105a940c/*ROM*/,addr_str,&handle);
          copy_string_to_buffer(line_buf,cell_buf);
          format_string_to_buffer_10545140(cell_buf,(char *)0x105a9468/*ROM*/,addr_str,&handle);
          copy_string_to_buffer(line_buf,cell_buf);
          sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
        }
        /* Write 16 8-bit bytes as CSV hex */
        format_string_to_buffer_10545140(line_buf,(char *)0x105a94c4/*ROM*/,(void *)(uintptr_t)(row * 0x10),&handle);
        {
          int col;
          for (col = 0; col < 16; col++) {
            format_string_to_buffer_10545140(cell_buf,
              (col == 15) ? (char *)0x105a9548/*ROM: \"%02X\"\r\n*/ : (char *)0x105a94d0/*ROM: \"%02X\","*/,
              (void *)(uintptr_t)eeprom_buf[row * 16 + col]);
            copy_string_to_buffer(line_buf,cell_buf);
          }
        }
        sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
      }
    }
    /* Write footer */
    format_string_to_buffer_10545140(line_buf,(char *)0x105a9554/*ROM*/,addr_str,&handle);
    sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
    heap_free_2((void *)eeprom_buf);
    sdfs_close(sd_fs, handle);
  }
  heap_free_2((void *)line_buf);
  heap_free_2((void *)cell_buf);
  return ok;
}
