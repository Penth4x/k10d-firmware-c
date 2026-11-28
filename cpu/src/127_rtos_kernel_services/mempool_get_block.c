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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"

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
