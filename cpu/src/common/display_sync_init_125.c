#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "display_sync_init_125.h"
#include "calendar_date.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "media_drive_mgr.h"
#include "cpucom_status_ctx.h"

/* @k10d FUN_10435546 @ 0x10435546
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 125_display_sync_init (address-natural: after query_two_flags_and_set_bits 0x104354f2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435546(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d FUN_10435554 @ 0x10435554
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 125_display_sync_init (address-natural: after write_field_at_offset_four_1043554e 0x1043554e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10435554(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc);
}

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
  calendar_date_new(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar3[3],puVar3[7],puVar3[0xb],puVar3[0xf]);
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
  calendar_date_delete(frame_.auStack_10,2);
  return iVar1;
}

/* @k10d query_two_flags_and_set_bits @ 0x104354f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 125_display_sync_init (unit names are model-proposed)
 * purpose:
 *   Reads two flags from a handle and sets corresponding bits in a status word.
 * summary:
 *   The function calls media_drive_mgr_acquire_drive twice with indices 0 and 1 on the value
 *   at param_1+0x5c. It then calls cpucom_status_ctx_set_field on the value at param_1+0x1c,
 *   setting bit 0x11 if the first query is non-zero and bit 0xf if the second query is non-
 *   zero. The specific meaning of the flags and the status word is not determinable from
 *   the provided pseudocode and unnamed callees.
 * @end */

void query_two_flags_and_set_bits(int param_1)

{
  int iVar1;
  
  iVar1 = media_drive_mgr_acquire_drive((MediaDriveMgr *)(uintptr_t)(*(uint32_t *)(param_1 + 0x5c)),0);
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 0x11,iVar1 != 0);
  iVar1 = media_drive_mgr_acquire_drive((MediaDriveMgr *)(uintptr_t)(*(uint32_t *)(param_1 + 0x5c)),1);
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 0xf,iVar1 != 0);
  return;
}

/* @k10d store_value_to_pointer_1043554a @ 0x1043554a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 125_display_sync_init (unit names are model-proposed)
 * @end */

void store_value_to_pointer_1043554a(uint32_t *param_1,uint32_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d write_field_at_offset_four_1043554e @ 0x1043554e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 125_display_sync_init (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the memory location at offset 4 of the first argument.
 * summary:
 *   The function performs a single 32-bit store to param_1 + 4 using param_2. It has no
 *   callees and no other side effects. The specific role of the data structure at param_1
 *   is not determinable from this code alone.
 * @end */

void write_field_at_offset_four_1043554e(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}
