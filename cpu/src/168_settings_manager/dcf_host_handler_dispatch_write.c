/* @k10d dcf_host_handler_dispatch_write @ 0x1047cc3c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on the object and, if non-zero, dispatches to one of three helpers
 *   based on a byte at param_3+0x859.
 * summary:
 *   Performs a Cfront virtual call to slot 2 of the object (vtable offset 0x14, this-
 *   adjustment from 0x10). If the result is non-zero, it reads a signed char at
 *   param_3+0x859 and branches: 0 calls dcf_host_handler_write_header, 1 calls
 *   dcf_host_handler_write_chunk, -1 calls dcf_host_handler_write_tail, otherwise
 *   returns 0x81. It then calls dcf_host_handler_post_write with param_1 and param_3 before
 *   returning the helper's result or the default 0x82. The callees are unnamed, so the
 *   specific camera subsystem is not determinable from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dcf_host_handler_dispatch_write(cls_105aaa50 *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = (((vtbl_entry*)(param_1->field_0x0))[2].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[2].adj,param_2,param_3);
  uVar3 = 0x82;
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_3 + 0x859);
    if (cVar1 == '\0') {
      uVar3 = dcf_host_handler_write_header((int)param_1,param_2,param_3);
    }
    else if (cVar1 == '\x01') {
      uVar3 = dcf_host_handler_write_chunk((int)param_1,param_2,param_3);
    }
    else if (cVar1 == 0xff) {
      uVar3 = dcf_host_handler_write_tail((int)param_1,param_2,param_3);
    }
    else {
      uVar3 = 0x81;
    }
    dcf_host_handler_post_write((uint32_t)(param_1),param_3);
  }
  return uVar3;
}
