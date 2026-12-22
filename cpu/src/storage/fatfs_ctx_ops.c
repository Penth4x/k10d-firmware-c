/* FatfsCtxOps (7 FATFS/lens-update context management helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_ctx_ops.h"

/* @k10d try_primary_then_fallback_loader @ 0x105381ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Calls a primary handler and, if it returns zero, calls a fallback handler with the same
 *   argument.
 * summary:
 *   The function passes param_1 to lens_fw_update_step_1053db22. If that call returns 0, it
 *   instead passes param_1 to process_unhandled_list_entries and returns that result;
 *   otherwise it returns the result of lens_fw_update_step_1053db22. Both callees are
 *   unnamed, so the specific subsystem role is not determinable from this code alone.
 * @end */
#include "fatfs_node_ops.h"

int try_primary_then_fallback_loader(void *param_1)

{
  int iVar1;
  
  iVar1 = lens_fw_update_step_1053db22((int)param_1);
  if (iVar1 == 0) {
    iVar1 = process_unhandled_list_entries(param_1);
  }
  return iVar1;
}

/* @k10d alloc_lens_fw_update_ctx @ 0x105381e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates and zero-initializes a 28-byte context structure for lens firmware update
 *   operations.
 * summary:
 *   Calls fatfs_pool_alloc to allocate 0x1c (28) bytes of memory. If successful, it zeroes
 *   the entire structure and stores the pointer at offset 100 of the object passed in
 *   param_1. Returns 0 on success or -12 (0xfffffff4) on allocation failure. The module
 *   context indicates this is part of the lens firmware update subsystem.
 * @end */
#include "sdfs_driver.h"

uint32_t alloc_lens_fw_update_ctx(void *param_1)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  
  puVar1 = (uint32_t *)fatfs_pool_alloc((void *)0x1c);
  if (puVar1 == (uint32_t *)0x0) {
    uVar2 = 0xfffffff4;
  }
  else {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    *(uint16_t *)(puVar1 + 3) = 0;
    *(uint16_t *)((int)puVar1 + 0xe) = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    *(uint32_t **)((int)param_1 + 100) = puVar1;
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d free_lens_update_lists @ 0x1053822a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "sdfs_node_pool.h"
#include "sdfs_driver.h"

uint32_t free_lens_update_lists(void *param_1)

{
  uint32_t *puVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar3 = *(void **)((int)param_1 + 100);
  if (pvVar3 != 0) {
    if (*(int *)((int)pvVar3 + 8) != 0) {
      puVar1 = *(void **)((int)pvVar3 + 8);
      while (puVar1 != 0) {
        pvVar2 = (void *)*puVar1;
        fatfs_pool_free(puVar1);
        puVar1 = pvVar2;
      }
    }
    if (*(int *)((int)pvVar3 + 0x18) != 0) {
      puVar1 = *(void **)((int)pvVar3 + 0x18);
      while (puVar1 != 0) {
        pvVar2 = (void *)*puVar1;
        sdfs_node_pool_release_ctx(puVar1);
        puVar1 = pvVar2;
      }
    }
    fatfs_pool_free(pvVar3);
    *(uint32_t *)((int)param_1 + 100) = 0;
  }
  return 0;
}

/* @k10d process_unhandled_list_entries @ 0x10538292
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Walks a linked list and calls a handler for each node whose flag at offset 0x10 is not
 *   set.
 * summary:
 *   The function reads a list head from offset 0x64 of the context object in param_1. It
 *   iterates through nodes, checking if the node's flag at offset 0x10 is 1. If not, it
 *   calls validate_and_swap_block_fields with the context, a pointer from the node's offset
 *   0x18, and the node's offset 0x08. On success, it sets the node's flag to 1. The loop
 *   continues until the list is empty or an error is returned.
 * @end */
#include "fatfs_dir_ops.h"

int __attribute__((noinline, noipa)) process_unhandled_list_entries(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)((int)param_1 + 100) + 0x14);
  do {
    if (iVar2 == 0) {
      return 0;
    }
    if ((*(int *)(*(int *)(iVar2 + 8) + 8) != 1) && (*(int *)(iVar2 + 0x10) != 1)) {
      iVar1 = validate_and_swap_block_fields(param_1,(int *)(*(int *)(iVar2 + 8) + 0x10),(char *)(iVar2 + 8));
      if (iVar1 != 0) {
        return iVar1;
      }
      *(uint32_t *)(iVar2 + 0x10) = 1;
    }
    iVar2 = *(int *)(iVar2 + 4);
  } while( true );
}

