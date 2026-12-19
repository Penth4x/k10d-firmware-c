/* @k10d modset_file_exists_check @ 0x1048734e
 * name: verified (ROM-verified: MODSET.TXT Parser — checks if MODSET.TXT exists on SD card)
 * unit: 183_settings_registry
 * purpose:
 *   Returns nonzero iff MODSET.TXT exists in the card root: deobfuscates the filename
 *   (XOR-0x29 at MODSET_FILENAME_XOR_ROM) into a 0xf-byte name and does an FS directory lookup.
 *   This presence test is what makes the secret ROM/EEPROM dumper menu item appear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs.h"
#include "modset_parser.h"

uint32_t modset_file_exists_check(uint32_t raw_self)

{
  void *filename_buf;
  void *sd_fs;
  cls_105ab468 lock_obj;
  uint32_t exists_result;

  filename_buf = (void *)heap_alloc_2(MODSET_FILENAME_LEN);
  FUN_10486a2c(raw_self, (int)(MODSET_FILENAME_XOR_ROM), (int)(filename_buf), (int)(MODSET_FILENAME_LEN));
  sd_fs = sdfs_from_camera();
  cls_105ab468_new(&lock_obj);
  exists_result = call_with_offset_lock_1048101c(sd_fs, filename_buf, &lock_obj);
  heap_free_2((void *)filename_buf);
  cls_105ab468_delete(&lock_obj, 2);
  return exists_result;
}
