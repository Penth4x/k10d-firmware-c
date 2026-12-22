/* ---------------------------------------------------------------------------
 * sdfs_driver.c — SdFsDriver (vtable 0x105aafd8, 59 functions, Units 171-173)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "calendar_date.h"
#include "object_base.h"
#include "sd_activity_led_driver.h"
#include "rtos_heap_pool.h"
#include "drive_mount_table.h"
#include "fat_codec.h"
#include "mbr_part.h"
#include "mbr_sector.h"
#include "rtc_clock.h"
#include "sd_file_info.h"
#include "sdfs_driver.h"
#include "fatfs_block_io.h"

/* @k10d fatfs_get_rtc_timestamp @ 0x1047f97e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   This function is a one-line wrapper that calls sdfs_driver_read_rtc_packed with no
 *   arguments. It has no local variables, no side effects of its own, and returns void. The
 *   role of the callee is unknown, so the wrapper's specific subsystem role cannot be
 *   determined.
 * @end */
void fatfs_get_rtc_timestamp(uint32_t param_x0)

{
  sdfs_driver_read_rtc_packed((uint *)param_x0);
  return;
}

/* @k10d fatfs_get_tick_count @ 0x1047f986
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls call_kernel_with_zero_arg and writes its return value into the memory location
 *   pointed to by param_1.
 * summary:
 *   The function invokes the single callee call_kernel_with_zero_arg, captures the 32-bit
 *   return value in r4, and stores it into the first argument pointer. It acts as a simple
 *   wrapper or getter that exposes the result of call_kernel_with_zero_arg to the caller
 *   via an output parameter. No other side effects or global state modifications are
 *   visible in the pseudocode.
 * @end */
void fatfs_get_tick_count(uint32_t *param_1)

{
  uint32_t uVar1;
  
  uVar1 = call_kernel_with_zero_arg();
  *param_1 = uVar1;
  return;
}

/* @k10d fatfs_pool_alloc @ 0x1047f99c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
uint32_t fatfs_pool_alloc(void *alloc_size)

{
  void *heap_base;
  uint32_t block;

  heap_base = (void *)get_system_heap();
  block = mempool_get_block(heap_base, alloc_size, 2);
  return block;
}

/* @k10d fatfs_pool_free @ 0x1047f9bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fatfs_pool_free(void *block_ptr)

{
  void *heap;

  heap = (void *)get_system_heap();
  mempool_release_block(heap,block_ptr);
  return;
}

/* @k10d sdfs_driver_new @ 0x1047f9da
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105aafd8; returns param_1)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aafd8 (vtable 0x105aafd8, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105aafd8; returns param_1
 * @end */
SdFsDriver *sdfs_driver_new(SdFsDriver *self)
{
  if ((self != NULL) ||
      (self = (SdFsDriver *)heap_alloc((void *)sizeof(SdFsDriver)), self != NULL)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105aafd8/*ROM*/;
    self->last_err = 0;
    self->drive_table = NULL;
    initialize_lens_update_object(&self->read_cb, 8);
    self->write_cb = (void *)sdfs_driver_write_sectors;
    self->read_cb = (void *)sdfs_driver_read_sectors;
  }
  return self;
}

/* @k10d sdfs_driver_delete @ 0x1047fa3a
 * name: verified (structural evidence: stores vtable 0x105aafd8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aafd8 (vtable 0x105aafd8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aafd8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void sdfs_driver_delete(SdFsDriver *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105aafd8/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d sdfs_driver_init @ 0x1047fa70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Stores a configuration pointer and allocates/initializes an array of 8-byte slots based
 *   on a count field.
 * summary:
 *   The function copies three integers from param_2 into global RAM locations
 *   (0x80010030-0x80010038). It then reads a count from offset 0x14 of the first stored
 *   pointer and allocates a buffer of size count*8 bytes using heap_alloc_2. The buffer
 *   pointer is stored at offset 8 of param_1. Finally, it initializes each 8-byte slot in
 *   the buffer with an incrementing index and a zero value. This appears to be a virtual
 *   method (slot 2) for initializing a dynamic array structure within an object.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sdfs_driver_init(SdFsDriver *self,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  iRam80010034 = param_2[1];
  _DAT_80010030/*SDRAM*/ = *param_2;
  iRam80010038 = param_2[2];
  uVar4 = heap_alloc_2(*(int *)(_DAT_80010030/*SDRAM*/ + 0x14) << 3);
  self->drive_table = (void *)(uintptr_t)uVar4;
  iVar1 = _DAT_80010030/*SDRAM*/;
  iVar3 = 0;
  if (0 < *(int *)(_DAT_80010030/*SDRAM*/ + 0x14)) {
    iVar2 = 0;
    do {
      *(int *)((int)(uintptr_t)self->drive_table + iVar2) = iVar3;
      *(uint32_t *)((int)(uintptr_t)self->drive_table + iVar2 + 4) = 0;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 8;
    } while (iVar3 < *(int *)(iVar1 + 0x14));
  }
  return 1;
}

