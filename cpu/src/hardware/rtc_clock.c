/* ---------------------------------------------------------------------------
 * rtc_clock.c — RtcClock class (vtable 0x105a8fd0, 0x0c bytes, 34 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "calendar_date.h"
#include "rtc_clock.h"
#include "service_registry.h"

/* @k10d rtc_clock_new @ 0x1046c826
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a8fd0; returns param_1)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8fd0 (vtable 0x105a8fd0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a8fd0; returns param_1
 * @end */
RtcClock *rtc_clock_new(RtcClock *self)
{
  if ((self != (RtcClock *)0x0) ||
      (self = (RtcClock *)heap_alloc((void *)sizeof(RtcClock)), self != (RtcClock *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105a8fd0/*ROM*/;
    self->rtc_hw = (void *)0x0;
    self->settings = (void *)0x0;
  }
  return self;
}

/* @k10d rtc_clock_delete @ 0x1046c864
 * name: verified (structural evidence: stores vtable 0x105a8fd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8fd0 (vtable 0x105a8fd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8fd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void rtc_clock_delete(RtcClock *self, uint flags)
{
  if (self != (RtcClock *)0x0) {
    self->vtable = 0x105a8fd0/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d rtc_clock_init @ 0x1046c89a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Populates the second and third fields of a 12-byte object with values from two helper
 *   functions.
 * summary:
 *   The function takes a pointer to an object (param_1) and writes the return value of
 *   service_registry_lookup(called with the result of get_or_init_sram_buffer_104277bc and
 *   constant 0xb1) to offset +4. It then calls camera_settings_mgr_get_instance and
 *   copies the value at offset 0x20 of the returned pointer to offset +8 of the object. It
 *   returns 1. The specific roles of the callees are unknown, so the exact semantic meaning
 *   of the fields is indeterminate.
 * @end */
uint32_t rtc_clock_init(RtcClock *self)
{
  void *dev_tbl;
  int settings_mgr;

  dev_tbl = (void *)service_registry_get_instance();
  self->rtc_hw = (void *)service_registry_lookup(dev_tbl, 0xb1);
  settings_mgr = camera_settings_mgr_get_instance();
  self->settings = *(void **)(settings_mgr + 0x20);
  return 1;
}

/* @k10d rtc_clock_stub_true @ 0x1046c8d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * @end */
uint32_t rtc_clock_stub_true(void)
{
  return 1;
}

/* @k10d rtc_clock_stub_noop @ 0x1046c8d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 153_display_sync_driver (address-natural: after rtc_clock_stub_true 0x1046c8d0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t rtc_clock_stub_noop(uint32_t arg1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)arg1;
}

/* @k10d rtc_clock_hw_write_time @ 0x1046c8d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+4 and the r5 register to apply_param_table_to_target and
 *   returns its result.
 * summary:
 *   A one-line wrapper that forwards two arguments (a dereferenced field from param_1 and
 *   the r5 register) to apply_param_table_to_target, returning the callee's return value
 *   unchanged. No other side effects are visible in this function.
 * @end */
int rtc_clock_hw_write_time(RtcClock *self,uint16_t *arg2)
{
  int iv1;
  
  iv1 = apply_param_table_to_target((int)(uintptr_t)self->rtc_hw,arg2);
  return iv1;
}

/* @k10d rtc_clock_hw_read_time @ 0x1046c8e8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+4 and param_2 to a single helper function.
 * summary:
 *   This is a one-line wrapper that dereferences the second field of the object pointed to
 *   by param_1 and forwards it along with param_2 to build_message_from_param2. No other
 *   operations, side effects, or state changes are visible in this function itself.
 * @end */
void rtc_clock_hw_read_time(RtcClock *self,void *arg2)
{
  build_message_from_param2((int)(uintptr_t)self->rtc_hw,arg2);
  return;
}

/* @k10d rtc_clock_reset_sys_time @ 0x1046c8fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * @end */
void rtc_clock_reset_sys_time(RtcClock *self)
{
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;
  
  _cfg_10.uStack_c = 0;
  _cfg_10.auStack_10[0] = 0;
  rtc_clock_rtos_set_tim(self,_cfg_10.auStack_10);
  return;
}

/* @k10d rtc_clock_set_epoch_default @ 0x1046c918
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a local structure, passes it to a processing function with param_1, then
 *   finalizes the structure.
 * summary:
 *   The function calls alloc_and_init_small_struct_1045c524 to initialize a local stack
 *   buffer (auStack_10) with a constant from DAT_105a5c18. It then calls
 *   rtc_clock_set_local_time, passing the original parameter and the initialized buffer.
 *   Finally, it calls free_heap_if_flag_set_1045c56c with the buffer and a value of 2,
 *   likely to clean up or finalize the state. The specific subsystem is not identifiable
 *   from the available information.
 * @end */
void rtc_clock_set_epoch_default(RtcClock *self)
{
  uint16_t auStack_10 [4];
  
  alloc_and_init_small_struct_1045c524(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
  rtc_clock_set_local_time(self,auStack_10);
  free_heap_if_flag_set_1045c56c(auStack_10,2);
  return;
}

/* @k10d rtc_clock_set_local_time @ 0x1046c96a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves two values from param_1, passes them with param_2 to a helper, and applies
 *   the resulting integer.
 * summary:
 *   The function calls rtc_clock_get_active_city and rtc_clock_is_active_dst with
 *   param_1 to obtain two values. It stores the low byte of the second value in a local
 *   buffer and calls rtc_clock_date_to_sec with param_1, a local integer
 *   initialized to 0, param_2, the first value, and the stored byte. Finally, it calls
 *   rtc_clock_set_unix_sec with param_1 and the updated local integer. The
 *   specific roles of the parameters and the subsystem are not determinable from the
 *   provided pseudocode and unnamed callees.
 * @end */
void rtc_clock_set_local_time(RtcClock *self,void *arg2)
{
  uint32_t uv1;
  uint32_t uv2;
  uint8_t *puv3;
  uint8_t auStack_20 [4];
  int local_c;
  
  puv3 = auStack_20;
  local_c = 0;
  uv1 = rtc_clock_get_active_city(self);
  uv2 = rtc_clock_is_active_dst(self);
  puv3[3] = (char)uv2;
  rtc_clock_date_to_sec(self,&local_c,arg2,uv1,puv3[3]);
  rtc_clock_set_unix_sec(self,local_c);
  return;
}

/* @k10d rtc_clock_set_unix_sec @ 0x1046c9a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a local 4-byte zeroed pair and passes it to two consecutive helper
 *   functions.
 * summary:
 *   The function sets up a local 4-byte structure (auStack_10/uStack_c) to zero. It then
 *   calls rtc_clock_sec_to_ms48 with param_1, the zeroed structure, and param_2.
 *   Finally, it calls rtc_clock_rtos_set_tim with param_1 and the same structure.
 *   The role of the helpers is unknown, so the function acts as a wrapper for this specific
 *   sequence.
 * @end */
void rtc_clock_set_unix_sec(RtcClock *self,uint32_t arg2)
{
  /* improper-split-buffer FIX (d329): the decompiler split ONE 8-byte buffer into auStack_10[2]
   * (address-taken) + uStack_c (NOT address-taken; written =0 then never read IN C, because the
   * real consumer rtc_clock_sec_to_ms48 writes it through the auStack_10 pointer at +4). The
   * compiler dead-eliminated uStack_c, shrinking the frame, so that +4 write overflowed onto the
   * saved frame pointer -> wild sp -> ret-to-0 (MENU LAYER-5). Merge into one addressable 8-byte
   * buffer the callees write/read whole, so nothing is dead-eliminated. */
  uint16_t auStack_10 [4];

  auStack_10[0] = 0;
  *(uint32_t *)(auStack_10 + 2) = 0;
  rtc_clock_sec_to_ms48(self,auStack_10,arg2);
  rtc_clock_rtos_set_tim(self,auStack_10);
  return;
}

/* @k10d rtc_clock_set_sys_ms @ 0x1046c9cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions sequentially, passing param_1 and param_2 along with a
 *   zero-initialized local.
 * summary:
 *   The function initializes a local variable to 0 and passes its address as the second
 *   argument to rtc_clock_ms48_to_sec. It then calls rtc_clock_rtos_set_tim with
 *   the original param_1 and param_2. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
void rtc_clock_set_sys_ms(RtcClock *self,ushort *arg2)
{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtc_clock_ms48_to_sec(self,&uStack_c,arg2);
  rtc_clock_rtos_set_tim(self,arg2);
  return;
}

/* @k10d rtc_clock_get_local_time @ 0x1046c9f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Reads three properties from param_1 and passes them to a handler function along with
 *   param_2.
 * summary:
 *   The function calls rtc_clock_get_unix_sec to retrieve an integer value
 *   into a local variable, then calls rtc_clock_get_active_city and
 *   rtc_clock_is_active_dst to retrieve two other values. It stores the low byte of the
 *   third value in a local array and finally calls rtc_clock_sec_to_date, passing
 *   param_1, param_2, the first integer, the second value, and the stored byte. The
 *   specific roles of the properties and the handler are unknown as the callees are
 *   unnamed.
 * @end */
void rtc_clock_get_local_time(RtcClock *self,void *arg2)
{
  int iv1;
  uint32_t uv2;
  uint32_t uv3;
  uint8_t *puv4;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_20[4];
    uint8_t pad_0_[16];
    int iStack_c;
  } frame_;
  puv4 = frame_.auStack_20;
  frame_.iStack_c = 0;
  rtc_clock_get_unix_sec(self,&frame_.iStack_c);
  iv1 = frame_.iStack_c;
  uv2 = rtc_clock_get_active_city(self);
  uv3 = rtc_clock_is_active_dst(self);
  puv4[3] = (char)uv3;
  rtc_clock_sec_to_date(self,arg2,iv1,uv2,puv4[3]);
  return;
}

/* @k10d rtc_clock_get_home_and_dest @ 0x1046ca2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Reads a state value from param_1, then invokes a shared handler twice with param_2 and
 *   param_3.
 * summary:
 *   The function calls rtc_clock_get_unix_sec to populate a local integer,
 *   then calls rtc_clock_get_home_city. It queries a boolean flag via
 *   rtc_clock_is_home_dst and passes the integer, flag, and param_2 to
 *   rtc_clock_sec_to_date. It then calls rtc_clock_get_dest_city,
 *   queries another flag via rtc_clock_is_dest_dst, and passes the same integer, new
 *   flag, and param_3 to rtc_clock_sec_to_date. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */
void rtc_clock_get_home_and_dest(RtcClock *self,uint16_t *arg2,uint16_t *arg3)
{
  int iv1;
  uint32_t uv_set;
  bool bv2;
  uint8_t *puv3;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_24[4];
    uint8_t pad_0_[20];
    int iStack_c;
  } frame_;
  puv3 = frame_.auStack_24;
  frame_.iStack_c = 0;
  rtc_clock_get_unix_sec(self,&frame_.iStack_c);
  iv1 = frame_.iStack_c;
  uv_set = rtc_clock_get_home_city(self);
  bv2 = rtc_clock_is_home_dst(self);
  puv3[3] = bv2;
  rtc_clock_sec_to_date(self,arg2,iv1,uv_set,puv3[3]);
  iv1 = frame_.iStack_c;
  uv_set = rtc_clock_get_dest_city(self);
  bv2 = rtc_clock_is_dest_dst(self);
  puv3[3] = bv2;
  rtc_clock_sec_to_date(self,arg3,iv1,uv_set,puv3[3]);
  return;
}

/* @k10d rtc_clock_get_home_time @ 0x1046ca80
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper to compute a value, then passes it with the input parameters to a second
 *   helper.
 * summary:
 *   The function calls rtc_clock_get_unix_sec with param_1 and a local integer
 *   initialized to 0. It then stores param_4 into a local buffer and calls
 *   rtc_clock_sec_to_date with param_1, param_2, the result from the first call,
 *   param_3, and param_4. The specific roles of the callees are unknown, so the function
 *   acts as a wrapper or sequencer for these two operations.
 * @end */
void rtc_clock_get_home_time(RtcClock *self,uint16_t *arg2,uint32_t arg3,uint8_t arg4)
{
  uint8_t *puv1;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_20[4];
    uint8_t pad_0_[16];
    int iStack_c;
  } frame_;
  puv1 = frame_.auStack_20;
  frame_.iStack_c = 0;
  rtc_clock_get_unix_sec(self,&frame_.iStack_c);
  puv1[3] = arg4;
  rtc_clock_sec_to_date(self,arg2,frame_.iStack_c,arg3,puv1[3]);
  return;
}

