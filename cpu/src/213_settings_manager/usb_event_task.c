#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_fsm_base.h"
#include "usb_buf_util.h"
#include "usb_event_task.h"

/* @k10d cls_105b7994_new @ 0x104af9d0
 * name: verified (structural evidence: heap_alloc(0x6c) when NULL; stores vtable 0x105b7994; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7994 (vtable 0x105b7994, 0x6c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x6c) when NULL; stores vtable 0x105b7994; returns param_1
 * @end */
int usb_event_task_new(uint32_t *param_1,uint8_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x6c), param_1 != (uint32_t *)0x0)) {
    cls_105a2c1c_new((cls_105a2c1c *)param_1);
    cls_1059e4e0_new(param_1 + 5);
    cls_105b827c_new((cls_105b827c *)(param_1 + 6));
    cls_105d8ae4_new((cls_105d8ae4 *)(param_1 + 7));
    param_1[4] = 0x105b7994/*ROM*/;
    param_1[5] = 0x105b7a3c/*ROM*/;
    param_1[6] = 0x105b7a64/*ROM*/;
    param_1[7] = 0x105b7ae4/*ROM*/;
    param_1[8] = 0;
    param_1[9] = 0;
    *(uint8_t *)(param_1 + 10) = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    *(uint8_t *)(param_1 + 0xe) = param_2;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    *(uint8_t *)(param_1 + 0x15) = 0;
    param_1[0x16] = 0;
    iVar1 = usb_buf_div_pow2(0x200,4,1);
    uVar2 = heap_alloc_2(iVar1 << 2);
    param_1[0x17] = uVar2;
    param_1[0x18] = 0;
    iVar1 = usb_buf_div_pow2(0x200,4,1);
    uVar2 = heap_alloc_2(iVar1 << 2);
    param_1[0x19] = uVar2;
    param_1[0x1a] = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105b7994_delete @ 0x104afad0
 * name: verified (structural evidence: stores vtable 0x105b7994 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7994 (vtable 0x105b7994): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7994 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_event_task_delete(cls_105b7994 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7994 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x105b7994/*ROM*/);
    param_1->field_0x14 = 0x105b7a3c/*ROM*/;
    param_1->field_0x18 = 0x105b7a64/*ROM*/;
    param_1->field_0x1c = 0x105b7ae4/*ROM*/;
    cls_105d8ae4_delete(&param_1->field_0x1c,0);
    cls_105b827c_delete((cls_105b827c *)&param_1->field_0x18,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    cls_105a2c1c_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_three_byte_arrays @ 0x104afb50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_event_task_alloc_slots(cls_105b7994 *param_1)

{
  uint uVar1;
  uint32_t *puVar2;
  int iVar3;
  
  puVar2 = (uint32_t *)cls_105a2af8_new((cls_105a2af8 *)0x0);
  param_1->field_0x34 = (uintptr_t)(puVar2);
  if (puVar2 != (uint32_t *)0x0) {
    wait_flg_obj(puVar2,0);
    iVar3 = heap_alloc_2((uint)param_1->field_0x38 << 2);
    param_1->field_0x3c = iVar3;
    if (iVar3 != 0) {
      iVar3 = heap_alloc_2((uint)param_1->field_0x38 << 2);
      param_1->field_0x40 = iVar3;
      if (iVar3 != 0) {
        iVar3 = heap_alloc_2((uint)param_1->field_0x38 << 2);
        param_1->field_0x44 = iVar3;
        if (iVar3 != 0) {
          uVar1 = 0;
          if (param_1->field_0x38 != 0) {
            do {
              iVar3 = uVar1 * 4;
              *(uint32_t *)(param_1->field_0x3c + iVar3) = 0;
              *(uint32_t *)(param_1->field_0x40 + iVar3) = 0;
              *(uint32_t *)(param_1->field_0x44 + iVar3) = 0;
              uVar1 = uVar1 + 1 & 0xff;
            } while (uVar1 < param_1->field_0x38);
          }
          alloc_pool_and_init_task((cls_105a2c1c *)param_1,0x12,0x2000,4);
          return 1;
        }
      }
    }
  }
  return 0;
}

/* @k10d iterate_and_call_virtual_slot_two @ 0x104afc04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_event_task_start_all(cls_105b7994 *param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  
  param_1->field_0x50 = 0;
  param_1->field_0x58 = 0;
  param_1->field_0x60 = 0;
  param_1->field_0x68 = 0;
  uVar3 = 0;
  if (param_1->field_0x38 != 0) {
    do {
      if (*(int *)(param_1->field_0x40 + uVar3 * 4) == 0) {
        return 0;
      }
      usb_fsm_base_reset_and_start(*(uint32_t **)(param_1->field_0x40 + uVar3 * 4));
      piVar1 = *(int **)(param_1->field_0x44 + uVar3 * 4);
      if ((piVar1 != (int *)0x0) &&
         (iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),
         iVar2 == 0)) {
        return 0;
      }
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < param_1->field_0x38);
  }
  return 1;
}

/* @k10d release_two_object_members @ 0x104afc7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_teardown(cls_105b7994 *param_1)

{
  uint32_t *puVar1;
  
  if (param_1->field_0x40 != 0) {
    heap_free_2((cls_105c0074 *)(param_1->field_0x40));
  }
  puVar1 = (uint32_t *)(param_1->field_0x34);
  if (puVar1 != (uint32_t *)0x0) {
    (((vtbl_entry*)(puVar1[1]))[1].fn)((int)*(short *)(puVar1[1] + 8) + (int)puVar1,3);
  }
  return;
}

/* @k10d FUN_104afcb2 @ 0x104afcb2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 213_settings_manager (address-natural: after release_two_object_members 0x104afc7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_task_register_mode(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = *(int **)(param_1 + 0x3c);
  uVar1 = 0;
  if (*(char *)(param_1 + 0x38) != '\0') {
    do {
      if (*piVar3 == 0) {
        iVar2 = uVar1 * 4;
        *(uint32_t *)(*(int *)(param_1 + 0x3c) + iVar2) = param_2;
        *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2) = param_3;
        *(uint32_t *)(*(int *)(param_1 + 0x44) + iVar2) = param_4;
        if (*(int *)(param_1 + 0x20) == 0) {
          *(uint32_t *)(param_1 + 0x20) = param_2;
          *(uint32_t *)(param_1 + 0x48) = param_3;
          *(uint32_t *)(param_1 + 0x4c) = param_4;
        }
        return 1;
      }
      uVar1 = uVar1 + 1 & 0xff;
      piVar3 = piVar3 + 1;
    } while (uVar1 < *(byte *)(param_1 + 0x38));
  }
  return 0;
}

/* @k10d set_flag_on_nested_object_104afd06 @ 0x104afd06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0001(cls_105b7994 *param_1)

{
  set_flg_obj((void *)param_1->field_0x34, 0x1);
  return;
}

/* @k10d set_flag_on_nested_object_104afd1a @ 0x104afd1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0002(cls_105b7994 *param_1)

{
  set_flg_obj((void *)param_1->field_0x34, 0x2);
  return;
}

/* @k10d store_value_and_set_flag_104afd2e @ 0x104afd2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0004(cls_105b7994 *param_1,uint32_t param_2)

{
  param_1->field_0x24 = param_2;
  set_flg_obj((void *)param_1->field_0x34, 0x4);
  return;
}

/* @k10d set_flag_on_nested_object_104afd46 @ 0x104afd46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0008(cls_105b7994 *param_1)

{
  set_flg_obj((void *)param_1->field_0x34, 0x8);
  return;
}

/* @k10d store_value_and_set_flag_104afd5a @ 0x104afd5a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0010(cls_105b7994 *param_1,uint32_t param_2)

{
  param_1->field_0x50 = param_2;
  set_flg_obj((void *)param_1->field_0x34, 0x10);
  return;
}

/* @k10d store_value_and_set_flag_104afd72 @ 0x104afd72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0020(cls_105b7994 *param_1,uint32_t param_2)

{
  param_1->field_0x50 = param_2;
  set_flg_obj((void *)param_1->field_0x34, 0x20);
  return;
}

/* @k10d set_flag_on_nested_object_104afd8a @ 0x104afd8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0040(cls_105b7994 *param_1)

{
  set_flg_obj((void *)param_1->field_0x34, 0x40);
  return;
}

/* @k10d set_flag_on_nested_object_104afd9e @ 0x104afd9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0080(cls_105b7994 *param_1)

{
  set_flg_obj((void *)param_1->field_0x34, 0x80);
  return;
}

/* @k10d store_result_and_set_flag_104afdb2 @ 0x104afdb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0100(cls_105b7994 *param_1,uint32_t *param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = usb_buf_copy_words32((void *)param_1->field_0x5c,param_2,param_3,0x200);
  param_1->field_0x60 = uVar1;
  set_flg_obj((void *)param_1->field_0x34, 0x100);
  return;
}

/* @k10d set_object_fields_and_flag_104afde2 @ 0x104afde2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0200(cls_105b7994 *param_1,uint8_t param_2,uint32_t param_3)

{
  param_1->field_0x54 = param_2;
  param_1->field_0x58 = param_3;
  set_flg_obj((void *)param_1->field_0x34, 0x200);
  return;
}

/* @k10d set_object_fields_and_flag_104afe00 @ 0x104afe00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0400(cls_105b7994 *param_1,uint8_t param_2,uint32_t param_3)

{
  param_1->field_0x54 = param_2;
  param_1->field_0x58 = param_3;
  set_flg_obj((void *)param_1->field_0x34, 0x400);
  return;
}

/* @k10d store_result_and_set_flag_104afe1e @ 0x104afe1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0800(cls_105b7994 *param_1,uint32_t *param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = usb_buf_copy_words32((uint32_t *)param_1->field_0x64,param_2,param_3,0x200);
  param_1->field_0x68 = uVar1;
  set_flg_obj((uint32_t *)param_1->field_0x34, 0x800);
  return;
}

/* @k10d FUN_104afe4e @ 0x104afe4e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 214_settings_manager (address-natural: after store_result_and_set_flag_104afe1e 0x104afe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_task_get_bus_state(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x48) != 0) {
    iVar2 = *(int *)(*(int *)(param_1 + 0x48) + 4);
    if (iVar2 == 1) {
      uVar1 = 1;
    }
    else if ((iVar2 == 2) || (iVar2 == 3)) {
      uVar1 = 2;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d return_0_stub_104afe78 @ 0x104afe78
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 214_settings_manager (address-natural: after store_result_and_set_flag_104afe1e 0x104afe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_task_stub_zero(void)

{
  return 0;
}

/* @k10d set_flag_on_object_field_104afe7c @ 0x104afe7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_1000(cls_105b7994 *param_1)

{
  set_flg_obj((void *)param_1->field_0x34, 0x1000);
  return;
}

/* @k10d poll_event_flags_and_dispatch_104afe92 @ 0x104afe92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void usb_event_task_run(cls_105b7994 *param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uStack_c;
  
  iVar2 = 0;
  iVar3 = _DAT_105a2af0/*ROM*/;
LAB_104afed8:
  uStack_c = 0;
  bVar1 = usb_event_task_wait_flags((int)param_1,&uStack_c,iVar3);
  if (bVar1) goto LAB_104afeea;
  iVar2 = 0;
  goto LAB_104b0190;
LAB_104afeea:
  if (uStack_c == 0) {
    bVar1 = iVar2 == 0;
  }
  else {
    do {
      if ((uStack_c & 8) == 0) {
        if ((uStack_c & 2) == 0) {
          if ((uStack_c & 0x10) == 0) {
            if ((uStack_c & 0x20) == 0) {
              if ((uStack_c & 0x40) == 0) {
                if ((uStack_c & 0x80) == 0) {
                  if ((uStack_c & 0x100) == 0) {
                    if ((uStack_c & 4) == 0) {
                      if ((uStack_c & 0x200) == 0) {
                        if ((uStack_c & 0x400) == 0) {
                          if ((uStack_c & 0x800) == 0) {
                            if ((uStack_c & 0x1000) == 0) {
                              if ((((uStack_c & 1) != 0) &&
                                  (uStack_c = uStack_c & 0xfffffffe, param_1->field_0x28 == '\0'))
                                 && (iVar2 = *(int *)(param_1->field_0x48 + 8),
                                    iVar2 = (((vtbl_entry*)(iVar2))[3].fn)
                                                      (param_1->field_0x48 +
                                                       (int)((vtbl_entry*)(iVar2))[3].adj), iVar2 == 1))
                              {
                                param_1->field_0x28 = '\x01';
                                iVar4 = *(uint32_t*)(param_1->field_0x2c);
                                (((vtbl_entry*)(iVar4))[5].fn)
                                          ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar4))[5].adj)
                                ;
                                uStack_c = 0;
                                bVar1 = false;
                                goto LAB_104b018e;
                              }
                            }
                            else {
                              iVar4 = *(uint32_t*)(param_1->field_0x4c);
                              (((vtbl_entry*)(iVar4))[5].fn)
                                        ((int)param_1->field_0x4c + (int)((vtbl_entry*)(iVar4))[5].adj);
                              uStack_c = uStack_c & 0xffffefff;
                            }
                          }
                          else {
                            uStack_c = uStack_c & 0xfffff7ff;
                            iVar2 = *(uint32_t*)(param_1->field_0x4c);
                            iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                                              ((int)param_1->field_0x4c +
                                               (int)((vtbl_entry*)(iVar2))[6].adj,param_1->field_0x64,
                                               param_1->field_0x68);
                          }
                        }
                        else {
                          iVar4 = *(uint32_t*)(param_1->field_0x4c);
                          (((vtbl_entry*)(iVar4))[4].fn)
                                    ((int)param_1->field_0x4c + (int)((vtbl_entry*)(iVar4))[4].adj,
                                     param_1->field_0x58);
                          uStack_c = uStack_c & 0xfffffbff;
                        }
                      }
                      else {
                        iVar4 = *(uint32_t*)(param_1->field_0x4c);
                        (((vtbl_entry*)(iVar4))[3].fn)
                                  ((int)param_1->field_0x4c + (int)((vtbl_entry*)(iVar4))[3].adj,
                                   param_1->field_0x58);
                        uStack_c = uStack_c & 0xfffffdff;
                      }
                    }
                    else {
                      uStack_c = 0;
                      usb_event_task_select_mode((uint32_t)(param_1),param_1->field_0x24);
                    }
                  }
                  else {
                    uStack_c = uStack_c & 0xfffffeff;
                    iVar2 = *(int *)(param_1->field_0x48 + 8);
                    iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                                      (param_1->field_0x48 + (int)((vtbl_entry*)(iVar2))[6].adj,
                                       param_1->field_0x5c,param_1->field_0x60);
                  }
                }
                else {
                  uStack_c = uStack_c & 0xffffff7f;
                  iVar2 = *(int *)(param_1->field_0x48 + 8);
                  iVar2 = (((vtbl_entry*)(iVar2))[10].fn)
                                    (param_1->field_0x48 + (int)((vtbl_entry*)(iVar2))[10].adj);
                }
              }
              else {
                uStack_c = uStack_c & 0xffffffbf;
                iVar2 = *(int *)(param_1->field_0x48 + 8);
                iVar2 = (((vtbl_entry*)(iVar2))[9].fn)
                                  (param_1->field_0x48 + (int)((vtbl_entry*)(iVar2))[9].adj);
              }
            }
            else {
              uStack_c = uStack_c & 0xffffffdf;
              iVar2 = *(int *)(param_1->field_0x48 + 8);
              iVar2 = (((vtbl_entry*)(iVar2))[8].fn)
                                (param_1->field_0x48 + (int)((vtbl_entry*)(iVar2))[8].adj,
                                 param_1->field_0x50);
            }
          }
          else {
            uStack_c = uStack_c & 0xffffffef;
            iVar2 = *(int *)(param_1->field_0x48 + 8);
            iVar2 = (((vtbl_entry*)(iVar2))[7].fn)
                              (param_1->field_0x48 + (int)((vtbl_entry*)(iVar2))[7].adj,
                               param_1->field_0x50);
          }
        }
        else {
          uStack_c = uStack_c & 0xfffffffd;
          iVar3 = *(int *)(param_1->field_0x48 + 8);
          (((vtbl_entry*)(iVar3))[4].fn)(param_1->field_0x48 + (int)((vtbl_entry*)(iVar3))[4].adj);
          iVar3 = 500;
        }
      }
      else {
        uStack_c = 0;
        iVar2 = *(int *)(param_1->field_0x48 + 8);
        iVar2 = (((vtbl_entry*)(iVar2))[5].fn)(param_1->field_0x48 + (int)((vtbl_entry*)(iVar2))[5].adj);
      }
    } while (uStack_c != 0);
    bVar1 = iVar2 == 0;
  }
