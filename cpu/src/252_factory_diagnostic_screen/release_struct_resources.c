/* @k10d release_struct_resources @ 0x104e4760
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"
#include "state_buf_ops_a.h"

void release_struct_resources(int param_1)

{
  int iVar1;
  code **ppcVar2;
  code **ppcVar3;
  struct {   /* stock frame layout: SP-0x10 .. SP-0x8 (0x8 bytes) */
    code *pcStack_10;  /* +0x00 */
    uint32_t uStack_c;  /* +0x04 */
  } _cfg_10;
  
  ppcVar2 = &_cfg_10.pcStack_10;
  ppcVar3 = &_cfg_10.pcStack_10;
  if (*(int *)(param_1 + 0x28) != 0) {
    _cfg_10.pcStack_10 = (code *)(void *)release_heap_block_if_valid;
    _cfg_10.uStack_c = 0;
    call_lens_update_helper_1054705e((int)(*(int *)(param_1 + 0x28)), (int)(0xffffffff), (int)(8), (void *)(call_helper_if_flag_set_104e438c), (uint32_t)(release_heap_block_if_valid), (uint32_t)(0));   /* stack arg: stock stores it at @(r15+0/+4) */
    *(uint32_t *)(param_1 + 0x28) = 0;
    ppcVar3 = ppcVar2;
  }
  iVar1 = *(int *)(param_1 + 0x30);
  if (iVar1 != 0) {
    *ppcVar3 = (code *)(void *)free_heap_block;
    ppcVar3[1] = (code *)0x0;
    call_lens_update_helper_1054705e((int)(iVar1), (int)(0xffffffff), (int)(0x2c), (void *)(init_object_with_vtable_and_flags), (uint32_t)(free_heap_block), (uint32_t)(0));   /* stack arg: stock stores it at @(r15+0/+4) */
    *(uint32_t *)(param_1 + 0x30) = 0;
  }
  if (*(void **)(param_1 + 0x34) != 0) {
    mempool_release_block(*(void **)(param_1 + 0x48),*(void **)(param_1 + 0x34));
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}
