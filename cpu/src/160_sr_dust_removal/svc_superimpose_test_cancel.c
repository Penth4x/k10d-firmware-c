/* @k10d svc_superimpose_test_cancel @ 0x10470040
 * Service diagnostics: cancel SUPERIMPOSE ALL ON test (sets +0x13 = 1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_superimpose_test_cancel(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  self->superimpose_cancel = 1;
}
