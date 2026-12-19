/* @k10d modset_parser_new @ 0x10487128
 * name: verified (ROM-verified: MODSET.TXT Parser constructor, vtable 0x105b2fd8, 0x88 bytes)
 * unit: 182_settings_context
 * purpose:
 *   Constructor of class cls_105b2fd8 (MODSET.TXT Parser).
 *   Heap-allocates the object when this is NULL, initializes base + task + iface,
 *   zeros all 23 token flags, sets vtables, and allocates the task pool.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "modset_parser.h"

int modset_parser_new(uint32_t *raw_self)

{
  ModsetParser *self;
  int i;

  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)0x88), raw_self != (uint32_t *)0x0)) {
    self = (ModsetParser *)(void *)raw_self;

    cls_105b2e98_new((cls_105b2e98 *)raw_self);
    cls_105a2c1c_new((cls_105a2c1c *)self->task_base);
    cls_1059e478_new((uint32_t *)&self->iface_base);

    self->vtable = MODSET_PARSER_VTABLE;
    self->task_vtable = MODSET_PARSER_TASK_VTABLE;
    self->iface_base.field_0x0 = MODSET_PARSER_IFACE_VTABLE;

    cls_105a2af8_new((cls_105a2af8 *)self->wake_flg);

    for (i = 0; i < MODSET_TOKEN_COUNT; i++) {
      self->token_flags[i] = 0;
    }

    self->done_flag = 0;
    self->next_screen = 0;

    wait_flg_obj(self->wake_flg, 0);
    alloc_pool_and_init_task((cls_105a2c1c *)self->task_base, 0x10, 0x1000, 4);
  }
  return (int)raw_self;
}