/* @k10d rtc_clock_get_unix_sec @ 0x1046cab2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a small local struct to zero and passes it to two helper functions along
 *   with the input parameters.
 * summary:
 *   The function sets up a 6-byte local structure (auStack_10/uStack_c) with zero values.
 *   It then calls rtc_clock_rtos_get_tim with param_1 and the zeroed struct, followed by
 *   rtc_clock_ms48_to_sec with param_1, param_2, and the struct. The role of the helpers
 *   and the specific data being manipulated is not determinable from the provided
 *   pseudocode and unknown callee names.
 * @end */
uint32_t rtc_clock_get_unix_sec(RtcClock *self,void *arg2)
{
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;
  
  _cfg_10.auStack_10[0] = 0;
  _cfg_10.uStack_c = 0;
  rtc_clock_rtos_get_tim(self,_cfg_10.auStack_10);
  return (uint32_t)rtc_clock_ms48_to_sec(self,arg2,_cfg_10.auStack_10);
}

/* @k10d rtc_clock_get_sys_ms_fwd @ 0x1046cadc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function contains no logic of its own; it simply calls rtc_clock_rtos_get_tim and
 *   returns. The specific behavior is entirely determined by the callee, which is not yet
 *   named or described. It is called from compare_two_memory_blocks.
 * @end */