/* @k10d sdfs_driver_start @ 0x1047fade
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper and returns true if the helper's result is zero.
 * summary:
 *   The function invokes allocate_lens_fw_buffer_10541184 and compares its return value to
 *   0. It returns a boolean indicating whether the called function returned zero. No other
 *   side effects or memory accesses are visible in the pseudocode.
 * @end */
bool sdfs_driver_start(void)

{
  int iVar1;
  
  iVar1 = fatfs_allocate_lens_fw_buffer_10541184();
  return iVar1 == 0;
}

/* @k10d sdfs_driver_shutdown @ 0x1047faf6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the value at offset 8 of the object to the
 *   second.
 * summary:
 *   This virtual method (slot 4 of cls_105aafd8) first calls
 *   release_lens_update_context_105441b6 with no arguments, then calls heap_free_2 with the
 *   integer stored at param_1 + 8. The object is 0x14 bytes and derives from cls_1059e4e0.
 *   No camera-specific behavior is evident from the pseudocode or callee names.
 * @end */
void sdfs_driver_shutdown(SdFsDriver *self)

{
  release_lens_update_context_105441b6();
  heap_free_2(self->drive_table);
  return;
}

/* @k10d sdfs_driver_mount @ 0x1047fb16
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_screen_activation_gate)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Determines if a screen is enabled or can be activated on-demand, returning a boolean
 *   gate status.
 * summary:
 *   The function first checks if the screen is already enabled via
 *   drive_mount_table_is_mounted. If not, it checks a condition via drive_mount_table_mount; if
 *   that passes, it attempts activation via sdfs_driver_mount_drive_slot. If activation fails,
 *   it calls drive_mount_table_unmount, likely to reset or disable the screen state.
 *   Returns true if the screen is active or successfully activated.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdfs_driver_mount(SdFsDriver *self, uint8_t *entry_key)

{
  char cur_enabled;
  int key_ok;
  bool enabled;

  /* _DAT_80010030 is the registry base word; the original re-reads it fresh as the
     1st argument of each of these three calls (an intervening call may mutate it),
     so the read is intentionally repeated rather than hoisted. */
  cur_enabled = drive_mount_table_is_mounted((DriveMountTable *)(uintptr_t)(_DAT_80010030), entry_key);
  enabled = true;
  if (cur_enabled == '\0') {
    key_ok = drive_mount_table_mount((DriveMountTable *)(uintptr_t)(_DAT_80010030), entry_key);
    if (key_ok == 0) {
      enabled = false;
    }
    else {
      enabled = sdfs_driver_mount_drive_slot(self, entry_key);
      if (!enabled) {
        drive_mount_table_unmount((DriveMountTable *)(uintptr_t)(_DAT_80010030), entry_key);
      }
    }
  }
  return enabled;
}

/* @k10d sdfs_driver_unmount @ 0x1047fb70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions with param_2 and stores their return values into a struct at
 *   param_1.
 * summary:
 *   The function invokes an external function at 0x10544148 with param_2 and writes the
 *   32-bit result to offset 4 of the object pointed to by param_1. It then calls
 *   drive_mount_table_unmount with a global pointer _DAT_80010030 and param_2, returning
 *   that result. The specific roles of the helpers and the struct layout are not
 *   determinable from the provided pseudocode and callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sdfs_driver_unmount(SdFsDriver *self,uint8_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = process_data_with_retry_flag((void *)(param_2));
  self->last_err = uVar1;
  uVar1 = drive_mount_table_unmount((DriveMountTable *)(uintptr_t)_DAT_80010030/*SDRAM*/,param_2);
  return uVar1;
}

/* @k10d sdfs_driver_open @ 0x1047fb9e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper to get a size, allocates a buffer of that size plus 0x20, and stores the
 *   pointer or error code.
 * summary:
 *   Invokes sdfs_driver_map_open_mode with param_1 and param_3 to obtain a value.
 *   Calls the function at 0x1053fcb4 (likely a memory allocator) with param_2, the result,
 *   and 0x20. If the result is less than 1, stores the error code in *(param_1 + 4);
 *   otherwise, stores the allocated pointer in *param_4 and clears *(param_1 + 4). Returns
 *   true if the result is positive.
 * @end */
bool sdfs_driver_open(SdFsDriver *self,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = sdfs_driver_map_open_mode(self,param_3);
  iVar2 = run_lens_update_sequence_1053fcb4((uint32_t)(param_2), (uint)(uVar1), (uint)(0x20));
  if (iVar2 < 1) {
    self->last_err = iVar2;
  }
  else {
    *param_4 = iVar2;
    self->last_err = 0;
  }
  return 0 < iVar2;
}

