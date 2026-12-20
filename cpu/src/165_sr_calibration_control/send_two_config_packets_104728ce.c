/* @k10d send_two_config_packets_104728ce @ 0x104728ce
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration packets to a peripheral, optionally including a computed
 *   payload.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f94 and a stack buffer). Between the calls, it conditionally constructs a
 *   payload using format_string_to_buffer_10545140 and passes it to
 *   wait_for_state_two_with_optional_delay. It also calls
 *   check_kernel_call_success_10459fea(1000), likely a delay or timeout. The specific
 *   subsystem is not identifiable from the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl_mgr.h"
#include "factory_test_host.h"
#include "service_ctrl.h"

void send_two_config_packets_104728ce(int param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  void *puVar4;
  uint8_t *puVar5;
  uint16_t *puVar5_h;
  uint32_t auStackY_88[3];   /* grown: written through an alias up to +12 */
  /* stock frame offsets 0x5c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[83];
    uint8_t uStack_9;
  } frame_;
  puVar5 = (uint8_t *)auStackY_88;
  puVar5_h = (uint16_t *)auStackY_88;
  puVar4 = &DAT_105a9f94/*ROM*/;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9f94/*ROM*/,6,0xff,'\0');
  iVar1 = get_or_create_camera_object();
  iVar2 = sd_file_lookup_locked(*(void **)(iVar1 + 0xc),&DAT_105a9fa4/*ROM*/);
  iVar1 = 0;
  if (iVar2 != 0) {
    iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    iVar1 = *(int *)(iVar1 + 4);
    heap_alloc_one_byte_1045926e((int)&frame_.uStack_9);
    pvVar3 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
    format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105a9fa8/*ROM*/,pvVar3,puVar4);
    iVar1 = eeprom_svc_load_verify_body_csv((ServiceCtrl *)(uintptr_t)(iVar1),(int)frame_.auStack_5c,0);
    heap_free_if_flagged(&frame_.uStack_9,2);
  }
  wait_for_state_two_with_optional_delay(param_1,iVar1);
  check_kernel_call_success_10459fea(0x3e8);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9fb8/*ROM*/,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  return;
}
