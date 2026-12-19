/* @k10d eeprom_svc_load_verify_lens_csv @ 0x1046e95c
 * name: verified (ROM-verified: LENS 8-bit EEPROM load + verify from CSV)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Loads lens 8-bit EEPROM from CSV, writes back via CPUCOM SPI 0x67, re-reads and
 *   compares byte-by-byte. Preserves exact 0x800 byte-compare verify loop.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Instruction at (ram,0x1046e9d6) overlaps instruction at (ram,0x1046e9d4)
    */

bool eeprom_svc_load_verify_lens_csv(int param_1,void *param_2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  uint8_t *csv_buf;
  uint8_t *eeprom_buf;
  uint8_t *verify_buf;
  int eeprom_size = 0x800;
  uint32_t handle = 0;
  int ok;
  bool verified;
  char osd_buf[80];
  uint16_t cmd[4];
  cls_105ab468 file_obj;
  int i;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  sd_fs = sdfs_from_camera();
  sr_dma_command(param_1,3,5,(void*)(0x105a9558/*ROM*/),7,0xff);
  cls_105ab468_new(&file_obj);
  ok = call_with_offset_lock_1048101c(sd_fs,param_2,&file_obj);
  if (ok == 0) {
    return false;
  }
  cfg.buffer = &handle;
  ok = sdfs_open(sd_fs, param_2, 1, &handle);
  if (ok == 0) {
    return false;
  }
  csv_buf = (uint8_t *)heap_alloc_2(file_obj.field_0x10 + 1);
  sdfs_read(sd_fs, handle, csv_buf, file_obj.field_0x10);
  sdfs_close(sd_fs, handle);
  reset_subobject_at_offset_0x2c_104706a0(param_1);
  csv_buf[file_obj.field_0x10] = 0;
  eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
  cfg.offset = 0;
  cfg.size = (uint16_t)eeprom_size;
  cfg.buffer = eeprom_buf;
  call_subroutine_and_flag_on_error(param_1,&cfg,1);
  verified = eeprom_svc_parse_csv_hex(param_1,(int)eeprom_buf,eeprom_size,(int)csv_buf);
  if (verified) {
    /* Write CSV data back to EEPROM */
    cfg.offset = 0;
    cfg.size = (uint16_t)eeprom_size;
    cfg.buffer = eeprom_buf;
    call_subroutine_and_set_flag(param_1,&cfg,1);
    /* Re-read and verify */
    verify_buf = (uint8_t *)heap_alloc_2(eeprom_size);
    cfg.offset = 0;
    cfg.size = (uint16_t)eeprom_size;
    cfg.buffer = verify_buf;
    call_subroutine_and_flag_on_error(param_1,&cfg,1);
    /* Exact stock verify loop: compare byte-by-byte */
    for (i = 0; i < eeprom_size; i++) {
      format_string_to_buffer_10545140(osd_buf,(char *)0x105a9560/*ROM*/,(void *)(uintptr_t)i,eeprom_buf);
      cmd[0] = 0;
      cmd[1] = 7;
      cmd[2] = 0;
      cmd[3] = 0xff;
      sr_dma_command(param_1,3,1,osd_buf,cmd[1],cmd[3]);
      if (eeprom_buf[i] != verify_buf[i]) {
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a9574/*ROM*/,(void *)(uintptr_t)i,eeprom_buf);
        cmd[0] = 0;
        cmd[1] = 7;
        cmd[2] = 0;
        cmd[3] = 0xff;
        sr_dma_command(param_1,4,1,osd_buf,cmd[1],cmd[3]);
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a9588/*ROM*/,
          (void *)(uintptr_t)verify_buf[i],(void *)(uintptr_t)eeprom_buf[i]);
        cmd[0] = 0;
        cmd[1] = 7;
        cmd[2] = 0;
        cmd[3] = 0xff;
        sr_dma_command(param_1,5,1,osd_buf,cmd[1],cmd[3]);
        verified = false;
        break;
      }
    }
    heap_free_2((void *)verify_buf);
  }
  else {
    format_string_to_buffer_10545140(osd_buf,(char *)0x105a959c/*ROM*/,(void *)(uintptr_t)eeprom_size,csv_buf);
    cmd[0] = 0;
    cmd[1] = 4;
    cmd[2] = 0;
    cmd[3] = 7;
    sr_dma_command(param_1,5,3,osd_buf,cmd[1],cmd[3]);
  }
  heap_free_2((void *)eeprom_buf);
  heap_free_2((void *)csv_buf);
  reset_subobject_at_offset_0x2c_104706b2(param_1);
  if (verified) {
    cmd[0] = 0;
    cmd[1] = 0;
    cmd[2] = 0;
    cmd[3] = 0xff;
    sr_dma_command(param_1,4,5,(void*)(0x105a95b4/*ROM*/),cmd[1],cmd[3]);
  }
  check_kernel_call_success_10459fea(0x7d0);
  update_field_at_offset_0x20(param_1);
  cls_105ab468_delete(&file_obj,2);
  return verified;
}
