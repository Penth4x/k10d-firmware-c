/* @k10d cls_105b4160_new @ 0x104919d0
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b4160; returns param_1)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4160 (vtable 0x105b4160, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b4160; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b4104 * cls_105b4160_new(cls_105b4160 *obj)

{
  uint32_t *cfg_block;
  int copy_off;
  int next_off;
  uint32_t pool_block;
  void *heap_desc;
  int field_val;
  void *heap_desc_1;
  uint8_t cfg_buf[16];

  if ((obj != (cls_105b4160 *)0x0) ||
     (obj = (cls_105b4160 *)heap_alloc((void *)0x1c), obj != (cls_105b4160 *)0x0)) {
    cls_105b4104_new((cls_105b4104 *)obj);
    ((cls_105b4104 *)obj)->field_0x18 = (uintptr_t)(&DAT_105b4160/*ROM*/);
    cfg_block = (uint32_t *)get_or_init_sram_block_1052b6fc();
    init_object_with_two_ids_1052b824(cfg_buf, cfg_block);
    cfg_block = &((cls_105b4104 *)obj)->field_0x10;
    copy_off = 8;
    do {
      next_off = copy_off - 4;
      cfg_block[next_off] = *(uint32_t *)(cfg_buf + next_off);
      copy_off = next_off;
    } while (next_off != 0);
    free_heap_if_flagged_1045c402(cfg_buf, 2);
    heap_desc_1 = (void *)get_system_heap();
    copy_off = return_first_word_1045c514(cfg_block);
    field_val = read_struct_field_at_offset_4(cfg_block);
    pool_block = mempool_get_block(heap_desc_1, (void *)((uint)(copy_off * field_val * 3) >> 1), 0);
    ((cls_105b4104 *)obj)->field_0x0 = pool_block;
    heap_desc = (void *)get_system_heap();
    copy_off = return_first_word_1045c514(cfg_block);
    field_val = read_struct_field_at_offset_4(cfg_block);
    pool_block = mempool_get_block(heap_desc, (void *)((uint)(copy_off * field_val * 3) >> 1), 0);
    ((cls_105b4104 *)obj)->field_0x4 = pool_block;
    heap_desc = (void *)get_system_heap();
    copy_off = return_first_word_1045c514(cfg_block);
    field_val = read_struct_field_at_offset_4(cfg_block);
    pool_block = mempool_get_block(heap_desc, (void *)((uint)(copy_off * field_val * 3) >> 1), 0);
    ((cls_105b4104 *)obj)->field_0x8 = pool_block;
  }
  return (cls_105b4104 *)obj;
}
