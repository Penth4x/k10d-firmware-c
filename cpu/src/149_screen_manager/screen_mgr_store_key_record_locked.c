/* @k10d screen_mgr_store_key_record_locked @ 0x1046bd00
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, invokes a registered callback at a fixed address with four parameters,
 *   and releases the lock.
 * summary:
 *   The function calls call_kernel_with_short_id on the object at raw_self+0x1ac, likely
 *   acquiring a mutex or semaphore. It then calls the function at 0x1046b38a, passing
 *   raw_self+0x78 and the other three parameters. Finally, it calls
 *   check_kernel_call_success_10459d88 on the same object, likely releasing the lock. The
 *   caller is a status-LCD render function, suggesting this is a protected dispatch to a
 *   rendering sink or callback.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void screen_mgr_store_key_record_locked(int raw_self,uint32_t arg2,uint32_t arg3,uint32_t arg4,
                 uint32_t arg5)

{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  uint32_t auStack_20[1];
  uint32_t *uptr1 = (uint32_t *)auStack_20;

  call_kernel_with_short_id((uint32_t *)self->lock_sem);
  *uptr1 = arg5;
  key_record_store((int)(uintptr_t)self->key_record, (int)arg2, (int)arg3, (int)arg4, (int)(*uptr1));
  check_kernel_call_success_10459d88((uint32_t *)self->lock_sem);
  return;
}
