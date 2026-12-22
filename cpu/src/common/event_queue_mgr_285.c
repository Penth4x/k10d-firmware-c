#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "display_state_alloc.h"
#include "event_queue_mgr_285.h"
#include "sys_param_mgr.h"
#include "sr_calibration.h"
#include "nv_settings_blocks_c.h"
#include "display_channel_manager.h"
#include "key_event_decoder.h"
#include "object_base.h"
#include "osd_blitter.h"
#include "media_root_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "rtos_semaphore.h"
#include "shooting_mode_ctx_ops.h"

/* @k10d FUN_10529e56 @ 0x10529e56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 285_event_queue_manager (address-natural: after initialize_object_buffer_pointers 0x10529d58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10529e56(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  *(uint32_t *)(param_1 + 8) = param_3;
  *(uint32_t *)(param_1 + 0xc) = param_4;
  return;
}

/* @k10d FUN_1052affe @ 0x1052affe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 124 bytes)
 * unit: 285_event_queue_manager (address-natural: after pop_stack_frame_and_swap 0x1052aefc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1052affe(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = *param_1 + 0x2e;
  param_1[*param_1 * 6 + 1] = iVar1;
  param_1[*param_1 * 6 + 3] = param_2;
  param_1[*param_1 * 6 + 4] = param_3;
  param_1[*param_1 * 6 + 5] = param_4;
  *(uint8_t *)(param_1 + *param_1 * 6 + 2) = 0;
  *(uint8_t *)(param_1 + *param_1 * 6 + 6) = 0;
  *(uint8_t *)((int)param_1 + *param_1 * 0x18 + 0x19) = 0;
  *(uint8_t *)((int)param_1 + *param_1 * 0x18 + 0x1a) = 0;
  *param_1 = *param_1 + 1;
  return iVar1;
}

/* @k10d accumulate_three_virtual_offsets @ 0x1052983c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

void accumulate_three_virtual_offsets(uint32_t param_1,int *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = (((vtbl_entry*)(*(int *)(param_3 + 0x208)))[8].fn)
                    (((vtbl_entry*)(*(int *)(param_3 + 0x208)))[8].adj + param_3,param_2,param_3);
  *param_2 = *param_2 + iVar1;
  iVar1 = (((vtbl_entry*)(*(int *)(param_3 + 0x208)))[9].fn)
                    (((vtbl_entry*)(*(int *)(param_3 + 0x208)))[9].adj + param_3);
  param_2[1] = param_2[1] + iVar1;
  iVar1 = (((vtbl_entry*)(*(int *)(param_3 + 0x208)))[10].fn)
                    (((vtbl_entry*)(*(int *)(param_3 + 0x208)))[10].adj + param_3);
  param_2[2] = param_2[2] + iVar1;
  return;
}

/* @k10d allocate_and_init_ui_event @ 0x1052a77a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a new object via key_event_decoder_new and invokes its virtual slot 8 with
 *   param_2.
 * summary:
 *   The function calls key_event_decoder_new(0) to obtain a pointer to a newly allocated object.
 *   It then performs a virtual call to slot 8 (offset 0x44) of the object's vtable, passing
 *   the adjusted this-pointer and param_2 as arguments. The pointer to the initialized
 *   object is returned to the caller. The specific role of the object is not determinable
 *   from the pseudocode alone, though the caller ui_post_input suggests it is used for UI
 *   input events.
 * @end */

int * allocate_and_init_ui_event(uint32_t param_1,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = (int *)key_event_decoder_new((KeyEventDecoder *)0x0);
  (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1,param_2);
  return piVar1;
}

/* @k10d apply_directional_pixel_filter @ 0x1052a18e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1052a1a8) overlaps instruction at (ram,0x1052a1a6)
    */

void apply_directional_pixel_filter(uint32_t param_1,uint param_2,uint param_3,uint32_t param_4,ushort param_5,
                 char param_6)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  ushort uVar9;
  uint uVar8;
  uint uStack_60;
  uint uStack_5c;
  
  uStack_60 = param_2;
  uStack_5c = param_3;
  switch(param_4) {
  case 0:
    if (param_6 == '\0') {
      iVar5 = read_packed_pixel_value(param_1,param_2 - 2 & 0xffff,param_3);
      iVar2 = read_packed_pixel_value(param_1,param_2 + 2 & 0xffff,param_3);
      iVar3 = read_packed_pixel_value(param_1,param_2,param_3 - 2 & 0xffff);
      iVar4 = read_packed_pixel_value(param_1,param_2,param_3 + 2 & 0xffff);
      iVar4 = iVar5 + iVar2 + iVar3 + iVar4;
    }
    else {
      uVar1 = param_2 - 1 & 0xffff;
      uVar6 = param_3 - 1 & 0xffff;
      iVar5 = read_packed_pixel_value(param_1,uVar1,uVar6);
      uVar7 = param_3 + 1 & 0xffff;
      iVar2 = read_packed_pixel_value(param_1,uVar1,uVar7);
      uVar1 = param_2 + 1 & 0xffff;
      iVar3 = read_packed_pixel_value(param_1,uVar1,uVar6);
      iVar4 = read_packed_pixel_value(param_1,uVar1,uVar7);
      iVar4 = iVar5 + iVar2 + iVar3 + iVar4;
    }
    uVar6 = iVar4 >> 2 & 0xffff;
    goto LAB_1052a734;
  case 1:
    if ((param_6 == '\0') || (param_5 != 1)) {
      uVar9 = 0;
      if (param_5 == 0) {
        return;
      }
      uVar6 = param_3 - 1 & 0xffff;
      uVar1 = param_3 + 1 & 0xffff;
      do {
        param_6 = param_6 == '\0';
        if ((bool)param_6) {
          iVar4 = read_packed_pixel_value(param_1,uStack_60,param_3 - 2 & 0xffff);
          iVar5 = read_packed_pixel_value(param_1,uStack_60,param_3 + 2 & 0xffff);
          uVar7 = iVar4 + iVar5 >> 1;
        }
        else {
          uVar7 = uStack_60 - 1 & 0xffff;
          iVar4 = read_packed_pixel_value(param_1,uVar7,uVar6);
          iVar5 = read_packed_pixel_value(param_1,uVar7,uVar1);
          uVar7 = uStack_60 + 1 & 0xffff;
          iVar2 = read_packed_pixel_value(param_1,uVar7,uVar6);
          iVar3 = read_packed_pixel_value(param_1,uVar7,uVar1);
          uVar7 = iVar4 + iVar5 + iVar2 + iVar3 >> 2;
        }
        write_nibble_to_packed_buffer(param_1,uStack_60,param_3,uVar7 & 0xffff);
        uStack_60 = uStack_60 + 1 & 0xffff;
        uVar9 = uVar9 + 1;
      } while (uVar9 < param_5);
      return;
    }
    iVar4 = read_packed_pixel_value(param_1,param_2 - 1 & 0xffff,param_3 + 1 & 0xffff);
    iVar5 = read_packed_pixel_value(param_1,param_2 + 1 & 0xffff,param_3 - 1 & 0xffff);
    uVar6 = iVar4 + iVar5 >> 1 & 0xffff;
    goto LAB_1052a734;
  case 2:
    if ((param_6 == '\0') || (param_5 != 1)) {
      uVar9 = 0;
      if (param_5 == 0) {
        return;
      }
      uVar6 = param_2 - 1 & 0xffff;
      uVar1 = param_2 + 1 & 0xffff;
      do {
        param_6 = param_6 == '\0';
        if ((bool)param_6) {
          iVar4 = read_packed_pixel_value(param_1,param_2 - 2 & 0xffff,uStack_5c);
          iVar5 = read_packed_pixel_value(param_1,param_2 + 2 & 0xffff,uStack_5c);
          uVar7 = iVar4 + iVar5 >> 1;
        }
        else {
          uVar8 = uStack_5c - 1 & 0xffff;
          iVar4 = read_packed_pixel_value(param_1,uVar6,uVar8);
          uVar7 = uStack_5c + 1 & 0xffff;
          iVar5 = read_packed_pixel_value(param_1,uVar6,uVar7);
          iVar2 = read_packed_pixel_value(param_1,uVar1,uVar8);
          iVar3 = read_packed_pixel_value(param_1,uVar1,uVar7);
          uVar7 = iVar4 + iVar5 + iVar2 + iVar3 >> 2;
        }
        write_nibble_to_packed_buffer(param_1,param_2,uStack_5c,uVar7 & 0xffff);
        uStack_5c = uStack_5c + 1 & 0xffff;
        uVar9 = uVar9 + 1;
      } while (uVar9 < param_5);
      return;
    }
    iVar4 = read_packed_pixel_value(param_1,param_2 - 1 & 0xffff,param_3 - 1 & 0xffff);
    iVar5 = read_packed_pixel_value(param_1,param_2 + 1 & 0xffff,param_3 + 1 & 0xffff);
    uVar6 = iVar4 + iVar5 >> 1 & 0xffff;
    goto LAB_1052a734;
  case 3:
    if ((param_6 == '\0') || (param_5 != 1)) {
      uVar9 = 0;
      if (param_5 == 0) {
        return;
      }
      uVar6 = param_3 - 1 & 0xffff;
      uVar1 = param_3 + 1 & 0xffff;
      do {
        if (param_6 == '\0') {
          iVar4 = read_packed_pixel_value(param_1,uStack_60,param_3 - 2 & 0xffff);
          iVar5 = read_packed_pixel_value(param_1,uStack_60,param_3 + 2 & 0xffff);
          uVar7 = iVar4 + iVar5 >> 1;
        }
        else {
          uVar7 = uStack_60 - 1 & 0xffff;
          iVar4 = read_packed_pixel_value(param_1,uVar7,uVar6);
          iVar5 = read_packed_pixel_value(param_1,uVar7,uVar1);
          uVar7 = uStack_60 + 1 & 0xffff;
          iVar2 = read_packed_pixel_value(param_1,uVar7,uVar6);
          iVar3 = read_packed_pixel_value(param_1,uVar7,uVar1);
          uVar7 = iVar4 + iVar5 + iVar2 + iVar3 >> 2;
        }
        write_nibble_to_packed_buffer(param_1,uStack_60,param_3,uVar7 & 0xffff);
        uVar9 = uVar9 + 1;
        uStack_60 = uStack_60 + 2 & 0xffff;
      } while (uVar9 < param_5);
      return;
    }
    uVar6 = param_2 + 1 & 0xffff;
    iVar4 = read_packed_pixel_value(param_1,uVar6,param_3 - 1 & 0xffff);
    iVar5 = read_packed_pixel_value(param_1,uVar6,param_3 + 1 & 0xffff);
    iVar4 = iVar4 + iVar5;
    break;
  case 4:
    if ((param_6 == '\0') || (param_5 != 1)) {
      uVar9 = 0;
      if (param_5 == 0) {
        return;
      }
      uVar6 = param_2 - 1 & 0xffff;
      uVar1 = param_2 + 1 & 0xffff;
      do {
        if (param_6 == '\0') {
          iVar4 = read_packed_pixel_value(param_1,param_2 - 2 & 0xffff,uStack_5c);
          iVar5 = read_packed_pixel_value(param_1,param_2 + 2 & 0xffff,uStack_5c);
          uVar7 = iVar4 + iVar5 >> 1;
        }
        else {
          uVar8 = uStack_5c - 1 & 0xffff;
          iVar4 = read_packed_pixel_value(param_1,uVar6,uVar8);
          uVar7 = uStack_5c + 1 & 0xffff;
          iVar5 = read_packed_pixel_value(param_1,uVar6,uVar7);
          iVar2 = read_packed_pixel_value(param_1,uVar1,uVar8);
          iVar3 = read_packed_pixel_value(param_1,uVar1,uVar7);
          uVar7 = iVar4 + iVar5 + iVar2 + iVar3 >> 2;
        }
        write_nibble_to_packed_buffer(param_1,param_2,uStack_5c,uVar7 & 0xffff);
        uStack_5c = uStack_5c + 2 & 0xffff;
        uVar9 = uVar9 + 1;
      } while (uVar9 < param_5);
      return;
    }
    uVar6 = param_2 - 1 & 0xffff;
    iVar4 = read_packed_pixel_value(param_1,uVar6,param_3 - 1 & 0xffff);
    iVar5 = read_packed_pixel_value(param_1,uVar6,param_3 + 1 & 0xffff);
    iVar4 = iVar4 + iVar5;
    break;
  case 5:
    if (param_6 == '\0') {
      iVar4 = read_packed_pixel_value(param_1,param_2 - 2 & 0xffff,param_3);
      iVar5 = read_packed_pixel_value(param_1,param_2 + 4 & 0xffff,param_3);
      uVar6 = (iVar4 * 2 + iVar5) / 3 & 0xffff;
      goto LAB_1052a734;
    }
    uVar6 = param_3 - 1 & 0xffff;
    iVar4 = read_packed_pixel_value(param_1,param_2 - 1 & 0xffff,uVar6);
    iVar5 = read_packed_pixel_value(param_1,param_2 + 1 & 0xffff,uVar6);
    iVar4 = iVar4 + iVar5;
    break;
  case 6:
    if (param_6 == '\0') {
      iVar4 = read_packed_pixel_value(param_1,param_2 - 4 & 0xffff,param_3);
      iVar5 = read_packed_pixel_value(param_1,param_2 + 2 & 0xffff,param_3);
      uVar6 = (iVar4 + iVar5 * 2) / 3 & 0xffff;
      goto LAB_1052a734;
    }
    uVar6 = param_3 + 1 & 0xffff;
    iVar4 = read_packed_pixel_value(param_1,param_2 - 1 & 0xffff,uVar6);
    iVar5 = read_packed_pixel_value(param_1,param_2 + 1 & 0xffff,uVar6);
    iVar4 = iVar4 + iVar5;
    break;
  default:
    return;
  }
  uVar6 = iVar4 >> 1 & 0xffff;
