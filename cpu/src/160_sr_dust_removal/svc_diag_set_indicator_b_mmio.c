/* @k10d svc_diag_set_indicator_b_mmio @ 0x1046fd70
 * Service diagnostics: set indicator B via diag_ctrl (passes 3 or 0xff) + sets MMIO bit 0x7f.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_set_indicator_b_mmio(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  void *sram_buf;
  uint32_t val;

  val = 3;
  if (arg2 == 0) {
    val = 0xff;
  }
  call_helper_with_stack_param_10462cb2(self->diag_ctrl, val);
  sram_buf = (void *)get_or_init_sram_buffer_104277bc();
  val = read_table_entry_field(sram_buf, 0x7f);
  set_bit_in_mmio_register(val, arg2);
}