/* @k10d sdfs_driver_close @ 0x1047fbda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_close(SdFsDriver *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = validate_and_dispatch_lens_state((uint32_t)(param_2));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_read @ 0x1047fbfe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_read(SdFsDriver *self,uint32_t param_2,uint32_t param_3,int param_4,int param_5)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = fatfs_write_data_blocks_to_device((uint32_t)(param_2), (int)(param_3), (uint)(param_4 * param_5), (int *)(&uStack_c));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_write @ 0x1047fc38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_write(SdFsDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = fatfs_write_data_to_connected_device((uint32_t)(param_2), (void *)(param_3), (uint)(param_4), (int *)(&uStack_c));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_seek @ 0x1047fc6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_seek(SdFsDriver *self,uint32_t param_2,uint32_t param_3,uint16_t param_4)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = validate_lens_fw_update_offset((uint32_t)(param_2), (uint)(param_3), (ushort)(param_4), (int *)(&uStack_c));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_remove @ 0x1047fca6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_remove(SdFsDriver *self,char *param_2)

{
  int iVar1;
  
  iVar1 = fatfs_run_seven_step_state_sequence_105406f4(param_2);
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_mkdir @ 0x1047fcca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls an allocator with size 0x1ff, stores the pointer in param_1+4, and returns 1 if
 *   the result is NULL or -0x11.
 * summary:
 *   Invokes the function at 0x1053f8de with param_2 and a size of 0x1ff (511 bytes). The
 *   return value is stored at offset 4 of the structure pointed to by param_1. The function
 *   returns 1 if the allocation result is 0 (NULL) or -0x11 (likely an error code),
 *   otherwise 0. This pattern suggests a check for successful allocation or a specific
 *   error state, though the exact semantics of -0x11 are not defined in the brief.
 * @end */
