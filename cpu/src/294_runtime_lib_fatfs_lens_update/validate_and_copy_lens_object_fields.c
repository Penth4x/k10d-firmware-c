/* @k10d validate_and_copy_lens_object_fields @ 0x1053f374
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 208 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_lens_update_entry 0x1053f27a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_node_pool.h"
int validate_and_copy_lens_object_fields(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x2bc..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2bc[672];
    int* piStack_1c;
    uint uStack_18;
  } frame_;
  if (param_2 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&frame_.piStack_1c));
    if (iVar1 == 0) {
      iVar2 = *frame_.piStack_1c;
      if (*(int *)(iVar2 + 8) == 2) {
        if (*(short *)(*(int *)(*(int *)(iVar2 + 0xc) + 100) + 0xe) == 0) {
          iVar1 = dispatch_param2_command(*(int *)(iVar2 + 0xc),(int *)(iVar2 + 0x10),frame_.auStack_2bc);
          if (iVar1 == 0) {
            iVar1 = validate_block_sequence(frame_.auStack_2bc,*(uint *)(iVar2 + 0x18),&frame_.uStack_18);
            if (iVar1 == 0) {
              extract_lens_fw_header_fields((int)(frame_.auStack_2bc), (int)(*(uint32_t *)(iVar2 + 0x18)), (void *)(param_2));
              *(uint16_t *)(param_2 + 0x20e) = *(uint16_t *)(frame_.piStack_1c + 3);
              *(uint16_t *)(param_2 + 0x210) = *(uint16_t *)((int)frame_.piStack_1c + 0xe);
              *(int *)(param_2 + 0x214) = frame_.piStack_1c[4];
              iVar1 = 0;
            }
            else {
              iVar1 = -0x38f;
            }
          }
        }
        else {
          iVar1 = -6;
        }
      }
      else {
        iVar1 = -9;
      }
    }
  }
  return iVar1;
}
