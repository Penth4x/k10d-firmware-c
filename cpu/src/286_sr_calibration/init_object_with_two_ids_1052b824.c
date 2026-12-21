/* @k10d init_object_with_two_ids_1052b824 @ 0x1052b824
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Initializes an 8-byte object by copying data from two source buffers into local
 *   temporaries and then into the target.
 * summary:
 *   The function takes a target pointer (param_1) and a source pointer (param_2). It calls
 *   osd_display_driver_get_layer_b_rect and osd_display_driver_get_layer_a_rect to populate local stack
 *   buffers, copies 16 bytes between them, and then calls
 *   check_call_result_is_zero_1045bf0e, destroy_text_widget, and copy_struct_via_stack to
 *   process the data. Finally, it copies 8 bytes from the processed local buffer to the
 *   target object pointed to by param_1. The callers are constructors for two small classes
 *   (0x1c bytes), suggesting this function initializes the core 8-byte payload of these
 *   objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "osd_display_driver.h"

/* WARNING: Type propagation algorithm not settling */

void init_object_with_two_ids_1052b824(void *obj, uint32_t *id_ptr)

{
  uint32_t *cfg_word1;
  int next_off;
  int off;
  uint8_t id_buf[12];
  uint32_t cfg_block[5];
  uint8_t tmp_buf[20];
  uint32_t ctx_block[7];

  osd_display_driver_get_layer_b_rect(id_buf,(OsdDisplayDriver *)(uintptr_t)((void *)*id_ptr));
  osd_display_driver_get_layer_a_rect(ctx_block + 1,(OsdDisplayDriver *)(uintptr_t)((void *)*id_ptr));
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)((int)cfg_block + off) = *(uint32_t *)((int)ctx_block + off);
    off = next_off;
  } while (next_off != 0);
  cfg_word1 = cfg_block + 1;
  gui_bounds_not_equals((const GuiBounds *)(const void *)id_buf, (const GuiBounds *)(const void *)cfg_word1);
  gui_bounds_delete((GuiBounds *)(void *)cfg_word1, 2);
  gui_bounds_delete((GuiBounds *)(void *)id_buf, 2);
  osd_display_driver_get_layer_b_rect(cfg_block + 1,(OsdDisplayDriver *)(uintptr_t)((void *)*id_ptr));
  gui_bounds_get_size((GuiSize *)(void *)tmp_buf, (const GuiBounds *)(const void *)cfg_word1);
  gui_bounds_delete((GuiBounds *)(void *)cfg_word1, 2);
  /* the result is the 8-byte struct copy_struct_via_stack left in tmp_buf (stock: cfg_block and
   * tmp_buf are adjacent frame slots, and the decompile read it as cfg_block + 0x14 / + 0x18) */
  ((uint32_t *)obj)[1] = ((uint32_t *)tmp_buf)[1];
  ((uint32_t *)obj)[0] = ((uint32_t *)tmp_buf)[0];
  return;
}