/* @k10d allocate_and_link_event_node_105382e4 @ 0x105382e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x3c-byte node, links it into a doubly-linked list, and increments a type-
 *   specific counter.
 * summary:
 *   The function checks a state flag (bit 8 of offset 0xe) to ensure the session is active.
 *   It attempts to find an existing node via a callback loop; if none is found, it
 *   allocates a 0x3c-byte node using fatfs_pool_alloc and initializes it. The node is
 *   linked into a doubly-linked list managed by the object at param_1+100. Finally, it
 *   increments a specific 16-bit counter within the node based on the event type (param_2),
 *   which ranges from 1 to 0x1e.
 * @end */
#include "sdfs_driver.h"

/* WARNING: Instruction at (ram,0x10538476) overlaps instruction at (ram,0x10538474)
    */

int allocate_and_link_event_node_105382e4(int param_1,ushort param_2,int *param_3,void *param_4)

{
  bool bVar1;
  code *pcVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  
  piVar6 = *(int **)(param_1 + 100);
  if ((*(ushort *)((int)piVar6 + 0xe) & 0x100) == 0) {
    *param_3 = 0;
    if (*(int *)((param_2 - 1) * 4 + -0x7ffeb67c) != 0) {
      for (iVar5 = piVar6[1]; iVar5 != 0; iVar5 = *(int *)(iVar5 + 4)) {
        pcVar2 = *(code **)((param_2 - 1) * 4 + -0x7ffeb67c);
        if (param_4 == 0) {
          iVar3 = (*pcVar2)(iVar5,0,0);
        }
        else {
          iVar3 = (*pcVar2)(iVar5,param_4,param_4);
        }
        if (iVar3 == 1) {
          *param_3 = iVar5;
        }
        else if (iVar3 != 0) {
          return iVar3;
        }
      }
    }
    if (*param_3 == 0) {
      iVar5 = fatfs_pool_alloc((void *)0x3c);
      *param_3 = iVar5;
      if (*param_3 == 0) {
        return -0xc;
      }
      fill_byte_array((void *)*param_3,0,0x3c);
      *(uint32_t *)(*param_3 + 4) = 0;
      *(int *)(*param_3 + 0xc) = param_1;
      if ((((param_4 == 0) || (param_2 == 1)) || (param_2 == 2)) ||
         (((param_2 == 3 || (param_2 == 4)) || ((param_2 == 5 || (param_2 == 0x17)))))) {
        *(uint32_t *)(*param_3 + 8) = 0;
        *(uint32_t *)(*param_3 + 0x10) = *(uint32_t *)(param_1 + 0x28);
        uVar4 = 0;
        *(uint32_t *)(*param_3 + 0x14) = 0;
        *(uint32_t *)(*param_3 + 0x18) = 0;
      }
      else {
        if ((*(byte *)((int)param_4 + 0x1f) & 0x10) == 0) {
          uVar4 = 2;
        }
        else {
          uVar4 = 1;
        }
        *(uint32_t *)(*param_3 + 8) = uVar4;
        iVar3 = *param_3;
        iVar5 = 0xc;
        do {
          iVar7 = iVar5 + -4;
          bVar1 = 3 < iVar5;
          *(uint32_t *)(iVar7 + iVar3 + 0x10) = *(uint32_t *)(iVar7 + (int)param_4);
          iVar5 = iVar7;
        } while (bVar1 && iVar7 != 0);
        uVar4 = *(uint32_t *)((int)param_4 + 0xc);
      }
      *(uint32_t *)(*param_3 + 0x1c) = uVar4;
      *piVar6 = *piVar6 + 1;
      if (piVar6[1] == 0) {
        piVar6[1] = *param_3;
      }
      if (piVar6[2] == 0) {
        *(int *)*param_3 = 0;
      }
      else {
        *(int *)*param_3 = piVar6[2];
        *(int *)(piVar6[2] + 4) = *param_3;
      }
      piVar6[2] = *param_3;
    }
    switch((uint)param_2) {
    case 1:
      *(ushort *)((int)piVar6 + 0xe) = *(ushort *)((int)piVar6 + 0xe) | 0x100;
      *(short *)(*param_3 + 0x22) = *(short *)(*param_3 + 0x22) + 1;
      break;
    case 2:
      *(short *)(*param_3 + 0x24) = *(short *)(*param_3 + 0x24) + 1;
      break;
    case 3:
      *(short *)(*param_3 + 0x20) = *(short *)(*param_3 + 0x20) + 1;
      break;
    case 4:
      *(short *)(*param_3 + 0x28) = *(short *)(*param_3 + 0x28) + 1;
      break;
    case 5:
      *(short *)(*param_3 + 0x26) = *(short *)(*param_3 + 0x26) + 1;
      break;
    case 6:
    case 9:
      *(short *)(*param_3 + 0x30) = *(short *)(*param_3 + 0x30) + 1;
      break;
    case 7:
    case 0xb:
    case 8:
    case 10:
      *(short *)(*param_3 + 0x32) = *(short *)(*param_3 + 0x32) + 1;
      break;
    case 0xc:
    case 0xd:
      iVar5 = *param_3;
      if (*(int *)(*param_3 + 8) == 1) {
        *(short *)(iVar5 + 0x2e) = *(short *)(iVar5 + 0x2e) + 1;
      }
      else if (*(int *)(iVar5 + 8) == 2) {
        *(short *)(*param_3 + 0x36) = *(short *)(*param_3 + 0x36) + 1;
      }
      break;
    case 0xe:
      *(short *)(*param_3 + 0x36) = *(short *)(*param_3 + 0x36) + 1;
      break;
    case 0xf:
    case 0x13:
      *(short *)(*param_3 + 0x2e) = *(short *)(*param_3 + 0x2e) + 1;
      break;
    case 0x10:
      iVar5 = *param_3;
      if (*(int *)(*param_3 + 8) == 1) {
        *(short *)(iVar5 + 0x2c) = *(short *)(iVar5 + 0x2c) + 1;
      }
      else if (*(int *)(iVar5 + 8) == 2) {
        *(short *)(*param_3 + 0x34) = *(short *)(*param_3 + 0x34) + 1;
      }
      break;
    case 0x11:
    case 0x12:
      *(short *)(*param_3 + 0x34) = *(short *)(*param_3 + 0x34) + 1;
      break;
    case 0x14:
      *(short *)(*param_3 + 0x2c) = *(short *)(*param_3 + 0x2c) + 1;
      break;
    case 0x15:
      break;
    case 0x16:
      *(short *)(*param_3 + 0x2a) = *(short *)(*param_3 + 0x2a) + 1;
      break;
    case 0x17:
      *(short *)(*param_3 + 0x38) = *(short *)(*param_3 + 0x38) + 1;
      break;
    case 0x18:
    case 0x19:
      *(short *)(*param_3 + 0x32) = *(short *)(*param_3 + 0x32) + 1;
      break;
    case 0x1a:
    case 0x1b:
      *(short *)(*param_3 + 0x2e) = *(short *)(*param_3 + 0x2e) + 1;
      break;
    case 0x1c:
      *(short *)(*param_3 + 0x36) = *(short *)(*param_3 + 0x36) + 1;
      break;
    case 0x1d:
      *(short *)(*param_3 + 0x32) = *(short *)(*param_3 + 0x32) + 1;
      break;
    case 0x1e:
      *(short *)(*param_3 + 0x2e) = *(short *)(*param_3 + 0x2e) + 1;
      break;
    default:
    }
    iVar5 = 0;
  }
  else {
    iVar5 = -0x10;
  }
  return iVar5;
}