void rtc_clock_get_sys_ms_fwd(RtcClock *self, uint16_t *out_ms)
{
  /* B-3c FIX (d329): thin forwarder passing incoming r4/r5 through to rtc_clock_rtos_get_tim. */
  rtc_clock_rtos_get_tim(self, out_ms);
}

/* @k10d rtc_clock_get_home_city @ 0x1046cae4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Checks a settings object for a dirty flag and refreshes the working copy if set, then
 *   reads setting 0xa5.
 * summary:
 *   The function takes a pointer to a settings object (param_1) and accesses the sub-object
 *   at offset 8. It calls camera_settings_store_is_dirty to check a condition (likely a
 *   dirty/modified flag). If true, it calls settings_refresh_working_copy to update the
 *   local working copy from the master block. Finally, it calls setting_get to read setting
 *   ID 0xa5 from the working copy, though the return value is discarded.
 * @end */
uint32_t rtc_clock_get_home_city(RtcClock *self)
{
  bool bv1;
  
  bv1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(self->settings));
  if (bv1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(self->settings));
  }
  return setting_get((CameraSettingsStore *)(uintptr_t)((int)(uintptr_t)self->settings),0xa5);
}

/* @k10d rtc_clock_get_dest_city @ 0x1046cb1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Checks a settings object for a dirty flag and refreshes the working copy if set, then
 *   reads setting 0xa6.
 * summary:
 *   The function takes a pointer to a settings object (param_1) and accesses the sub-object
 *   at offset 8. It calls camera_settings_store_is_dirty to check a condition (likely a
 *   dirty/modified flag). If true, it calls settings_refresh_working_copy to update the
 *   local working copy from the master block. Finally, it calls setting_get to read setting
 *   ID 0xa6 from the working copy, though the return value is discarded.
 * @end */
