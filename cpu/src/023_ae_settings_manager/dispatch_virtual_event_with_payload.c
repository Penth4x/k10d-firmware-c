/* @k10d dispatch_virtual_event_with_payload @ 0x1036da2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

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
  event_cfg.uStack_28 = *(uint32_t *)((int)obj->_tail * 0x214 + 0x80015f38);
  event_cfg.uStack_24 = *(uint32_t *)((int)obj->_tail * 0x214 + 0x80015f3c);
  event_cfg.uStack_20 = *(uint32_t *)((int)obj->_tail * 0x214 + 0x80015f40);

  copy_two_words_from_param2((int)scratch_buf,
                             (int)obj->_tail * 0x214 + 0x80015f18);

  word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  event_cfg.uStack_1c = (short)word_val;

  word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  event_cfg.uStack_1a = (short)word_val;

  vtbl = *(int *)obj->field_0x70;

  ((vtbl_entry *)vtbl)[19].fn(
      (int)obj->field_0x70 + (int)((vtbl_entry *)vtbl)[19].adj,
      obj->_tail,
      &event_cfg.uStack_28);

  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
}
