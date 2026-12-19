/* @k10d svc_lens_fw_poll_ready_and_init @ 0x10470784
 * ServiceCtrl: enters diag service mode, polls bit 8 on +0x30 up to 64x16ms, calls 1046312e on +0x2c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t svc_lens_fw_poll_ready_and_init(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  int ready;
  uint32_t result;
  int attempt;
  bool found;
  cls_105a6eac status;

  found = false;
  svc_diag_ctrl_enter_service_mode(raw_self);
  attempt = 0;
  do {
    cls_105a6eac_new(&status);
    copy_four_bytes_from_struct_field_1045e59a((int)self->eeprom_cfg, &status);
    ready = test_field_bit_or_nonzero(&status, 8);
    if (ready != 0) {
      cls_105a6eac_delete(&status, 2);
      found = true;
      break;
    }
    check_kernel_call_success_10459fea(0x10);
    cls_105a6eac_delete(&status, 2);
    attempt = attempt + 1;
  } while (attempt < 0x40);
  result = 0;
  if (found) {
    result = call_helper_with_fixed_args_1046312e(self->diag_ctrl);
  }
  return result;
}
