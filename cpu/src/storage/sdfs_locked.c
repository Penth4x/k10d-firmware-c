/* ---------------------------------------------------------------------------
 * sdfs_locked.c — SdFsLocked (vtable 0x105ab47c, 32 methods, Unit 175)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_mutex.h"
#include "fat_codec.h"
#include "sdfs_driver.h"
#include "sd_file_info.h"
#include "sd_dir_find.h"
#include "sdfs_locked.h"

/* @k10d sdfs_locked_new @ 0x10480c00
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105ab47c; returns param_1)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab47c (vtable 0x105ab47c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105ab47c; returns param_1
 * @end */
SdFsLocked *sdfs_locked_new(SdFsLocked *self)
{
  if ((self != NULL) ||
      (self = (SdFsLocked *)heap_alloc((void *)sizeof(SdFsLocked)), self != NULL)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    sdfs_iface_new((cls_105ab430 *)&self->fs_vtable);
    self->vtable = 0x105ab47c/*ROM*/;
    self->fs_vtable = 0x105ab4cc/*ROM*/;
    self->fs_driver = NULL;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)self->mutex));
  }
  return self;
}

/* @k10d sdfs_locked_delete @ 0x10480c5c
 * name: verified (structural evidence: stores vtable 0x105ab47c to *this; heap_free(this) under (param_2 & 1))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab47c (vtable 0x105ab47c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab47c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void sdfs_locked_delete(SdFsLocked *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105ab47c/*ROM*/;
    self->fs_vtable = 0x105ab4cc/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)self->mutex, 2);
    sdfs_iface_delete(&self->fs_vtable, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d sdfs_locked_init_mutex @ 0x10480cb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
bool sdfs_locked_init_mutex(SdFsLocked *self)

{
  int iVar1;
  
  iVar1 = rtos_mutex_create_auto((RtosMutex *)(void *)self->mutex, 1, 0x1f);
  return 0 < iVar1;
}

/* @k10d sdfs_locked_stub_true @ 0x10480cd6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105ab47c that simply returns 1.
 *   It has no arguments, no side effects, and no callees. The specific camera subsystem
 *   role cannot be determined from the code alone.
 * @end */
uint32_t sdfs_locked_stub_true(void)

{
  return 1;
}

/* @k10d sdfs_locked_stub_noop @ 0x10480cda
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 175_sd_file_settings (address-natural: after sdfs_locked_stub_true 0x10480cd6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t sdfs_locked_stub_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d sdfs_locked_open @ 0x10480cdc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with three parameters, releases the lock, and returns
 *   the helper's result.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at offset 0xc of param_1,
 *   then invokes sdfs_driver_open with the value at offset 8 of param_1,
 *   param_2, param_3, and param_4. It then calls check_kernel_call_success_10459d88 on the
 *   same pointer at offset 0xc and returns the result from sdfs_driver_open.
 *   The pattern suggests a critical section or mutex lock/unlock around the core operation.
 * @end */
uint32_t sdfs_locked_open(SdFsLocked *self,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_open(self->fs_driver, param_2, param_3, param_4);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_close @ 0x10480d20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Calls a helper function on a field of param_1 while bracketing it with two other helper
 *   calls.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at param_1+0xc, then calls
 *   sdfs_driver_close with the value at param_1+8 and param_2, and
 *   finally calls check_kernel_call_success_10459d88 on the pointer at param_1+0xc. It
 *   returns the result of the middle call. The pattern suggests a lock/unlock or begin/end
 *   pair around a core operation, but the specific roles of the callees are unknown.
 * @end */
uint32_t sdfs_locked_close(SdFsLocked *self,uint32_t param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_close(self->fs_driver, param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_read @ 0x10480d58
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with four parameters, releases the lock, and returns
 *   the helper's result.
 * summary:
 *   The function calls call_kernel_with_short_id on a pointer derived from param_1 + 0xc,
 *   likely acquiring a lock or entering a critical section. It then reads an integer from
 *   param_1 + 8 and calls sdfs_driver_read with that value, param_2,
 *   param_3, the constant 1, and param_4. Finally, it calls
 *   check_kernel_call_success_10459d88 on the same pointer, likely releasing the lock, and
 *   returns the boolean result from sdfs_driver_read. The pattern
 *   strongly suggests a synchronized call to an underlying operation.
 * @end */
bool sdfs_locked_read(SdFsLocked *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  uint32_t auStack_20[1];
  
  piVar3 = (int *)auStack_20;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  iVar1 = (int)(uintptr_t)self->fs_driver;
  *piVar3 = param_4;
  bVar2 = sdfs_driver_read((SdFsDriver *)(uintptr_t)(iVar1), param_2, param_3, 1, *piVar3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return bVar2;
}

/* @k10d sdfs_locked_write @ 0x10480da2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler function with three parameters, releases the lock, and
 *   returns the handler's result.
 * summary:
 *   The function calls call_kernel_with_short_id on a pointer derived from param_1 + 0xc,
 *   likely acquiring a mutex or disabling interrupts. It then reads a function pointer from
 *   param_1 + 8 and calls sdfs_driver_write with that pointer and the
 *   remaining arguments (param_2, param_3, param_4). Finally, it calls
 *   check_kernel_call_success_10459d88 on the same pointer, likely releasing the lock, and
 *   returns the value from sdfs_driver_write. The pattern suggests a
 *   thread-safe or interrupt-safe invocation of a callback stored in a structure.
 * @end */
uint32_t sdfs_locked_write(SdFsLocked *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t uVar1;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = (uint32_t)(uintptr_t)self->fs_driver;
  uVar1 = sdfs_driver_write((SdFsDriver *)(uintptr_t)(uVar1), param_2, param_3, param_4);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_seek @ 0x10480dee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a target function with three parameters, releases the lock, and
 *   returns the result.
 * summary:
 *   The function calls call_kernel_with_short_id on a pointer derived from param_1 + 0xc,
 *   likely acquiring a mutex or disabling interrupts. It then calls
 *   sdfs_driver_seek, passing the value at param_1 + 8 as the first
 *   argument along with param_2, param_3, and param_4. Finally, it calls
 *   check_kernel_call_success_10459d88 on the same pointer, likely releasing the lock, and
 *   returns the value from sdfs_driver_seek. The pattern strongly
 *   suggests a critical section wrapper around an operation on an object pointed to by
 *   param_1.
 * @end */
uint32_t sdfs_locked_seek(SdFsLocked *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_seek(self->fs_driver, param_2, param_3, param_4);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_remove @ 0x10480e32
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Locks a field at offset 0xc, calls a helper with field at offset 8 and param_2, then
 *   unlocks.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at param_1+0xc, likely
 *   acquiring a lock or setting a state. It then calls sdfs_driver_remove
 *   with the value at param_1+8 and param_2, capturing the return value. Finally, it calls
 *   check_kernel_call_success_10459d88 on param_1+0xc, likely releasing the lock or
 *   resetting the state, and returns the result from sdfs_driver_remove.
 *   The pattern suggests a critical section wrapper around a specific operation.
 * @end */
uint32_t sdfs_locked_remove(SdFsLocked *self,void *param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_remove(self->fs_driver, param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_mkdir @ 0x10480e6a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler with a parameter, releases the lock, and returns the
 *   handler's result.
 * summary:
 *   The function takes a pointer to a structure (param_1) and a value (param_2). It calls
 *   call_kernel_with_short_id on the field at offset 0xc, which likely acquires a mutex or
 *   lock. It then calls sdfs_driver_mkdir, passing the field at offset 8 and param_2,
 *   and stores the return value. Finally, it calls check_kernel_call_success_10459d88 on
 *   the field at offset 0xc, likely releasing the lock, and returns the result from
 *   sdfs_driver_mkdir. The pattern strongly suggests a critical section wrapper
 *   around a specific operation.
 * @end */
uint32_t sdfs_locked_mkdir(SdFsLocked *self,uint32_t param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_mkdir(self->fs_driver, param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_rmdir @ 0x10480ea2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Calls a handler function on a struct field while holding a lock acquired on another
 *   field.
 * summary:
 *   The function acquires a lock by calling call_kernel_with_short_id on the pointer at
 *   offset 0xc of param_1. It then calls sdfs_driver_rmdir, passing the
 *   value at offset 8 of param_1 and param_2. Finally, it releases the lock by calling
 *   check_kernel_call_success_10459d88 on the same pointer at offset 0xc and returns the
 *   result of the handler call. The pattern suggests a critical section protecting the
 *   execution of sdfs_driver_rmdir.
 * @end */
uint32_t sdfs_locked_rmdir(SdFsLocked *self,uint32_t param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_rmdir(self->fs_driver, param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_get_attr @ 0x10480eda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
int sdfs_locked_get_attr(SdFsLocked *self,void *param_2,uint8_t *param_3)

{
  uint8_t uVar1;
  bool bVar2;
  uint uStack_c;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uStack_c = 0;
  bVar2 = sdfs_driver_get_attr(self->fs_driver, param_2, &uStack_c);
  if (bVar2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = (uint8_t)uStack_c;
  }
  *param_3 = uVar1;
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return (uint)bVar2;
}

/* @k10d sdfs_locked_set_attr @ 0x10480f2c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a target function while holding a lock acquired from an object field.
 * summary:
 *   Acquires a synchronization primitive via call_kernel_with_short_id on the field at
 *   offset 0xc of param_1. Calls sdfs_driver_set_attr with the value at
 *   offset 8 of param_1, param_2, and param_3. Releases the lock via
 *   check_kernel_call_success_10459d88 and returns the result of the inner call.
 * @end */
uint32_t sdfs_locked_set_attr(SdFsLocked *self,void *param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_set_attr(self->fs_driver, param_2, param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_rename @ 0x10480f68
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a handler function while bracketing it with two calls on a field at offset 0xc.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at param_1+0xc, then calls
 *   sdfs_driver_rename with the value at param_1+8 plus param_2 and
 *   param_3, and finally calls check_kernel_call_success_10459d88 on the same pointer at
 *   param_1+0xc. The return value of sdfs_driver_rename is returned. The
 *   paired calls on the same field suggest a lock/unlock or begin/end pattern around the
 *   handler invocation, but the specific subsystem is not determinable from the available
 *   information.
 * @end */
uint32_t sdfs_locked_rename(SdFsLocked *self,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_rename(self->fs_driver, param_2, param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_copy @ 0x10480fa4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Calls a handler function while holding a lock acquired via a paired lock/unlock helper.
 * summary:
 *   The function acquires a lock by calling call_kernel_with_short_id on a pointer derived
 *   from param_1+0xc. It then calls sdfs_driver_copy with the value at
 *   param_1+8 and the other two parameters, capturing the boolean return value. Finally, it
 *   releases the lock by calling check_kernel_call_success_10459d88 on the same pointer and
 *   returns the handler's result. The specific subsystem is not identifiable from the
 *   available information.
 * @end */
bool sdfs_locked_copy(SdFsLocked *self,void *param_2,void *param_3)

{
  bool bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  bVar1 = sdfs_driver_copy(self->fs_driver, param_2, param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return bVar1;
}

/* @k10d sdfs_locked_move @ 0x10480fe0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a target function between two lock/unlock calls on a field at offset 0xc.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at param_1+0xc, then calls
 *   sdfs_driver_move with the value at param_1+8 and the two string parameters. It
 *   then calls check_kernel_call_success_10459d88 on the same pointer at param_1+0xc and
 *   returns the result of the middle call. The pattern suggests a critical section or mutex
 *   protection around the call to sdfs_driver_move.
 * @end */
int sdfs_locked_move(SdFsLocked *self,char *param_2,char *param_3)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  iVar1 = sdfs_driver_move(self->fs_driver, param_2, param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return iVar1;
}

/* @k10d sdfs_locked_stat @ 0x1048101c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
uint sdfs_locked_stat(SdFsLocked *self,void *param_2,void *param_3)

{
  bool bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  bVar1 = sdfs_driver_stat(self->fs_driver, param_2, param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return (uint)bVar1;
}

/* @k10d sdfs_locked_fstat @ 0x10481058
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a target function with two arguments, releases the lock, and
 *   returns the result.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at offset 0xc of param_1,
 *   likely acquiring a mutex or disabling interrupts. It then calls
 *   sdfs_driver_fstat with the value at offset 8 of param_1, param_2,
 *   and param_3. Finally, it calls check_kernel_call_success_10459d88 on the same pointer
 *   at offset 0xc, likely releasing the lock, and returns the result from
 *   sdfs_driver_fstat. The pattern strongly suggests a critical
 *   section wrapper around a specific operation.
 * @end */
uint32_t sdfs_locked_fstat(SdFsLocked *self,uint32_t param_2,void *param_3)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_fstat(self->fs_driver, param_2, param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_get_free_space @ 0x10481094
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a query function with three output parameters, releases the
 *   lock, and returns the result.
 * summary:
 *   The function initializes a local struct with three zeroed fields. It calls
 *   call_kernel_with_short_id on a pointer derived from param_1 (likely a lock acquire),
 *   then calls sdfs_driver_get_free_space passing a value from param_1+8, param_2,
 *   and pointers to the local struct fields. It then calls
 *   check_kernel_call_success_10459d88 (likely a lock release) and copies the three local
 *   fields into the memory pointed to by param_3. The return value is the boolean result
 *   from sdfs_driver_get_free_space.
 * @end */
bool sdfs_locked_get_free_space(SdFsLocked *self,uint32_t param_2,uint32_t *param_3)

{
  struct {
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_14;
  int iVar1;
  bool bVar2;
  int *piVar3;
  uint32_t auStack_28[1];
  piVar3 = (int *)auStack_28;
  _cfg_14.uStack_14 = 0;
  _cfg_14.uStack_10 = 0;
  _cfg_14.uStack_c = 0;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  iVar1 = (int)(uintptr_t)self->fs_driver;
  *piVar3 = (int)&_cfg_14.uStack_c;
  bVar2 = sdfs_driver_get_free_space((SdFsDriver *)(uintptr_t)(iVar1), param_2, &_cfg_14.uStack_14, &_cfg_14.uStack_10, (uint *)*piVar3);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  *param_3 = _cfg_14.uStack_14;
  param_3[1] = _cfg_14.uStack_10;
  param_3[2] = _cfg_14.uStack_c;
  return bVar2;
}

/* @k10d sdfs_locked_get_last_error @ 0x104810fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Invokes the second virtual method of an object via its vtable pointer.
 * summary:
 *   Reads the vtable pointer from offset 8 of the object passed in param_1. It then calls
 *   the function pointer located at offset 8 of that vtable (virtual slot 2), passing the
 *   object as the first argument. The return value from the callee is returned directly.
 *   This is a standard Cfront virtual call idiom.
 * @end */
uint32_t sdfs_locked_get_last_error(SdFsLocked *self)

{
  uint32_t uVar1;
  
  uVar1 = sdfs_driver_get_last_error(self->fs_driver);
  return uVar1;
}

/* @k10d sdfs_locked_find_first @ 0x1048110e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Calls an inner function while bracketing it with two helper calls on a field at offset
 *   0xc.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer (param_1 + 0xc), then
 *   invokes sdfs_locked_find_open_unlocked with param_1 through param_5 (passing param_5 via a
 *   stack slot), and finally calls check_kernel_call_success_10459d88 on the same (param_1
 *   + 0xc) pointer. It returns the value produced by sdfs_locked_find_open_unlocked. The paired
 *   calls on the 0xc field resemble a lock/unlock or enter/exit pair around the inner
 *   operation, but the specific role of those helpers is not established.
 * @end */
uint32_t sdfs_locked_find_first(SdFsLocked *self,void *param_2,char *param_3,uint32_t param_4,uint32_t param_5)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  uint32_t auStack_20[1];
  
  puVar2 = (uint32_t *)auStack_20;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  *puVar2 = param_5;
  uVar1 = sdfs_locked_find_open_unlocked(self,param_2,param_3,param_4,(uint32_t *)*puVar2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_find_next @ 0x10481152
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Calls a helper function on param_1/param_2 while guarding the call with two adjacent
 *   lock/unlock operations on a field at offset 0xc.
 * summary:
 *   The function first calls call_kernel_with_short_id on the pointer at param_1+0xc, which
 *   appears to be a lock or disable operation. It then checks if the integer at param_2+4
 *   is zero; if so, it returns 0, otherwise it calls sdfs_locked_match_dir_entry with
 *   param_1 and param_2. Finally, it calls check_kernel_call_success_10459d88 on
 *   param_1+0xc, likely an unlock or enable operation, and returns the result of the helper
 *   call. The pattern suggests a critical section or resource-guarded operation.
 * @end */
uint32_t sdfs_locked_find_next(SdFsLocked *self,void *param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  if (*(int *)((int)param_2 + 4) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = sdfs_locked_match_dir_entry(self,param_2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_find_close @ 0x1048118e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions in sequence, passing param_1+0xc and param_1/param_2 to
 *   them.
 * summary:
 *   The function takes two parameters and calls call_kernel_with_short_id with a pointer to
 *   param_1+0xc, then calls sdfs_locked_find_close_unlocked with both original parameters, and finally
 *   calls check_kernel_call_success_10459d88 with the same pointer to param_1+0xc. The
 *   specific roles of the callees are unknown, so the overall purpose is a sequence of
 *   three helper invocations.
 * @end */
void sdfs_locked_find_close(SdFsLocked *self,void *param_2)

{
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  sdfs_locked_find_close_unlocked(self,param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return;
}

/* @k10d sdfs_locked_find_file_info @ 0x104811ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
uint32_t sdfs_locked_find_file_info(SdFsLocked *self,void *param_2,char *param_3,void *param_4,int param_5)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint32_t auStack_64[1];
  struct {   /* stock S0-0x40 .. S0-0x8: the 0x18-byte record sdfs_locked_find_open_unlocked fills, then the 0x20 object */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar3 = (uint32_t *)auStack_64;
  uVar2 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  _cfg_40.auStack_40[0] = 0;
  _cfg_40.auStack_40[1] = 0;
  sd_file_info_new((SdFileInfo *)&_cfg_40.cStack_28);
  _cfg_40.uStack_38 = 0;
  *puVar3 = (uintptr_t)(&_cfg_40.auStack_40[0]);
  iVar1 = sdfs_locked_find_open_unlocked(self,param_2,param_3,0,(uint32_t *)*puVar3);
  if (iVar1 != 0) {
    sd_file_info_assign((SdFileInfo *)(uintptr_t)param_5, (SdFileInfo *)&_cfg_40.cStack_28);
    uVar2 = 1;
    if ((_cfg_40.cStack_28.field_0xd & 1) == 0) {
      uVar2 = 2;
    }
    uVar2 = sdfs_driver_open_entry(self->fs_driver, _cfg_40.auStack_40[1], uVar2, param_4);
    sdfs_locked_find_close_unlocked(self,&_cfg_40.auStack_40[0]);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  sd_file_info_delete((SdFileInfo *)&_cfg_40.cStack_28, 2);
  return uVar2;
}

/* @k10d sdfs_locked_mount @ 0x10481260
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed lookup_file_with_lock)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, performs a file lookup by name, releases the lock, and returns the
 *   result.
 * summary:
 *   The function calls call_kernel_with_short_id on a pointer derived from param_1 (offset
 *   0xc), which appears to be a lock acquisition. It then calls sdfs_driver_mount
 *   with a pointer from param_1 (offset 8) and param_2, which prior notes suggest is a
 *   filesystem file lookup by name. Finally, it calls check_kernel_call_success_10459d88 on
 *   the same pointer as the first call, likely releasing the lock. The return value of the
 *   lookup is passed through.
 * @end */
uint32_t sdfs_locked_mount(SdFsLocked *self, void *drive_name)
{
  uint32_t result;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  result = sdfs_driver_mount((SdFsDriver *)(uintptr_t)((char *)self->fs_driver), drive_name);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return result;
}

/* @k10d sdfs_locked_unmount @ 0x10481298
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Locks a field, calls a helper with a stored pointer and param_2, then unlocks the
 *   field.
 * summary:
 *   The function calls call_kernel_with_short_id on the field at offset 0xc of param_1,
 *   likely acquiring a lock or setting a state. It then calls sdfs_driver_unmount,
 *   passing the value at offset 8 of param_1 and param_2, and stores the result. Finally,
 *   it calls check_kernel_call_success_10459d88 on the field at offset 0xc, likely
 *   releasing the lock or resetting the state, and returns the result from
 *   sdfs_driver_unmount.
 * @end */
uint32_t sdfs_locked_unmount(SdFsLocked *self,void *param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_unmount(self->fs_driver, param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_is_mounted @ 0x104812d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with two arguments, releases the lock, and returns the
 *   helper's result.
 * summary:
 *   The function calls call_kernel_with_short_id on a pointer derived from param_1 + 0xc,
 *   then calls sdfs_driver_is_mounted with *(param_1 + 8) and param_2. It
 *   then calls check_kernel_call_success_10459d88 on the same pointer derived from param_1
 *   + 0xc. The return value of sdfs_driver_is_mounted is returned. The
 *   pattern suggests call_kernel_with_short_id and check_kernel_call_success_10459d88 are
 *   lock/unlock or enter/exit functions for a critical section or resource associated with
 *   the object at param_1.
 * @end */
uint32_t sdfs_locked_is_mounted(SdFsLocked *self, void *drive_name)
{
  uint32_t query_result;
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  query_result = sdfs_driver_is_mounted(self->fs_driver, (uint32_t)(uintptr_t)drive_name);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return query_result;
}

/* @k10d sdfs_locked_is_write_protected @ 0x10481308
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler with a parameter, releases the lock, and returns the
 *   handler's result.
 * summary:
 *   The function takes a pointer to a structure and a parameter. It calls
 *   call_kernel_with_short_id on a field at offset 0xc, likely acquiring a mutex or lock.
 *   It then calls sdfs_driver_is_write_protected, passing a field at offset 8 (possibly a
 *   function pointer or object) and the input parameter. Finally, it calls
 *   check_kernel_call_success_10459d88 on the same field at offset 0xc, likely releasing
 *   the lock, and returns the result from sdfs_driver_is_write_protected.
 * @end */
uint32_t sdfs_locked_is_write_protected(SdFsLocked *self,uint32_t param_2)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->mutex);
  uVar1 = sdfs_driver_is_write_protected(self->fs_driver, param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)self->mutex);
  return uVar1;
}

/* @k10d sdfs_locked_get_drive_offset @ 0x10481340
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * purpose:
 *   Extracts the pointer at offset 8 of param_1 and forwards it with in_r5 to
 *   sdfs_driver_get_drive_offset, returning its result.
 * summary:
 *   A thin wrapper that dereferences the second word (offset 8) of the object pointed to by
 *   param_1 and passes it, along with the in_r5 register value, as arguments to
 *   sdfs_driver_get_drive_offset. The return value of sdfs_driver_get_drive_offset is passed
 *   through unchanged. It is invoked as virtual method slot 2 by several class instances,
 *   suggesting it implements a common interface operation that delegates to a shared
 *   helper.
 * @end */
int sdfs_locked_get_drive_offset(SdFsLocked *self, int index)
{
  return sdfs_driver_get_drive_offset(self->fs_driver, index);
}

/* @k10d sdfs_locked_match_dir_entry @ 0x10481352
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
/* WARNING: Instruction at (ram,0x10481400) overlaps instruction at (ram,0x104813fe)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int sdfs_locked_match_dir_entry(SdFsLocked *self,int *param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  bool bVar5;
  uint32_t uVar4;
  int iVar6;
  uint8_t *puVar7;
  /* stock frame offsets 0x254..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_254[16];
    uint8_t pad_0_[28];
    uint8_t auStack_228[512];
    /* SP-0x28 .. SP-0x8: the tail of the 0x218-byte record the callee writes from auStack_228 (stock reads
     * the name at fp-0x20, the flags at fp-0x13), so it must follow auStack_228 directly, as in stock */
    struct {
    byte bStack_28;  /* +0x00 */
    byte abStack_27[12];  /* +0x01 */
    byte bStack_1b;  /* +0x0d */
    ushort uStack_1a;  /* +0x0e */
    ushort uStack_18;  /* +0x10 */
    uint8_t _pad_12[2];  /* +0x12 */
    int iStack_14;  /* +0x14 */
    uint16_t auStack_10[4];  /* +0x18 */
    } c28;
  } frame_;
  
  puVar7 = frame_.auStack_254;
  iVar6 = 0;
  do {
    bVar5 = sdfs_driver_readdir(self->fs_driver, param_2[1], frame_.auStack_228);
    if (!bVar5) {
      return iVar6;
    }
    if ((frame_.c28.bStack_1b & 8) == 0) {
      if (*param_2 == 0) {
        if ((frame_.c28.bStack_1b & 0x10) == 0) {
LAB_104813ea:
          if (frame_.c28.bStack_28 != 0x2e) {
            pbVar2 = (byte *)(param_2 + 2);
            bVar5 = true;
            pbVar3 = &frame_.c28.bStack_28;
            while (bVar1 = *pbVar2, bVar1 == 0x3f) {
code_r0x10481476:
              pbVar2 = pbVar2 + 1;
              pbVar3 = pbVar3 + 1;
code_r0x10481478:
              if ((*pbVar2 == 0) || (*pbVar3 == 0)) goto code_r0x10481484;
            }
            if (bVar1 == 0x23) {
              if ((0x2f < *pbVar3) && (*pbVar3 < 0x3a)) goto code_r0x10481476;
code_r0x10481470:
              bVar5 = false;
            }
            else {
              if (bVar1 != 0x2a) {
                if (bVar1 == *pbVar3) goto code_r0x10481476;
                goto code_r0x10481470;
              }
              pbVar2 = pbVar2 + 1;
              bVar1 = *pbVar2;
              while (bVar1 == 0x2a) {
                pbVar2 = pbVar2 + 1;
                bVar1 = *pbVar2;
              }
              if (*pbVar2 != 0) {
                if ((*pbVar3 != 0) && (*pbVar2 != *pbVar3)) {
                  do {
                    pbVar3 = pbVar3 + 1;
                    if (*pbVar3 == 0) break;
                  } while (*pbVar2 != *pbVar3);
                }
                if (*pbVar3 != 0) goto code_r0x10481478;
                goto code_r0x10481470;
              }
            }
code_r0x10481484:
            if ((*pbVar2 == 0) && (bVar5)) {
              sd_file_info_set_name((SdFileInfo *)(param_2 + 6),(char *)&frame_.c28.bStack_28);
              *(byte *)((int)param_2 + 0x25) = frame_.c28.bStack_1b;
              param_2[10] = frame_.c28.iStack_14;
              puVar7[3] = 0;
              puVar7[7] = 0;
              puVar7[0xb] = 0;
              puVar7[0xf] = 0;
              alloc_and_init_small_struct_1045c524(frame_.c28.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar7[3],puVar7[7],puVar7[0xb],
                           puVar7[0xf]);
              uVar4 = fat_codec_get_instance();
              fat_codec_decode_datetime((FatCodec *)(uintptr_t)(uVar4), (uint)frame_.c28.uStack_1a, (uint)frame_.c28.uStack_18, frame_.c28.auStack_10);
              copy_eight_bytes_1045c584((uint16_t *)(param_2 + 0xb),frame_.c28.auStack_10);
              iVar6 = 1;
              free_heap_if_flag_set_1045c56c(frame_.c28.auStack_10,2);
            }
          }
        }
      }
      else if ((frame_.c28.bStack_1b & 0x10) != 0) goto LAB_104813ea;
    }
    if (iVar6 != 0) {
      return iVar6;
    }
  } while( true );
}

/* @k10d sdfs_locked_find_close_unlocked @ 0x10481570
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a value from param_1 if a pointer field in param_2 is non-null, then
 *   nulls that field.
 * summary:
 *   Checks the 4-byte field at offset 4 of param_2. If it is non-zero, it calls
 *   sdfs_driver_closedir with the value at offset 8 of param_1 as an
 *   argument, and then sets the field at offset 4 of param_2 to zero. This pattern is
 *   typical for releasing or invalidating a resource or pointer stored in a structure.
 * @end */
void sdfs_locked_find_close_unlocked(SdFsLocked *self, void *find_ctx)

{
  if (*(int *)((int)find_ctx + 4) != 0) {
    sdfs_driver_closedir(self->fs_driver, *(uint32_t *)((int)find_ctx + 4));
    *(uint32_t *)((int)find_ctx + 4) = 0;
  }
  return;
}

/* @k10d sdfs_locked_find_open_unlocked @ 0x10481596
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores param_4 into param_5, validates it via sd_dir_find_set_pattern and
 *   sdfs_driver_opendir, then calls sdfs_locked_match_dir_entry if checks
 *   pass.
 * summary:
 *   The function writes param_4 to the first element of the param_5 array. It then checks
 *   if the second element is zero and calls sd_dir_find_set_pattern with param_5 and
 *   param_3. If that returns non-zero, it calls sdfs_driver_opendir with a value
 *   from param_1+8, param_2, and param_5+1. If both conditions are met, it calls
 *   sdfs_locked_match_dir_entry with param_1 and param_5, returning its result.
 *   Otherwise, it returns 0.
 * @end */
uint32_t
sdfs_locked_find_open_unlocked(SdFsLocked *self, void *dir_path, char *pattern, uint32_t param_4, uint32_t *find_ctx)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  *find_ctx = param_4;
  if (((find_ctx[1] == 0) && (iVar1 = sd_dir_find_set_pattern((SdDirFind *)find_ctx, pattern), iVar1 != 0)) &&
     (bVar2 = sdfs_driver_opendir(self->fs_driver, dir_path, find_ctx + 1), bVar2)) {
    uVar3 = sdfs_locked_match_dir_entry(self, (int *)find_ctx);
  }
  return uVar3;
}
