/* @k10d fwupdater_load_kbchg_override @ 0x10467cec
 * name: verified (structural evidence: opens C:\KBCHG.BIN via sd_fs_obj vtable[5], reads via vtable[7], null-terminates, sscanf into kb_model_override, draws "KB%03d DETECT." on LCD)
 * unit: 146_firmware_update
 * purpose:
 *   Loads the C:\KBCHG.BIN override file from the SD card into a heap buffer, parses the
 *   model number via sscanf(buf, "%ld", &obj->kb_model_override), and draws "KB" + "%03d"
 *   + " DETECT.   " on LCD row 2 (cols _DAT_800042d0+1/+3/+6, color 4). The file is closed
 *   and the buffer freed after processing.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fwupdater_load_kbchg_override(void *raw_self)
{
  FwUpdater *obj = (FwUpdater *)raw_self;
  int result;
  byte *buf;
  ushort lcd_col;
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t file_handle;
    uint32_t file_size;
  } frame_;

  frame_.file_handle = 0;
  frame_.file_size = 0;

  /* Stat C:\KBCHG.BIN to get its size, then open it via sd_fs_obj. */
  result = call_helper_with_temp_object((int)raw_self, s_C__KBCHG_BIN_1054740a, (void *)(&frame_.file_size));
  if ((result != 0) &&
      (sdfs_open(obj->sd_fs_obj, s_C__KBCHG_BIN_1054740a, 1, &frame_.file_handle) != 0)) {
    /* Allocate buffer and read file contents. */
    buf = (byte *)heap_alloc_2((int)frame_.file_size + 1);
    result = sdfs_read(obj->sd_fs_obj, frame_.file_handle, buf, frame_.file_size);
    if (result != 0) {
      /* Null-terminate and parse the model number. */
      buf[frame_.file_size] = 0;
      count_lens_fw_update_chars(buf, (void *)(&DAT_105a8070/*ROM*/), (char *)&obj->kb_model_override, frame_.file_size);

      /* Draw "KB" on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 1;
      forward_params_to_helper_1046a5be(raw_self, 2, (uint)lcd_col, (void *)(&DAT_105a8074/*ROM*/), 4);

      /* Draw "%03d" (model number) on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 3;
      build_and_send_param_struct_1046a60e(raw_self, 2, (uint)lcd_col, (void *)obj->kb_model_override, (char *)(&DAT_105a8078/*ROM*/), 4);

      /* Draw " DETECT.   " on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 6;
      forward_params_to_helper_1046a5be(raw_self, 2, (uint)lcd_col, (void *)(&DAT_105a8080/*ROM*/), 4);
    }

    /* Close the file and free the buffer. */
    sdfs_close(obj->sd_fs_obj, frame_.file_handle);
    heap_free_2((void *)buf);
  }
}
