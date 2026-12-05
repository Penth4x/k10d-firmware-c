/* @k10d cls_105b4130_new @ 0x10491828
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b4130; returns param_1)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4130 (vtable 0x105b4130, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b4130; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b4104 * cls_105b4130_new(cls_105b4130 *obj)

{
  uint32_t *sram_cfg;
  void     *heap_desc;
  int       src_idx;
  uint32_t  pool_block;
  int       dst_idx;
  uint8_t   id_scratch[16];

  if ((obj != (cls_105b4130 *)0x0) ||
     (obj = (cls_105b4130 *)heap_alloc((void *)0x1c), obj != (cls_105b4130 *)0x0)) {
    cls_105b4104_new((cls_105b4104 *)obj);
    ((cls_105b4104 *)obj)->field_0x18 = (uintptr_t)(&DAT_105b4130/*ROM*/);
    sram_cfg = (uint32_t *)get_or_init_sram_block_1052b6fc();
    init_object_with_two_ids_1052b824(id_scratch, sram_cfg);
    /* copy 2 words from id_scratch into obj->field_0x10 / field_0x14 */
    src_idx = 8;
    do {
      dst_idx = src_idx + -4;
      *(uint32_t *)(dst_idx + (int)&((cls_105b4104 *)obj)->field_0x10)
        = *(uint32_t *)(id_scratch + src_idx + -4);   /* as cls_105b4160_new: the result pair in id_scratch */
      src_idx = dst_idx;
    } while (dst_idx != 0);
    free_heap_if_flagged_1045c402(id_scratch, 2);
    heap_desc = (void *)get_system_heap();
    {
      int word0 = return_first_word_1045c514(&((cls_105b4104 *)obj)->field_0x10);
      int word1 = read_struct_field_at_offset_4(&((cls_105b4104 *)obj)->field_0x10);
      pool_block = mempool_get_block(heap_desc, (void *)(word0 * word1 * 2), 0);
    }
    ((cls_105b4104 *)obj)->field_0x0 = pool_block;
    heap_desc = (void *)get_system_heap();
    {
      int word0 = return_first_word_1045c514(&((cls_105b4104 *)obj)->field_0x10);
      int word1 = read_struct_field_at_offset_4(&((cls_105b4104 *)obj)->field_0x10);
      pool_block = mempool_get_block(heap_desc, (void *)(word0 * word1 * 2), 0);
    }
    ((cls_105b4104 *)obj)->field_0x4 = pool_block;
    heap_desc = (void *)get_system_heap();
    {
      int word0 = return_first_word_1045c514(&((cls_105b4104 *)obj)->field_0x10);
      int word1 = read_struct_field_at_offset_4(&((cls_105b4104 *)obj)->field_0x10);
      pool_block = mempool_get_block(heap_desc, (void *)(word0 * word1 * 2), 0);
    }
    ((cls_105b4104 *)obj)->field_0x8 = pool_block;
  }
  return (cls_105b4104 *)obj;
}
