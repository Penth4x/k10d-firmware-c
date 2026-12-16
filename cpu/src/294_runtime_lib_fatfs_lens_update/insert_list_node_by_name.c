/* @k10d insert_list_node_by_name @ 0x1053e792
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 498 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after iterate_flagged_table_entries 0x1053e754)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Type propagation algorithm not settling */

int insert_list_node_by_name(int param_1,int param_2,char *param_3)

{
  bool bVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  int iVar7;
  uintptr_t sp;
  int *piVar8;
  /* stock frame offsets 0x2ac..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2ac[524];
    uint32_t uStack_a0;
    uint32_t auStack_9c[7];
    uint8_t pad_0_[3];
    uint8_t uStack_7d;
    uint8_t pad_1_[16];
    uint32_t auStack_6c[8];
    uint8_t pad_2_[3];
    uint8_t uStack_49;
    uint8_t pad_3_[20];
    uint32_t uStack_34;
    int iStack_30;
    int iStack_2c;
    int iStack_28;
    int iStack_24;
    int iStack_20;
    int iStack_1c;
  } frame_;
  piVar8 = (int *)frame_.auStack_2ac;
  if ((*param_3 == '\\') || (*param_3 == '/')) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0xc);
  }
  frame_.uStack_a0 = (frame_.uStack_a0 & ~(((uint64_t)0xff) << 8)) | ((((uint64_t)(0)) & ((uint64_t)0xff)) << 8);
  pcVar2 = (char *)parse_delimited_token(param_3,(void *)((int)&frame_.uStack_a0 + 2),&frame_.iStack_30,&frame_.iStack_2c);
  if (frame_.iStack_30 != 0) {
    for (pcVar3 = (char *)((int)&frame_.uStack_a0 + 1); *pcVar3 == '\0'; pcVar3 = pcVar3 + -1) {
    }
    while ((*pcVar3 == '.' || (*pcVar3 == ' '))) {
      *pcVar3 = '\0';
      if (pcVar3 == pcVar2) {
        return -0x208;
      }
      pcVar3 = pcVar3 + -1;
      if (*pcVar3 == '\0') {
        return -0x208;
      }
    }
  }
  do {
    if (iVar6 == 0) {
LAB_1053e870:
      uVar5 = *(uint32_t *)(param_1 + 0x28);
      frame_.uStack_34 = *(uint32_t *)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0x10);
LAB_1053e884:
      if (frame_.iStack_30 == 0) {
        if (iVar6 == 0) {
          *(uint32_t *)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0x10) = 0;
        }
        else {
          iVar4 = 0xc;
          do {
            iVar7 = iVar4 + -4;
            bVar1 = 3 < iVar4;
            *(uint32_t *)((int)frame_.auStack_6c + iVar4) = *(uint32_t *)(iVar7 + iVar6);
            iVar4 = iVar7;
          } while (bVar1 && iVar7 != 0);
          frame_.uStack_49 = 0x10;
          iVar4 = allocate_and_link_event_node_105382e4(param_1,0x16,&frame_.iStack_1c,frame_.auStack_6c + 1);
          if (iVar4 != 0) {
            return iVar4;
          }
          *(uint32_t *)(iVar6 + 0x14) = 0;
        }
        *(int *)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0xc) = iVar6;
      }
      else {
        *piVar8 = (int)&frame_.iStack_28;
        piVar8[1] = (int)&frame_.iStack_24;
        iVar4 = parse_and_link_header_records((void *)param_1,pcVar2,frame_.iStack_30,uVar5,(int *)*piVar8,(int *)piVar8[1]);
        if (iVar4 != 0) {
          return iVar4;
        }
        iVar4 = 0xc;
        do {
          iVar7 = iVar4 + -4;
          bVar1 = 3 < iVar4;
          *(uint32_t *)((int)&frame_.uStack_a0 + iVar4) = *(uint32_t *)(iVar7 + frame_.iStack_24);
          iVar4 = iVar7;
        } while (bVar1 && iVar7 != 0);
        frame_.uStack_7d = 0x10;
        iVar4 = allocate_and_link_event_node_105382e4(param_1,0x16,&frame_.iStack_20,frame_.auStack_9c);
        if (iVar4 != 0) {
          free_linked_list_nodes((void *)frame_.iStack_28);
          return iVar4;
        }
        *(int *)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0xc) = frame_.iStack_24;
        *(int *)(frame_.iStack_28 + 0x10) = iVar6;
        if (iVar6 == 0) {
          *(int *)(param_2 + (uint)*(ushort *)(param_1 + 10) * 8 + 0x10) = frame_.iStack_28;
        }
        else {
          *(int *)(iVar6 + 0x14) = frame_.iStack_28;
        }
      }
      free_linked_list_nodes((void *)frame_.uStack_34);
      return 0;
    }
    if (frame_.iStack_2c == 0) {
      if (iVar6 != 0) {
        uVar5 = *(uint32_t *)(iVar6 + 0xc);
        frame_.uStack_34 = *(uint32_t *)(iVar6 + 0x14);
        goto LAB_1053e884;
      }
      goto LAB_1053e870;
    }
    iVar6 = *(int *)(iVar6 + 0x10);
    frame_.iStack_2c = frame_.iStack_2c + -1;
  } while( true );
}