/* @k10d FUN_105385ea @ 0x105385ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 328 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after allocate_and_link_event_node_105382e4 0x105382e4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x105386fa) overlaps instruction at (ram,0x105386f8)
    */

uint32_t FUN_105385ea(int param_1,int param_2,int *param_3,int *param_4)

{
  int iVar1;
  int r3_in = -2;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 100);
  iVar1 = 0;
  if ((*(ushort *)(iVar3 + 0xe) & 0x100) == 0) {
    switch(param_2) {
    case 2:
    case 4:
    case 5:
    case 0x17:
      r3_in = 0;
      break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xe:
    case 0x11:
    case 0x12:
      r3_in = 2;
      break;
    case 0xc:
    case 0xd:
    case 0x10:
      r3_in = -1;
      break;
    case 0xf:
    case 0x13:
    case 0x14:
    case 0x16:
      r3_in = 1;
    default:
      break;
    }
    *param_4 = 0;
    if (r3_in == 0) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 && ((*(int *)(iVar1 + 8) != 0 || (*(int *)(iVar1 + 0xc) != param_1))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    else if (param_2 == 0x16) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 &&
          ((((*(int *)(iVar1 + 8) != r3_in || (*(int *)(iVar1 + 0xc) != param_1)) ||
            (*(int *)(iVar1 + 0x10) != *param_3)) ||
           ((*(int *)(iVar1 + 0x14) != param_3[1] || (*(short *)(iVar1 + 0x2a) == 0))))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    else if ((r3_in == 2) || (r3_in == 1)) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 &&
          ((((*(int *)(iVar1 + 8) != r3_in || (*(int *)(iVar1 + 0xc) != param_1)) ||
            (*(int *)(iVar1 + 0x10) != *param_3)) ||
           ((*(int *)(iVar1 + 0x14) != param_3[1] || (*(short *)(iVar1 + 0x2a) != 0))))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    else if (r3_in == -1) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 &&
          (((*(int *)(iVar1 + 8) != 2 && (*(int *)(iVar1 + 8) != 1)) ||
           ((*(int *)(iVar1 + 0xc) != param_1 ||
            ((*(int *)(iVar1 + 0x10) != *param_3 || (*(int *)(iVar1 + 0x14) != param_3[1]))))))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    if (iVar1 == 0) {
      uVar2 = 0xfffffffe;
    }
    else {
      *param_4 = iVar1;
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0xfffffff0;
  }
  return uVar2;
}

/* @k10d decrement_lens_update_step @ 0x10538732
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "sdfs_node_pool.h"
#include "sdfs_driver.h"

/* WARNING: Instruction at (ram,0x10538770) overlaps instruction at (ram,0x1053876e)
    */

int decrement_lens_update_step(uint16_t param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = sdfs_node_pool_has_entry(param_2);
  if (iVar1 == 0) {
    piVar2 = *(int **)(param_2[3] + 100);
    switch(param_1) {
    case 1:
      *(ushort *)((int)piVar2 + 0xe) = *(ushort *)((int)piVar2 + 0xe) & 0xfeff;
      if (*(short *)((int)param_2 + 0x22) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x22) = *(short *)((int)param_2 + 0x22) + -1;
      break;
    case 2:
      if (*(short *)(param_2 + 9) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 9) = *(short *)(param_2 + 9) + -1;
      break;
    case 3:
      if (*(short *)(param_2 + 8) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 8) = *(short *)(param_2 + 8) + -1;
      break;
    case 4:
      if (*(short *)(param_2 + 10) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 10) = *(short *)(param_2 + 10) + -1;
      break;
    case 5:
      if (*(short *)((int)param_2 + 0x26) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x26) = *(short *)((int)param_2 + 0x26) + -1;
      break;
    case 6:
    case 9:
      if (*(short *)(param_2 + 0xc) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 0xc) = *(short *)(param_2 + 0xc) + -1;
      break;
    case 7:
    case 0xb:
      if (*(short *)((int)param_2 + 0x32) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x32) = *(short *)((int)param_2 + 0x32) + -1;
      break;
    case 8:
    case 10:
      if (*(short *)((int)param_2 + 0x36) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x36) = *(short *)((int)param_2 + 0x36) + -1;
      break;
    case 0xc:
    case 0xd:
      if (param_2[2] == 1) {
        if (*(short *)((int)param_2 + 0x2e) == 0) {
          return -0x16;
        }
        *(short *)((int)param_2 + 0x2e) = *(short *)((int)param_2 + 0x2e) + -1;
      }
      else if (param_2[2] == 2) {
        if (*(short *)((int)param_2 + 0x36) == 0) {
          return -0x16;
        }
        *(short *)((int)param_2 + 0x36) = *(short *)((int)param_2 + 0x36) + -1;
      }
      break;
    case 0xe:
      if (*(short *)((int)param_2 + 0x36) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x36) = *(short *)((int)param_2 + 0x36) + -1;
      break;
    case 0xf:
    case 0x13:
      if (*(short *)((int)param_2 + 0x2e) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x2e) = *(short *)((int)param_2 + 0x2e) + -1;
      break;
    case 0x10:
      if (param_2[2] == 1) {
        if (*(short *)(param_2 + 0xb) == 0) {
          return -0x16;
        }
        *(short *)(param_2 + 0xb) = *(short *)(param_2 + 0xb) + -1;
      }
      else if (param_2[2] == 2) {
        if (*(short *)(param_2 + 0xd) == 0) {
          return -0x16;
        }
        *(short *)(param_2 + 0xd) = *(short *)(param_2 + 0xd) + -1;
      }
      break;
    case 0x11:
    case 0x12:
      if (*(short *)(param_2 + 0xd) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 0xd) = *(short *)(param_2 + 0xd) + -1;
      break;
    case 0x14:
      if (*(short *)(param_2 + 0xb) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 0xb) = *(short *)(param_2 + 0xb) + -1;
      break;
    case 0x15:
      break;
    case 0x16:
      if (*(short *)((int)param_2 + 0x2a) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x2a) = *(short *)((int)param_2 + 0x2a) + -1;
      break;
    case 0x17:
      if (*(short *)(param_2 + 0xe) == 0) {
        return -0x16;
      }
      *(short *)(param_2 + 0xe) = *(short *)(param_2 + 0xe) + -1;
      break;
    case 0x18:
    case 0x19:
      if (*(short *)((int)param_2 + 0x32) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x32) = *(short *)((int)param_2 + 0x32) + -1;
      break;
    case 0x1a:
    case 0x1b:
      if (*(short *)((int)param_2 + 0x2e) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x2e) = *(short *)((int)param_2 + 0x2e) + -1;
      break;
    case 0x1c:
      if (*(short *)((int)param_2 + 0x36) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x36) = *(short *)((int)param_2 + 0x36) + -1;
      break;
    case 0x1d:
      if (*(short *)((int)param_2 + 0x32) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x32) = *(short *)((int)param_2 + 0x32) + -1;
      break;
    case 0x1e:
      if (*(short *)((int)param_2 + 0x2e) == 0) {
        return -0x16;
      }
      *(short *)((int)param_2 + 0x2e) = *(short *)((int)param_2 + 0x2e) + -1;
      break;
    default:
    }
    iVar1 = param_2[2];
    if (iVar1 == 0) {
      if ((uint)*(ushort *)((int)param_2 + 0x22) + (uint)*(ushort *)(param_2 + 8) +
          (uint)*(ushort *)(param_2 + 9) + (uint)*(ushort *)((int)param_2 + 0x26) +
          (uint)*(ushort *)(param_2 + 10) + (uint)*(ushort *)(param_2 + 0xe) != 0) {
        return 0;
      }
    }
    else if (iVar1 == 1) {
      if ((uint)*(ushort *)((int)param_2 + 0x2a) + (uint)*(ushort *)(param_2 + 0xb) +
          (uint)*(ushort *)((int)param_2 + 0x2e) != 0) {
        return 0;
      }
    }
    else if ((iVar1 == 2) &&
            ((uint)*(ushort *)(param_2 + 0xc) + (uint)*(ushort *)((int)param_2 + 0x32) +
             (uint)*(ushort *)((int)param_2 + 0x36) != 0)) {
      return 0;
    }
    *piVar2 = *piVar2 + -1;
    if ((int *)piVar2[1] == param_2) {
      piVar2[1] = param_2[1];
    }
    if ((int *)piVar2[2] == param_2) {
      piVar2[2] = *param_2;
    }
    if (*param_2 != 0) {
      *(int *)(*param_2 + 4) = param_2[1];
    }
    if ((int *)param_2[1] != (int *)0x0) {
      *(int *)param_2[1] = *param_2;
    }
    fatfs_pool_free(param_2);
    iVar1 = 0;
  }
  return iVar1;
}