LAB_1052a734:
  write_nibble_to_packed_buffer(param_1,param_2,param_3,uVar6);
  return;
}

/* @k10d build_key_event_queue @ 0x1052a7a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1052aa6a) overlaps instruction at (ram,0x1052aa68)
    */

bool build_key_event_queue(int param_1,int *param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint32_t *puVar4;
  int *piVar5;
  int iVar6;
  uint8_t *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint32_t uVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  int iStack_f8;
  int iStack_f0;
  int iStack_d4;
  int iStack_d0;
  int iStack_c4;
  int aiStack_c0 [46];
  
  iVar2 = 0x16;
  iVar10 = 0;
  do {
    puVar4 = (uint32_t *)(param_1 + 0x2a0 + iVar10);
    *puVar4 = 0xffff;
    puVar4[1] = 0;
    puVar4 = (uint32_t *)(param_1 + 0x2a0 + iVar10 + 8);
    *puVar4 = 0xffff;
    puVar4[1] = 0;
    iVar2 = iVar2 + -1;
    iVar10 = iVar10 + 0x10;
  } while (-1 < iVar2);
  iVar2 = 0;
  iStack_d0 = 0x21;
  iStack_d4 = 200;
  do {
    if ((((iVar2 != 0xd) && (iVar2 != 0xe)) && (iVar2 != 0xf)) && (iVar2 != 0x10)) {
      iVar10 = (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,iVar2)
      ;
      if (iVar10 != 0) {
        *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = iVar2;
        *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
        *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
      }
      iVar10 = (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,iVar2)
      ;
      if (iVar10 != 0) {
        *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = iStack_d4;
        *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
        *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
      }
    }
    iVar2 = iVar2 + 1;
    iStack_d4 = iStack_d4 + 1;
    iVar10 = iStack_d0 + -1;
    bVar1 = 0 < iStack_d0;
    iStack_d0 = iVar10;
  } while (bVar1 && iVar10 != 0);
  iVar2 = (((vtbl_entry*)(*param_2))[10].fn)((int)((vtbl_entry*)(*param_2))[10].adj + (int)param_2);
  if (iVar2 != 0xffff) {
    *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = iVar2;
    *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
    *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
  }
  iVar2 = (((vtbl_entry*)(*param_2))[11].fn)((int)((vtbl_entry*)(*param_2))[11].adj + (int)param_2);
  if (iVar2 != 0xffff) {
    iVar10 = param_1 + 0x2a0;
    *(int *)(*(int *)(param_1 + 0x410) * 8 + iVar10) = iVar2 + 200;
    *(uint32_t *)(*(int *)(param_1 + 0x410) * 8 + iVar10 + 4) = 1;
    *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
    iVar2 = (((vtbl_entry*)(*param_2))[10].fn)((int)((vtbl_entry*)(*param_2))[10].adj + (int)param_2);
    if (iVar2 != 0xffff) {
      *(int *)(*(int *)(param_1 + 0x410) * 8 + iVar10) = iVar2;
      *(uint32_t *)(*(int *)(param_1 + 0x410) * 8 + iVar10 + 4) = 1;
      *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
    }
  }
  iVar2 = 0x22;
  iStack_f0 = 3;
  do {
    iVar10 = (((vtbl_entry*)(*param_2))[6].fn)((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,iVar2);
    if (iVar10 != 0) {
      *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = iVar2;
      iVar10 = *(int *)(param_1 + 0x410);
      uVar11 = (((vtbl_entry*)(*param_2))[7].fn)((int)((vtbl_entry*)(*param_2))[7].adj + (int)param_2,iVar2)
      ;
      *(uint32_t *)(param_1 + 0x2a0 + iVar10 * 8 + 4) = uVar11;
      *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
    }
    iVar13 = iVar2 + 1;
    iVar10 = (((vtbl_entry*)(*param_2))[6].fn)((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,iVar13);
    if (iVar10 != 0) {
      *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = iVar13;
      iVar10 = *(int *)(param_1 + 0x410);
      uVar11 = (((vtbl_entry*)(*param_2))[7].fn)
                         ((int)((vtbl_entry*)(*param_2))[7].adj + (int)param_2,iVar13);
      *(uint32_t *)(param_1 + 0x2a0 + iVar10 * 8 + 4) = uVar11;
      *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
    }
    iVar13 = iVar2 + 2;
    iVar10 = (((vtbl_entry*)(*param_2))[6].fn)((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,iVar13);
    if (iVar10 != 0) {
      *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = iVar13;
      iVar10 = *(int *)(param_1 + 0x410);
      uVar11 = (((vtbl_entry*)(*param_2))[7].fn)
                         ((int)((vtbl_entry*)(*param_2))[7].adj + (int)param_2,iVar13);
      *(uint32_t *)(param_1 + 0x2a0 + iVar10 * 8 + 4) = uVar11;
      *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
    }
    iVar2 = iVar2 + 3;
    iStack_f0 = iStack_f0 + -1;
  } while (-1 < iStack_f0);
  if (*(int *)(param_1 + 4) != 0xffff) {
    iVar2 = 0;
    do {
      piVar5 = (int *)(param_1 + 0x2a0);
      if (*piVar5 != 0xffff) {
        iVar10 = 0;
        do {
          iVar6 = 0;
          iVar8 = 0;
          iVar12 = -1;
          iVar13 = 3;
          do {
            iVar9 = param_1 + 4 + iVar2;
            iVar3 = iVar9 + 0x14;
            if ((*(char *)(iVar3 + iVar6) == '\0') &&
               (*(int *)(param_1 + 0x2a0 + iVar10) == *(int *)(iVar9 + 8 + iVar8))) {
              *(uint8_t *)(iVar3 + iVar6) = 1;
            }
            else if ((*(char *)(iVar3 + iVar6) == '\0') ||
                    (*(int *)(param_1 + 0x2a0 + iVar10) != *(int *)(iVar9 + 8 + iVar8) + 200)) {
              if (*(int *)(iVar9 + 8 + iVar8) == 0xffff) {
                *(uint8_t *)(iVar3 + iVar6) = *(uint8_t *)(iVar3 + iVar12);
              }
            }
            else {
              *(uint8_t *)(iVar3 + iVar6) = 0;
            }
            iVar6 = iVar6 + 1;
            iVar12 = iVar12 + 1;
            iVar3 = iVar13 + -1;
            bVar1 = 0 < iVar13;
            iVar8 = iVar8 + 4;
            iVar13 = iVar3;
          } while (bVar1 && iVar3 != 0);
          iVar10 = iVar10 + 8;
        } while (*(int *)(param_1 + 0x2a0 + iVar10) != 0xffff);
      }
      iVar10 = param_1 + 4;
      if (((*(char *)(iVar10 + iVar2 + 4) == '\0') &&
          (piVar14 = (int *)(iVar10 + iVar2), *(char *)(piVar14 + 5) != '\0')) &&
         ((*(char *)((int)piVar14 + 0x15) != '\0' && (*(char *)((int)piVar14 + 0x16) != '\0')))) {
        piVar5[*(int *)(param_1 + 0x410) * 2] = *piVar14;
        piVar5[*(int *)(param_1 + 0x410) * 2 + 1] = 1;
        *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
        *(uint8_t *)(piVar14 + 1) = 1;
      }
      else {
        piVar14 = (int *)(iVar2 + iVar10);
        if ((*(char *)(piVar14 + 1) != '\0') &&
           (((*(char *)(piVar14 + 5) == '\0' || (*(char *)((int)piVar14 + 0x15) == '\0')) ||
            (*(char *)((int)piVar14 + 0x16) == '\0')))) {
          piVar5[*(int *)(param_1 + 0x410) * 2] = *piVar14 + 200;
          piVar5[*(int *)(param_1 + 0x410) * 2 + 1] = 1;
          *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
          *(uint8_t *)(piVar14 + 1) = 0;
        }
      }
      iVar2 = iVar2 + 0x18;
    } while (*(int *)(iVar10 + iVar2) != 0xffff);
  }
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x16c)) {
    iVar10 = 0;
    do {
      iVar13 = 0;
      if (0 < *(int *)(param_1 + 0x410)) {
        iVar6 = 0;
        do {
          if (*(int *)(param_1 + 0x170 + iVar10) == *(int *)(param_1 + 0x2a0 + iVar6)) {
            iVar13 = param_1 + 0x170 + iVar10;
            *(int *)(iVar13 + 8) = *(int *)(iVar13 + 4) + 0x200;
            break;
          }
          iVar13 = iVar13 + 1;
          iVar6 = iVar6 + 8;
        } while (iVar13 < *(int *)(param_1 + 0x410));
      }
      iVar2 = iVar2 + 1;
      iVar10 = iVar10 + 0xc;
    } while (iVar2 < *(int *)(param_1 + 0x16c));
  }
  iVar13 = 0;
  iVar2 = 0x16;
  iVar10 = 0;
  do {
    *(uint32_t *)((int)aiStack_c0 + iVar10) = 0;
    *(uint32_t *)((int)aiStack_c0 + iVar10 + 4) = 0;
    iVar10 = iVar10 + 8;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  iStack_f8 = 0;
  iStack_c4 = 10;
  iVar2 = 0;
  do {
    iVar10 = (((vtbl_entry*)(*param_2))[2].fn)
                       ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,iStack_f8);
    if (iVar10 != 0) {
      iVar13 = iVar13 + 1;
      *(int *)((int)aiStack_c0 + iVar2) = iStack_f8;
      iVar2 = iVar2 + 4;
    }
    iVar10 = (((vtbl_entry*)(*param_2))[2].fn)
                       ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,iStack_f8 + 1);
    if (iVar10 != 0) {
      iVar13 = iVar13 + 1;
      *(int *)((int)aiStack_c0 + iVar2) = iStack_f8 + 1;
      iVar2 = iVar2 + 4;
    }
    iVar10 = (((vtbl_entry*)(*param_2))[2].fn)
                       ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,iStack_f8 + 2);
    if (iVar10 != 0) {
      iVar13 = iVar13 + 1;
      *(int *)((int)aiStack_c0 + iVar2) = iStack_f8 + 2;
      iVar2 = iVar2 + 4;
    }
    iStack_f8 = iStack_f8 + 3;
    iStack_c4 = iStack_c4 + -1;
  } while (-1 < iStack_c4);
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x16c)) {
    iVar10 = 0;
    while( true ) {
      if (0 < iVar13) {
        iVar6 = iVar13 + -3;
        iVar8 = 0;
        if (2 < iVar6) {
          do {
            piVar5 = (int *)(param_1 + 0x170 + iVar10);
            if ((*piVar5 == *(int *)((int)aiStack_c0 + iVar8)) &&
               (iVar12 = piVar5[2], iVar3 = iVar12 + -0x80, piVar5[2] = iVar3,
               iVar12 < 0x80 || iVar3 == 0)) {
              *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = *piVar5;
              *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
              piVar5[2] = piVar5[1];
              *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
            }
            if ((*piVar5 == *(int *)((int)aiStack_c0 + iVar8 + 4)) &&
               (iVar12 = piVar5[2], iVar3 = iVar12 + -0x80, piVar5[2] = iVar3,
               iVar12 < 0x80 || iVar3 == 0)) {
              *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = *piVar5;
              *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
              piVar5[2] = piVar5[1];
              *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
            }
            if ((*piVar5 == *(int *)((int)aiStack_c0 + iVar8 + 8)) &&
               (iVar12 = piVar5[2], iVar3 = iVar12 + -0x80, piVar5[2] = iVar3,
               iVar12 < 0x80 || iVar3 == 0)) {
              *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = *piVar5;
              *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
              piVar5[2] = piVar5[1];
              *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
            }
            iVar6 = iVar6 + -3;
            iVar8 = iVar8 + 0xc;
          } while (-1 < iVar6);
        }
        iVar6 = iVar6 + 2;
        if (-1 < iVar6) {
          puVar7 = ((uint8_t *)aiStack_c0 + 0xb8) + iVar8;
          do {
            piVar5 = (int *)(param_1 + 0x170 + iVar10);
            if ((*piVar5 == *(int *)(puVar7 + -0xb8)) &&
               (iVar8 = piVar5[2], iVar12 = iVar8 + -0x80, piVar5[2] = iVar12,
               iVar8 < 0x80 || iVar12 == 0)) {
              *(int *)(*(int *)(param_1 + 0x410) * 8 + param_1 + 0x2a0) = *piVar5;
              *(uint32_t *)(param_1 + 0x2a0 + *(int *)(param_1 + 0x410) * 8 + 4) = 1;
              piVar5[2] = piVar5[1];
              *(int *)(param_1 + 0x410) = *(int *)(param_1 + 0x410) + 1;
            }
            iVar6 = iVar6 + -1;
            puVar7 = puVar7 + 4;
          } while (-1 < iVar6);
        }
      }
      iVar2 = iVar2 + 1;
      if (*(int *)(param_1 + 0x16c) <= iVar2) break;
      iVar10 = iVar10 + 0xc;
    }
  }
  return 0 < *(int *)(param_1 + 0x410);
}

