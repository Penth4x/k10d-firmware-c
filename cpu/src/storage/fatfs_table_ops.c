/* FatfsTableOps (10 FATFS table/linked-list operation helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_table_ops.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"

/* @k10d reset_lens_update_context @ 0x1053e552
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes a lens firmware update context structure by clearing two 8-byte fields and
 *   zeroing header words.
 * summary:
 *   The function iterates twice, calling free_lens_fw_update_context on offsets 0xc and
 *   0x14 of the parameter structure. It then explicitly sets the 4th and 1st words of the
 *   structure to 0. Given the module context 'lens_firmware_update', this appears to be a
 *   reset or initialization routine for a data structure used during lens firmware
 *   operations.
 * @end */

void reset_lens_update_context(uint32_t *param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = 0;
  do {
    free_lens_fw_update_context((uint32_t *)((int)param_1 + iVar2 + 0xc));
    uVar1 = uVar1 + 1;
    iVar2 = iVar2 + 8;
  } while (uVar1 < 2);
  param_1[2] = 0;
  *param_1 = 0;
  return;
}

/* @k10d free_lens_fw_update_context @ 0x1053e580
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Releases the second field of a lens firmware update context structure and nulls both
 *   fields.
 * summary:
 *   Takes a pointer to a two-word structure. If non-NULL, it calls free_linked_list_nodes
 *   on the second word (param_1[1]), then sets both words to zero. This is a standard
 *   cleanup/teardown pattern for a resource handle or sub-structure within the lens
 *   firmware update module. The specific resource freed by free_linked_list_nodes is
 *   unknown.
 * @end */

void __attribute__((noinline, noipa)) free_lens_fw_update_context(uint32_t *param_1)

{
  if (param_1 != (uint32_t *)0x0) {
    free_linked_list_nodes((void *)param_1[1]);
    *param_1 = 0;
    param_1[1] = 0;
  }
  return;
}

/* @k10d free_linked_list_nodes @ 0x1053e5a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "sdfs_driver.h"

void __attribute__((noinline, noipa)) free_linked_list_nodes(void *param_1)

{
  void *pvVar1;
  
  while (param_1 != 0) {
    pvVar1 = *(void **)((int)param_1 + 0x14);
    fatfs_pool_free(param_1);
    param_1 = pvVar1;
  }
  return;
}

/* @k10d FUN_1053e5c4 @ 0x1053e5c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after free_linked_list_nodes 0x1053e5a2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_1053e5c4(int param_1,short *param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  
  *param_2 = 0;
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar1 = 0xfffffda7;
  }
  else {
    uVar2 = 0;
    iVar3 = 0;
    do {
      if ((*(int *)((int)_DAT_800149fc/*SDRAM*/ + iVar3) == 1) && (((int *)((int)_DAT_800149fc/*SDRAM*/ + iVar3))[2] == param_1)
         ) {
        *param_2 = *param_2 + 1;
      }
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 0x1c;
    } while (uVar2 < 0x14);
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d check_lens_fw_update_status @ 0x1053e63c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 110 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after free_linked_list_nodes 0x1053e5a2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_lens_fw_update_status(int param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  iVar1 = 0;
  while ((*(int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1) != 1 || (((int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1))[2] != param_1)))
  {
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 0x1c;
    if (0x13 < uVar2) {
      uVar2 = 0;
      iVar1 = 0;
      do {
        if (*(int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1) == 1) {
          free_lens_fw_update_context((int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1) + (uint)*(ushort *)(param_1 + 10) * 2 + 3);
        }
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 0x1c;
      } while (uVar2 < 0x14);
      return 0;
    }
  }
  return 0xfffffff0;
}

/* @k10d FUN_1053e6ee @ 0x1053e6ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_update_status 0x1053e63e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_1053e6ee(int param_1,int *param_2)

{
  int *piVar1;
  uint32_t uVar2;
  uint uVar3;
  
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar2 = 0xfffffda7;
  }
  else {
    uVar3 = 0;
    do {
      piVar1 = (int *)((int)_DAT_800149fc/*SDRAM*/ + uVar3 * 0x1c);
      if (*piVar1 == 1) {
        for (piVar1 = (int *)piVar1[(uint)*(ushort *)(param_1 + 10) * 2 + 4]; piVar1 != (int *)0x0;
            piVar1 = (int *)piVar1[5]) {
          if ((*piVar1 == *param_2) && (piVar1[1] == param_2[1])) {
            return 0xfffffe0a;
          }
        }
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x14);
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d iterate_flagged_table_entries @ 0x1053e754
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Loops over 20 table entries and calls a helper for each entry whose first field equals
 *   1.
 * summary:
 *   The function iterates 20 times (0x14) over a table at 0x800149fc with a stride of 0x1c
 *   bytes. For each entry, it checks if the first integer is 1. If so, it calls
 *   free_lens_fw_update_context with a pointer calculated from the table entry, an offset
 *   from param_1 (at offset 10), and a constant 3. The specific subsystem or data type is
 *   not determinable from the pseudocode alone.
 * note: unreferenced in stock (no call, no ldi:32, no 32-bit pointer anywhere in the image)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void iterate_flagged_table_entries(int param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)((char*)_DAT_800149fc/*SDRAM*/ + iVar2) == 1) {
      free_lens_fw_update_context((int *)((char*)_DAT_800149fc/*SDRAM*/ + iVar2) + (uint)*(ushort *)(param_1 + 10) * 2 + 3);
    }
    uVar1 = uVar1 + 1;
    iVar2 = iVar2 + 0x1c;
  } while (uVar1 < 0x14);
  return;
}

