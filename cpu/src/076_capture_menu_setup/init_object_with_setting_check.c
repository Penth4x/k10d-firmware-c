/* @k10d init_object_with_setting_check @ 0x103d59c8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 076_capture_menu_setup (unit names are model-proposed)
 * purpose:
 *   Initializes object fields and conditionally configures a subsystem based on a character
 *   flag at offset 0x21.
 * summary:
 *   The function checks if the byte at offset 0x21 of the object is '>'. If so, it calls
 *   setting_set with ID 0xa4 and value 0, then initializes a local buffer and calls a
 *   series of configuration functions (alloc_and_init_small_struct_1045c524,
 *   store_second_word, etc.) passing this buffer and various constants. It also interacts
 *   with an object obtained from rtc_clock_mgr_get_instance. Finally, it sets
 *   bytes at offsets 0x22 and 0x23 to 0xff, stores param_2 at offset 0x0c, and calls
 *   check_mode_transition_validity.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_object_with_setting_check(cls_1059639c *param_1,uint16_t param_2)

{
  int iVar1;
  uint8_t *puVar2;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2c[16];
    uint8_t pad_0_[12];
    uint16_t auStack_10[4];
  } frame_;
  puVar2 = frame_.auStack_2c;
  if (param_1->field_0x21 == '>') {
    setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa4,0);
    puVar2[3] = 0;
    puVar2[7] = 0;
    puVar2[0xb] = 0;
    puVar2[0xf] = 0;
    alloc_and_init_small_struct_1045c524(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar2[3],puVar2[7],puVar2[0xb],puVar2[0xf]);
    iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), frame_.auStack_10);
    store_second_word(frame_.auStack_10,0x7d6);
    set_clamped_byte_field(frame_.auStack_10,1);
    clamp_and_store_byte_at_offset3(frame_.auStack_10,1,0);
    store_capped_byte_at_offset(frame_.auStack_10,0);
    store_clamped_byte_at_offset_6(frame_.auStack_10,0);
    iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    rtc_clock_set_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), frame_.auStack_10);
    free_heap_if_flag_set_1045c56c(frame_.auStack_10,2);
  }
  param_1->field_0x23 = 0xff;
  param_1->field_0x22 = 0xff;
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}