/* @k10d call_helper_and_notify_result @ 0x10529ae0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with all parameters, then notifies a global object of the result based
 *   on a flag.
 * summary:
 *   Invokes compute_conditional_offset with the seven input parameters and stores the
 *   return value. Retrieves a pointer from get_or_create_singleton_object_1050b118. If
 *   param_7 is zero, calls forward_params_via_offset with the pointer, result, and 0;
 *   otherwise calls forward_params_via_offset_0x28 with the pointer, result, 0, and 3. The
 *   specific subsystem is not identifiable from the provided callees.
 * @end */

uint call_helper_and_notify_result(void *param_1,int param_2,int param_3,uint32_t param_4,uint8_t param_5,
                 char param_6,byte param_7)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = compute_conditional_offset(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  if (param_7 == 0) {
    uVar2 = get_or_create_singleton_object_1050b118();
    return forward_params_via_offset(uVar2,iVar1,0);
  }
  else {
    uVar2 = get_or_create_singleton_object_1050b118();
    return forward_params_via_offset_0x28(uVar2,iVar1,0,3);
  }
}

/* @k10d check_four_pixel_flags @ 0x1052a06c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if four 16-bit values at computed offsets all have bits 13-15 set.
 * summary:
 *   The function takes a pointer to a structure and checks four 32-bit fields at offsets
 *   0x40-0x4c. If all are less than 0x2b01, it uses them as indices into four arrays
 *   pointed to by fields at 0x30-0x3c. It then checks if the upper three bits (0xe000) of
 *   the 16-bit value at each computed index are set. Returns 1 if all four checks pass, 0
 *   otherwise. No callees are present.
 * @end */

