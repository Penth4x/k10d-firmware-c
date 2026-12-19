/* @k10d svc_osd_alloc_and_enable_display @ 0x10470048
 * ServiceCtrl: allocates two 0x96000-byte OSD buffers, configures display, enables output.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_osd_alloc_and_enable_display(int param_1)

{
  void *heap;
  uint32_t buf_a;
  int buf_b;
  int debug_mode;
  uint32_t display_state;

  heap = (void *)get_system_heap();
  buf_a = mempool_get_block(heap, (void *)0x96000, 0);
  *(uint32_t *)(svc_ctrl_get_osd_buf_a(param_1)) = buf_a;

  heap = (void *)get_system_heap();
  buf_b = mempool_get_block(heap, (void *)0x96000, 0);
  *(int *)(svc_ctrl_get_osd_buf_b(param_1)) = buf_b;

  if ((*(int *)svc_ctrl_get_osd_buf_a(param_1) != 0) && (buf_b != 0)) {
    sr_state_machine(*(int *)svc_ctrl_get_sr_state_mgr(param_1), *(int *)svc_ctrl_get_osd_buf_a(param_1), buf_b);
    sr_enable_channels(*(uint32_t *)svc_ctrl_get_sr_state_mgr(param_1), 0x7fff);
    sr_cal_transfer(*(uint32_t *)svc_ctrl_get_sr_state_mgr(param_1), *(uint32_t *)svc_ctrl_get_osd_buf_a(param_1), 1);
    sr_cal_transfer(*(uint32_t *)svc_ctrl_get_sr_state_mgr(param_1), *(uint32_t *)svc_ctrl_get_osd_buf_b(param_1), 0);

    debug_mode = svc_is_debug_mode_enabled(param_1);
    if (debug_mode == 0) {
      display_state = svc_is_debug_mode_enabled(param_1);
      debug_mode = 0;
    }
    else {
      display_state = svc_is_debug_mode_enabled(param_1);
      debug_mode = 2;
    }
    svc_menu_display_dispatch(param_1, debug_mode, display_state, __frv_reg_unset(7));
    display_output_enable(*(uint32_t *)svc_ctrl_get_sr_state_mgr(param_1));
    check_kernel_call_success_10459fea(0x1388);
    deactivate_display_state(*(int *)svc_ctrl_get_sr_state_mgr(param_1));
  }

  heap = (void *)get_system_heap();
  mempool_release_block(heap, *(void **)svc_ctrl_get_osd_buf_a(param_1));
  heap = (void *)get_system_heap();
  mempool_release_block(heap, *(void **)svc_ctrl_get_osd_buf_b(param_1));
  *(uint32_t *)(svc_ctrl_get_osd_buf_a(param_1)) = 0;
  *(uint32_t *)(svc_ctrl_get_osd_buf_b(param_1)) = 0;
}
