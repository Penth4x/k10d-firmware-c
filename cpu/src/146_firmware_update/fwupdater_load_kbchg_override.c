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

void fwupdater_load_kbchg_override(void *param_1)
{
  FwUpdater *obj = (FwUpdater *)param_1;
  bool ok;
  byte *buf;
  ushort lcd_col;
  void *file_size;
  int result;
  uint32_t *params;
  uint8_t local_28[8];
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t file_handle;
    void *file_size;
  } frame_;

  params = (uint32_t *)local_28;
  frame_.file_handle = 0;
  frame_.file_size = (void *)0x0;

  /* Open C:\KBCHG.BIN and get its size via sd_fs_obj vtable[5]. */
  ok = call_helper_with_temp_object((int)param_1, s_C__KBCHG_BIN_1054740a, (void *)(&frame_.file_size));
  if ((ok) &&
     (result = **(int **)((int)param_1 + 0x248),
     result = (((vtbl_entry *)(result))[5].fn)
                       ((int)*(int **)((int)param_1 + 0x248) + (int)((vtbl_entry *)(result))[5].adj,
                        s_C__KBCHG_BIN_1054740a, 1, &frame_.file_handle), result != 0)) {
    /* Allocate buffer and read file contents via vtable[7]. */
    buf = (byte *)heap_alloc_2((int)frame_.file_size + 1);
    result = **(int **)((int)param_1 + 0x248);
    file_size = frame_.file_size;
    result = (((vtbl_entry *)(result))[7].fn)
                      ((int)*(int **)((int)param_1 + 0x248) + (int)((vtbl_entry *)(result))[7].adj,
                       frame_.file_handle, buf, frame_.file_size);
    if (result != 0) {
      /* Null-terminate and parse the model number. */
      buf[(int)frame_.file_size] = 0;
      count_lens_fw_update_chars(buf, (void *)(&DAT_105a8070/*ROM*/), (char *)((int)param_1 + 0x25c), file_size);

      /* Draw "KB" on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 1;
      *(uint16_t *)((int)params + 2) = 4;
      forward_params_to_helper_1046a5be(param_1, 2, (uint)lcd_col, (void *)(&DAT_105a8074/*ROM*/), *(uint16_t *)((int)params + 2));

      /* Draw "%03d" (model number) on LCD row 2. */
      file_size = *(void **)((int)param_1 + 0x25c);
      lcd_col = _DAT_800042d0/*SDRAM*/ + 3;
      *params = (uint32_t)(&DAT_105a8078/*ROM*/);
      *(uint16_t *)((int)params + 6) = 4;
      build_and_send_param_struct_1046a60e(param_1, 2, (uint)lcd_col, file_size, (char *)*params, *(uint16_t *)((int)params + 6));

      /* Draw " DETECT.   " on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 6;
      *(uint16_t *)((int)params + 2) = 4;
      forward_params_to_helper_1046a5be(param_1, 2, (uint)lcd_col, (void *)(&DAT_105a8080/*ROM*/), *(uint16_t *)((int)params + 2));
    }

    /* Close the file via vtable[6] and free the buffer. */
    result = **(int **)((int)param_1 + 0x248);
    (((vtbl_entry *)(result))[6].fn)
              ((int)*(int **)((int)param_1 + 0x248) + (int)((vtbl_entry *)(result))[6].adj, frame_.file_handle);
    heap_free_2((void *)buf);
  }
}