uint32_t check_four_pixel_flags(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((((*(uint *)(param_1 + 0x40) < 0x2b01) && (*(uint *)(param_1 + 0x44) < 0x2b01)) &&
      (*(uint *)(param_1 + 0x48) < 0x2b01)) && (*(uint *)(param_1 + 0x4c) < 0x2b01)) {
    if ((((*(ushort *)(*(int *)(param_1 + 0x30) + (*(uint *)(param_1 + 0x40) & 0xfffffffe) + -2) &
          0xe000) == 0xe000) &&
        ((*(ushort *)(*(int *)(param_1 + 0x34) + (*(uint *)(param_1 + 0x44) & 0xfffffffe) + -2) &
         0xe000) == 0xe000)) &&
       (((*(ushort *)(*(int *)(param_1 + 0x38) + (*(uint *)(param_1 + 0x48) & 0xfffffffe) + -2) &
         0xe000) == 0xe000 &&
        ((*(ushort *)(*(int *)(param_1 + 0x3c) + (*(uint *)(param_1 + 0x4c) & 0xfffffffe) + -2) &
         0xe000) == 0xe000)))) {
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d clamp_and_store_two_fields @ 0x10529e64
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Clamps param_2 to a maximum of 300 and stores it and param_3 into two fields of the
 *   object pointed to by param_1.
 * summary:
 *   The function calls get_sysparam_store_instance and get_sysparam_store_byte with a
 *   constant 0x1c, likely to check a condition or acquire a resource. If the result is zero
 *   and param_2 exceeds 300, it clamps param_2 to 300. It then writes the clamped value as
 *   a short to offset 0x14 of the object in param_1 and writes param_3 as a 32-bit value to
 *   offset 0x18. The caller is a virtual method slot 3 of a class, suggesting this is an
 *   object configuration or state update routine.
 * @end */

void clamp_and_store_two_fields(void *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x1c));
  if ((iVar2 == 0) && (300 < param_2)) {
    param_2 = 300;
  }
  *(short *)((int)param_1 + 0x14) = (short)param_2;
  *(uint32_t *)((int)param_1 + 0x18) = param_3;
  return;
}

/* @k10d clear_pair_array @ 0x1052b2f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes an array of 8-byte pairs pointed to by a struct field and resets its count to
 *   zero.
 * summary:
 *   Reads a count from offset 0x224 of the object in param_1. If the count is positive, it
 *   iterates over the array starting at offset 0x228, writing 0xffff to the first word and
 *   0x0 to the second word of each 8-byte entry. Finally, it sets the count field at 0x224
 *   to 0 and returns 1. No callees are invoked.
 * @end */

uint32_t clear_pair_array(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t *puVar3;
  
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x224)) {
    iVar1 = 0;
    do {
      puVar3 = (uint32_t *)(param_1 + 0x228 + iVar1);
      *puVar3 = 0xffff;
      puVar3[1] = 0;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 8;
    } while (iVar2 < *(int *)(param_1 + 0x224));
  }
  *(uint32_t *)(param_1 + 0x224) = 0;
  return 1;
}

/* @k10d cls_105f9a64_delete @ 0x10529d1e
 * name: verified (structural evidence: stores vtable 0x105f9a64 to *this; heap_free(this) under (param_2 & 1))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9a64 (vtable 0x105f9a64): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9a64 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f9a64_delete(cls_105f9a64 *param_1,uint param_2)

{
  if (param_1 != (cls_105f9a64 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105f9a64/*ROM*/);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105f9a64_new @ 0x10529c84
 * name: verified (structural evidence: heap_alloc(0x60) when NULL; stores vtable 0x105f9a64; returns param_1)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9a64 (vtable 0x105f9a64, 0x60 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x60) when NULL; stores vtable 0x105f9a64; returns param_1
 * @end */

uint32_t * cls_105f9a64_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x60), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105f9a64/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    *(uint16_t *)(param_1 + 5) = 0;
    *(uint16_t *)((int)param_1 + 0x16) = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    *(uint8_t *)(param_1 + 8) = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
  }
  return param_1;
}

/* @k10d cls_105f9ab0_new @ 0x1052b334
 * name: verified (structural evidence: heap_alloc(0x418) when NULL; stores vtable 0x105f9ab0; returns param_1)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9ab0 (vtable 0x105f9ab0, 0x418 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x418) when NULL; stores vtable 0x105f9ab0; returns param_1
 * @end */

void cls_105f9ab0_new(cls_105f9ab0 *self)

{
  int idx;
  uint32_t *entry;
  int byte_stride;
  int word_stride;

  if ((self != (cls_105f9ab0 *)0x0) ||
     (self = (cls_105f9ab0 *)heap_alloc((void *)0x418), self != (cls_105f9ab0 *)0x0)) {
    self->field_0x414 = (uintptr_t)(&DAT_105f9ab0/*ROM*/);
    self->field_0x0 = 0;
    self->field_0x16c = 0;
    self->field_0x224 = 0;
    self->field_0x410 = 0;

    /* 15-iteration init of 0x18-byte entries starting at offset 0x4 */
    idx = 0;
    byte_stride = 0;
    word_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x4 + byte_stride);
      *(uint8_t *)(entry + 1) = 0;
      *entry = 0xffff;
      *(uint8_t *)((int)entry + idx + 0x14) = 0;
      *(uint32_t *)((int)entry + word_stride + 8) = 0xffff;
      *(uint8_t *)((int)entry + idx + 0x14) = 0;
      *(uint32_t *)((int)entry + word_stride + 8) = 0xffff;
      *(uint8_t *)((int)entry + idx + 0x14) = 0;
      *(uint32_t *)((int)entry + word_stride + 8) = 0xffff;
      idx = idx + 1;
      byte_stride = byte_stride + 0x18;
      word_stride = word_stride + 4;
    } while (idx < 0xf);

    /* 3-iteration init of 5x 12-byte records at offsets 0x170..0x1a0 */
    idx = 2;
    byte_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x170 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x17c + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x188 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x194 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x1a0 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      idx = idx + -1;
      byte_stride = byte_stride + 0x3c;
    } while (-1 < idx);

    /* 3-iteration init of 5x 8-byte records at offsets 0x228..0x248 */
    idx = 2;
    byte_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x228 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x230 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x238 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x240 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x248 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      idx = idx + -1;
      byte_stride = byte_stride + 0x28;
    } while (-1 < idx);

    /* 23-iteration init of 2x 8-byte records at offsets 0x2a0, 0x2a8 */
    idx = 0x16;
    byte_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x2a0 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x2a8 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      idx = idx + -1;
      byte_stride = byte_stride + 0x10;
    } while (-1 < idx);
  }
  return;
}

