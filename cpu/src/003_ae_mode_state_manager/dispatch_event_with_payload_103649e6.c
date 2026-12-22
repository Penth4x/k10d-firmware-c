/* @k10d dispatch_event_with_payload_103649e6 @ 0x103649e6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 12-byte payload from a table, extracts two short fields, and invokes a virtual
 *   method on an object.
 * summary:
 *   The function reads a 12-byte structure from a memory location calculated via an index
 *   in param_1+0x214. It calls copy_two_words_from_param2 to populate a local buffer, then
 *   extracts two 16-bit values using return_first_word_1045c514 and
 *   read_struct_field_at_offset_4. It performs a virtual call on the object at param_1+0x70
 *   (slot at offset 0x9c) passing the index and the local payload. Finally, it calls
 *   free_heap_if_flagged_1045c402 with the buffer and a constant 2. The specific subsystem
 *   is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

void dispatch_event_with_payload_103649e6(cls_105575b0 *obj)

{
  struct {
    uint32_t word0;
    uint32_t word1;
    uint32_t word2;
    uint16_t short_a;
    uint16_t short_b;
  } payload;
  uint32_t word_val;
  uint32_t vtbl_obj;
  uint32_t scratch_buf[4];

  payload.word0 = *(uint32_t *)(*(int *)((uint8_t *)obj + 0x214) * 0x214 + -0x7ffea0c8);
  payload.word1 = *(uint32_t *)(*(int *)((uint8_t *)obj + 0x214) * 0x214 + -0x7ffea0c4);
  payload.word2 = *(uint32_t *)(*(int *)((uint8_t *)obj + 0x214) * 0x214 + -0x7ffea0c0);
  copy_two_words_from_param2((int)scratch_buf, *(int *)((uint8_t *)obj + 0x214) * 0x214 + -0x7ffea0e8);
  word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  payload.short_a = (short)word_val;
  word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  vtbl_obj = obj->field_0x70;
  payload.short_b = (short)word_val;
  (((vtbl_entry *)(*(uint32_t *)vtbl_obj))[19].fn)
            (vtbl_obj + (int)((vtbl_entry *)(*(uint32_t *)vtbl_obj))[19].adj,
             *(uint32_t *)((uint8_t *)obj + 0x214), &payload.word0);
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  return;
}
