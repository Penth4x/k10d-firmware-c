/* @k10d dispatch_virtual_event_with_payload @ 0x1036da2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_virtual_event_with_payload(int param_1)

{
  cls_10557d80 *obj = (cls_10557d80 *)param_1;

  struct {
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
  } event_cfg;
  uint32_t word_val;
  uint32_t scratch_buf[4];
  int vtbl;

  /* each line reloads obj+0x24c independently (matches original, no CSE) */
  event_cfg.uStack_28 = *(uint32_t *)((int)*(uint32_t *)obj->_tail * 0x214 + 0x80015f38);
  event_cfg.uStack_24 = *(uint32_t *)((int)*(uint32_t *)obj->_tail * 0x214 + 0x80015f3c);
  event_cfg.uStack_20 = *(uint32_t *)((int)*(uint32_t *)obj->_tail * 0x214 + 0x80015f40);

  copy_two_words_from_param2((int)scratch_buf,
                             (int)*(uint32_t *)obj->_tail * 0x214 + 0x80015f18);

  word_val = return_first_word_1045c514(scratch_buf);
  event_cfg.uStack_1c = (short)word_val;

  word_val = read_struct_field_at_offset_4(scratch_buf);
  event_cfg.uStack_1a = (short)word_val;

  vtbl = *(int *)obj->field_0x70;

  ((vtbl_entry *)vtbl)[19].fn(
      (int)vtbl + (int)((vtbl_entry *)vtbl)[19].adj,
      *(uint32_t *)obj->_tail,
      &event_cfg.uStack_28);

  free_heap_if_flagged_1045c402(scratch_buf, 2);
}