/* @k10d cls_105f9ac8_delete @ 0x1052b4ee
 * name: verified (structural evidence: stores vtable 0x105f9ac8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9ac8 (vtable 0x105f9ac8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9ac8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f9ac8_delete(cls_105f9ac8 *param_1,uint param_2)

{
  if (param_1 != (cls_105f9ac8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105f9ac8/*ROM*/);
    osd_base_delete((OsdBase *)&param_1->base_105b40c4,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105f9ac8_new @ 0x1052b4ba
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105f9ac8; returns param_1)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9ac8 (vtable 0x105f9ac8, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105f9ac8; returns param_1
 * @end */

cls_105b40c4 * cls_105f9ac8_new(cls_105f9ac8 *param_1)

{
  if ((param_1 != (cls_105f9ac8 *)0x0) ||
     (param_1 = (cls_105f9ac8 *)heap_alloc((void *)4), param_1 != (cls_105f9ac8 *)0x0)) {
    osd_base_new((OsdBase *)param_1);
    ((cls_105b40c4 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105f9ac8/*ROM*/);
  }
  return (cls_105b40c4 *)param_1;
}

/* @k10d compute_and_dispatch_metering_zone @ 0x10529664
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Computes a metering zone index from weighted sensor coordinates and dispatches a zone
 *   update via accumulate_four_counters.
 * summary:
 *   Calculates a weighted sum of param_2, the midpoint of param_3/param_4, and param_5
 *   using coefficients in DAT_105f9760-105f9780 to derive a zone index (iVar4). It reads a
 *   byte from a table pointed to by param_1+0x3118 using scaled coordinates and calls
 *   accumulate_four_counters with a calculated offset, width 0x36, and the zone index. The
 *   function returns a clamped value (max 0x10) derived from param_1+4 or a constant 8,
 *   likely representing a metering mode or zone count.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint compute_and_dispatch_metering_zone(int param_1,int param_2,int param_3,int param_4,int param_5,short param_6,
                 short param_7)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar5 = (param_3 + param_4) / 2;
  iVar1 = _DAT_105f9760/*ROM*/ * param_2 + _DAT_105f9764/*ROM*/ * iVar5 + _DAT_105f9768/*ROM*/ * param_5;
  iVar1 = ((uint)(iVar1 >> 0xb) >> 0x14) + iVar1;
  iVar4 = iVar1 >> 0xc;
  iVar2 = _DAT_105f976c/*ROM*/ * param_2 + _DAT_105f9770/*ROM*/ * iVar5 + _DAT_105f9774/*ROM*/ * param_5;
  iVar5 = _DAT_105f9778/*ROM*/ * param_2 + _DAT_105f977c/*ROM*/ * iVar5 + _DAT_105f9780/*ROM*/ * param_5;
  if (*(char *)(param_1 + 0x3114) == '\0') {
    uVar3 = ((int)*(short *)(DAT_105f97a8/*ROM*/ + (iVar1 >> 0x10) * 2) >> 8) + *(int *)(param_1 + 4);
  }
  else {
    uVar3 = 8;
  }
  uVar3 = uVar3 & 0xffff;
  if (0xf < uVar3) {
    uVar3 = 0x10;
  }
  if (0 < iVar4) {
    iVar1 = (((int)(((uint)(iVar2 >> 0xb) >> 0x14) + iVar2) >> 0xc) * 0x36) / iVar4;
    iVar4 = (((int)(((uint)(iVar5 >> 0xb) >> 0x14) + iVar5) >> 0xc) * 0x36) / iVar4;
    uVar6 = (uint)*(byte *)(*(int *)(param_1 + 0x3118) + iVar1 + 0x80 + (iVar4 + 0x80) * 0x100);
    if (0xf < uVar6) {
      uVar6 = 0;
    }
    accumulate_four_counters(param_1 + 0x1054 + uVar6 * 0x20c,uVar3,0x36,iVar1,iVar4,param_6 + param_7);
  }
  return uVar3;
}

/* @k10d compute_centered_range_bounds @ 0x10529a10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

void compute_centered_range_bounds(void *param_1,int param_2,int param_3,short *param_4,short *param_5)

{
  uint uVar1;
  
  uVar1 = ((uint)*(ushort *)(param_2 + 0x12) << 8) /
          (((uint)*(ushort *)(param_2 + 0x10) << 8) / (uint)*(ushort *)(param_3 + 0x10)) & 0xfffe;
  *param_5 = (short)uVar1;
  uVar1 = (int)(*(ushort *)(param_3 + 0x12) - uVar1) / 2;
  *param_4 = (short)uVar1;
  if ((uVar1 & 1) != 0) {
    *param_4 = *param_4 + 1;
    *param_5 = *param_5 + -2;
  }
  return;
}

/* @k10d compute_conditional_offset @ 0x10529b38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

int compute_conditional_offset(void *param_1,int param_2,int param_3,int param_4,byte param_5,char param_6,
                char param_7)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  cls_1059e05c cStack_c;
  
  iVar3 = media_root_mgr_get_instance();
  iVar5 = **(int **)(iVar3 + 8);
  iVar4 = (((vtbl_entry*)(iVar5))[6].fn)((int)*(int **)(iVar3 + 8) + (int)((vtbl_entry*)(iVar5))[6].adj,0);
  iVar3 = media_root_mgr_get_instance();
  iVar5 = **(int **)(iVar3 + 8);
  iVar3 = (((vtbl_entry*)(iVar5))[6].fn)((int)*(int **)(iVar3 + 8) + (int)((vtbl_entry*)(iVar5))[6].adj,1);
  iVar5 = media_root_mgr_get_instance();
  iVar6 = **(int **)(iVar5 + 8);
  iVar6 = (((vtbl_entry*)(iVar6))[6].fn)((int)*(int **)(iVar5 + 8) + (int)((vtbl_entry*)(iVar6))[6].adj,2);
  iVar5 = media_root_mgr_get_instance();
  iVar7 = **(int **)(iVar5 + 8);
  iVar5 = (((vtbl_entry*)(iVar7))[6].fn)((int)*(int **)(iVar5 + 8) + (int)((vtbl_entry*)(iVar7))[6].adj,3);
  cls_1059e05c_new(&cStack_c);
  lookup_table_entry(&cStack_c,param_4,(uint)param_5);
  iVar7 = lookup_table_value_minus_offset(&cStack_c,param_4,(uint)param_5);
  if (param_6 == '\0') {
    iVar3 = iVar4;
  }
  iVar3 = iVar7 + iVar3 + 0x2000;
  if (param_3 == 0) {
    iVar5 = iVar6 + 0xfc8400;
  }
  else {
    iVar5 = iVar5 + 0xfd4500;
  }
  if (param_7 != '\0') {
    iVar5 = 0;
  }
  bVar1 = false;
  bVar2 = false;
  if (param_2 == 0) goto LAB_10529c68;
  if (param_2 == 1) {
LAB_10529c60:
    bVar2 = true;
    bVar1 = !bVar1;
  }
  else {
    if (param_2 == 2) {
      bVar1 = true;
      goto LAB_10529c60;
    }
    bVar1 = true;
  }
  if (bVar1) {
    iVar3 = 0;
  }
LAB_10529c68:
  if (bVar2) {
    iVar3 = iVar3 + iVar5;
  }
  virtual_destructor_free_104266ce((void*)(&cStack_c),2);
  return iVar3;
}

/* @k10d copy_eight_words_and_set_flag @ 0x10529fb8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Copies eight 32-bit words from a pointer stored at offset 0x2c into offsets 0x40-0x5c,
 *   then calls a helper and sets a flag at 0x20 if it returns non-zero.
 * summary:
 *   The function reads a pointer from param_1+0x2c and copies the eight words it points to
 *   into a contiguous block at param_1+0x40 through param_1+0x5c. It then calls
 *   check_four_pixel_flags with param_1 as an argument. If that call returns a non-zero
 *   value, the byte at param_1+0x20 is set to 1. The specific camera subsystem is not
 *   identifiable from the code alone.
 * @end */

void copy_eight_words_and_set_flag(void *param_1)

{
  int iVar1;
  uint32_t *puVar2;
  
  puVar2 = *(uint32_t **)((int)param_1 + 0x2c);
  *(uint32_t *)((int)param_1 + 0x40) = *puVar2;
  *(uint32_t *)((int)param_1 + 0x50) = puVar2[1];
  *(uint32_t *)((int)param_1 + 0x44) = puVar2[2];
  *(uint32_t *)((int)param_1 + 0x54) = puVar2[3];
  *(uint32_t *)((int)param_1 + 0x48) = puVar2[4];
  *(uint32_t *)((int)param_1 + 0x58) = puVar2[5];
  *(uint32_t *)((int)param_1 + 0x4c) = puVar2[6];
  *(uint32_t *)((int)param_1 + 0x5c) = puVar2[7];
  iVar1 = check_four_pixel_flags((int)param_1);
  if (iVar1 != 0) {
    *(uint8_t *)((int)param_1 + 0x20) = 1;
  }
  return;
}

/* @k10d copy_struct_fields_to_buffer_1052a012 @ 0x1052a012
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Copies eight 32-bit fields from a source struct to a destination buffer and sets a flag
 *   based on a callee's return value.
 * summary:
 *   The function reads a pointer from offset 0x2c of the input structure and writes eight
 *   consecutive 32-bit values from offsets 0x40-0x5c of the input to that destination. It
 *   then calls check_four_pixel_flags with the input structure; if the callee returns non-
 *   zero, it sets the byte at offset 0x20 of the input to 1. The specific camera subsystem
 *   or data type is not determinable from the pseudocode alone.
 * @end */

void copy_struct_fields_to_buffer_1052a012(int param_1)

{
  int iVar1;
  uint32_t *puVar2;
  
  puVar2 = *(uint32_t **)(param_1 + 0x2c);
  *puVar2 = *(uint32_t *)(param_1 + 0x40);
  puVar2[1] = *(uint32_t *)(param_1 + 0x50);
  puVar2[2] = *(uint32_t *)(param_1 + 0x44);
  puVar2[3] = *(uint32_t *)(param_1 + 0x54);
  puVar2[4] = *(uint32_t *)(param_1 + 0x48);
  puVar2[5] = *(uint32_t *)(param_1 + 0x58);
  puVar2[6] = *(uint32_t *)(param_1 + 0x4c);
  puVar2[7] = *(uint32_t *)(param_1 + 0x5c);
  iVar1 = check_four_pixel_flags(param_1);
  if (iVar1 != 0) {
    *(uint8_t *)(param_1 + 0x20) = 1;
  }
  return;
}

/* @k10d empty_stub_10529e54 @ 0x10529e54
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 285_event_queue_manager (address-natural: after initialize_object_buffer_pointers 0x10529d58)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10529e54(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d evaluate_weighted_threshold @ 0x105298a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Computes a weighted sum of 16 virtual object values and compares it against a
 *   threshold.
 * summary:
 *   Iterates over 16 objects at a fixed stride, calling virtual slot 2 on each to retrieve
 *   a 16-bit value. It sums these values, then computes a weighted average using 16-bit
 *   weights from param_2. Finally, it compares the result against param_3 to return a
 *   boolean-like flag (0 or 1). The specific camera subsystem is not identifiable from the
 *   code alone.
 * @end */

uint32_t evaluate_weighted_threshold(int param_1,void *param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint32_t uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint local_48 [16];
  
  uVar6 = 0;
  uVar5 = 0;
  do {
    iVar2 = param_1 + 0x1054 + uVar5 * 0x20c;
    iVar7 = *(int *)(iVar2 + 0x208);
    uVar3 = (((vtbl_entry*)(iVar7))[3].fn)(iVar2 + ((vtbl_entry*)(iVar7))[3].adj,param_2,param_3);
    local_48[uVar5] = uVar3 & 0xffff;
    uVar6 = (uVar3 & 0xffff) + uVar6;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0x10);
  if (uVar6 == 0) {
    uVar4 = 0;
  }
  else {
    uVar5 = 0;
    iVar2 = 0;
    uVar3 = 0;
    do {
      uVar1 = (local_48[uVar3] << 8) / uVar6 & 0xffff;
      local_48[uVar3] = uVar1;
      if (uVar1 <= uVar5) {
        uVar1 = uVar5;
      }
      uVar5 = uVar1;
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x10);
    uVar6 = 0;
    do {
      iVar2 = (int)*(short *)(uVar6 * 2 + (int)param_2) * local_48[uVar6] + iVar2;
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 < 0x10);
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    uVar4 = 1;
    if (iVar2 / (int)uVar5 <= param_3) {
      uVar4 = 0;
    }
  }
  return uVar4;
}

/* @k10d free_object_if_flag_set_1052b496 @ 0x1052b496
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Stores a vtable pointer at offset 0x414 and frees the object if the low bit of param_2
 *   is set.
 * summary:
 *   This is virtual slot 1 of cls_105f9ab0. It writes the class vtable address (0x105f9ab0)
 *   into the object at offset 0x414, then calls heap_free on the object pointer if param_2
 *   has bit 0 set. This matches the C++ operator delete pattern: restore the vtable, then
 *   free the heap block if the flag indicates the object was heap-allocated.
 * @end */

void free_object_if_flag_set_1052b496(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 0x414) = &DAT_105f9ab0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d get_or_init_sram_object_1052b524 @ 0x1052b524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_init_sram_object_1052b524(void)

{
  if (iRam8005a814 == 0) {
    iRam8005a814 = 1;
    cls_105f9bb0_new((void *)0x8005a804/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80013618/*SDRAM*/);
  }
  return 0x8005a804/*SDRAM*/;
}

/* @k10d get_ui_root_object @ 0x1052a742
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a UI root object, initializing it on first call if the global flag
 *   is unset.
 * summary:
 *   Checks the global flag at 0x8005a800. If zero, sets it to 1, calls cls_105f9ab0_new to
 *   construct an object at 0x8005a3e8, and calls prepend_to_singly_linked_list with a
 *   parameter. Returns the pointer 0x8005a3e8. The caller ui_post_input suggests this
 *   object is the UI root or context used for posting input messages.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_ui_root_object(void)
{
  /* Lazy singleton: first caller constructs the UI root object and links it. */
  if (_DAT_8005a800/*SDRAM*/ == 0) {
    _DAT_8005a800/*SDRAM*/ = 1;
    cls_105f9ab0_new((cls_105f9ab0 *)0x8005a3e8/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x800135e4/*SDRAM*/);
  }
  return 0x8005a3e8/*SDRAM*/;
}