LAB_104b018e:
  if (bVar1) {
LAB_104b0190:
    (((vtbl_entry*)(param_1->field_0x10))[4].fn)
              ((uint8_t *)&param_1->field_0x0 + ((vtbl_entry*)(param_1->field_0x10))[4].adj,0);
    param_1->field_0x28 = '\0';
    iVar3 = *(uint32_t*)(param_1->field_0x2c);
    (((vtbl_entry*)(iVar3))[6].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar3))[6].adj);
    iVar3 = _DAT_105a2af0/*ROM*/;
  }
  goto LAB_104afed8;
}

/* @k10d call_subobject_method_and_reset @ 0x104b01d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the object at offset 0x34 with a -1 sentinel, then calls a reset
 *   helper on the same object.
 * summary:
 *   Reads the pointer stored at param_1 + 0x34 and passes it, along with 0xffffffff,
 *   param_2, and param_3, to eventflag_wai_flg. It then calls eventflag_clr_flg with the
 *   same sub-object pointer and the 0xffffffff constant. The return value of the first call
 *   is propagated to the caller. The specific roles of the sub-object and the two callees
 *   are not determinable from the provided information.
 * @end */
bool usb_event_task_wait_flags(int param_1,void *param_2,int param_3)

{
  bool bVar1;
  
  bVar1 = eventflag_wai_flg(*(uint32_t **)(param_1 + 0x34),0xffffffff,param_2,param_3);
  eventflag_clr_flg(*(uint32_t **)(param_1 + 0x34),0xffffffff);
  return bVar1;
}

