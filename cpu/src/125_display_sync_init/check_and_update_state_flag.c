/* @k10d check_and_update_state_flag @ 0x10435462
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 125_display_sync_init (unit names are model-proposed)
 * purpose:
 *   Checks a state value from a global object and conditionally updates or resets it based
 *   on a parameter.
 * summary:
 *   Retrieves a pointer from rtc_clock_mgr_get_instance and reads an integer
 *   at offset 4. Initializes a local 16-byte buffer and calls
 *   alloc_and_init_small_struct_1045c524 with it. Calls
 *   rtc_clock_hw_write_time with the read integer; if the result is non-zero
 *   or param_2 is non-zero, it calls rtc_clock_set_epoch_default, otherwise
 *   rtc_clock_set_local_time. Finally calls free_heap_if_flag_set_1045c56c and returns a
 *   boolean-like value (0 or 1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int check_and_update_state_flag(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint8_t *puVar3;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2c[16];
    uint8_t pad_0_[12];
    uint16_t auStack_10[4];
  } frame_;
  puVar3 = frame_.auStack_2c;
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar2 = *(int *)(iVar1 + 4);
  puVar3[3] = 0;
  puVar3[7] = 0;
  puVar3[0xb] = 0;
  puVar3[0xf] = 0;
  alloc_and_init_small_struct_1045c524(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar3[3],puVar3[7],puVar3[0xb],puVar3[0xf]);
  iVar1 = rtc_clock_hw_write_time((RtcClock *)(uintptr_t)(iVar2), (uint16_t *)(uintptr_t)(frame_.auStack_10));
  if ((iVar1 == 0) || (param_2 != 0)) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  if (iVar1 == 0) {
    rtc_clock_set_local_time((RtcClock *)(uintptr_t)(iVar2), frame_.auStack_10);
  }
  else {
    rtc_clock_set_epoch_default((RtcClock *)(uintptr_t)(iVar2));
  }
  free_heap_if_flag_set_1045c56c(frame_.auStack_10,2);
  return iVar1;
}