uint32_t sdfs_driver_mkdir(SdFsDriver *self,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = run_lens_update_sequence_1053f8de((uint32_t)(param_2), (uint32_t)(0x1ff));
  self->last_err = iVar1;
  if ((iVar1 == 0) || (iVar1 == -0x11)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d sdfs_driver_rmdir @ 0x1047fcfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_rmdir(SdFsDriver *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = run_seven_step_state_sequence_10540d3c((uint32_t)(param_2));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_rename @ 0x1047fd1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_rename(SdFsDriver *self,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = fatfs_process_two_buffer_transfer((uint32_t)(param_2), (uint32_t)(param_3));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_get_attr @ 0x1047fd44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_get_attr(SdFsDriver *self,void *param_2,uint *param_3)

{
  uint32_t uVar1;
  byte bStack_9;
  
  bStack_9 = 0;
  uVar1 = read_byte_via_helper(param_2,&bStack_9);
  self->last_err = uVar1;
  *param_3 = (uint)bStack_9;
  return self->last_err == 0;
}

/* @k10d sdfs_driver_set_attr @ 0x1047fd7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_set_attr(SdFsDriver *self,char *param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = run_seven_step_operation_sequence(param_2,param_3 & 0xff);
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_move @ 0x1047fda4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
int sdfs_driver_move(SdFsDriver *self,char *param_2,char *param_3)

{
  uint uVar1;
  bool bVar2;
  int iVar3;
  uint uStack_c;
  
  uStack_c = 0;
  uVar1 = 1;
  iVar3 = 0;
  do {
    if (iVar3 == 0) {
      bVar2 = sdfs_driver_copy(self,param_2,param_3);
      uVar1 = (uint)bVar2;
    }
    else if (iVar3 == 1) {
      bVar2 = sdfs_driver_get_attr(self,param_2,&uStack_c);
      uVar1 = (uint)bVar2;
    }
    else if (iVar3 == 2) {
      uVar1 = sdfs_driver_set_attr(self,param_3,uStack_c);
    }
    else if (iVar3 == 3) {
      uVar1 = sdfs_driver_remove(self,param_2);
    }
    iVar3 = iVar3 + 1;
  } while ((iVar3 < 4) && (uVar1 == 1));
  return uVar1;
}

/* @k10d sdfs_driver_copy @ 0x1047fe0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
bool sdfs_driver_copy(SdFsDriver *self,void *param_2,void *param_3)

{
  int iVar1;
  
  iVar1 = process_two_object_transfer((uint32_t)(param_2), (uint32_t)(param_3));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_stat @ 0x1047fe34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Copies a 128-byte block from ROM to the stack, calls a validation routine, and if
 *   successful, initializes and dispatches a data structure to param_3.
 * summary:
 *   The function first copies 0x80 bytes from 0x105aaffc to a local stack buffer. It then
 *   calls sdfs_driver_raw_stat_path with param_1, param_2, and this buffer. If
 *   that call returns true, it calls sd_file_info_set_name to populate a local
 *   structure, copies specific fields to param_3, and invokes a sequence of helper
 *   functions (alloc_and_init_small_struct_1045c524, fat_codec_get_instance,
 *   fat_codec_decode_datetime, copy_eight_bytes_1045c584, free_heap_if_flag_set_1045c56c)
 *   that appear to initialize and process a 16-byte object. The specific camera subsystem
 *   is not identifiable from the available callee names.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdfs_driver_stat(SdFsDriver *self,void *param_2,void *param_3)

{
  bool bVar2;
  uint32_t uVar1;
  int i;
  /* the file-info record the FatFs stat fills: ONE 0x218-byte object (stock r14-0x220), started from the
   * template at ROM 0x105AB000; its name at +0x200, attribute byte +0x20D, date/time halfwords +0x20E and
   * +0x210, size word +0x214 */
  uint32_t info[0x218 / 4];
  uint16_t auStack_10 [4];

  for (i = 0x218 / 4 - 1; i >= 0; i--)
    info[i] = ((const uint32_t *)0x105ab000)[i];
  bVar2 = sdfs_driver_raw_stat_path(self,param_2,info);
  if (bVar2) {
    sd_file_info_set_name((SdFileInfo *)(uintptr_t)(param_3), (char *)info + 0x200);
    *(uint8_t *)((int)param_3 + 0xd) = *((uint8_t *)info + 0x20d);
    *(uint32_t *)((int)param_3 + 0x10) = info[0x214 / 4];
    calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
    uVar1 = fat_codec_get_instance();
    fat_codec_decode_datetime((FatCodec *)(uintptr_t)(uVar1), (uint)*(uint16_t *)((uint8_t *)info + 0x20e), (uint)*(uint16_t *)((uint8_t *)info + 0x210), auStack_10);
    calendar_date_copy((uint16_t *)((int)param_3 + 0x14),auStack_10);
    calendar_date_delete(auStack_10,2);
  }
  return bVar2;
}

/* @k10d sdfs_driver_fstat @ 0x1047fef6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdfs_driver_fstat(SdFsDriver *self,uint32_t param_2,void *param_3)

{
  bool bVar2;
  uint32_t uVar1;
  int iVar3;
  uint8_t *puVar5;
  /* stock frame offsets 0x240..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_240[16];
    uint8_t pad_0_[8];
    uint32_t auStack_228[128];
    char acStack_28[13];
    uint8_t uStack_1b;
    ushort uStack_1a;
    ushort uStack_18;
    uint8_t pad_1_[2];
    uint32_t uStack_14;
    uint16_t auStack_10[4];
  } frame_;
  int iVar4;
  
  puVar5 = frame_.auStack_240;
  iVar4 = 0x218;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)((int)frame_.auStack_228 + iVar4 + -4) = *(uint32_t *)(DAT_105ab214/*ROM*/ + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  bVar2 = sdfs_driver_raw_stat_handle(self,param_2,frame_.auStack_228);
  if (bVar2) {
    sd_file_info_set_name((SdFileInfo *)(uintptr_t)(param_3), frame_.acStack_28);
    *(uint8_t *)((int)param_3 + 0xd) = frame_.uStack_1b;
    *(uint32_t *)((int)param_3 + 0x10) = frame_.uStack_14;
    puVar5[3] = 0;
    puVar5[7] = 0;
    puVar5[0xb] = 0;
    puVar5[0xf] = 0;
    calendar_date_new(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],puVar5[0xf]);
    uVar1 = fat_codec_get_instance();
    fat_codec_decode_datetime((FatCodec *)(uintptr_t)(uVar1), (uint)frame_.uStack_1a, (uint)frame_.uStack_18, frame_.auStack_10);
    calendar_date_copy((uint16_t *)((int)param_3 + 0x14),frame_.auStack_10);
    calendar_date_delete(frame_.auStack_10,2);
  }
  return bVar2;
}

/* @k10d sdfs_driver_get_free_space @ 0x1047ffb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
bool sdfs_driver_get_free_space(SdFsDriver *self,uint32_t param_2,void *param_3,void *param_4,uint *param_5)

{
  int iVar1;
  
  iVar1 = (int)init_context_and_dispatch((void *)param_2,(uint32_t *)param_3,(int *)param_4,(int)param_5);
  self->last_err = iVar1;
  if ((iVar1 == 0) && (1 < *param_5)) {
    *param_5 = *param_5 - 1;
  }
  return self->last_err == 0;
}

/* @k10d sdfs_driver_format_drive @ 0x1047fff8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with two args, stores the result at offset 4 of the first struct, and
 *   returns whether it was zero.
 * summary:
 *   Invokes get_lens_info_string(param_2, param_3) and writes the returned integer into
 *   *(param_1 + 4). Returns true if the helper returned 0, false otherwise. The role of
 *   get_lens_info_string is unknown, so the camera subsystem cannot be determined.
 * @end */
bool sdfs_driver_format_drive(SdFsDriver *self,void *param_2,char *param_3)

{
  int iVar1;
  
  iVar1 = get_lens_info_string(param_2,param_3);
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_is_write_protected @ 0x1048001e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * purpose:
 *   Queries a virtual method on an object retrieved from a global pointer and returns true
 *   if the result is zero.
 * summary:
 *   The function calls drive_mount_table_get_dev with the global pointer
 *   _DAT_80010030 to obtain an object handle. It then performs a virtual call to slot 10
 *   (offset 0x54) of that object's vtable, passing the object as the 'this' pointer. The
 *   return value is compared to zero, indicating a boolean check on the object's state or a
 *   specific property.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdfs_driver_is_write_protected(SdFsDriver *self, uint32_t drive_idx)

{
  int iVar1;
  
  iVar1 = drive_mount_table_get_dev((DriveMountTable *)(uintptr_t)(_DAT_80010030/*SDRAM*/),(uint8_t *)(drive_idx));
  iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].adj);
  return iVar1 == 0;
}

