#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_heap_pool.h"

/* @k10d get_system_heap @ 0x10459b3e
 * name: verified (structural evidence: decomp; used by heap_alloc and heap_free)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the system heap descriptor pointer, initializing it once on first call.
 * summary:
 *   Checks the flag at 0x8002f088; if zero, sets it to 1, calls rtos_heap_pool_new
 *   with the heap descriptor address 0x8002eff8, and prepends 0x8000fe20 to a singly linked
 *   list. Always returns 0x8002eff8. The module context (rtos_wrappers_and_heap) and
 *   callers (font_expand_plane, cls constructors/destructors) confirm this is the heap
 *   accessor used for memory allocation.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

RtosHeapPool *get_system_heap(void)
{
  RtosHeapPool *heap_desc = (RtosHeapPool *)0x8002eff8; /* SDRAM: system heap descriptor block */

  /* One-time init: if the heap-ready flag is clear, set it and initialise the heap. */
  if (_DAT_8002f088/*SDRAM*/ == 0) {
    _DAT_8002f088/*SDRAM*/ = 1;
    rtos_heap_pool_new(heap_desc);
    prepend_to_singly_linked_list((void *)0x8000fe20/*SDRAM*/);
  }
  return heap_desc;
}

/* @k10d mempool_get_block @ 0x10459b70
 * name: verified (structural evidence: disassembly: bounds check 0..6, entry = heap+idx*0x14, ldi:32 0x10010138,r12; int 0x40)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates from pool pool_idx (0-6) of an RtosHeapPool (7 entries x 0x14 bytes)
 *   through kernel routine 0x10010138; returns the block or 0.
 * summary:
 *   VERIFIED: disassembly: bounds check 0..6, entry = heap+idx*0x14, ldi:32 0x10010138,r12;
 *   int 0x40
 * @end */

uint32_t mempool_get_block(RtosHeapPool *self, void *alloc_size, int pool_idx)
{
  RtosMemPoolSlot *entry;
  int trap_status;
  uint32_t out_block;

  if ((pool_idx < 0) || (6 < pool_idx)) {
    out_block = 0;
  }
  else {
    entry = &self->slots[pool_idx];
    if (entry->in_use == 0) {
      out_block = 0;
    }
    else {
      out_block = 0;
      /* kernel pool id: 32-bit load at +0xc, sign-extended to 16 bits */
      trap_status = __trap_kernel_alloc_pool_block(
          (int)(short)entry->pool_id, alloc_size, &out_block);
      if (trap_status != 0) {
        out_block = 0;
      }
    }
  }
  return out_block;
}

/* @k10d mempool_release_block @ 0x10459bb8
 * name: verified (structural evidence: disassembly: scans 7 entries x 0x14 for start<=ptr<=end, ldi:32 0x10010660,r12; int 0x40)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Frees a block from a heap pool by locating its pool entry and calling the kernel free
 *   routine.
 * summary:
 *   Scans the 7-entry heap descriptor (0x14 bytes each) in self for an entry whose
 *   [start,end] range contains block_ptr. On match, reads the kernel pool id at offset +0xc
 *   of that entry and passes it to __trap_heap_pool_free_block. Returns 1 if the block was
 *   found and freed, 0 otherwise.
 * @end */

/* WARNING: Instruction at (ram,0x10459bd6) overlaps instruction at (ram,0x10459bd4)
    */

uint32_t mempool_release_block(RtosHeapPool *self, void *block_ptr)
{
  /* Scan 7 pool entries (0x14 bytes each) for one whose [start,end] range
     contains block_ptr.  On match, extract the signed 16-bit pool id and
     issue the kernel free syscall (int #0x40).  Returns 1 if rc==0, 0 otherwise. */
  int i;

  for (i = 0; i < 7; i++) {
    RtosMemPoolSlot *e = &self->slots[i];
    uint32_t start     = e->start;
    uint32_t end       = e->end;
    int16_t  pool_id   = (int16_t)e->pool_id;

    if (e->in_use != 0 && start <= (uint32_t)block_ptr && (uint32_t)block_ptr <= end) {
      return __trap_heap_pool_free_block(pool_id, (int *)block_ptr) == 0;
    }
  }
  return 0;
}

