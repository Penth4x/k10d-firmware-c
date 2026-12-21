/* @k10d invoke_fourteen_helpers_on_subobject @ 0x10412980
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls fourteen helper functions in sequence, passing the pointer stored at offset 0x30
 *   of the input object.
 * summary:
 *   The function dereferences param_1 + 0x30 to obtain a sub-object pointer and passes it
 *   as the first argument to fourteen consecutive calls (write_three_words_to_param through
 *   invoke_object_method_at_offset_0x18_1044087a). Two of the calls also pass small integer
 *   constants (0xc and 0x20) as a second argument. The callees are unnamed, so the specific
 *   subsystem or side effects cannot be determined from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "spi_port_driver.h"

void invoke_fourteen_helpers_on_subobject(void *param_1)

{
  spi_port_driver_reset_regs(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_pin0_set_data(*(SpiPortDriver **)((int)param_1 + 0x30));
  invoke_object_method_at_offset_0x18_10440820(*(void **)((int)param_1 + 0x30));
  spi_port_driver_pin0_set_periph_mode(*(SpiPortDriver **)((int)param_1 + 0x30));
  call_helper_on_field_0x18_104407ea(*(void **)((int)param_1 + 0x30));
  call_subobject_method_at_offset_0x14_10440736(*(void **)((int)param_1 + 0x30));
  spi_port_driver_configure_mode(*(SpiPortDriver **)((int)param_1 + 0x30),0xc);
  spi_port_driver_set_ctrl_bit2(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_set_bit_order(*(SpiPortDriver **)((int)param_1 + 0x30),0x20);
  spi_port_driver_enable_clock(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_enable_baud(*(SpiPortDriver **)((int)param_1 + 0x30));
  invoke_object_method_at_offset_0x10_10440712(*(void **)((int)param_1 + 0x30));
  invoke_object_method_at_offset_0x14(*(void **)((int)param_1 + 0x30));
  invoke_object_method_at_offset_0x18_1044087a(*(void **)((int)param_1 + 0x30));
  return;
}