/* @k10d sdfs_driver_is_mounted @ 0x10480050
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object from a global pointer and invokes a virtual method to return a
 *   boolean result.
 * summary:
 *   The function calls drive_mount_table_get_dev with the global _DAT_80010030
 *   as an argument to obtain an object pointer. It then performs a virtual function call on
 *   this object, specifically accessing the vtable at offset 0x4c (slot 9) and applying a
 *   this-adjustment from offset 0x48. The return value of this virtual call is tested
 *   against zero and returned as a boolean.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdfs_driver_is_mounted(SdFsDriver *self, uint32_t key_out)

{
  int iVar1;
  
  iVar1 = drive_mount_table_get_dev((DriveMountTable *)(uintptr_t)(_DAT_80010030/*SDRAM*/),(uint8_t *)(key_out));
  iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj);
  return iVar1 != 0;
}

/* @k10d sdfs_driver_get_drive_offset @ 0x10480082
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int sdfs_driver_get_drive_offset(SdFsDriver *self,int param_2)

{
  return *(int *)(_DAT_80010030/*SDRAM*/ + 0xc) + param_2 * 8 + 4;
}

/* @k10d sdfs_driver_get_last_error @ 0x10480096
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * purpose:
 *   Reads the second int field of the object pointed to by param_1 and passes it as the
 *   second argument to sdfs_driver_map_error.
 * summary:
 *   This is a thin wrapper that dereferences param_1, extracts the integer at offset +4,
 *   and forwards both the object pointer and that value to sdfs_driver_map_error. It
 *   returns the callee's result directly. No other side effects or globals are touched.
 * @end */
uint32_t sdfs_driver_get_last_error(SdFsDriver *self)

{
  uint32_t uVar1;
  
  uVar1 = sdfs_driver_map_error(self,self->last_err);
  return uVar1;
}

/* @k10d sdfs_driver_opendir @ 0x104800a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
bool sdfs_driver_opendir(SdFsDriver *self,void *param_2,uint32_t *param_3)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = fatfs_execute_lens_operation((uint32_t)(param_2), (int)(&uStack_c));
  self->last_err = iVar1;
  *param_3 = uStack_c;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_readdir @ 0x104800da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
bool sdfs_driver_readdir(SdFsDriver *self,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  iVar1 = validate_and_dispatch_update_request((uint32_t)(param_2), (int)(param_3));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_closedir @ 0x10480100
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * @end */
bool sdfs_driver_closedir(SdFsDriver *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = check_lens_fw_update_ready((uint32_t)(param_2));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_open_entry @ 0x10480124
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 172_key_entry_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1 and param_3, passes the result to a function at 0x104e6a1c
 *   with param_2, and stores the outcome in either param_1+4 or param_4 based on the sign
 *   of the result.
 * summary:
 *   The function invokes sdfs_driver_map_open_mode(param_1, param_3) to obtain an
 *   intermediate value. It then calls an unknown function at 0x104e6a1c with param_2 and
 *   that intermediate value. If the return value is less than 1, it is stored at param_1 +
 *   4; otherwise, it is stored in *param_4 and param_1 + 4 is set to 0. The function
 *   returns true if the final result is positive.
 * @end */
bool sdfs_driver_open_entry(SdFsDriver *self,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = sdfs_driver_map_open_mode(self,param_3);
  iVar2 = process_sensor_readout_request_104e6a1c((uint32_t)(param_2), (uint)(uVar1));
  if (iVar2 < 1) {
    self->last_err = iVar2;
  }
  else {
    *param_4 = iVar2;
    self->last_err = 0;
  }
  return 0 < iVar2;
}

/* @k10d sdfs_driver_read_rtc_packed @ 0x10480158
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sdfs_driver_read_rtc_packed(uint *param_1)

{
  byte bVar2;
  int iVar1;
  uint16_t auStack_10 [4];
  
  calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
  rtc_clock_get_local_time((RtcClock *)(uintptr_t)(uRam80010034), auStack_10);
  bVar2 = read_byte_at_offset_seven(auStack_10);
  *param_1 = (uint)bVar2;
  bVar2 = read_byte_at_offset_six(auStack_10);
  param_1[1] = (uint)bVar2;
  bVar2 = read_byte_at_offset_5(auStack_10);
  param_1[2] = (uint)bVar2;
  bVar2 = read_byte_at_offset_three(auStack_10);
  param_1[3] = (uint)bVar2;
  bVar2 = read_byte_at_offset_two(auStack_10);
  param_1[4] = bVar2 - 1;
  iVar1 = read_first_word_1045c66c(auStack_10);
  param_1[5] = iVar1 - 0x76c;
  calendar_date_delete(auStack_10,2);
  return;
}

/* @k10d sdfs_driver_read_sectors @ 0x10480210
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sdfs_driver_read_sectors(void *param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_10;
  
  iVar1 = drive_mount_table_get_dev((DriveMountTable *)(uintptr_t)(_DAT_80010030/*SDRAM*/),(uint8_t *)(*(int *)((int)_DAT_80010030 + 0xc) + *(int *)param_1 * 8 + 4));
  iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj + iVar1);
  if (iVar2 == 0) {
    uStack_10 = 0xffffffed;
  }
  else {
    iVar2 = 0;
    sd_activity_led_driver_on((SdActivityLedDriver *)(void *)((void*)(pvRam80010038)));
    uStack_10 = 0xfffffffb;
    while (iVar3 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[7].fn)
                             (((vtbl_entry*)(*(int *)(iVar1 + 4)))[7].adj + iVar1,
                              *(int *)((int)param_1 + 4) + param_2,param_3,param_4), iVar3 == 0) {
      iVar3 = (**(code **)(*(int *)(iVar1 + 4) + 0x1c))
                        (*(short *)(*(int *)(iVar1 + 4) + 0x18) + iVar1,0);
      if ((iVar3 == 0) || (iVar2 = iVar2 + 1, 2 < iVar2)) goto LAB_104802c0;
    }
    uStack_10 = 0;
