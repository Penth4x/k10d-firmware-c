/* @k10d issue_sequential_command_updates @ 0x10471c18
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Reads two state bytes, transforms a local buffer, and issues a sequence of command
 *   updates via a helper.
 * summary:
 *   The function initializes a local buffer and calls factory_test_host_draw_text with
 *   specific parameters. It retrieves a pointer via
 *   rtc_clock_mgr_get_instance, processes data through
 *   alloc_and_init_small_struct_1045c524 and rtc_clock_hw_read_time, and reads
 *   two bytes via read_byte_at_offset_six and read_byte_at_offset_seven. These values are
 *   passed to format_string_to_buffer_10545140, followed by multiple calls to
 *   factory_test_host_draw_text with different command codes (4 and 5) and data
 *   pointers, suggesting a sequence of state updates or command transmissions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void issue_sequential_command_updates(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  byte bVar4;
  byte bVar5;
  uint16_t *puVar6;
  int iVar7;
  uint8_t *puVar8;
  uint16_t *puVar8_h;
  uint32_t auStackY_a0[4];   /* grown: written through an alias up to +16 */
  /* stock frame offsets 0x68..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_68[79];
    uint8_t auStack_19[9];
    uint16_t auStack_10[4];
  } frame_;
  puVar8 = (uint8_t *)auStackY_a0;
  puVar8_h = (uint16_t *)auStackY_a0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9b68/*ROM*/,6,0xff,'\0');
  iVar2 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar1 = *(int *)(iVar2 + 4);
  rtc_clock_set_epoch_default((RtcClock *)(uintptr_t)(iVar1));
  puVar8[3] = 0;
  puVar8[7] = 0;
  puVar8[0xb] = 0;
  puVar6 = frame_.auStack_10;
  puVar8[0xf] = 0;
  alloc_and_init_small_struct_1045c524(puVar6,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar8[3],puVar8[7],puVar8[0xb],puVar8[0xf]);
  iVar2 = 8;
  do {
    iVar7 = iVar2 + -1;
    frame_.auStack_19[iVar2] = ((uint8_t *)frame_.auStack_10)[iVar2 - 1];
    iVar2 = iVar7;
  } while (iVar7 != 0);
  rtc_clock_hw_read_time((RtcClock *)(uintptr_t)(iVar1), frame_.auStack_19 + 1);
  free_heap_if_flag_set_1045c56c(frame_.auStack_19 + 1,2);
  uVar3 = rtc_clock_hw_write_time((RtcClock *)(uintptr_t)(iVar1), (uint16_t *)(uintptr_t)(puVar6));
  bVar4 = read_byte_at_offset_six(puVar6);
  bVar5 = read_byte_at_offset_seven(puVar6);
  format_string_to_buffer_10545140(frame_.auStack_68,&DAT_105a9b74/*ROM*/,(void *)(uint)bVar4,(void *)(uint)bVar5);
  puVar8_h[1] = 6;
  puVar8_h[3] = 0xff;
  puVar8[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),5,2,frame_.auStack_68,puVar8_h[1],puVar8_h[3],
               puVar8[0xb]);
  wait_for_state_two_with_optional_delay(param_1,uVar3);
  puVar8_h[1] = 6;
  puVar8_h[3] = 0xff;
  puVar8[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9b8c/*ROM*/,puVar8_h[1],puVar8_h[3],
               puVar8[0xb]);
  puVar8_h[1] = 6;
  puVar8_h[3] = 0xff;
  puVar8[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),5,2,&DAT_105a9ba0/*ROM*/,puVar8_h[1],puVar8_h[3],
               puVar8[0xb]);
  free_heap_if_flag_set_1045c56c(puVar6,2);
  return;
}
