/* @k10d copy_rodata_and_dispatch @ 0x1047fe34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Copies a 128-byte block from ROM to the stack, calls a validation routine, and if
 *   successful, initializes and dispatches a data structure to param_3.
 * summary:
 *   The function first copies 0x80 bytes from 0x105aaffc to a local stack buffer. It then
 *   calls call_helper_and_store_result_10480496 with param_1, param_2, and this buffer. If
 *   that call returns true, it calls sd_file_info_set_name to populate a local
 *   structure, copies specific fields to param_3, and invokes a sequence of helper
 *   functions (alloc_and_init_small_struct_1045c524, get_or_init_global_buffer,
 *   write_six_fields_to_param4, copy_eight_bytes_1045c584, free_heap_if_flag_set_1045c56c)
 *   that appear to initialize and process a 16-byte object. The specific camera subsystem
 *   is not identifiable from the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_file_info.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool copy_rodata_and_dispatch(int param_1,void *param_2,void *param_3)

{
  bool bVar2;
  uint32_t uVar1;
  int i;
  /* the file-info record the FatFs stat fills: ONE 0x218-byte object (stock r14-0x220), started from the
   * template at ROM 0x105AB000; its name at +0x200, attribute byte +0x20D, date/time halfwords +0x20E and
   * +0x210, size word +0x214 */
  uint32_t info[0x218 / 4];
  uint16_t auStack_10 [4];

  for (i = 0x218 / 4 - 1; i >= 0; i--)
    info[i] = ((const uint32_t *)0x105ab000)[i];
  bVar2 = call_helper_and_store_result_10480496(param_1,param_2,info);
  if (bVar2) {
    sd_file_info_set_name((SdFileInfo *)(uintptr_t)(param_3), (char *)info + 0x200);
    *(uint8_t *)((int)param_3 + 0xd) = *((uint8_t *)info + 0x20d);
    *(uint32_t *)((int)param_3 + 0x10) = info[0x214 / 4];
    alloc_and_init_small_struct_1045c524(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
    uVar1 = get_or_init_global_buffer();
    write_six_fields_to_param4(uVar1,(uint)*(uint16_t *)((uint8_t *)info + 0x20e),
                               (uint)*(uint16_t *)((uint8_t *)info + 0x210),auStack_10);
    copy_eight_bytes_1045c584((uint16_t *)((int)param_3 + 0x14),auStack_10);
    free_heap_if_flag_set_1045c56c(auStack_10,2);
  }
  return bVar2;
}