LAB_104802c0:
    sd_activity_led_driver_off((SdActivityLedDriver *)(void *)((void*)(pvRam80010038)));
  }
  return uStack_10;
}

/* @k10d sdfs_driver_write_sectors @ 0x104802d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sdfs_driver_write_sectors(int param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_10;
  
  iVar1 = drive_mount_table_get_dev((DriveMountTable *)(uintptr_t)(_DAT_80010030/*SDRAM*/),(uint8_t *)(*(int *)((int)_DAT_80010030 + 0xc) + *(int *)param_1 * 8 + 4));
  iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj + iVar1);
  if (iVar2 == 0) {
    uStack_10 = 0xffffffed;
  }
  else {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].fn)
                      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].adj + iVar1);
    if (iVar2 == 0) {
      iVar2 = 0;
      sd_activity_led_driver_on((SdActivityLedDriver *)(void *)((void*)(pvRam80010038)));
      uStack_10 = 0xfffffc17;
      while (iVar3 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[6].fn)
                               (((vtbl_entry*)(*(int *)(iVar1 + 4)))[6].adj + iVar1,
                                *(int *)(param_1 + 4) + param_2,param_3,param_4), iVar3 == 0) {
        iVar3 = (**(code **)(*(int *)(iVar1 + 4) + 0x1c))
                          (*(short *)(*(int *)(iVar1 + 4) + 0x18) + iVar1,0);
        if ((iVar3 == 0) || (iVar2 = iVar2 + 1, 2 < iVar2)) goto LAB_104803a6;
      }
      uStack_10 = 0;
LAB_104803a6:
      sd_activity_led_driver_off((SdActivityLedDriver *)(void *)((void*)(pvRam80010038)));
    }
    else {
      uStack_10 = 0xffffffe2;
    }
  }
  return uStack_10;
}