/* @k10d initialize_object_buffer_pointers @ 0x10529d58
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Populates an object with pointers to a shared buffer and conditionally initializes sub-
 *   components based on status checks.
 * summary:
 *   The function retrieves a context via nv_settings_subsystem_get_instance and allocates or queries a
 *   buffer using nv_settings_mgr_get_module. It writes a base pointer and four offsets (0x40,
 *   0x2b40, 0x5640, 0x8140) into the object at param_1. It then performs two conditional
 *   blocks: if check_magic_value_104382e4 returns true, it calls
 *   store_clamped_value_at_offset; if check_magic_sentinel_104384a6 returns true, it calls
 *   clamp_and_store_two_fields and copy_eight_words_and_set_flag. The specific subsystem
 *   (display, sensor, etc.) is not identifiable from the provided pseudocode or unverified
 *   callee names.
 * @end */

uint32_t initialize_object_buffer_pointers(cls_105f9a64 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  int *piVar4;
  bool bVar5;
  void *pvVar6;
  
  iVar1 = nv_settings_subsystem_get_instance();
  pvVar6 = *(void **)(iVar1 + 4);
  uVar2 = nv_settings_mgr_get_module(pvVar6,0x1c);
  nv_settings_mgr_get_module(pvVar6,0x1d);
  iVar1 = return_sram_address_10438862();
  puVar3 = (uint32_t *)add_offset_to_pointer_1043860c(iVar1);
  param_1->field_0x28 = (int)puVar3;
  param_1->field_0x24 = (int)puVar3;
  param_1->field_0x2c = (uintptr_t)(puVar3);
  param_1->field_0x30 = (int)(puVar3 + 0x10);
  param_1->field_0x34 = (int)(puVar3 + 0xad0);
  param_1->field_0x38 = (int)(puVar3 + 0x1590);
  param_1->field_0x3c = (int)(puVar3 + 0x2050);
  piVar4 = (int *)return_sram_base_address(uVar2);
  bVar5 = check_magic_value_104382e4(piVar4);
  if (bVar5) {
    iVar1 = read_offset_four_10438328((uint32_t)return_sram_base_address(uVar2));
    uVar2 = FUN_10438446((int)return_sram_base_address(uVar2));
    store_clamped_value_at_offset(param_1,iVar1,uVar2);
  }
  piVar4 = (int *)return_sram_address_10438862();
  bVar5 = check_magic_sentinel_104384a6(piVar4);
  if (bVar5) {
    iVar1 = read_offset_four_104384ea((uint32_t)return_sram_address_10438862());
    uVar2 = FUN_10438608((int)return_sram_address_10438862());
    clamp_and_store_two_fields(param_1,iVar1,uVar2);
    copy_eight_words_and_set_flag(param_1);
  }
  return 1;
}

/* @k10d iterate_and_call_handler_for_entries @ 0x10529ed4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a count of 3-word entries in a linked list and calls a handler for each.
 * summary:
 *   Stores param_2 into the object at offset 0x10. Reads a count from offset 0x14 and a
 *   pointer to a list of 3-ushort entries from offset 0x18. For each entry, it extracts
 *   fields (low nibble of the 3rd word, high nibble, and a sign-like bit) and calls
 *   apply_directional_pixel_filter with the object and these extracted values. The specific
 *   camera subsystem is not identifiable from the code alone.
 * @end */

void iterate_and_call_handler_for_entries(int param_1,uint32_t param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort *puVar5;
  uint8_t *puVar6;
  uint16_t *puVar6_h;
  uint32_t auStack_18[2];
  
  puVar6 = (uint8_t *)auStack_18;
  
  puVar6_h = (uint16_t *)auStack_18;
  puVar5 = *(ushort **)(param_1 + 0x18);
  *(uint32_t *)(param_1 + 0x10) = param_2;
  if ((*(short *)(param_1 + 0x14) != 0) && (uVar4 = 0, *(short *)(param_1 + 0x14) != 0)) {
    do {
      uVar1 = *puVar5;
      uVar2 = puVar5[1];
      uVar3 = puVar5[2];
      puVar6_h[1] = uVar3 >> 8 & 0xf;
      puVar6[7] = (uVar3 & 0x8000) == 0;
      apply_directional_pixel_filter(param_1,(uint)uVar1,(uint)uVar2,uVar3 & 0xf,puVar6_h[1],puVar6[7]);
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 3;
    } while (uVar4 < *(ushort *)(param_1 + 0x14));
  }
  return;
}