uint32_t rtc_clock_get_dest_city(RtcClock *self)
{
  bool bv1;
  
  bv1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(self->settings));
  if (bv1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(self->settings));
  }
  return setting_get((CameraSettingsStore *)(uintptr_t)((int)(uintptr_t)self->settings),0xa6);
}

/* @k10d rtc_clock_is_home_dst @ 0x1046cb50
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and returns whether setting 0xa7 is non-
 *   zero.
 * summary:
 *   The function takes an object pointer, calls camera_settings_store_is_dirty on the sub-
 *   object at offset 8. If that call returns true, it invokes settings_refresh_working_copy
 *   to update the local settings copy. It then reads setting ID 0xa7 via setting_get and
 *   returns whether the value is non-zero. The specific camera subsystem for setting 0xa7
 *   is not identifiable from the provided context.
 * @end */
bool rtc_clock_is_home_dst(RtcClock *self)
{
  bool bv2;
  int iv1;
  
  bv2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(self->settings));
  if (bv2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(self->settings));
  }
  iv1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)(uintptr_t)self->settings),0xa7);
  return iv1 != 0;
}

/* @k10d rtc_clock_is_dest_dst @ 0x1046cb90
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and returns whether setting 0xa8 is non-
 *   zero.
 * summary:
 *   The function takes an object pointer, calls an unknown helper on the sub-object at
 *   offset 8. If that helper returns true, it calls settings_refresh_working_copy to update
 *   the local settings copy. It then reads setting ID 0xa8 from the working copy via
 *   setting_get and returns whether the value is non-zero. The specific meaning of setting
 *   0xa8 is not determinable from the provided context.
 * @end */
