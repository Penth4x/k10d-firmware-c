/* SpiContextOps (8 flat C SPI context manager helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "spi_context_ops.h"

/* @k10d dispatch_event_to_subobject @ 0x10506b06
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * purpose:
 *   Routes specific event codes to a sub-object via a virtual call and sets a flag on the
 *   parent object.
 * summary:
 *   The function checks param_2 against specific event codes (0x40003, 0x40001, 0xa0001,
 *   0xa010). For 0x40003 and 0x40001, it sets a flag at param_1+0x1c (via set_flg_obj or
 *   eventflag_clr_flg) and invokes a virtual method (slot at offset 0x1c) on the object
 *   pointer stored at param_1+0x10, passing a modified this pointer and a specific sub-code
 *   (0x80002 or 0x80001). For 0xa0001 and 0xa010, it only sets the flag. The role of the
 *   specific event codes and the sub-object is not determinable from the provided context.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Struct "cls_105d5104": ignoring multiple overlapping fields */

uint32_t spc_dispatch_event_to_subobject(cls_105d5104 *param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  int iVar2;
  
  if (param_2 == 0x40003) {
    if (((uint32_t *)&(param_1->field_0x8))[2] != 0) {
      rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x1c), 0x3);
      piVar1 = (int *)((uint32_t *)&(param_1->field_0x8))[2];
      iVar2 = *piVar1;
      (((vtbl_entry*)(iVar2))[3].fn)
                ((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[3].adj),0x80002,param_3);
    }
  }
  else if (param_2 < 0x40004) {
    if ((param_2 == 0x40001) && (((uint32_t *)&(param_1->field_0x8))[2] != 0)) {
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x1c), 3);
      piVar1 = (int *)((uint32_t *)&(param_1->field_0x8))[2];
      iVar2 = *piVar1;
      (((vtbl_entry*)(iVar2))[3].fn)
                ((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[3].adj),0x80001,param_3);
    }
  }
  else if (param_2 == 0xa0001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x1c), 0x1);
  }
  else if (param_2 == 0xa0010) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x1c), 0x2);
  }
  return 1;
}

/* @k10d empty_stub_10506c30 @ 0x10506c30
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 268_spi_context_manager (address-natural: after release_object_at_offset_0x18_10506c1e 0x10506c1e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t spc_empty_stub_10506c30(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d empty_stub_10506c32 @ 0x10506c32
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 268_spi_context_manager (address-natural: after release_object_at_offset_0x18_10506c1e 0x10506c1e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t spc_empty_stub_10506c32(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d empty_stub_10506c34 @ 0x10506c34
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 268_spi_context_manager (address-natural: after release_object_at_offset_0x18_10506c1e 0x10506c1e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t spc_empty_stub_10506c34(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d release_object_at_offset_0x18_10506bda @ 0x10506bda
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions in sequence on the pointer stored at offset 0x18 of the
 *   input object.
 * summary:
 *   The function dereferences param_1 + 0x18 to obtain a sub-object pointer and passes it
 *   to three callees: cpucom_poll_timeout_rdy_set_edge ((CpucomPollTimeout *)(uintptr_t)(with an additional argument of 2)),
 *   cpucom_poll_timeout_req_low, and cpucom_poll_timeout_rst_low. The sequence suggests a
 *   cleanup or deinitialization routine for a component embedded within a larger structure.
 *   No camera-specific subsystem is identifiable from the available information.
 * @end */
#include "cpucom_poll_timeout.h"

void spc_release_object_at_offset_0x18_10506bda(int param_1)

{
  cpucom_poll_timeout_rdy_set_edge((CpucomPollTimeout *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), 2);
  cpucom_poll_timeout_req_low((CpucomPollTimeout *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)));
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d release_object_at_offset_0x18_10506c0c @ 0x10506c0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * @end */
#include "cpucom_poll_timeout.h"

void spc_release_object_at_offset_0x18_10506c0c(int param_1)

{
  cpucom_poll_timeout_req_high((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d release_object_at_offset_0x18_10506c1e @ 0x10506c1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * @end */
#include "cpucom_poll_timeout.h"

void spc_release_object_at_offset_0x18_10506c1e(int param_1)

{
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d wait_cpucom_line_clear_10506bc0 @ 0x10506bc0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * @end */
#include "cpucom_poll_timeout.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void spc_wait_cpucom_line_clear_10506bc0(int param_1)

{
  cpucom_wait_line_clear((CpucomPollTimeout *)(uintptr_t)((char *)(*(uint32_t *)(param_1 + 0x18))), _DAT_105a7de4/*ROM*/);
  return;
}
