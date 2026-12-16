/* @k10d alloc_3072_byte_buffer @ 0x10427848
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xc00-byte heap buffer, calling get_lens_fw_update_status on success, and
 *   returns the pointer.
 * summary:
 *   If param_1 is non-NULL it is returned directly; otherwise heap_alloc(0xc00) is called
 *   and the result stored in param_1. On successful allocation get_lens_fw_update_status()
 *   is invoked with no arguments. The allocated pointer (or the original param_1) is
 *   returned in r4. The role of get_lens_fw_update_status is unknown, so the broader
 *   subsystem purpose is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int alloc_3072_byte_buffer(int param_1)

{
  void *pv_alloc_;
  if ((param_1 != 0) || (pv_alloc_ = heap_alloc((void *)0xc00), param_1 = (uintptr_t)pv_alloc_, param_1 != 0)) {
    /* The original reaches alloc_and_init_lens_fw_buffer through the get_lens_fw_update_status
       forwarder (r4=buffer, r5=0x100 count, r6=0xc elem, r7=init_fn). The buffer is initialised
       as 0x100 elements of 0xc bytes, each zeroed by alloc_and_zero_struct_104278ce. Call it via
       the forwarder (not the callee directly) so the frame sequence matches stock. (0x100*0xc ==
       0xc00 == the heap_alloc size.) */
    get_lens_fw_update_status((cls_105a2be0 *)(param_1),0x100,0xc,(vec_ctor_fn)alloc_and_zero_struct_104278ce);
  }
  return param_1;
}