/* @k10d rtos_heap_pool_new @ 0x10459c30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

RtosHeapPool *rtos_heap_pool_new(RtosHeapPool *self)
{
  if ((self != (RtosHeapPool *)0x0) ||
      (self = (RtosHeapPool *)heap_alloc((void *)sizeof(RtosHeapPool)), self != (RtosHeapPool *)0x0)) {
    self->active_count = 0;
    rtos_heap_pool_init_slots(self);
  }
  return self;
}

/* @k10d rtos_heap_pool_delete @ 0x10459c5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void rtos_heap_pool_delete(RtosHeapPool *self, uint flags)
{
  if ((self != (RtosHeapPool *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d rtos_heap_pool_init_slots @ 0x10459c74
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Copies the 7-entry memory-pool template from ROM (0x105a2b6c) onto the stack and
 *   creates each REALOS memory pool, populating self->slots[0..6] and self->active_count.
 * @end */

void rtos_heap_pool_init_slots(RtosHeapPool *self)
{
  bool bVar1;
  RtosMemPoolSlot *slot;
  uint8_t *puVar3;
  int iVar4;
  uint8_t *puVar5;
  int iVar6;
  int iStack_7c;
  int aiStack_78[29];
  int slot_idx;

  /* B-14/frame-ref bug preserved: aiStack_78 is int[29]=0x74 bytes, so &aiStack_78[29] IS
   * the frame top r14; puVar3 = puVar5 - 0x70 = &aiStack_78[1], the 7 x 0x10-byte ROM template. */
  puVar5 = (uint8_t *)aiStack_78 + 0x74;
  iVar4 = 0x70;
  do {
    iVar6 = iVar4 + -4;
    *(uint32_t *)((int)aiStack_78 + iVar4) = *(uint32_t *)(iVar4 + 0x105a2b6c/*ROM*/);
    iVar4 = iVar6;
  } while (iVar6 != 0);
  self->active_count = 0;
  iStack_7c = 7;
  slot_idx = 0;
  aiStack_78[0] = -0x70;
  do {
    puVar3 = puVar5 + aiStack_78[0];
    iVar6 = __trap_allocate_kernel_task_slot_1000d89c(puVar3);
    slot = &self->slots[slot_idx];
    if (iVar6 < 0) {
      slot->in_use = 0;
      slot->flags = 0;
    }
    else {
      slot->start = *(uint32_t *)(puVar3 + 8);
      slot->end = *(uint32_t *)(puVar3 + 8) + *(uint32_t *)(puVar3 + 4) - 1;
      slot->in_use = 1;
      slot->flags = 0;
      slot->pool_id = iVar6;
      slot->size = *(uint32_t *)(puVar3 + 4);
      self->active_count = self->active_count + 1;
    }
    slot_idx = slot_idx + 1;
    puVar5 = puVar5 + 0x10;
    iVar6 = iStack_7c + -1;
    bVar1 = 0 < iStack_7c;
    iStack_7c = iVar6;
  } while (bVar1 && iVar6 != 0);
  return;
}

/* @k10d heap_alloc @ 0x10459e10
 * name: verified (structural evidence: disassembly: get_system_heap then mempool_get_block((RtosHeapPool *)heap, size, 3); constructors call it and store a vtable into the result)
 * unit: rtos
 * purpose:
 *   Allocates alloc_size bytes from the system heap (pool mode 3); operator new.
 * @end */
void *heap_alloc(void *alloc_size)
{
    RtosHeapPool *heap = get_system_heap();
    return (void *)mempool_get_block(heap, alloc_size, 3);
}

/* @k10d heap_free @ 0x10459e30
 * name: verified (structural evidence: get_system_heap + mempool_release_block)
 * unit: rtos
 * purpose:
 *   Frees a heap block (no-op on NULL); operator delete.
 * @end */
uint32_t heap_free(void *block_ptr)
{
    if (block_ptr != (void *)0) {
        RtosHeapPool *heap = get_system_heap();
        return mempool_release_block(heap, block_ptr);
    }
    return 0U;
}

/* @k10d heap_alloc_2 @ 0x10459e52
 * name: verified (structural evidence: disassembly identical to heap_alloc; operator new[])
 * unit: rtos
 * @end */
uint32_t heap_alloc_2(int param_1)
{
    RtosHeapPool *heap = get_system_heap();
    return mempool_get_block(heap, (void *)param_1, 3);
}

/* @k10d heap_free_2 @ 0x10459e72
 * name: verified (system heap release entry point; operator delete[])
 * unit: rtos
 * @end */
void heap_free_2(void *block)
{
    if (block != (void *)0) {
        RtosHeapPool *heap = get_system_heap();
        mempool_release_block(heap, block);
    }
}
