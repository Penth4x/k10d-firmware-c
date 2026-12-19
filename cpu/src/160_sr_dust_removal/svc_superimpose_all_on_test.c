/* @k10d svc_superimpose_all_on_test @ 0x1046ffca
 * Service diagnostics: SUPERIMPOSE ALL ON test — shows OSD, enables superimpose, polls +0x13.
 * ROM string: " SUPERIMPOSE ALL ON..." (0x105a9660)
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_superimpose_all_on_test(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  char cancel;
  uint16_t *cfg_h;
  uint32_t auStack_14[2];

  cfg_h = (uint16_t *)auStack_14;
  self->superimpose_cancel = 0;
  svc_display_mgr_post_event(raw_self, 1);
  configure_timer_object(raw_self, 1);
  /* Show " SUPERIMPOSE ALL ON..." OSD */
  cfg_h[1] = 3;
  cfg_h[3] = 0xff;
  sr_dma_command(raw_self, 3, 1, (byte *)(0x105a9660/*ROM*/), cfg_h[1], cfg_h[3]);
  /* Enable superimpose */
  svc_diag_set_superimpose_all_on(raw_self, 1);

  /* Poll volatile +0x13 cancel flag */
  cancel = self->superimpose_cancel;
  while (cancel == '\0') {
    check_kernel_call_success_10459fea(0x64);
    cancel = self->superimpose_cancel;
  }

  /* Disable superimpose + teardown */
  svc_diag_set_superimpose_all_on(raw_self, 0);
  self->superimpose_cancel = 0;
  svc_display_mgr_post_event(raw_self, 0);
}