bool rtc_clock_is_dest_dst(RtcClock *self)
{
  bool bv2;
  int iv1;
  
  bv2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(self->settings));
  if (bv2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(self->settings));
  }
  iv1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)(uintptr_t)self->settings),0xa8);
  return iv1 != 0;
}

/* @k10d rtc_clock_is_dest_active @ 0x1046cbd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and returns whether setting 0x96 is non-
 *   zero.
 * summary:
 *   The function takes an object pointer, calls an unknown helper
 *   (camera_settings_store_is_dirty) on the sub-object at offset 8. If that helper returns
 *   true, it calls settings_refresh_working_copy to update the local settings cache. It
 *   then reads setting ID 0x96 from the working copy via setting_get and returns whether
 *   the value is non-zero.
 * @end */
bool rtc_clock_is_dest_active(RtcClock *self)
{
  bool bv2;
  int iv1;
  
  bv2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(self->settings));
  if (bv2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(self->settings));
  }
  iv1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)(uintptr_t)self->settings),0x96);
  return iv1 != 0;
}

/* @k10d rtc_clock_get_active_city @ 0x1046cc10
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calls a predicate on param_1 and branches to one of two handlers based on the boolean
 *   result.
 * summary:
 *   The function invokes rtc_clock_is_dest_active(param_1) to obtain a boolean condition.
 *   If true, it calls rtc_clock_get_dest_city(param_1); otherwise, it calls
 *   rtc_clock_get_home_city(param_1). It returns the value from the executed
 *   handler in r4. The specific subsystem is not identifiable from the pseudocode or callee
 *   names.
 * @end */
uint32_t rtc_clock_get_active_city(RtcClock *self)
{
  bool bv2;
  uint32_t uv1;
  
  bv2 = rtc_clock_is_dest_active(self);
  if (bv2) {
    uv1 = rtc_clock_get_dest_city(self);
  }
  else {
    uv1 = rtc_clock_get_home_city(self);
  }
  return uv1;
}

/* @k10d rtc_clock_is_active_dst @ 0x1046cc2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calls a first predicate and branches to one of two secondary predicates based on its
 *   result.
 * summary:
 *   The function takes a single integer argument and passes it to
 *   rtc_clock_is_dest_active. If that call returns true, it calls
 *   rtc_clock_is_dest_dst; otherwise it calls rtc_clock_is_home_dst. The boolean
 *   result of the secondary call is returned as an unsigned integer. No camera-specific
 *   subsystem is identifiable from the available callees or code structure.
 * @end */
uint rtc_clock_is_active_dst(RtcClock *self)
{
  bool bv1;
  
  bv1 = rtc_clock_is_dest_active(self);
  if (bv1) {
    bv1 = rtc_clock_is_dest_dst(self);
  }
  else {
    bv1 = rtc_clock_is_home_dst(self);
  }
  return (uint)bv1;
}

/* @k10d rtc_clock_elapsed_ms @ 0x1046cc48
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a local struct to zero, passes it to a helper, then processes it with a
 *   second parameter.
 * summary:
 *   The function sets up a 4-byte local structure (auStack_10) with zero values. It calls
 *   rtc_clock_rtos_get_tim with the first argument and this local structure, likely to
 *   populate or initialize it. It then calls rtc_clock_diff_ms with the first
 *   argument, the local structure, and the second argument, returning the result of this
 *   second call. The specific roles of the callees are unknown, so the function acts as a
 *   wrapper for this two-step initialization and processing sequence.
 * @end */
uint32_t rtc_clock_elapsed_ms(RtcClock *self,void *arg2)
{
  uint32_t uv1;
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;
  
  _cfg_10.auStack_10[0] = 0;
  _cfg_10.uStack_c = 0;
  rtc_clock_rtos_get_tim(self,_cfg_10.auStack_10);
  uv1 = rtc_clock_diff_ms(self,_cfg_10.auStack_10,arg2);
  return uv1;
}

