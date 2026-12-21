#include "frv_intrinsics.h"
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

void * get_system_heap(void)
{
  void *heap_desc = (void *)0x8002eff8; /* SDRAM: system heap descriptor block */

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
 *   Allocates from pool param_3 (0-6) of a heap descriptor (7 entries x 0x14 bytes: in-use,
 *   start, end, kernel pool id at +0xc) through kernel routine 0x10010138; returns the
 *   block or 0.
 * summary:
 *   VERIFIED: disassembly: bounds check 0..6, entry = heap+idx*0x14, ldi:32 0x10010138,r12;
 *   int 0x40
 * @end */

uint32_t mempool_get_block(uint8_t *heap_desc, void *alloc_size, int pool_idx)

{
  uint8_t *entry;
  int trap_status;
  uint32_t out_block;

  if ((pool_idx < 0) || (6 < pool_idx)) {
    out_block = 0;
  }
  else {
    entry = heap_desc + pool_idx * 0x14;
    if (*entry == 0) {
      out_block = 0;
    }
    else {
      out_block = 0;
      /* kernel pool id: 32-bit load at +0xc, sign-extended to 16 bits */
      trap_status = __trap_kernel_alloc_pool_block(
          (int)(short)*(uint32_t *)(entry + 0xc), alloc_size, &out_block);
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
 *   Scans the 7-entry heap descriptor (0x14 bytes each) in param_1 for an entry whose
 *   [start,end) range contains param_2. On match, reads the kernel pool id at offset +0xc
 *   of that entry and passes it to __trap_heap_pool_free_block(the kernel free routine,
 *   counterpart to the alloc at 0x10010138 used by mempool_get_block). Returns 1 if the
 *   block was found and freed, 0 otherwise. This is the release counterpart to
 *   mempool_get_block in the rtos_wrappers_and_heap module.
 * @end */

/* WARNING: Instruction at (ram,0x10459bd6) overlaps instruction at (ram,0x10459bd4)
    */

uint32_t mempool_release_block(void *pool_desc, void *block_ptr)
{
  /* Scan 7 pool entries (0x14 bytes each) for one whose [start,end] range
     contains block_ptr.  On match, extract the signed 16-bit pool id at
     entry+0xc and issue the kernel free syscall (int #0x40).  Returns 1
     if the kernel reported success (rc==0), 0 otherwise. */
  int entry_off;

  for (entry_off = 0; entry_off <= 0x8b; entry_off += 0x14) {
    uint8_t  *e      = (uint8_t *)pool_desc + entry_off;
    uint32_t  start  = *(uint32_t *)(e + 4);   /* pool range start */
    uint32_t  end    = *(uint32_t *)(e + 8);   /* pool range end   */
    int16_t   pool_id = (int16_t)(*(uint32_t *)(e + 0xc)); /* signed 16-bit kernel pool id */

    if (*e != 0 && start <= (uint32_t)block_ptr && (uint32_t)block_ptr <= end) {
      return __trap_heap_pool_free_block(pool_id, (int *)block_ptr) == 0;
    }
  }
  return 0;
}

/* @k10d rtos_heap_pool_new @ 0x10459c30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

int rtos_heap_pool_new(void *heap_desc)
{
  if ((heap_desc != 0) || (heap_desc = (void *)heap_alloc((void *)0x90), heap_desc != 0)) {
    uint32_t *field_0x8c = (uint32_t *)((int)heap_desc + 0x8c);
    *field_0x8c = 0;
    rtos_heap_pool_init_slots(heap_desc);
  }
  return (int)heap_desc;
}

/* @k10d rtos_heap_pool_delete @ 0x10459c5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void rtos_heap_pool_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d rtos_heap_pool_init_slots @ 0x10459c74
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_seven_entry_table)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Copies a 7-entry template from ROM into param_1 and populates each 0x14-byte entry
 *   based on a service call result.
 * summary:
 *   The function iterates 7 times, copying 0x10 bytes from ROM address 0x105a2b6c into a
 *   local stack buffer. For each entry, it calls allocate_kernel_task_slot_1000d89c with a
 *   pointer to the stack buffer. If the call returns a non-negative value, it writes a
 *   0x14-byte structure to param_1 (marking it valid, storing the return value, and
 *   calculating a size field); otherwise, it writes a zeroed entry. It increments a counter
 *   at param_1+0x8c for each successful entry. The callee
 *   allocate_kernel_task_slot_1000d89c is unidentified, and the specific subsystem (e.g.,
 *   CPUCOM, heap, or RTOS) is not determinable from the provided context.
 * @end */

void rtos_heap_pool_init_slots(void *param_1)

{
  bool bVar1;
  uint8_t *puVar2;
  uint8_t *puVar3;
  int iVar4;
  uint8_t *puVar5;
  int iVar6;
  int iStack_7c;
  int aiStack_78 [29];

  /* B-14/frame-ref bug: the decompiler's `((uint8_t *)stk_frame + 0x0)` (meant to be the frame top, r14, from
   * which the original forms the task-descriptor pointer r14-0x70) compiled to the LITERAL address
   * 0xfffffffc, so puVar3 = 0xfffffffc-0x70 = 0xffffff8c — a garbage pointer. The int#0x40
   * allocate_kernel_task_slot trap then got a bogus descriptor, returned <0, every cpucom txn entry
   * was built empty, and the empty table led to a null handler table / B-6 crash downstream.
   * aiStack_78 is int[29]=0x74 bytes and sits at r14-0x74 in the original, so &aiStack_78[29] IS the
   * frame top r14 — derive puVar5 from the real local so puVar3 = puVar5-0x70 = &aiStack_78[1], the
   * template buffer the copy above filled. Confirmed by FULLREGS: r4 goes from 0xffffff8c to a real
   * stack address. */
  puVar5 = (uint8_t *)aiStack_78 + 0x74;
  iVar4 = 0x70;
  do {
    iVar6 = iVar4 + -4;
    *(uint32_t *)((int)aiStack_78 + iVar4) = *(uint32_t *)(iVar4 + 0x105a2b6c/*ROM*/);
    iVar4 = iVar6;
  } while (iVar6 != 0);
  *(uint32_t *)((int)param_1 + 0x8c) = 0;
  iStack_7c = 7;
  iVar4 = 0;
  aiStack_78[0] = -0x70;
  do {
    puVar3 = puVar5 + aiStack_78[0];
    iVar6 = __trap_allocate_kernel_task_slot_1000d89c(puVar3);
    puVar2 = (uint8_t *)((int)param_1 + iVar4);
    if (iVar6 < 0) {
      *puVar2 = 0;
      puVar2[1] = 0;
    }
    else {
      *(uint32_t *)(puVar2 + 4) = *(uint32_t *)(puVar3 + 8);
      *(int *)(puVar2 + 8) = *(int *)(puVar3 + 8) + *(int *)(puVar3 + 4) + -1;
      *puVar2 = 1;
      puVar2[1] = 0;
      *(int *)(puVar2 + 0xc) = iVar6;
      *(uint32_t *)(puVar2 + 0x10) = *(uint32_t *)(puVar3 + 4);
      *(int *)((int)param_1 + 0x8c) = *(int *)((int)param_1 + 0x8c) + 1;
    }
    iVar4 = iVar4 + 0x14;
    puVar5 = puVar5 + 0x10;
    iVar6 = iStack_7c + -1;
    bVar1 = 0 < iStack_7c;
    iStack_7c = iVar6;
  } while (bVar1 && iVar6 != 0);
  return;
}
