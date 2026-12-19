/* @k10d lens_com_check_screen_new @ 0x10486f18
 * name: verified (ROM-verified: Lens Communication Check Screen constructor, vtable 0x105b2f68, 0x6c bytes)
 * unit: 181_test_mode_init
 * purpose:
 *   Constructor of class cls_105b2f68 (Lens Communication Check Screen).
 *   Runs svc_lens_comm_check / svc_lens_comm_check_cancel.
 *   Heap-allocates the object when this is NULL, initializes base + wait_flg + task pool, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int lens_com_check_screen_new(cls_105b2f68 *raw_self)

{
  if ((raw_self != (cls_105b2f68 *)0x0) ||
     (raw_self = (cls_105b2f68 *)heap_alloc((void *)0x6c), raw_self != (cls_105b2f68 *)0x0)) {
    SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

    cls_105b2e98_new((cls_105b2e98 *)raw_self);
    cls_105a2c1c_new((cls_105a2c1c *)self->task_base);
    self->vtable = ((uintptr_t)&DAT_105b2f68/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b2f98/*ROM*/);
    cls_105a2af8_new((cls_105a2af8 *)self->wake_flg);
    self->done_flag = 0;
    wait_flg_obj(self->wake_flg, 0);
    alloc_pool_and_init_task((cls_105a2c1c *)self->task_base, 0x10, 0x1000, 4);
  }
  return (int)raw_self;
}
