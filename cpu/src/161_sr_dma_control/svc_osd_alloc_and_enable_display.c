/* @k10d svc_osd_alloc_and_enable_display @ 0x10470048
 * ServiceCtrl: allocates two 0x96000-byte OSD buffers, configures display, enables output.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_osd_alloc_and_enable_display(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  void *heap;
  uint32_t buf_a;
  int buf_b;
  int debug_mode;
  uint32_t display_state;

  heap = (void *)get_system_heap();
  buf_a = mempool_get_block(heap, (void *)0x96000, 0);
  self->osd_buf_a = buf_a;

  heap = (void *)get_system_heap();
  buf_b = mempool_get_block(heap, (void *)0x96000, 0);
  self->osd_buf_b = buf_b;

  if (((int)self->osd_buf_a != 0) && (buf_b != 0)) {
    sr_state_machine((int)self->sr_state_mgr, (int)self->osd_buf_a, buf_b);
    sr_enable_channels(self->sr_state_mgr, 0x7fff);
    sr_cal_transfer(self->sr_state_mgr, self->osd_buf_a, 1);
    sr_cal_transfer(self->sr_state_mgr, self->osd_buf_b, 0);

    debug_mode = svc_is_debug_mode_enabled(raw_self);
    if (debug_mode == 0) {
      display_state = svc_is_debug_mode_enabled(raw_self);
      debug_mode = 0;
    }
    else {
      display_state = svc_is_debug_mode_enabled(raw_self);
      debug_mode = 2;
    }
    svc_menu_display_dispatch(raw_self, debug_mode, display_state, __frv_reg_unset(7));
    display_output_enable(self->sr_state_mgr);
    check_kernel_call_success_10459fea(0x1388);
    deactivate_display_state((int)self->sr_state_mgr);
  }

  heap = (void *)get_system_heap();
  mempool_release_block(heap, (void *)(uintptr_t)self->osd_buf_a);
  heap = (void *)get_system_heap();
  mempool_release_block(heap, (void *)(uintptr_t)self->osd_buf_b);
  self->osd_buf_a = 0;
  self->osd_buf_b = 0;
}
