/* @k10d call_kernel_service_with_four_args @ 0x1000d51c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint64_t call_kernel_service_with_four_args(uint32_t arg1,uint32_t arg2,uint32_t arg3,uint32_t arg4)

{
  uintptr_t sp;
  uint8_t *svc_record;
  uint8_t svc_record_buf [16];
  uint32_t arg1_slot;
  uint32_t arg2_slot;
  uint32_t arg3_slot;
  uint32_t arg4_slot;

  svc_record = svc_record_buf;
  arg1_slot = arg1;
  arg2_slot = arg2;
  arg3_slot = arg3;
  arg4_slot = arg4;
  (*(code *)PTR_FUN_10011c70)(svc_record);
  return *(uint64_t *)(svc_record + 0x10);
}