/* @k10d insert_list_node_by_name @ 0x1053e792
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 498 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after iterate_flagged_table_entries 0x1053e754)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "path_str_utils.h"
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
  int *piVar8;
  /* stock frame offsets 0x2ac..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2ac[131];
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
  *(uint8_t *)((char *)&frame_.uStack_a0 + 2) = 0;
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

/* @k10d parse_and_link_header_records @ 0x1053e984
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "sdfs_driver.h"
#include "fatfs_dir_ops.h"

int __attribute__((noinline, noipa)) parse_and_link_header_records(void *param_1,char *param_2,int param_3,uint param_4,int *param_5,int *param_6)

{
  bool bVar1;
  int iVar2;
  void *pvVar3;
  uint *puVar4;
  int iVar5;
  /* stock frame offsets 0x64..0x0: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint auStack_64[8];
    uint8_t pad_0_[3];
    byte bStack_41;
    uint8_t pad_1_[20];
    uint* puStack_2c;
    int iStack_28;
    uint uStack_24;
    uint8_t pad_2_[28];
    int iStack_4;
  } frame_;
  *param_5 = 0;
  *param_6 = 0;
  frame_.uStack_24 = param_4;
  frame_.iStack_4 = param_3;
  while( true ) {
    if (frame_.iStack_4 == 0) {
      return 0;
    }
    frame_.iStack_28 = count_string_bytes(param_2);
    puVar4 = frame_.auStack_64 + 1;
    iVar2 = init_lens_update_context_1053b0ae(param_2,puVar4);
    frame_.puStack_2c = puVar4;
    if ((iVar2 != 0) || (iVar2 = process_0x20_byte_records(param_1,frame_.uStack_24,puVar4), iVar2 != 0)) break;
    if ((frame_.bStack_41 & 0x10) != 0x10) {
      iVar2 = -0x14;
      break;
    }
    pvVar3 = (void *)fatfs_pool_alloc((void *)0x18);
    if (pvVar3 == 0) {
      iVar2 = -0xc;
      break;
    }
    fill_byte_array(pvVar3,0,0x18);
    iVar2 = 0xc;
    do {
      iVar5 = iVar2 + -4;
      bVar1 = 3 < iVar2;
      *(uint32_t *)(iVar5 + (int)pvVar3) = *(uint32_t *)((int)frame_.auStack_64 + iVar2);
      iVar2 = iVar5;
    } while (bVar1 && iVar5 != 0);
    *(uint *)((int)pvVar3 + 0xc) = frame_.auStack_64[4];
    if (*param_5 == 0) {
      *param_5 = (int)pvVar3;
    }
    else {
      *(int *)((int)pvVar3 + 0x10) = *param_6;
      *(void **)(*param_6 + 0x14) = pvVar3;
    }
    *param_6 = (int)pvVar3;
    frame_.uStack_24 = frame_.auStack_64[4];
    param_2 = param_2 + frame_.iStack_28 + 1;
    frame_.iStack_4 = frame_.iStack_4 + -1;
  }
  free_linked_list_nodes((void *)(*param_5));
  return iVar2;
}

/* @k10d update_lens_fw_entry_value @ 0x1053ea6a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Updates a specific value in the lens firmware update table based on a key match.
 * summary:
 *   Iterates through a fixed-size array of 20 entries (0x14) pointed to by _DAT_800149fc.
 *   For each active entry (flag == 1), it traverses a linked list of sub-structures and
 *   updates fields matching param_2 with param_3. Returns 0 on success or an error code if
 *   the table is null.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t update_lens_fw_entry_value(void *param_1,int param_2,int param_3)

{
  uint uVar1;
  int *piVar2;
  uint32_t uVar3;
  
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar3 = 0xfffffda7;
  }
  else {
    uVar1 = 0;
    do {
      piVar2 = (int *)((char*)_DAT_800149fc/*SDRAM*/ + uVar1 * 0x1c);
      if (*piVar2 == 1) {
        for (piVar2 = (int *)piVar2[(uint)*(ushort *)((int)param_1 + 10) * 2 + 4];
            piVar2 != (int *)0x0; piVar2 = (int *)piVar2[5]) {
          if (*piVar2 == param_2) {
            *piVar2 = param_3;
          }
          if (piVar2[3] == param_2) {
            piVar2[3] = param_3;
          }
        }
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < 0x14);
    uVar3 = 0;
  }
  return uVar3;
}
