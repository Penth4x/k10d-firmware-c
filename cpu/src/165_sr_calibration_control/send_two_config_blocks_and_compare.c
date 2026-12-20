/* @k10d send_two_config_blocks_and_compare @ 0x104729c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration blocks via factory_test_host_draw_text, compares two values
 *   from alloc_and_init_small_struct_1045c524 objects, and reports the result.
 * summary:
 *   The function initializes two local structures using
 *   alloc_and_init_small_struct_1045c524 with parameters from DAT_105a5c18. It sends a
 *   block with ID 4 and another with ID 5 using factory_test_host_draw_text, passing
 *   data from DAT_105a9fcc and a buffer prepared by format_string_to_buffer_10545140. It
 *   then compares values retrieved via read_byte_at_offset_six and
 *   read_byte_at_offset_seven from the two structures. The comparison result (0 or 1) is
 *   passed to wait_for_state_two_with_optional_delay. Finally, it sends two more blocks
 *   with IDs 4 and 5 using data from DAT_105a9ff0 and DAT_105aa004, and cleans up the local
 *   structures with free_heap_if_flag_set_1045c56c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void send_two_config_blocks_and_compare(int param_1)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  uint32_t uVar4;
  uint8_t *puVar5;
  uint16_t *puVar5_h;
  uint32_t auStackY_a8[4];   /* grown: written through an alias up to +16 */
  /* stock frame offsets 0x68..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_68[80];
    uint16_t auStack_18[4];
    uint16_t auStack_10[4];
  } frame_;
  puVar5 = (uint8_t *)auStackY_a8;
  puVar5_h = (uint16_t *)auStackY_a8;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9fcc/*ROM*/,6,0xff,'\0');
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar1 = *(int *)(iVar1 + 4);
  puVar5[3] = 0;
  puVar5[7] = 0;
  puVar5[0xb] = 0;
  puVar5[0xf] = 0;
  alloc_and_init_small_struct_1045c524(frame_.auStack_18,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],puVar5[0xf]);
  iVar1 = rtc_clock_hw_write_time((RtcClock *)(uintptr_t)(iVar1), (uint16_t *)(uintptr_t)(frame_.auStack_18));
  bVar2 = read_byte_at_offset_six(frame_.auStack_18);
  bVar3 = read_byte_at_offset_seven(frame_.auStack_18);
  format_string_to_buffer_10545140(frame_.auStack_68,&DAT_105a9fd8/*ROM*/,(void *)(uint)bVar2,(void *)(uint)bVar3);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),5,2,frame_.auStack_68,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  puVar5[3] = 0;
  puVar5[7] = 0;
  puVar5[0xb] = 0;
  puVar5[0xf] = 0;
  alloc_and_init_small_struct_1045c524(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],puVar5[0xf]);
  if (iVar1 == 0) {
LAB_10472af8:
    uVar4 = 0;
  }
  else {
    bVar2 = read_byte_at_offset_six(frame_.auStack_18);
    bVar3 = read_byte_at_offset_six(frame_.auStack_10);
    if (bVar2 <= bVar3) {
      bVar2 = read_byte_at_offset_seven(frame_.auStack_18);
      bVar3 = read_byte_at_offset_seven(frame_.auStack_10);
      if (bVar2 <= bVar3) goto LAB_10472af8;
    }
    uVar4 = 1;
  }
  wait_for_state_two_with_optional_delay(param_1,uVar4);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9ff0/*ROM*/,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),5,2,&DAT_105aa004/*ROM*/,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  free_heap_if_flag_set_1045c56c(frame_.auStack_10,2);
  free_heap_if_flag_set_1045c56c(frame_.auStack_18,2);
  return;
}
