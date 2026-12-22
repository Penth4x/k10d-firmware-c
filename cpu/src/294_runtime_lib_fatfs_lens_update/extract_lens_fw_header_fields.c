/* @k10d extract_lens_fw_header_fields @ 0x1053ab02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 158 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after swap_lens_info_fields 0x1053a9b6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_lib_ops.h"
void extract_lens_fw_header_fields(int param_1,int param_2,void *param_3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(param_1 + (param_2 + -1) * 0x20);
  *(ushort *)((int)param_3 + 0x20e) =
       CONCAT11(*(uint8_t *)((int)pvVar1 + 0x19),*(uint8_t *)((int)pvVar1 + 0x18));
  *(ushort *)((int)param_3 + 0x210) =
       CONCAT11(*(uint8_t *)((int)pvVar1 + 0x17),*(uint8_t *)((int)pvVar1 + 0x16));
  *(uint *)((int)param_3 + 0x214) =
       CONCAT13(*(uint8_t *)((int)pvVar1 + 0x1f),
                CONCAT12(*(uint8_t *)((int)pvVar1 + 0x1e),
                         CONCAT11(*(uint8_t *)((int)pvVar1 + 0x1d),
                                  *(uint8_t *)((int)pvVar1 + 0x1c))));
  *(uint8_t *)((int)param_3 + 0x20d) = *(uint8_t *)((int)pvVar1 + 0xb);
  rt_append_dot_to_buffer(pvVar1,(void *)((int)param_3 + 0x200));
  memcpy_bytes(param_3,(void *)((int)param_3 + 0x200),0xd);
  return;
}