/* @k10d sdfs_driver_raw_init_fs @ 0x104803ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_init_fs(SdFsDriver *self)

{
  int iVar1;
  
  iVar1 = call_function_at_0x1053e4f4();
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_mount_vol @ 0x104803dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_mount_vol(SdFsDriver *self,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = populate_lens_info_struct((void *)(param_2), (uint32_t *)(param_3));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_unmount_vol @ 0x10480402
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_unmount_vol(SdFsDriver *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = lens_fw_update_step_1053f500((void *)(param_2));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_flush_vol @ 0x10480426
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_flush_vol(SdFsDriver *self,void *param_2)

{
  int iVar1;
  
  iVar1 = fatfs_run_two_step_helper(param_2);
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_set_cwd @ 0x1048044a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_set_cwd(SdFsDriver *self,void *param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = fatfs_write_buffer_to_device(param_2,param_3);
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_get_cwd @ 0x10480470
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_get_cwd(SdFsDriver *self,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = fatfs_set_lens_update_state((void *)(param_2), (int)(param_3));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_stat_path @ 0x10480496
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_stat_path(SdFsDriver *self,char *param_2,void *param_3)

{
  int extraout_r4;
  
  extraout_r4 = (int)fatfs_process_buffer_with_status_check(param_2,param_3);
  self->last_err = extraout_r4;
  return extraout_r4 == 0;
}

/* @k10d sdfs_driver_raw_stat_handle @ 0x104804bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_stat_handle(SdFsDriver *self,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  iVar1 = validate_and_copy_lens_object_fields((uint32_t)(param_2), (int)(param_3));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_ioctl @ 0x104804e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
uint32_t sdfs_driver_raw_ioctl(SdFsDriver *self,uint32_t param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  int iStack_c;
  
  iStack_c = 0;
  iVar1 = write_data_block_to_device((uint32_t)(param_2), (uint)(param_3), (uint *)(&iStack_c));
  self->last_err = iVar1;
  if ((iVar1 != 0) || (uVar2 = 1, param_3 != iStack_c)) {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d sdfs_driver_raw_sync_handle @ 0x1048051a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_sync_handle(SdFsDriver *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = process_lens_update_entry((char *)(param_2));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_raw_truncate @ 0x1048053e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
bool sdfs_driver_raw_truncate(SdFsDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = init_context_and_dispatch_callback((void *)(param_2), (uint8_t *)(param_3), (int)(param_4));
  self->last_err = iVar1;
  return iVar1 == 0;
}

/* @k10d sdfs_driver_mount_drive_slot @ 0x10480566
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed lazy_activate_screen_entry)
 * unit: 173_screen_activation (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block, builds and activates a screen object via vtable calls, and
 *   stores the result or an error code in the container.
 * summary:
 *   The function retrieves a block from the system heap and looks up an entry using
 *   drive_mount_table_get_dev. It invokes virtual methods at offsets 0x1c and
 *   0x3c to build and activate the object. On success, it initializes a sub-object via
 *   sdfs_driver_lookup_drive_slot and registers it with
 *   process_buffer_state_transition_1053f676; on failure, it sets the container's status
 *   field to 0xfffffcae or 0xfffffffb. Finally, it releases the heap block and returns a
 *   boolean indicating success.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdfs_driver_mount_drive_slot(SdFsDriver *self, void *entry_key)

{
  bool bVar1;
  void *block;
  int obj;
  int vret;
  uint32_t le_word;
  void *heap;
  uint32_t sub_obj;
  uint8_t zero_buf [8];
  uint8_t le_buf [8];

  block = (void *)get_system_heap();
  block = (void *)mempool_get_block(block,(void *)0x200,2);
  obj = drive_mount_table_get_dev((DriveMountTable *)(uintptr_t)(_DAT_80010030/*SDRAM*/),entry_key);
  bVar1 = true;
  vret = (((vtbl_entry*)(*(int *)(obj + 4)))[3].fn)
                 (((vtbl_entry*)(*(int *)(obj + 4)))[3].adj + obj,0);
  if ((vret != 0) &&
     (vret = (((vtbl_entry*)(*(int *)(obj + 4)))[7].fn)
                    (((vtbl_entry*)(*(int *)(obj + 4)))[7].adj + obj,0,1,block), vret != 0)) {
    bVar1 = false;
    mbr_sector_new((MbrSector *)(uintptr_t)(&sub_obj), block);
    mbr_part_new((MbrPart *)(uintptr_t)(zero_buf));
    vret = mbr_sector_find_partition((MbrSector *)(uintptr_t)(&sub_obj), zero_buf);
    if (vret == 0) {
      vret = sdfs_driver_lookup_drive_slot(self,entry_key);
      *(uint32_t *)(vret + 4) = 0;
    }
    else {
      vret = sdfs_driver_lookup_drive_slot(self,entry_key);
      le_word = mbr_part_get_le32((MbrPart *)(uintptr_t)(zero_buf), le_buf);
      *(uint32_t *)(vret + 4) = le_word;
    }
    vret = process_buffer_state_transition_1053f676(entry_key,(char *)&self->read_cb,vret);
    self->last_err = vret;
    mbr_part_delete((MbrPart *)(uintptr_t)(zero_buf), 2);
    mbr_sector_delete((MbrSector *)(uintptr_t)(&sub_obj), 2);
  }
  if (bVar1) {
    obj = (((vtbl_entry*)(*(int *)(obj + 4)))[12].fn)(((vtbl_entry*)(*(int *)(obj + 4)))[12].adj + obj)
    ;
    if (obj == 5) {
      self->last_err = (int)0xfffffcae;
    }
    else {
      self->last_err = (int)0xfffffffb;
    }
  }
  heap = (void *)get_system_heap();
  mempool_release_block(heap,block);
  if (self->last_err == 0) {
    sdfs_driver_raw_set_cwd(self,entry_key,5000);
  }
  return self->last_err == 0;
}

/* @k10d sdfs_driver_map_open_mode @ 0x104806c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 173_screen_activation (unit names are model-proposed)
 * purpose:
 *   Returns a fixed code value based on an integer index parameter.
 * summary:
 *   The function takes an integer parameter and returns one of five hardcoded values: 0,
 *   0x102, 2, 10, or 0xffff. The first parameter is unused. Without context from callers or
 *   callees, the specific meaning of these codes is unknown.
 * @end */
uint32_t sdfs_driver_map_open_mode(SdFsDriver *self,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 1) {
    uVar1 = 0;
  }
  else if (param_2 == 0) {
    uVar1 = 0x102;
  }
  else if (param_2 == 2) {
    uVar1 = 2;
  }
  else if (param_2 == 3) {
    uVar1 = 10;
  }
  else {
    uVar1 = 0xffff;
  }
  return uVar1;
}