/* @k10d rtc_clock_diff_ms @ 0x1046cc72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * @end */
int rtc_clock_diff_ms(RtcClock *self,short *arg2,short *arg3)
{
  short sv1;
  int iv2;
  
  sv1 = *arg2;
  if (*(uint *)(arg2 + 2) < *(uint *)(arg3 + 2)) {
    sv1 = sv1 + -1;
  }
  if (sv1 == *arg3) {
    iv2 = *(uint *)(arg2 + 2) - *(uint *)(arg3 + 2);
  }
  else if (*arg3 < sv1) {
    iv2 = -1;
  }
  else {
    iv2 = 0;
  }
  return iv2;
}

/* @k10d rtc_clock_sec_to_date @ 0x1046cc9e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calculates sensor readout timing parameters (line count, frame offset) based on a size
 *   value and writes them to a timing structure.
 * summary:
 *   The function takes a size parameter (param_3) and uses a series of helper calls
 *   (alloc_and_init_small_struct_1045c524, calendar_is_leap_year, calendar_days_in_month) to
 *   determine timing values. It performs arithmetic with constants like 0x15180 (86720),
 *   0xe10 (3600), and 0x3c (60) to derive line counts and offsets, which are then written
 *   to a structure via copy_eight_bytes_1045c584. The final call
 *   free_heap_if_flag_set_1045c56c sets a mode or flag to 2. The arithmetic pattern
 *   suggests calculation of sensor readout timing or exposure timing parameters.
 * @end */
void rtc_clock_sec_to_date(RtcClock *self,uint16_t *arg2,int arg3,uint32_t arg4,
                 uint8_t arg5)
{
  uint uv1;
  int iv2;
  uint uv3;
  byte bv4;
  uint uv5;
  uint8_t *puv6;
  bool bv7;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_34[16];
    uint8_t pad_0_[20];
    uint16_t auStack_10[4];
  } frame_;
  puv6 = frame_.auStack_34;
  iv2 = rtc_clock_city_tz_offset_sec(self,arg4,arg5);
  puv6[3] = 0;
  puv6[7] = 0;
  uv3 = iv2 + arg3;
  puv6[0xb] = 0;
  puv6[0xf] = 0;
  alloc_and_init_small_struct_1045c524(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puv6[3],puv6[7],puv6[0xb],puv6[0xf]);
  uv1 = _DAT_80048764/*SDRAM*/;
  while( true ) {
    uv1 = uv1 & 0xffff;
    iv2 = calendar_is_leap_year((CalendarDate *)frame_.auStack_10,uv1);
    if (iv2 == 0) {
      iv2 = 0x1e13380;
      bv7 = uv3 < 0x1e13380;
    }
    else {
      iv2 = 0x1e28500;
      bv7 = uv3 < 0x1e28500;
    }
    if (bv7) break;
    uv3 = uv3 - iv2;
    uv1 = uv1 + 1;
  }
  store_second_word(frame_.auStack_10,uv1);
  uv5 = 1;
  while( true ) {
    bv4 = calendar_days_in_month((CalendarDate *)frame_.auStack_10,uv1,uv5);
    if (uv3 < (uint)bv4 * 0x15180) break;
    uv3 = uv3 + (uint)bv4 * -0x15180;
    uv5 = uv5 + 1 & 0xff;
  }
  set_clamped_byte_field(frame_.auStack_10,uv5);
  clamp_and_store_byte_at_offset3(frame_.auStack_10,uv3 / 0x15180 + 1 & 0xff,0);
  uv1 = (uv3 % 0x15180) % 0xe10;
  store_capped_byte_at_offset(frame_.auStack_10,(uv3 % 0x15180) / 0xe10);
  store_clamped_byte_at_offset_6(frame_.auStack_10,uv1 / 0x3c);
  store_clamped_byte_at_offset_7(frame_.auStack_10,uv1 % 0x3c);
  copy_eight_bytes_1045c584(arg2,frame_.auStack_10);
  free_heap_if_flag_set_1045c56c(frame_.auStack_10,2);
  return;
}

