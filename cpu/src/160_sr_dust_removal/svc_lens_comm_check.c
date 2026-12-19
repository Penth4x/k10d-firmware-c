/* @k10d svc_lens_comm_check @ 0x1046fdba
 * Service diagnostics: LENS COMUNICATION CHECK — shows OSD, waits 200ms, runs lens check.
 * ROM string: "LENS COMUNICATION CHECK" (0x105a95fc)
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_lens_comm_check(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint16_t *cfg_h;
  uint32_t auStack_14[2];

  cfg_h = (uint16_t *)auStack_14;
  self->lens_comm_cancel = 0;
  svc_display_mgr_post_event(raw_self, 1);
  /* Show "LENS COMUNICATION CHECK" OSD */
  cfg_h[1] = 7;
  cfg_h[3] = 0xff;
  sr_dma_command(raw_self, 4, 3, (byte *)(0x105a95fc/*ROM*/), cfg_h[1], cfg_h[3]);
  /* Wait 200ms */
  check_kernel_call_success_10459fea(0xc8);
  /* Run lens comm check via diag_ctrl */
  svc_diag_ctrl_enter_service_mode(raw_self);
  call_helper_with_offset_and_zero_1046307c((int *)(self->diag_ctrl));
  self->lens_comm_cancel = 0;
  svc_display_mgr_post_event(raw_self, 0);
}
