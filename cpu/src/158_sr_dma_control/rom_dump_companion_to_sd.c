/* @k10d rom_dump_companion_to_sd @ 0x1046eea6
 * name: verified (ROM-verified: COMPANION 256 KiB ROM dumper to SD)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Dumps 256 KiB of companion ROM to SD card in 16 x 16 KiB chunks
 *   from 0x0C0000..0x0FFFFF -> CPU_ROM_STORE. Service menu item 7.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int rom_dump_companion_to_sd(int param_1,void *param_2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  uint8_t *rom_buf;
  uint32_t handle = 0;
  int ok;
  uint chunk;
  uint rom_addr;
  uint16_t err_cmd[4];

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  sd_fs = sdfs_from_camera();
  call_with_offset_lock_10480e32(sd_fs,param_2);
  ok = sdfs_open(sd_fs, param_2, 0, &handle);
  if (ok != 0) {
    reset_subobject_at_offset_0x2c_104706a0(param_1);
    rom_buf = (uint8_t *)heap_alloc_2(0x4000);
    rom_addr = CPU_ROM_STORE;
    cfg.size = 0x4000;
    cfg.buffer = rom_buf;
    for (chunk = 0; chunk < 16; chunk++) {
      cfg.offset = rom_addr;
      ok = dispatch_event_with_timeout_1046f01e(param_1,&cfg.offset);
      if (ok == 0) break;
      sdfs_write(sd_fs, handle, rom_buf, 0x4000);
      rom_addr += 0x4000;
    }
    sdfs_close(sd_fs, handle);
    heap_free_2((void *)rom_buf);
    reset_subobject_at_offset_0x2c_104706b2(param_1);
  }
  if (ok == 0) {
    err_cmd[0] = 0;
    err_cmd[1] = 7;
    err_cmd[2] = 0;
    err_cmd[3] = 0xff;
    sr_dma_command(param_1,5,3,(void*)(&DAT_105a95cc/*ROM*/),err_cmd[1],err_cmd[3]);
  }
  return ok;
}
