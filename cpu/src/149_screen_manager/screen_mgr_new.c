/* @k10d screen_mgr_new @ 0x1046b3ca
 * name: verified (structural evidence: heap_alloc(0x1bc) when NULL; stores vtable 0x105a8b34; returns raw_self)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8b34 (vtable 0x105a8b34, 0x1bc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1bc) when NULL; stores vtable 0x105a8b34; returns raw_self
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

uint32_t * screen_mgr_new(uint32_t *raw_self)
{
  ScreenManager *self;
  int i;

  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)sizeof(ScreenManager)), raw_self != (uint32_t *)0x0)) {
    self = (ScreenManager *)(void *)raw_self;
    cls_1059e4e0_new(raw_self);
    cls_1059e458_new((cls_1059e458 *)(void *)&self->observer_vtable);
    cls_105a2c1c_new((cls_105a2c1c *)self->task_obj);
    self->vtable = 0x105a8b34u;
    self->observer_vtable = 0x105a8b74u;
    self->task_vtable = 0x105a8b94u;
    self->refs[0] = (void *)0;
    self->refs[1] = (void *)0;
    self->refs[2] = (void *)0;
    self->active_flag = 1;
    cls_105a8a1c_new((cls_105a8a1c *)self->key_record);
    self->cpucom_ctx = (void *)0;
    get_lens_fw_update_status((char *)self->sub_bc, 2, 0x10, (vec_ctor_fn)cls_105a705c_new);
    get_lens_fw_update_status((char *)self->sub_dc, 2, 0x1c, (vec_ctor_fn)cls_105a6d8c_new);
    get_lens_fw_update_status((char *)self->sub_114, 2, 0x4c, (vec_ctor_fn)cls_105a6cfc_new);
    cls_105a2be0_new((cls_105a2be0 *)self->lock_sem);
    cls_105a2af8_new((cls_105a2af8 *)self->wake_flg);
    /* Initialize 15 segment bytes × 4 arrays */
    for (i = 0; i < 15; i++) {
      self->seg_prev[i]    = 0xff;
      self->seg_cur[i]     = 0;
      self->seg_blink_a[i] = 0;
      self->seg_blink_b[i] = 0;
    }
    self->input_sinks[0] = (int *)0;
    self->input_sinks[1] = (int *)0;
    self->input_sinks[2] = (int *)0;
    self->input_sinks[3] = (int *)0;
  }
  return raw_self;
}
