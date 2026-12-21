/* @k10d execute_lens_operation @ 0x10540236
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 264 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after prepare_and_dispatch_two_structs 0x1054019c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_node_pool.h"
int execute_lens_operation(uint32_t param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t *puVar3;
  /* stock frame offsets 0x90..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_90[1];
    uint auStack_8c[3];
    uint32_t uStack_80;
    uint8_t pad_0_[15];
    byte bStack_6d;
    uint8_t pad_1_[20];
    int* piStack_58;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint8_t pad_2_[8];
    uint32_t uStack_48;
    uint32_t uStack_44;
    uint8_t pad_3_[4];
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    char* pcStack_24;
    uint uStack_20;
    void* pvStack_1c;
  } frame_;
  puVar3 = (uint32_t *)frame_.auStack_90;
  if (param_2 == 0) {
    iVar2 = -0x16;
  }
  else {
    iVar2 = dispatch_parsed_string_result((char *)param_1,(uint32_t *)&frame_.pvStack_1c,(int *)&frame_.pcStack_24);
    pvVar1 = frame_.pvStack_1c;
    if (iVar2 == 0) {
      if (*(short *)(*(int *)((int)frame_.pvStack_1c + 100) + 0xe) == 0) {
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_24,(int *)&frame_.uStack_20,(int *)frame_.auStack_8c,
                             (int *)*puVar3);
        if ((iVar2 == -0x191) ||
           ((iVar2 == 0 && (iVar2 = process_0x20_byte_records(frame_.pvStack_1c,frame_.uStack_20,frame_.auStack_8c), iVar2 == 0)))) {
          if ((frame_.bStack_6d & 0x10) == 0) {
            iVar2 = -0x14;
          }
          else {
            iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_1c,0x14,(int *)&frame_.piStack_58,frame_.auStack_8c);
            if (iVar2 == 0) {
              frame_.uStack_52 = 0;
              frame_.uStack_54 = 0x14;
              frame_.uStack_48 = 0;
              frame_.uStack_44 = frame_.uStack_80;
              frame_.uStack_3c = 1;
              frame_.uStack_38 = frame_.uStack_80;
              frame_.uStack_34 = 1;
              frame_.uStack_30 = 0;
              frame_.uStack_2c = 0;
              frame_.uStack_28 = 0;
              iVar2 = sdfs_node_pool_alloc_and_link((int)(frame_.pvStack_1c), (int *)(&frame_.piStack_58), (uint *)(param_2));
              if (iVar2 == 0) {
                iVar2 = 0;
              }
              else {
                decrement_lens_update_step(0x14,frame_.piStack_58);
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
