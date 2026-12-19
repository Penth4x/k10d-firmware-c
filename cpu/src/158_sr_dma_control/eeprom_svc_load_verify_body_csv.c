/* @k10d eeprom_svc_load_verify_body_csv @ 0x1046e07c
 * name: verified (ROM-verified: BODY 16-bit EEPROM load + verify from CSV)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Loads body 16-bit EEPROM from CSV, writes back via CPUCOM SPI 0x62, re-reads and
 *   compares. Preserves exact stock verify loop `for (i = 0; i < eeprom_size / 2; i++)`
 *   comparing [i] and [i+1]. arg3=show_osd.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Instruction at (ram,0x1046e0fa) overlaps instruction at (ram,0x1046e0f8)
    */

int eeprom_svc_load_verify_body_csv(int param_1,int param_2,int show_osd)

{
  EepromTransferReq cfg;
  void *sd_fs;
  uint8_t *csv_buf;
  uint8_t *eeprom_buf;
  uint8_t *verify_buf;
  int eeprom_size = 0;
  uint32_t handle = 0;
  int ok = 0;
  char osd_buf[80];
  cls_105ab468 file_obj;
  int i;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  sd_fs = sdfs_from_camera();
  if (show_osd != 0) {
    sr_dma_command(param_1,3,5,(void*)(0x105a9340/*ROM: "Wait..."*/),7,0xff);
  }
  cls_105ab468_new(&file_obj);
  ok = call_with_offset_lock_1048101c(sd_fs,(void *)param_2,&file_obj);
  if (ok != 0) {
    ok = sdfs_open(sd_fs, (void *)param_2, 1, &handle);
    if (ok != 0) {
      csv_buf = (uint8_t *)heap_alloc_2(file_obj.field_0x10 + 1);
      ok = sdfs_read(sd_fs, handle, csv_buf, file_obj.field_0x10);
      sdfs_close(sd_fs, handle);
      eeprom_size = eeprom_svc_size_code_to_bytes(param_1);
      if ((ok != 0) && (0 < eeprom_size) && (eeprom_size < 0x801)) {
        reset_subobject_at_offset_0x2c_104706a0(param_1);
        csv_buf[file_obj.field_0x10] = 0;
        eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
        cfg.offset = 0;
        cfg.size = (uint16_t)eeprom_size;
        cfg.buffer = eeprom_buf;
        call_subroutine_and_flag_on_error(param_1,&cfg,0);
        ok = eeprom_svc_parse_csv_hex(param_1,(int)eeprom_buf,eeprom_size,(int)csv_buf);
        if (ok == 0) {
          if (show_osd != 0) {
            format_string_to_buffer_10545140(osd_buf,(char *)0x105a938c/*ROM*/,(void *)(uintptr_t)eeprom_size,csv_buf);
            sr_dma_command(param_1,5,3,osd_buf,4,7);
          }
        }
        else {
          /* Write CSV data back to EEPROM */
          cfg.offset = 0;
          cfg.size = (uint16_t)eeprom_size;
          cfg.buffer = eeprom_buf;
          call_subroutine_and_set_flag(param_1,&cfg,0);
          request_twai_object(param_1);
          /* Re-read and verify */
          verify_buf = (uint8_t *)heap_alloc_2(eeprom_size);
          cfg.offset = 0;
          cfg.size = (uint16_t)eeprom_size;
          cfg.buffer = verify_buf;
          call_subroutine_and_flag_on_error(param_1,&cfg,0);
          /* Exact stock verify loop: compare word-by-word */
          for (i = 0; i < eeprom_size / 2; i++) {
            if (show_osd != 0) {
              format_string_to_buffer_10545140(osd_buf,(char *)0x105a9348/*ROM: "Verify Address:%04X"*/,(void *)(uintptr_t)i,eeprom_buf);
              sr_dma_command(param_1,3,1,osd_buf,7,0xff);
            }
            if ((eeprom_buf[i] != verify_buf[i]) || (eeprom_buf[i+1] != verify_buf[i+1])) {
              if (show_osd != 0) {
                format_string_to_buffer_10545140(osd_buf,(char *)0x105a935c/*ROM*/,(void *)(uintptr_t)i,eeprom_buf);
                sr_dma_command(param_1,4,1,osd_buf,7,0xff);
                format_string_to_buffer_10545140(osd_buf,(char *)0x105a9370/*ROM*/,
                  (void *)(uintptr_t)verify_buf[i],(void *)(uintptr_t)verify_buf[i+1],
                  (void *)(uintptr_t)eeprom_buf[i],(void *)(uintptr_t)eeprom_buf[i+1]);
                sr_dma_command(param_1,5,1,osd_buf,7,0xff);
              }
              ok = 0;
              break;
            }
          }
          heap_free_2((void *)verify_buf);
        }
        heap_free_2((void *)eeprom_buf);
        reset_subobject_at_offset_0x2c_104706b2(param_1);
      }
      heap_free_2((void *)csv_buf);
    }
  }
  if ((ok != 0) && (show_osd != 0)) {
    sr_dma_command(param_1,4,5,(void*)(0x105a93a4/*ROM*/),0,0xff);
  }
  check_kernel_call_success_10459fea(0x7d0);
  if (show_osd != 0) {
    update_field_at_offset_0x20(param_1);
  }
  cls_105ab468_delete(&file_obj,2);
  return ok;
}
