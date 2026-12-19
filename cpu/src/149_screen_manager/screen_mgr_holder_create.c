/* @k10d screen_mgr_holder_create @ 0x1046be94
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x1bc-byte object, initializes it, and stores the pointer in raw_self+4.
 * summary:
 *   Allocates 0x1bc bytes via heap_alloc. If successful, calls screen_mgr_new to
 *   construct the object. Stores the resulting pointer at offset 4 of raw_self. Then calls
 *   initialize_singleton_object_1045d6a0 to get a context pointer, copies a value from
 *   offset 0x1c of that context to offset 0xb8 of the new object, and finally invokes
 *   virtual slot 2 of the new object with argument 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void screen_mgr_holder_create(void *raw_self)
{
  ScreenManagerHolder *self = (ScreenManagerHolder *)(void *)raw_self;
  ScreenManager *mgr;
  int ctx;

  mgr = (ScreenManager *)heap_alloc((void *)0x1bc);
  if (mgr != (ScreenManager *)0x0) {
    screen_mgr_new((uint32_t *)(void *)mgr);
  }
  self->mgr = mgr;

  ctx = initialize_singleton_object_1045d6a0();
  if (self->mgr != (ScreenManager *)0x0) {
    self->mgr->cpucom_ctx = *(void **)(ctx + 0x1c);
    screen_mgr_invoke_slot2(self->mgr, 0);
  }
}
