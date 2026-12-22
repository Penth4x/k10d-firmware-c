/* @k10d dispatch_mode_transition_10364bdc @ 0x10364bdc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state flag and dispatches to one of two setup routines based on a mode value.
 * summary:
 *   The function reads a byte from a sub-object at offset 0x1c and checks a global flag. If
 *   conditions are met, it calls check_and_send_status_packet_10364e9e to get a mode value.
 *   If the mode is 1, it initializes two pointers and calls
 *   retry_operation_five_times_10364f94 three times with indices 0, 1, and 2. If the mode
 *   is 2, it calls init_object_with_three_params_10364e66. Finally, if another global flag
 *   is set, it performs additional setup involving register_menu_item_with_data_10385198
 *   and set_menu_item_flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "gui_size.h"
#include "cluster_map2.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_transition_10364bdc(cls_10559218 *obj)

{
  struct {
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
  } menu_cfg;
  uint16_t entry_half;
  int sub_obj_ptr;
  uint state_byte_u;
  int entry_ptr;
  uint32_t word_val;
  cls_10559218 *menu_item;
  uint32_t *pair_buf;
  uint8_t pair_buf_raw[8];
  uint32_t word_buf[4];
  uint8_t state_byte;

  pair_buf = (uint32_t *)pair_buf_raw;
  sub_obj_ptr = (int)obj + 0x1c;
  state_byte = read_byte_at_offset_five_1051e50e(sub_obj_ptr);
  state_byte_u = (uint)state_byte;
  read_array_element_at_offset(sub_obj_ptr, state_byte_u);
  entry_ptr = read_array_element_at_offset(sub_obj_ptr, state_byte_u);
  entry_half = *(uint16_t *)(entry_ptr + 2);
  entry_ptr = read_array_element_at_offset(sub_obj_ptr, state_byte_u);
  if ((*(char *)(entry_ptr + 4) == '\0') &&
      (*(char *)(state_byte_u * 0x214 + -0x7ffe9ed8) != '\0')) {
    write_six_param_config_block_10364da4((int)obj);
    entry_ptr = check_and_send_status_packet_10364e9e(obj);
    if (entry_ptr == 1) {
      *pair_buf = 0x80015af0/*SDRAM*/;
      pair_buf[1] = 0x800158dc/*SDRAM*/;
      entry_ptr = retry_operation_five_times_10364f94(obj, 0, (void *)0x80018058/*SDRAM*/,
          0x80015d04/*SDRAM*/, *pair_buf, pair_buf[1]);
      if (entry_ptr == 0) {
        *pair_buf = 0x80015af0/*SDRAM*/;
        pair_buf[1] = 0x800158dc/*SDRAM*/;
        entry_ptr = retry_operation_five_times_10364f94(obj, 1, (void *)0x80018058/*SDRAM*/,
            0x80015d04/*SDRAM*/, *pair_buf, pair_buf[1]);
        if (entry_ptr == 0) {
          *pair_buf = 0x80015af0/*SDRAM*/;
          pair_buf[1] = 0x800158dc/*SDRAM*/;
          entry_ptr = retry_operation_five_times_10364f94(obj, 2, (void *)0x80018058/*SDRAM*/,
              0x80015d04/*SDRAM*/, *pair_buf, pair_buf[1]);
          if (entry_ptr == 0) {
            invoke_virtual_slot2_on_three_objects((void *)(obj));
          }
        }
      }
    }
    else if (entry_ptr == 2) {
      init_object_with_three_params_10364e66(obj);
    }
    if (DAT_80015f14/*SDRAM*/ != '\0') {
      menu_cfg.uStack_28 = _DAT_80015d24/*SDRAM*/;
      menu_cfg.uStack_24 = _DAT_80015d28/*SDRAM*/;
      menu_cfg.uStack_20 = _DAT_80015d2c/*SDRAM*/;
      copy_two_words_from_param2((int)word_buf, -0x7ffea2fc);
      word_val = gui_size_get_width((const GuiSize *)(const void *)word_buf);
      menu_cfg.uStack_1c = (short)word_val;
      word_val = gui_size_get_height((const GuiSize *)(const void *)word_buf);
      menu_item = (cls_10559218 *)((int)obj + 0x1b4);
      menu_cfg.uStack_1a = (uint16_t)word_val;
      register_menu_item_with_data_10385198(menu_item, 1, &menu_cfg.uStack_28);
      sub_obj_ptr = read_array_element_at_offset(sub_obj_ptr, state_byte_u);
      state_byte = *(byte *)(sub_obj_ptr + 4);
      sub_obj_ptr = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)((int *)((int)obj + 0x224)), (int)(entry_half));
      set_menu_item_flags(menu_item, (uint)state_byte, (uint)(sub_obj_ptr == 1));
      *(uint32_t *)((int)obj + 0x204) = 2;
      call_helper_on_struct_field_1036c46c();
      call_helper_on_struct_field_1036c41a(obj, menu_item, 1);
      gui_size_delete((GuiSize *)(void *)word_buf, 2);
    }
  }
  return;
}