/* @k10d rtc_clock_date_to_sec @ 0x1046cea8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calculates an exposure offset value from sensor/AFE parameters and stores the
 *   difference from a reference value.
 * summary:
 *   The function retrieves several byte and integer parameters from a structure via helper
 *   functions (read_first_word_1045c66c, read_byte_at_offset_two, etc.). It performs a
 *   weighted sum calculation using constants like 0x1e13380 and 0x15180, which suggests
 *   fixed-point arithmetic for exposure or gain values. It then compares this calculated
 *   value against a result from rtc_clock_city_tz_offset_sec and stores the non-negative
 *   difference in the integer pointer param_2.
 * @end */
void rtc_clock_date_to_sec(RtcClock *self,int *arg2,uint16_t *arg3,uint32_t arg4,
                 uint8_t arg5)
{
  uint uv1;
  byte bv2;
  byte bv3;
  byte bv4;
  byte bv5;
  uint uv6;
  int iv7;
  
  uv1 = read_first_word_1045c66c(arg3);
  uv6 = 1;
  iv7 = (uv1 - _DAT_80048764/*SDRAM*/) * 0x1e13380 +
          (((uv1 - 0x7d1 >> 2) - (uv1 - 0x7d1) / 100) - _DAT_80048768/*SDRAM*/) * 0x15180;
  bv2 = read_byte_at_offset_two(arg3);
  if (1 < bv2) {
    do {
      bv3 = calendar_days_in_month((CalendarDate *)arg3,uv1,uv6);
      iv7 = (uint)bv3 * 0x15180 + iv7;
      uv6 = uv6 + 1 & 0xff;
    } while (uv6 < bv2);
  }
  bv2 = read_byte_at_offset_three(arg3);
  bv3 = read_byte_at_offset_5(arg3);
  bv4 = read_byte_at_offset_six(arg3);
  bv5 = read_byte_at_offset_seven(arg3);
  uv6 = (bv2 - 1) * 0x15180 + iv7 + (uint)bv3 * 0xe10 + (uint)bv4 * 0x3c + (uint)bv5;
  uv1 = rtc_clock_city_tz_offset_sec(self,arg4,arg5);
  if (uv1 < uv6) {
    iv7 = uv6 - uv1;
  }
  else {
    iv7 = 0;
  }
  *arg2 = iv7;
  return;
}

/* @k10d rtc_clock_sec_to_ms48 @ 0x1046cfe2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * @end */
void rtc_clock_sec_to_ms48(RtcClock *self,uint16_t *arg2,uint arg3)
{
  uint uv1;
  int iv2;
  
  uv1 = (arg3 & 0xffff) * 1000;
  iv2 = (arg3 >> 0x10) * 1000 + (uv1 >> 0x10);
  *(uint *)(arg2 + 2) = iv2 * 0x10000 + (uv1 & 0xffff);
  *arg2 = (short)((uint)iv2 >> 0x10);
  return;
}

/* @k10d rtc_clock_ms48_to_sec @ 0x1046d010
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * @end */
uint32_t rtc_clock_ms48_to_sec(RtcClock *self,int *arg2,ushort *arg3)
{
  uint uv1;
  uint uv2;
  int iv3;
  
  uv1 = (uint)*arg3;
  uv2 = *(uint *)(arg3 + 2);
  if ((uv1 < 999) || ((uv1 < 1000 && (uv2 < 0xfffffc18)))) {
    uv1 = (uv1 * 0x400000) / 1000;
    iv3 = uv1 * 0x400 + uv2 / 1000 + (uv1 * -0xfa000 + uv2 % 1000) / 1000;
  }
  else {
    iv3 = -1;
  }
  *arg2 = iv3;
  return (uint32_t)iv3;
}

/* @k10d rtc_clock_city_tz_offset_sec @ 0x1046d124
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 154_kernel_service_query (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a table at DAT_105a8eb0 indexed by param_2, adding 0xe10 if
 *   param_3 is non-zero.
 * summary:
 *   The function performs a simple table lookup. It calculates an offset of either 0 or
 *   0xe10 based on whether param_3 is zero. It then adds this offset to the value stored at
 *   address DAT_105a8eb0 + param_2 * 4. The result is returned in r4. No side effects or
 *   memory writes are observed.
 * @end */