/* @k10d update_cached_value_and_notify @ 0x104b020e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Searches a table for a matching key, updates cached fields if found, and invokes a
 *   virtual method with the current key.
 * summary:
 *   The function checks if the value at offset 0x20 differs from param_2 and if a count at
 *   0x38 is non-zero. It iterates through a table pointed to by 0x3c, comparing entries to
 *   param_2. On a match, it copies values from tables at 0x40 and 0x44 into offsets 0x48
 *   and 0x4c, updates the key at 0x20, and breaks. Finally, it calls virtual slot 7 (offset
 *   0x3c) on the object at 0x2c, passing the updated key. The specific camera subsystem is
 *   not identifiable from the code alone.
 * @end */
void usb_event_task_select_mode(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0x20) != param_2) && (uVar1 = 0, *(char *)(param_1 + 0x38) != '\0')) {
    do {
      iVar2 = uVar1 * 4;
      if (*(int *)(*(int *)(param_1 + 0x3c) + iVar2) == param_2) {
        *(uint32_t *)(param_1 + 0x48) = *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2);
        *(uint32_t *)(param_1 + 0x4c) = *(uint32_t *)(*(int *)(param_1 + 0x44) + iVar2);
        *(int *)(param_1 + 0x20) = param_2;
        break;
      }
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < *(byte *)(param_1 + 0x38));
  }
  iVar2 = **(int **)(param_1 + 0x2c);
  (((vtbl_entry*)(iVar2))[7].fn)
            ((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[7].adj,
             *(uint32_t *)(param_1 + 0x20));
  return;
}
