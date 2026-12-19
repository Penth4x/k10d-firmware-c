/* @k10d screen_mgr_init_task @ 0x1046b60e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting up a timer, clearing fields, and storing three
 *   references from a global object.
 * summary:
 *   The function calls alloc_pool_and_init_task to initialize a sub-structure at offset 8,
 *   then calls forward_three_args_to_helper_10459d64 and wait_flg_obj to configure fields
 *   at offsets 0x1ac and 0x1b4. It retrieves a global object via
 *   get_or_init_sram_buffer_104277bc and extracts three values (indices 0x4c, 0x4e, 0x4d)
 *   using read_table_entry_field, storing them at offsets 0x68, 0x6c, and 0x70. Finally, it
 *   calls allocate_free_slot_in_table_1045e7f2 with a pointer from offset 0xb8 and returns
 *   1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

uint32_t screen_mgr_init_task(void *raw_self)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  void *global_obj;
  uint32_t val;

  alloc_pool_and_init_task((cls_105a2c1c *)self->task_obj, 0xc, 0x1000, 4);
  forward_three_args_to_helper_10459d64((char *)self->lock_sem, 1, 0x1f);
  wait_flg_obj((char *)self->wake_flg, 0);
  global_obj = (void *)get_or_init_sram_buffer_104277bc();
  val = read_table_entry_field(global_obj, 0x4c);
  self->refs[0] = (void *)val;
  val = read_table_entry_field(global_obj, 0x4e);
  self->refs[1] = (void *)val;
  val = read_table_entry_field(global_obj, 0x4d);
  self->refs[2] = (void *)val;
  allocate_free_slot_in_table_1045e7f2(self->cpucom_ctx, 0x16, (int)(uintptr_t)&self->observer_vtable);
  return 1;
}
