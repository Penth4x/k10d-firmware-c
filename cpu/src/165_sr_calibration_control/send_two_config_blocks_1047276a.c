/* @k10d send_two_config_blocks_1047276a @ 0x1047276a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration blocks to a device via factory_test_host_draw_text,
 *   interleaved with state updates and a helper call.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f48 and DAT_105a9f5c) and parameters. Between these calls, it invokes
 *   get_or_init_sram_buffer_104277bc, read_table_entry_field,
 *   call_subroutine_on_field_16_104ea70a, factory_test_host_alloc_osd,
 *   factory_test_host_set_osd_mode, wait_for_state_two_with_optional_delay, and
 *   factory_test_host_clear_osd, which appear to manage state or resources related to
 *   param_1. The second call to factory_test_host_draw_text uses values stored on the
 *   stack (6, 0xff, 0).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void send_two_config_blocks_1047276a(int param_1)

{
  void *pvVar1;
  uint8_t *puVar2;
  uint16_t *puVar2_h;
  uint32_t auStackY_28[3];   /* grown: written through an alias up to +12 */
  
  puVar2 = (uint8_t *)auStackY_28;
  
  puVar2_h = (uint16_t *)auStackY_28;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9f48/*ROM*/,6,0xff,'\0');
  pvVar1 = (void *)get_or_init_sram_buffer_104277bc();
  pvVar1 = (void *)read_table_entry_field(pvVar1,0xcd);
  call_subroutine_on_field_16_104ea70a(pvVar1);
  factory_test_host_alloc_osd((FactoryTestHost *)(uintptr_t)(param_1));
  factory_test_host_set_osd_mode((FactoryTestHost *)(uintptr_t)(param_1),1);
  wait_for_state_two_with_optional_delay(param_1,0);
  factory_test_host_set_osd_mode((FactoryTestHost *)(uintptr_t)(param_1),0);
  factory_test_host_clear_osd((FactoryTestHost *)(uintptr_t)(param_1));
  invoke_object_method_at_offset_0x10_104ea71c(pvVar1);
  puVar2_h[1] = 6;
  puVar2_h[3] = 0xff;
  puVar2[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9f5c/*ROM*/,puVar2_h[1],puVar2_h[3],
               puVar2[0xb]);
  return;
}