/* @k10d iterate_and_dispatch_param_records @ 0x10529f3c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Loops over an array of 3-ushort records and calls a handler for entries whose first two
 *   fields exceed thresholds 0x24 and 0x14.
 * summary:
 *   Stores param_2 at offset 0x10 of the object in param_1. Reads a count from offset 0x16
 *   and a pointer from offset 0x1c. For each record, if field0 > 0x24 and field1 > 0x14, it
 *   extracts bits from field2 and calls apply_directional_pixel_filter with adjusted
 *   coordinates (field0-0x25, field1-0x15) and the extracted bits. The caller is
 *   dispatch_event_0x1180001. The specific camera subsystem is not determinable from the
 *   pseudocode alone.
 * @end */

void iterate_and_dispatch_param_records(int param_1,uint32_t param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort *puVar5;
  uint8_t *puVar6;
  uint16_t *puVar6_h;
  uint32_t auStack_18[2];
  
  puVar6 = (uint8_t *)auStack_18;
  
  puVar6_h = (uint16_t *)auStack_18;
  puVar5 = *(ushort **)(param_1 + 0x1c);
  *(uint32_t *)(param_1 + 0x10) = param_2;
  if ((*(short *)(param_1 + 0x16) != 0) && (uVar4 = 0, *(short *)(param_1 + 0x16) != 0)) {
    do {
      uVar1 = *puVar5;
      uVar2 = puVar5[1];
      if ((0x24 < uVar1) && (0x14 < uVar2)) {
        uVar3 = puVar5[2];
        puVar6_h[1] = uVar3 >> 8 & 0xf;
        puVar6[7] = (uVar3 & 0x8000) == 0;
        apply_directional_pixel_filter(param_1,(uint)(ushort)(uVar1 - 0x25),(uint)(ushort)(uVar2 - 0x15),uVar3 & 0xf,
                     puVar6_h[1],puVar6[7]);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 3;
    } while (uVar4 < *(ushort *)(param_1 + 0x16));
  }
  return;
}

/* @k10d pop_stack_frame_and_swap @ 0x1052aefc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Pops a 32-byte stack frame into param_1 and conditionally swaps entries in a linked
 *   list.
 * summary:
 *   The function first iterates through a list of 8-byte nodes (counted by
 *   *(param_2+0x410)) and compares them against a target list at param_2+0x228. If a match
 *   is found, it swaps the node's position in the list based on flags. It then decrements
 *   the count at param_2+0x410. Finally, it copies 8 words (32 bytes) from the current
 *   stack frame into the memory pointed to by param_1, effectively popping a stack frame or
 *   restoring a context.
 * @end */

void pop_stack_frame_and_swap(void *param_1,int param_2)

{
  uint32_t result[2];      /* the popped (event id, parameter); (0xffff, 0) when the queue is empty */
  int iVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  result[0] = 0xffff;
  result[1] = 0;
  iVar9 = 0;
  if (0 < *(int *)(param_2 + 0x410)) {
    iVar8 = 0;
    iVar1 = *(int *)(param_2 + 0x224);
    do {
      iVar6 = 0;
      if (0 < iVar1) {
        iVar5 = 0;
        do {
          piVar2 = (int *)(param_2 + 0x2a0);
          piVar3 = (int *)((int)piVar2 + iVar8);
          piVar4 = (int *)(param_2 + 0x228 + iVar5);
          iVar1 = *piVar3;
          if ((iVar1 == *piVar4) || (iVar1 == *piVar4 + 200)) {
            iVar7 = piVar3[1];
            if (piVar4[1] == 1) {
              *piVar3 = piVar2[(*(int *)(param_2 + 0x410) + -1) * 2];
              piVar3[1] = piVar2[(*(int *)(param_2 + 0x410) + -1) * 2 + 1];
              piVar2[(*(int *)(param_2 + 0x410) + -1) * 2] = iVar1;
              piVar2[(*(int *)(param_2 + 0x410) + -1) * 2 + 1] = iVar7;
            }
            if (piVar4[1] == 2) {
              *piVar3 = *piVar2;
              piVar3[1] = *(int *)(param_2 + 0x2a4);
              *piVar2 = iVar1;
              *(int *)(param_2 + 0x2a4) = iVar7;
            }
          }
          iVar1 = *(int *)(param_2 + 0x224);
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + 8;
        } while (iVar6 < iVar1);
      }
      iVar9 = iVar9 + 1;
      iVar8 = iVar8 + 8;
    } while (iVar9 < *(int *)(param_2 + 0x410));
  }
  if (0 < *(int *)(param_2 + 0x410)) {
    iVar1 = *(int *)(param_2 + 0x410) + -1;
    result[0] = *(uint32_t *)(param_2 + 0x2a0 + iVar1 * 8);
    result[1] = *(uint32_t *)(param_2 + 0x2a4 + iVar1 * 8);
    *(int *)(param_2 + 0x410) = iVar1;
  }
  ((uint32_t *)param_1)[1] = result[1];
  ((uint32_t *)param_1)[0] = result[0];
  return;
}

/* @k10d process_two_entry_state_array @ 0x1052b1c4
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over two 0x3c-byte entries, dispatching non-sentinel values at four offsets to
 *   a helper, then resets four sentinel fields.
 * summary:
 *   The function loops twice (iVar3=2), advancing a 0x3c-byte stride over param_1. For each
 *   entry it reads four 32-bit fields at offsets 0x170, 0x17c, 0x188, 0x194, 0x1a0 and
 *   calls remove_entry_from_array_1052b11c(param_1, value) for any value not equal to 0xd,
 *   0xe, 0xf, or 0x10. After the loop it calls update_or_add_entry_in_table(param_1, id,
 *   0x80) for each of the four sentinel ids (0xf, 0x10, 0xe, 0xd). Returns 1. The callees
 *   are unnamed, so the subsystem is not determinable.
 * @end */

uint32_t process_two_entry_state_array(void *state_block)

{
  int slot_val;
  int slot_stride;
  int entry_count;

  entry_count = 2;
  slot_stride = 0;
  do {
    slot_val = *(int *)((int)state_block + slot_stride + 0x170);
    if ((((slot_val != 0xf) && (slot_val != 0x10)) && (slot_val != 0xe)) && (slot_val != 0xd)) {
      remove_entry_from_array_1052b11c(state_block, slot_val);
    }
    slot_val = *(int *)((int)state_block + slot_stride + 0x17c);
    if (((slot_val != 0xf) && (slot_val != 0x10)) && ((slot_val != 0xe && (slot_val != 0xd)))) {
      remove_entry_from_array_1052b11c(state_block, slot_val);
    }
    slot_val = *(int *)((int)state_block + slot_stride + 0x188);
    if (((slot_val != 0xf) && (slot_val != 0x10)) && ((slot_val != 0xe && (slot_val != 0xd)))) {
      remove_entry_from_array_1052b11c(state_block, slot_val);
    }
    slot_val = *(int *)((int)state_block + slot_stride + 0x194);
    if ((((slot_val != 0xf) && (slot_val != 0x10)) && (slot_val != 0xe)) && (slot_val != 0xd)) {
      remove_entry_from_array_1052b11c(state_block, slot_val);
    }
    slot_val = *(int *)((int)state_block + slot_stride + 0x1a0);
    if (((slot_val != 0xf) && (slot_val != 0x10)) && ((slot_val != 0xe && (slot_val != 0xd)))) {
      remove_entry_from_array_1052b11c(state_block, slot_val);
    }
    entry_count = entry_count + -1;
    slot_stride = slot_stride + 0x3c;
  } while (-1 < entry_count);
  update_or_add_entry_in_table(state_block, 0xf, 0x80);
  update_or_add_entry_in_table(state_block, 0x10, 0x80);
  update_or_add_entry_in_table(state_block, 0xe, 0x80);
  update_or_add_entry_in_table(state_block, 0xd, 0x80);
  return 1;
}

/* @k10d read_packed_pixel_value @ 0x1052a0f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Extracts a 16-bit value from a packed byte array using a computed offset and bit-
 *   shifting logic.
 * summary:
 *   The function calculates a pointer into a data buffer defined by param_1 (base + stride
 *   * index) and param_2 (offset). It reads two consecutive bytes and combines them into a
 *   16-bit integer. The combination logic depends on the least significant bit of param_2:
 *   if even, it shifts the first byte left by 4 and the second right by 4; if odd, it masks
 *   the first byte to the lower 4 bits and shifts it left by 8. This pattern is
 *   characteristic of unpacking 12-bit or 10-bit pixel data stored in a packed format.
 * @end */

uint read_packed_pixel_value(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  byte *pbVar2;
  uint uVar3;
  
  pbVar2 = (byte *)(*(int *)(param_1 + 0x10) + param_3 * *(int *)(param_1 + 0xc) +
                   ((param_2 & 0xffff) * 3) / 2);
  uVar3 = (uint)*pbVar2;
  uVar1 = (uint)pbVar2[1];
  if ((param_2 & 1) == 0) {
    uVar3 = uVar3 << 4;
    uVar1 = (int)(uVar1 & 0xf0) >> 4;
  }
  else {
    uVar3 = (uVar3 & 0xf) << 8;
  }
  return uVar3 | uVar1;
}

/* @k10d remove_entry_from_array_1052b11c @ 0x1052b11c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

void remove_entry_from_array_1052b11c(void *state_block,int match_key)

{
  bool entry_found;
  int dst_byte_off;
  uint32_t *dst_entry;
  int src_byte_off;
  int entry_idx;
  uint32_t *src_entry;

  entry_idx = 0;
  entry_found = false;
  if (0 < *(int *)((int)state_block + 0x16c)) {
    dst_byte_off = 0;
    do {
      if (*(int *)((int)state_block + dst_byte_off + 0x170) == match_key) {
        dst_entry = (uint32_t *)((int)state_block + entry_idx * 0xc + 0x170);
        *dst_entry = 0xffff;
        dst_entry[1] = 0;
        dst_entry[2] = 0;
        entry_found = true;
        break;
      }
      entry_idx = entry_idx + 1;
      dst_byte_off = dst_byte_off + 0xc;
    } while (entry_idx < *(int *)((int)state_block + 0x16c));
  }
  if (entry_found) {
    if (entry_idx < *(int *)((int)state_block + 0x16c) + -1) {
      dst_byte_off = entry_idx * 0xc;
      src_byte_off = (entry_idx + 1) * 0xc;
      do {
        src_entry = (uint32_t *)((int)state_block + src_byte_off + 0x170);
        dst_entry = (uint32_t *)((int)state_block + dst_byte_off + 0x170);
        *dst_entry = *src_entry;
        src_byte_off = src_byte_off + 0xc;
        dst_entry[1] = src_entry[1];
        dst_byte_off = dst_byte_off + 0xc;
        dst_entry[2] = src_entry[2];
        entry_idx = entry_idx + 1;
      } while (entry_idx < *(int *)((int)state_block + 0x16c) + -1);
    }
    *(int *)((int)state_block + 0x16c) = *(int *)((int)state_block + 0x16c) + -1;
  }
  return;
}

/* @k10d return_true_stub_10529d54 @ 0x10529d54
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that returns 1. It is virtual method slot 2 of class
 *   cls_105f9a64, which derives from cls_1059e4e0. No side effects or callees are present.
 * @end */

uint32_t return_true_stub_10529d54(void)

{
  return 1;
}

/* @k10d signal_sem_if_flag_set @ 0x1052b556
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Sets a status field to 2 if param_2 is 0x41000 and *param_3 is 1, then signals a
 *   semaphore.
 * summary:
 *   The function initializes the field at offset 0xc of the object to 0. It checks if
 *   param_2 equals 0x41000 and param_3 is non-null. If *param_3 is 1, it sets the field at
 *   offset 0xc to 2 and calls sig_sem_obj on the semaphore at offset 4. If *param_3 is not
 *   1, it returns early without signaling. This appears to be a virtual method (slot 2) for
 *   handling a specific event or state change.
 * @end */

uint32_t signal_sem_if_flag_set(cls_105f9bb0 *param_1,int param_2,int *param_3)

{
  param_1->field_0xc = 0;
  if ((param_2 == 0x41000) && (param_3 != (int *)0x0)) {
    if (*param_3 == 0) {
      param_1->field_0xc = 0;
    }
    else {
      if (*param_3 != 1) {
        return 0;
      }
      param_1->field_0xc = 2;
    }
    rtos_semaphore_signal((RtosSemaphore *)(void *)&param_1->field_0x4);
  }
  return 0;
}

/* @k10d store_clamped_value_at_offset @ 0x10529e9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Writes a clamped integer and a raw value into a struct at fixed offsets.
 * summary:
 *   The function calls get_sysparam_store_instance and get_sysparam_store_byte with a
 *   constant 0x1c, likely to check a condition or retrieve a limit. It clamps param_2 to a
 *   maximum of 200 if the check passes and param_2 is greater than 200. It then stores the
 *   clamped value as a short at offset 0x16 of param_1 and stores param_3 as a 32-bit value
 *   at offset 0x1c.
 * @end */

void store_clamped_value_at_offset(void *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((void *)uVar1,0x1c);
  if ((iVar2 == 0) && (200 < param_2)) {
    param_2 = 200;
  }
  *(short *)((int)param_1 + 0x16) = (short)param_2;
  *(uint32_t *)((int)param_1 + 0x1c) = param_3;
  return;
}

/* @k10d update_or_add_entry_in_table @ 0x1052b07a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Updates the value at offset 0x174 for a matching key at 0x170, or appends a new entry
 *   if the key is absent and capacity allows.
 * summary:
 *   The function treats param_1 as a structure containing a count at offset 0x16c and an
 *   array of 12-byte entries starting at 0x170. It iterates through existing entries to
 *   find one where the first field matches param_2; if found, it updates the second field
 *   (offset 0x174) to param_3 (clamped to a minimum of 0x80). If no match is found and the
 *   count is less than 15, it appends a new entry with param_2 and param_3, and sets a
 *   third field (offset 0x178) to param_3 + 0x200. Returns 1 on success (update or add), 0
 *   if no match and table is full.
 * @end */

int update_or_add_entry_in_table(void *table,int key,uint value)

{
  int found;
  int entry_idx;
  int entry_off;

  found = 0;
  if (value < 0x80) {
    value = 0x80;
  }
  entry_idx = 0;
  if (0 < *(int *)((int)table + 0x16c)) {
    entry_off = 0;
    do {
      if (*(int *)((int)table + entry_off + 0x170) == key) {
        *(uint *)((int)table + entry_idx * 0xc + 0x174) = value;
        found = 1;
        break;
      }
      entry_idx = entry_idx + 1;
      entry_off = entry_off + 0xc;
    } while (entry_idx < *(int *)((int)table + 0x16c));
  }
  if ((found == 0) && (*(int *)((int)table + 0x16c) < 0xf)) {
    *(int *)((int)table + *(int *)((int)table + 0x16c) * 0xc + 0x170) = key;
    *(uint *)((int)table + *(int *)((int)table + 0x16c) * 0xc + 0x174) = value;
    entry_off = *(int *)((int)table + 0x16c) * 0xc;
    *(int *)((int)table + entry_off + 0x178) = *(int *)((int)table + entry_off + 0x174) + 0x200;
    found = 1;
    *(int *)((int)table + 0x16c) = *(int *)((int)table + 0x16c) + 1;
  }
  return found;
}

/* @k10d upsert_key_value_pair @ 0x1052b296
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Updates or appends a key-value pair in a dynamic array of 8-byte records.
 * summary:
 *   Iterates through an array of 8-byte records pointed to by param_1+0x228, using the
 *   count at param_1+0x224. If a record's first field matches param_2, its second field is
 *   set to param_3. If no match is found, a new record is appended at the end of the array
 *   and the count is incremented. Returns 1 on success (update or insert).
 * @end */

int upsert_key_value_pair(int param_1,int param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar1 = 0;
  if (0 < *(int *)(param_1 + 0x224)) {
    iVar3 = 0;
    do {
      piVar2 = (int *)(param_1 + 0x228 + iVar3);
      if (*piVar2 == param_2) {
        piVar2[1] = param_3;
        iVar1 = 1;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 8;
    } while (iVar4 < *(int *)(param_1 + 0x224));
  }
  if (iVar1 == 0) {
    *(int *)(*(int *)(param_1 + 0x224) * 8 + param_1 + 0x228) = param_2;
    *(int *)(param_1 + 0x228 + *(int *)(param_1 + 0x224) * 8 + 4) = param_3;
    iVar1 = 1;
    *(int *)(param_1 + 0x224) = *(int *)(param_1 + 0x224) + 1;
  }
  return iVar1;
}

/* @k10d write_nibble_to_packed_buffer @ 0x1052a134
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */

void write_nibble_to_packed_buffer(int param_1,uint param_2,int param_3,uint param_4)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)(*(int *)(param_1 + 0x10) + param_3 * *(int *)(param_1 + 0xc) +
                   ((param_2 & 0xffff) * 3) / 2);
  if ((param_2 & 1) == 0) {
    *pbVar1 = (byte)((param_4 & 0xff0) >> 4);
    pbVar1[1] = pbVar1[1] & 0xf | (byte)((param_4 & 0xf) << 4);
  }
  else {
    *pbVar1 = *pbVar1 & 0xf0 | (byte)(param_4 >> 8) & 0xf;
    pbVar1[1] = (byte)param_4;
  }
  return;
}
