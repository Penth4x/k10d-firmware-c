/* @k10d execute_lens_operation @ 0x10540238
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Performs a lens operation by preparing a buffer and invoking a virtual method on the
 *   lens object.
 * summary:
 *   The function retrieves a lens object via dispatch_parsed_string_result and checks a
 *   status flag at offset 0xe. It prepares a buffer using resolve_file_path_and_read and
 *   allocate_and_link_event_node_105382e4, then calls virtual slot 2 of the lens object
 *   (via the pointer at 0x10538b86) with the provided parameters. If the operation fails,
 *   it cleans up the buffer using decrement_lens_update_step. The specific operation is
 *   determined by the virtual method called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int execute_lens_operation(char *param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uintptr_t sp;
  uint32_t *puVar3;
  uint8_t auStack_80 [4];
  struct {   /* stock frame layout: SP-0x7c .. SP-0x5c (0x20 bytes) */
    uint auStack_7c[3];  /* +0x00 */
    uint32_t uStack_70;  /* +0x0c */
    uint8_t _pad_10[15];  /* +0x10 */
    byte bStack_5d;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_7c;
  struct {   /* stock SP-0x48 .. SP-0x14 (0x34 bytes) */
    int * piStack_48;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint8_t pad_40[8];
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint8_t pad_30[4];
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
  } _cfg_48;
  char *pcStack_14;
  uint uStack_10;
  void *pvStack_c;
  
  puVar3 = (uint32_t *)auStack_80;
  if (param_2 == 0) {
    iVar2 = -0x16;
  }
  else {
    iVar2 = dispatch_parsed_string_result(param_1,&pvStack_c,&pcStack_14);
    pvVar1 = pvStack_c;
    if (iVar2 == 0) {
      if (*(short *)(*(int *)((int)pvStack_c + 100) + 0xe) == 0) {
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,pcStack_14,(int *)&uStack_10,(int *)_cfg_7c.auStack_7c,
                             (int *)*puVar3);
        if ((iVar2 == -0x191) ||
           ((iVar2 == 0 && (iVar2 = process_0x20_byte_records(pvStack_c,uStack_10,_cfg_7c.auStack_7c), iVar2 == 0)))) {
          if ((_cfg_7c.bStack_5d & 0x10) == 0) {
            iVar2 = -0x14;
          }
          else {
            iVar2 = allocate_and_link_event_node_105382e4((int)pvStack_c,0x14,(int *)&_cfg_48.piStack_48,_cfg_7c.auStack_7c);
            if (iVar2 == 0) {
              _cfg_48.uStack_42 = 0;
              _cfg_48.uStack_44 = 0x14;
              _cfg_48.uStack_38 = 0;
              _cfg_48.uStack_34 = _cfg_7c.uStack_70;
              _cfg_48.uStack_2c = 1;
              _cfg_48.uStack_28 = _cfg_7c.uStack_70;
              _cfg_48.uStack_24 = 1;
              _cfg_48.uStack_20 = 0;
              _cfg_48.uStack_1c = 0;
              _cfg_48.uStack_18 = 0;
              iVar2 = FUN_10538b86((int)(pvStack_c), (int *)(&_cfg_48.piStack_48), (uint *)(param_2));
              if (iVar2 == 0) {
                iVar2 = 0;
              }
              else {
                decrement_lens_update_step(0x14,_cfg_48.piStack_48);
              }
            }
          }
        }
      }
      else {
        iVar2 = -6;
      }
    }
  }
  return iVar2;
}