int rtc_clock_city_tz_offset_sec(RtcClock *self,int arg2,int arg3)
{
  int iv1;
  
  if (arg3 == 0) {
    iv1 = 0;
  }
  else {
    iv1 = 0xe10;
  }
  return *(int *)(DAT_105a8eb0/*ROM*/ + arg2 * 4) + iv1;
}

/* @k10d rtc_clock_rtos_set_tim @ 0x1046d13e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 154_kernel_service_query (unit names are model-proposed)
 * purpose:
 *   Copies a 6-byte struct from param_2 onto the stack and calls
 *   dispatch_kernel_service_10010b10, returning true if it returns 0.
 * summary:
 *   The function reads the first ushort and the next 4 bytes from the pointer in param_2
 *   into local stack variables uStack_c and uStack_8. It then passes the address of
 *   uStack_c to the callee dispatch_kernel_service_10010b10. The return value of the callee
 *   is compared to 0, and the result is returned as a boolean. The role of param_1 is not
 *   used in the visible pseudocode.
 * @end */
bool rtc_clock_rtos_set_tim(RtcClock *self,ushort *arg2)
{
  /* B-13 FIX (d329): 2-word INPUT descriptor. The kernel reads it ASCENDING from the pointer it is
   * passed {word0@+0, word1@+4}. The original builds the two words CONTIGUOUSLY at sp-8 (st word0,@sp-8;
   * st word1,@sp-4; &desc=sp-8 — orig 0x1046d13e). The decompiler split them into non-adjacent DESCENDING
   * locals (uStack_c@sp+0xc base, uStack_8@sp+8 = base-4) and passed &uStack_c, so the trap read word1
   * from base+4 (sp+0x10, uninitialized garbage) instead of uStack_8 — the 2nd input word was garbage.
   * Lay the descriptor out contiguously. */
  int iv1;
  uint32_t desc[2];

  desc[0] = (uint32_t)*arg2;
  desc[1] = *(uint32_t *)(arg2 + 2);
  iv1 = __trap_dispatch_kernel_service_10010b10(desc);
  return iv1 == 0;
}

/* @k10d rtc_clock_rtos_get_tim @ 0x1046d166
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 154_kernel_service_query (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a two-word stack buffer and returns success if the helper returns
 *   zero.
 * summary:
 *   Initializes a local 8-byte buffer to zero and passes its address to
 *   call_kernel_service_with_param. Copies the first two bytes of the buffer into the
 *   caller's param_2 and the remaining four bytes into param_2+2. Returns true if
 *   call_kernel_service_with_param returned 0, indicating success. The specific subsystem
 *   is not identifiable from the available callees.
 * @end */
bool rtc_clock_rtos_get_tim(RtcClock *self,uint16_t *arg2)
{
  /* B-13 FIX (d329): 2-word OUTPUT descriptor. The kernel WRITES two result words ASCENDING to the
   * pointer it is passed {word0@+0, word1@+4}. The original lays them CONTIGUOUSLY at sp-8 (clears sp-8
   * and sp-4; &desc=sp-8; reads back *(sp-8) and *(sp-4) — orig 0x1046d166). The decompiler split them
   * into non-adjacent DESCENDING locals (uStack_c@sp+0xc base, uStack_8@sp+8 = base-4) and read word1
   * from uStack_8 (base-4) — a slot the trap never writes — so the 2nd result word (at base+4) was LOST
   * and *(arg2+2) was always 0. Lay the descriptor out contiguously and read desc[1]. */
  int iv1;
  uint32_t desc[2];

  desc[0] = 0;
  desc[1] = 0;
  iv1 = __trap_call_kernel_service_with_param(desc);
  *arg2 = (short)desc[0];
  *(uint32_t *)(arg2 + 2) = desc[1];
  return iv1 == 0;
}

/* @k10d rtc_clock_static_init @ 0x1046d19a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 155_settings_manager (unit names are model-proposed)
 * @end */
uint32_t rtc_clock_static_init(uint32_t arg1)
{
  uint uv1;

  _DAT_80048764/*SDRAM*/ = _DAT_105a5c18/*ROM*/ - 1;
  uv1 = _DAT_105a5c18/*ROM*/ - 0x7d2;
  _DAT_80048768/*SDRAM*/ = (uv1 >> 2) - uv1 / 100;
  return arg1;
}
