/* @k10d fwupdater_init_kb_paths @ 0x10467b06
 * name: verified (structural evidence: XOR-0xb4 decode of C:\KB421.BIN/KB421C.BIN/KB421B.BIN into FwUpdater+0x264/0x274/0x284)
 * unit: 146_firmware_update
 * purpose:
 *   Initializes the FwUpdater's KB firmware path fields by decoding three XOR-0xb4 obfuscated
 *   ROM tables into kb_main_path, kb_companion_c_path, and kb_both_path. Also populates
 *   sd_fs_obj (from camera object), notify_obj + table_0x8a_val (from SRAM config table),
 *   sensor_field (from sensor singleton), and formats the kernel ID into the cfg buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void fwupdater_init_kb_paths(void *param_1, uint32_t param_2, uint32_t param_3, void *cfg)
{
  FwUpdater *obj = (FwUpdater *)param_1;
  struct {
    uint8_t cfg_hi;
    uint8_t cfg_mid;
    uint8_t cfg_lo;
    uint8_t _pad[1];
  } cfg_buf;
  int i;

  /* Populate SD filesystem object from camera object (+0xc). */
  obj->sd_fs_obj = *(void **)(get_or_create_camera_object() + 0xc);

  /* Populate notify_obj and table_0x8a_val from SRAM config table entries 0x7f and 0x8a. */
  obj->notify_obj = (void *)read_table_entry_field(get_or_init_sram_buffer_104277bc(), 0x7f);
  obj->table_0x8a_val = read_table_entry_field(get_or_init_sram_buffer_104277bc(), 0x8a);

  /* Populate sensor_field from sensor singleton (+4). */
  obj->sensor_field = *(uint32_t *)(get_sensor_singleton() + 4);

  /* Clear kb_model_override. */
  obj->kb_model_override = 0;

  /* Format model ID into cfg buffer using "%03d" template. */
  format_string_to_buffer_10545140(&cfg_buf.cfg_hi, &DAT_105a8068/*ROM*/,
                                    get_kernel_object_id((int)&obj->model_info), cfg);

  /* Decode three XOR-0xb4 obfuscated KB path tables into the FwUpdater.
   * Each table is 16 bytes; the loop runs 4 iterations × 4 bytes = 16 bytes per path.
   * The decoded paths are:
   *   kb_main_path:         C:\KB421.BIN   (main CPU firmware)
   *   kb_companion_c_path:  C:\KB421C.BIN  (companion MCU firmware, type C)
   *   kb_both_path:         C:\KB421B.BIN  (both main + companion)
   */
  for (i = 0; i < 16; i += 4) {
    obj->kb_main_path[i]     = (uint8_t)(DAT_105a7fd8/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_companion_c_path[i] = (uint8_t)(DAT_105a7fe8/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_both_path[i]     = (uint8_t)(DAT_105a7ff8/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_main_path[i+1]   = (uint8_t)(DAT_105a7fd9/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_companion_c_path[i+1] = (uint8_t)(DAT_105a7fe9/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_both_path[i+1]   = (uint8_t)(DAT_105a7ff9/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_main_path[i+2]   = (uint8_t)(DAT_105a7fda/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_companion_c_path[i+2] = (uint8_t)(DAT_105a7fea/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_both_path[i+2]   = (uint8_t)(DAT_105a7ffa/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_main_path[i+3]   = (uint8_t)(DAT_105a7fdb/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_companion_c_path[i+3] = (uint8_t)(DAT_105a7feb/*ROM*/)[i] ^ FW_XOR_KEY;
    obj->kb_both_path[i+3]   = (uint8_t)(DAT_105a7ffb/*ROM*/)[i] ^ FW_XOR_KEY;
  }

  /* Overwrite the model number bytes (offsets [6][7][8] in each path) with the
   * formatted kernel ID from the cfg buffer.
   * "C:\\KB000.BIN" has C=0, :=1, \=2, \=3, K=4, B=5, 0=6, 0=7, 0=8 */
  obj->kb_main_path[6]     = cfg_buf.cfg_hi;
  obj->kb_companion_c_path[6] = cfg_buf.cfg_hi;
  obj->kb_both_path[6]     = cfg_buf.cfg_hi;
  obj->kb_main_path[7]     = cfg_buf.cfg_mid;
  obj->kb_companion_c_path[7] = cfg_buf.cfg_mid;
  obj->kb_both_path[7]     = cfg_buf.cfg_mid;
  obj->kb_main_path[8]     = cfg_buf.cfg_lo;
  obj->kb_companion_c_path[8] = cfg_buf.cfg_lo;
  obj->kb_both_path[8]     = cfg_buf.cfg_lo;
}
