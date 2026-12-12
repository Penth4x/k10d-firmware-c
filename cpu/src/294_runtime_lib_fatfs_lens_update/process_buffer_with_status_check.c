/* @k10d process_buffer_with_status_check @ 0x105411e2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Processes data from a source into a destination buffer, gated by a status flag check.
 * summary:
 *   The function takes a source identifier (param_1) and a destination buffer (param_2). It
 *   calls dispatch_parsed_string_result to retrieve pointers and checks a short value at
 *   offset 0xe of a structure. If the check passes, it processes data via
 *   resolve_file_path_and_read and process_0x20_byte_records, then writes results to
 *   param_2+0x200 using copy_null_terminated_string. It updates specific fields at offsets
 *   0x20d-0x214 in the destination structure and calls decrement_lens_update_step to
 *   finalize. The module context suggests lens-related operations, but the specific
 *   'firmware' role is not verifiable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint64_t process_buffer_with_status_check(char *param_1,void *param_2)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  uintptr_t sp;
  uint32_t *puVar4;
  /* stock frame offsets 0x5c..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[4];
    uint8_t pad_0_[52];
    char* pcStack_24;
    uint uStack_20;
    int* piStack_1c;
    void* pvStack_18;
  } frame_;
  /* the directory entry the path lookup fills: ONE 0x34-byte object (stock r14-0x44) -- size +0x10,
   * date +0x14, time +0x16, attribute +0x1F, extension +0x24 (4), base name +0x28 (12) */
  uint32_t ent[0x34 / 4];
  puVar4 = (uint32_t *)frame_.auStack_5c;
  if (param_2 == 0) {
    iVar2 = 0;
    iVar3 = -0x16;
  }
  else {
    iVar2 = dispatch_parsed_string_result(param_1,&frame_.pvStack_18,&frame_.pcStack_24);
    pvVar1 = frame_.pvStack_18;
    iVar3 = iVar2;
    if (iVar2 == 0) {
      if (*(short *)(*(int *)((int)frame_.pvStack_18 + 100) + 0xe) == 0) {
        *puVar4 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_24,(int *)&frame_.uStack_20,(int *)ent,
                             (int *)*puVar4);
        if (((iVar2 == -0x191) ||
            ((iVar3 = iVar2, iVar2 == 0 &&
             (iVar2 = process_0x20_byte_records(frame_.pvStack_18,frame_.uStack_20,ent), iVar3 = iVar2, iVar2 == 0))))
           && (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_18,0x10,(int *)&frame_.piStack_1c,ent),
              iVar3 = iVar2, iVar2 == 0)) {
          copy_null_terminated_string((char *)((int)param_2 + 0x200),(char *)ent + 0x28);
          if (*((char *)ent + 0x24) != '\0') {
            copy_string_to_buffer((char *)((int)param_2 + 0x200),&DAT_10621f9c);
            copy_string_to_buffer((char *)((int)param_2 + 0x200),(char *)ent + 0x24);
          }
          copy_null_terminated_string(param_2,(char *)((int)param_2 + 0x200));
          *(uint16_t *)((int)param_2 + 0x20e) = *(uint16_t *)((char *)ent + 0x14);
          *(uint16_t *)((int)param_2 + 0x210) = *(uint16_t *)((char *)ent + 0x16);
          *(uint8_t *)((int)param_2 + 0x20d) = *((uint8_t *)ent + 0x1f);
          *(uint32_t *)((int)param_2 + 0x214) = ent[0x10 / 4];
          iVar2 = decrement_lens_update_step(0x10,frame_.piStack_1c);
          iVar3 = iVar2;
        }
      }
      else {
        iVar3 = -6;
      }
    }
  }
  return (uint64_t)(uint32_t)(iVar3);   /* stock returns this in r4; fcc's 64-bit types are 32 bits, so CONCAT44 kept only the low word */
}
