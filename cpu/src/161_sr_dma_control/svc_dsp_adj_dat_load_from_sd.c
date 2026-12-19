/* @k10d svc_dsp_adj_dat_load_from_sd @ 0x10470228
 * ServiceCtrl: reads 0x12000 B from SD via sdfs_*, writes DSP adj blocks 3 & 0x85.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

bool svc_dsp_adj_dat_load_from_sd(uint32_t param_1,void *param_2)

{
  int sd_fs;
  int handle;
  bool ok;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes) */
    cls_105ab468 cStack_2c;  /* +0x00 */
    uint32_t uStack_c;  /* +0x20 */
  } _cfg_2c;

  sd_fs = get_or_create_camera_object();
  cls_105ab468_new(&_cfg_2c.cStack_2c);
  handle = call_with_offset_lock_1048101c(*(int **)(sd_fs + 0xc), param_2, &_cfg_2c.cStack_2c);
  ok = false;
  if ((handle != 0) && (_cfg_2c.cStack_2c.field_0x10 == 0x12000)) {
    uint32_t sdfs_handle;
    if (sdfs_open((void *)sd_fs, param_2, 1, &sdfs_handle) != 0) {
      int heap_buf = heap_alloc_2(0x12000);
      sdfs_read((void *)sd_fs, sdfs_handle, (void *)heap_buf, 0x12000);
      sdfs_close((void *)sd_fs, sdfs_handle);
      void *sram_buf = (void *)get_or_init_sram_buffer_104277bc();
      uint32_t adj_table = read_table_entry_field(sram_buf, 0xa7);
      copy_buffer_with_clamped_length(adj_table, 3, heap_buf, 0x1000);
      ok = copy_buffer_with_clamped_length(adj_table, 0x85, heap_buf + 0x2000, 0x8000) == 0;
      heap_free_2((cls_105c0074 *)(heap_buf));
    }
  }
  cls_105ab468_delete(&_cfg_2c.cStack_2c, 2);
  return ok;
}
