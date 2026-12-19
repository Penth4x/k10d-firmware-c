/* @k10d rom_dump_main_flash_to_sd @ 0x1046efa8
 * name: verified (ROM-verified: MAIN 8 MiB FLASH ROM dumper to SD)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Dumps 8 MiB of main flash ROM to SD card: 0x10000000 len 0x800000 -> DSP_ROM_STORE.
 *   Service menu item 8.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int rom_dump_main_flash_to_sd(uint32_t param_1,void *param_2)

{
  void *sd_fs;
  uint32_t handle = 0;
  int ok;

  sd_fs = sdfs_from_camera();
  call_with_offset_lock_10480e32(sd_fs,param_2);
  ok = sdfs_open(sd_fs, param_2, 0, &handle);
  if (ok != 0) {
    /* Write 8 MiB of main flash ROM to SD card */
    sdfs_write(sd_fs, handle, (void *)DSP_ROM_STORE, 0x800000);
    sdfs_close(sd_fs, handle);
  }
  return ok;
}
