/* @k10d alloc_and_init_0x90_block @ 0x10459c30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int alloc_and_init_0x90_block(void *heap_desc)
{
  if ((heap_desc != 0) || (heap_desc = (void *)heap_alloc((void *)0x90), heap_desc != 0)) {
    uint32_t *field_0x8c = (uint32_t *)((int)heap_desc + 0x8c);
    *field_0x8c = 0;
    cpucom_txn_table_setup(heap_desc);
  }
  return (int)heap_desc;
}