/* @k10d sdfs_driver_map_error @ 0x104806ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
uint32_t sdfs_driver_map_error(SdFsDriver *self,int param_2)

{
  if (param_2 == -0x1d) {
    return 4;
  }
  if (param_2 < -0x1c) {
    if (param_2 != -0x259) {
      if (-0x259 < param_2) {
        if (param_2 == -0x1f6) {
          return 6;
        }
        if (param_2 < -0x1f5) {
          if (param_2 == -600) {
            return 0xd;
          }
          if (param_2 != -0x208) {
            if (param_2 == -0x1ff) {
              return 10;
            }
            return 0x15;
          }
        }
        else {
          if (param_2 == -0x1f5) {
            return 5;
          }
          if (param_2 != -0x4e) {
            if (param_2 == -0x27) {
              return 7;
            }
            if (param_2 == -0x1e) {
              return 10;
            }
            return 0x15;
          }
        }
        return 2;
      }
      if (param_2 == -0x32a) {
        return 9;
      }
      if (param_2 < -0x329) {
        if (param_2 == -1000) {
          return 0x11;
        }
        if (param_2 != -0x38e) {
          if (param_2 == -0x352) {
            return 0x13;
          }
          return 0x15;
        }
      }
      else if (param_2 != -0x321) {
        if (param_2 == -0x26c) {
          return 0xd;
        }
        if (param_2 == -0x263) {
          return 0xd;
        }
        if (param_2 == -0x262) {
          return 0xd;
        }
        return 0x15;
      }
      return 1;
    }
  }
  else if (param_2 != -0x10) {
    if (param_2 < -0xf) {
      if (param_2 == -0x16) {
        return 0xc;
      }
      if (-0x16 < param_2) {
        if (param_2 == -0x15) {
          return 10;
        }
        if (param_2 == -0x14) {
          return 2;
        }
        if (param_2 == -0x13) {
          return 0xf;
        }
        if (param_2 != -0x11) {
          return 0x15;
        }
        return 8;
      }
      if ((param_2 != -0x1c) && (param_2 != -0x1b)) {
        if (param_2 != -0x18) {
          return 0x15;
        }
        return 3;
      }
    }
    else {
      if (param_2 == -5) {
        return 0x12;
      }
      if (param_2 < -4) {
        if (param_2 != -0xc) {
          if (param_2 == -9) {
            return 0xb;
          }
          if (param_2 == -6) {
            return 0xf;
          }
          return 0x15;
        }
      }
      else if (param_2 != -3) {
        if (param_2 == -2) {
          return 2;
        }
        if (param_2 != 0) {
          if (param_2 == 1) {
            return 5;
          }
          return 0x15;
        }
        return 0;
      }
    }
  }
  return 0xd;
}

/* @k10d sdfs_driver_lookup_drive_slot @ 0x104808f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 173_screen_activation (unit names are model-proposed)
 * purpose:
 *   Returns a byte offset computed as a base value plus an index times 8, or zero if the
 *   index lookup fails.
 * summary:
 *   Calls drive_mount_table_find_slot with a global pointer and param_2 to obtain an index. If the
 *   result is negative, returns 0. Otherwise, adds the result multiplied by 8 to the
 *   integer stored at offset 8 of param_1. The function appears to be a simple offset
 *   calculator for an 8-byte-stride table or array.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int sdfs_driver_lookup_drive_slot(SdFsDriver *self, uint8_t *key)

{
  int index;
  int base_offset;

  index = drive_mount_table_find_slot((DriveMountTable *)(uintptr_t)_DAT_80010030/*SDRAM*/, key);
  if (index < 0) {
    return 0;
  }
  base_offset = (int)(uintptr_t)self->drive_table;
  return base_offset + index * 8;
}

/* @k10d sdfs_drive_table_new @ 0x10480920
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 173_screen_activation (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte heap block (or uses a provided pointer) and zeroes its three 32-bit
 *   fields.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(0xc) to obtain a 12-byte block; on success (or if
 *   param_1 was non-NULL) it writes 0 to the first three words of the block. The caller is
 *   virtual method slot 2 of cls_105ab50c, suggesting this is a constructor or reset
 *   routine for a small 3-word object. No camera-specific MMIO or subsystem behavior is
 *   visible in the code itself.
 * @end */
void sdfs_drive_table_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d sdfs_drive_table_delete @ 0x10480944
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
void sdfs_drive_table_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d sdfs_iface_new @ 0x1048095c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105ab430; returns param_1)
 * unit: 173_screen_activation (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab430 (vtable 0x105ab430, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105ab430; returns param_1
 * @end */
void sdfs_iface_new(cls_105ab430 *param_1)

{
  if ((param_1 != (cls_105ab430 *)0x0) ||
     (param_1 = (cls_105ab430 *)heap_alloc((void *)4), param_1 != (cls_105ab430 *)0x0)) {
    param_1->field_0x0 = 0x105ab430/*ROM*/;
  }
  return;
}

/* @k10d sdfs_iface_delete @ 0x1048097c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 173_screen_activation (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105ab430: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the object's first word (vtable pointer) to 0x105ab430, then calls heap_free on
 *   the object if param_2 has bit 0 set. This is virtual slot 1 of cls_105ab430, matching
 *   the standard C++ deleting destructor pattern seen in sibling classes cls_105ab47c and
 *   cls_105ab720. The object is 4 bytes (just the vtable pointer), so no member destruction
 *   is needed.
 * @end */
void sdfs_iface_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105ab430/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d sdfs_clamp_max @ 0x1048099c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 173_screen_activation (unit names are model-proposed)
 * @end */
int sdfs_clamp_max(int param_1,int param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}
