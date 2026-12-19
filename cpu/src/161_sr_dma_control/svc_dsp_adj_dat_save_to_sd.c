/* @k10d svc_dsp_adj_dat_save_to_sd @ 0x10470158
 * ServiceCtrl: reads DSP adj blocks 3 & 0x85 (0x12000 B) via SRAM table 0xa7, writes to SD.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t svc_dsp_adj_dat_save_to_sd(uint32_t param_1,void *param_2)

{
  void *sram_buf;
  uint32_t adj_table;
  int heap_buf;
  int ok;
  int sd_fs;

  uint32_t result;

  sram_buf = (void *)get_or_init_sram_buffer_104277bc();
  adj_table = read_table_entry_field(sram_buf, 0xa7);
  result = 0;
  heap_buf = heap_alloc_2(0x12000);
  ok = copy_buffer_with_length_check(adj_table, 3, heap_buf, 0x1000);
  if ((ok == 0) && (ok = copy_buffer_with_length_check(adj_table, 0x85, heap_buf + 0x2000, 0x8000), ok == 0)) {
    sd_fs = get_or_create_camera_object();
    uint32_t handle;
    if (sdfs_open((void *)sd_fs, param_2, 0, &handle) != 0) {
      sdfs_write((void *)sd_fs, handle, (void *)heap_buf, 0x12000);
      sdfs_close((void *)sd_fs, handle);
    }
  }
  heap_free_2((void *)(uintptr_t)(heap_buf));
  return result;
}
