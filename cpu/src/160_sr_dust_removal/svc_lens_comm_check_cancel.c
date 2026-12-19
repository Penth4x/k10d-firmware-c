/* @k10d svc_lens_comm_check_cancel @ 0x1046fe2a
 * Service diagnostics: cancel LENS COMUNICATION CHECK (sets +0x11 = 1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_lens_comm_check_cancel(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  self->lens_comm_cancel = 1;
}
