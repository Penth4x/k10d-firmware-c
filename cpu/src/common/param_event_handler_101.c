#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "param_event_handler_101.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "capture_seq_ops.h"
#include "camera_mode_ops_d.h"
#include "ui_ctx_ops_c.h"

/* @k10d align_down_to_16_bytes @ 0x1042659a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

uint align_down_to_16_bytes(uint32_t param_1,int param_2)

{
  return param_2 + 0xfU & 0xfffffff0;
}

/* @k10d cls_1059dec8_delete @ 0x1042604e
 * name: verified (structural evidence: stores vtable 0x1059dec8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059dec8 (vtable 0x1059dec8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059dec8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059dec8_delete(cls_1059dec8 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059dec8 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dec8/*ROM*/);
    (*pcRam1059deec)((int)&param_1->field_0x0 + (int)sRam1059dee8);
    piVar1 = (int *)((uintptr_t)(param_1->field_0x0));
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    reset_vtable_and_free_if_flagged_103c71c8(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059dec8_new @ 0x10425fcc
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x1059dec8; returns param_1)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059dec8 (vtable 0x1059dec8, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x1059dec8; returns param_1
 * @end */

int cls_1059dec8_new(cls_1059dec8 *param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  
  if ((param_1 != (cls_1059dec8 *)0x0) ||
     (param_1 = (cls_1059dec8 *)heap_alloc((void *)0x24), param_1 != (cls_1059dec8 *)0x0)) {
    cls_105956e0_new((cls_105956e0 *)param_1);
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dec8/*ROM*/);
    *(uint32_t *)&param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x21 = 0;
    param_1->field_0x22 = 0;
    (*pcRam1059dedc)((int)&param_1->field_0x0 + (int)sRam1059ded8);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj);
    build_circular_node_list(param_1,0,r6_in,r7_in);
  }
  return (int)param_1;
}

/* @k10d cls_1059df50_delete @ 0x10426126
 * name: verified (structural evidence: stores vtable 0x1059df50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059df50 (vtable 0x1059df50): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059df50 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059df50_delete(cls_1059df50 *param_1,uint param_2)

{
  if (param_1 != (cls_1059df50 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1059df50/*ROM*/);
    param_1->field_0x4 = 0x1059df88/*ROM*/;
    param_1->field_0x18 = 0x1059dfa0/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x2c), 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x8,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059df50_new @ 0x104260b0
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x1059df50; returns param_1)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059df50 (vtable 0x1059df50, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x1059df50; returns param_1
 * @end */

uint32_t * cls_1059df50_new(cls_1059df50 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x1059df50/*ROM*/;
    param_1[1] = 0x1059df88/*ROM*/;
    param_1[6] = 0x1059dfa0/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
  }
  return param_1;
}

/* @k10d copy_exposure_param_block @ 0x1042630a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Copies a 0x54-byte exposure parameter structure from param_2 to param_3, adjusting
 *   field offsets based on a mode index.
 * summary:
 *   The function reads a 4-byte mode index from param_1+0x28 and uses it to select one of
 *   four offset patterns for copying fields from param_2 to param_3. It calls
 *   align_down_to_16_bytes twice to compute values for fields at param_3+0x18 and
 *   param_3+0x1c, passing sums of fields from param_2. The remaining fields are copied
 *   directly with offsets that vary by mode (0x5e or 0x66 base for a trailing byte). The
 *   final section copies a fixed set of fields from param_2 to param_3 regardless of mode.
 * @end */

void copy_exposure_param_block(int param_1,uint16_t *param_2,uint8_t *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if (iVar1 == 0) {
    *(uint32_t *)(param_3 + 0xc) = *(uint32_t *)(param_2 + 2);
    *(uint32_t *)(param_3 + 0x10) = *(uint32_t *)(param_2 + 4);
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x14) + *(int *)(param_2 + 0x18));
    *(uint32_t *)(param_3 + 0x18) = uVar2;
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x14) + *(int *)(param_2 + 0x1a));
    *(uint32_t *)(param_3 + 0x1c) = uVar2;
    *(uint32_t *)(param_3 + 0x20) = *(uint32_t *)(param_2 + 0x24);
    *(uint32_t *)(param_3 + 4) = *(uint32_t *)(param_2 + 0x20);
    *(uint16_t *)(param_3 + 0x24) = param_2[0x2c];
    *(uint16_t *)(param_3 + 0x26) = param_2[0x2d];
    *(uint16_t *)(param_3 + 0x28) = param_2[0x2e];
    iVar1 = 0x5e;
  }
  else if (iVar1 == 1) {
    *(uint32_t *)(param_3 + 0xc) = *(uint32_t *)(param_2 + 6);
    *(uint32_t *)(param_3 + 0x10) = *(uint32_t *)(param_2 + 8);
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x14) + *(int *)(param_2 + 0x1c));
    *(uint32_t *)(param_3 + 0x18) = uVar2;
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x14) + *(int *)(param_2 + 0x1e));
    *(uint32_t *)(param_3 + 0x1c) = uVar2;
    *(uint32_t *)(param_3 + 0x20) = *(uint32_t *)(param_2 + 0x26);
    *(uint32_t *)(param_3 + 4) = *(uint32_t *)(param_2 + 0x22);
    *(uint16_t *)(param_3 + 0x24) = param_2[0x2c];
    *(uint16_t *)(param_3 + 0x26) = param_2[0x2d];
    *(uint16_t *)(param_3 + 0x28) = param_2[0x2e];
    iVar1 = 0x5e;
  }
  else if (iVar1 == 2) {
    *(uint32_t *)(param_3 + 0xc) = *(uint32_t *)(param_2 + 10);
    *(uint32_t *)(param_3 + 0x10) = *(uint32_t *)(param_2 + 0xc);
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x16) + *(int *)(param_2 + 0x18));
    *(uint32_t *)(param_3 + 0x18) = uVar2;
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x16) + *(int *)(param_2 + 0x1a));
    *(uint32_t *)(param_3 + 0x1c) = uVar2;
    *(uint32_t *)(param_3 + 0x20) = *(uint32_t *)(param_2 + 0x28);
    *(uint32_t *)(param_3 + 4) = *(uint32_t *)(param_2 + 0x20);
    *(uint16_t *)(param_3 + 0x24) = param_2[0x30];
    *(uint16_t *)(param_3 + 0x26) = param_2[0x31];
    *(uint16_t *)(param_3 + 0x28) = param_2[0x32];
    iVar1 = 0x66;
  }
  else {
    if (iVar1 != 3) goto code_r0x104264c2;
    *(uint32_t *)(param_3 + 0xc) = *(uint32_t *)(param_2 + 0xe);
    *(uint32_t *)(param_3 + 0x10) = *(uint32_t *)(param_2 + 0x10);
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x16) + *(int *)(param_2 + 0x1c));
    *(uint32_t *)(param_3 + 0x18) = uVar2;
    uVar2 = align_down_to_16_bytes(param_1,*(int *)(param_2 + 0x16) + *(int *)(param_2 + 0x1e));
    *(uint32_t *)(param_3 + 0x1c) = uVar2;
    *(uint32_t *)(param_3 + 0x20) = *(uint32_t *)(param_2 + 0x2a);
    *(uint32_t *)(param_3 + 4) = *(uint32_t *)(param_2 + 0x22);
    *(uint16_t *)(param_3 + 0x24) = param_2[0x30];
    *(uint16_t *)(param_3 + 0x26) = param_2[0x31];
    *(uint16_t *)(param_3 + 0x28) = param_2[0x32];
    iVar1 = 0x66;
  }
  *(uint16_t *)(param_3 + 0x2a) = *(uint16_t *)(iVar1 + (int)param_2);
code_r0x104264c2:
  *param_3 = 0;
  param_3[1] = 0;
  param_3[2] = *(uint8_t *)(param_2 + 0x48);
  param_3[3] = 1;
  *(uint16_t *)(param_3 + 8) = *param_2;
  *(uint16_t *)(param_3 + 10) = param_2[1];
  *(uint16_t *)(param_3 + 0x14) = param_2[0x12];
  *(uint16_t *)(param_3 + 0x2c) = param_2[0x34];
  *(uint16_t *)(param_3 + 0x2e) = param_2[0x35];
  *(uint16_t *)(param_3 + 0x30) = param_2[0x36];
  *(uint16_t *)(param_3 + 0x32) = param_2[0x37];
  param_3[0x34] = *(uint8_t *)(param_2 + 0x38);
  param_3[0x35] = *(uint8_t *)((int)param_2 + 0x71);
  param_3[0x36] = *(uint8_t *)(param_2 + 0x39);
  param_3[0x37] = *(uint8_t *)((int)param_2 + 0x73);
  *(uint32_t *)(param_3 + 0x38) = *(uint32_t *)(param_2 + 0x3a);
  *(uint32_t *)(param_3 + 0x3c) = *(uint32_t *)(param_2 + 0x3c);
  *(uint32_t *)(param_3 + 0x40) = *(uint32_t *)(param_2 + 0x3e);
  *(uint32_t *)(param_3 + 0x44) = *(uint32_t *)(param_2 + 0x40);
  *(uint32_t *)(param_3 + 0x48) = *(uint32_t *)(param_2 + 0x42);
  param_3[0x4c] = *(uint8_t *)(param_2 + 0x44);
  param_3[0x4e] = *(uint8_t *)(param_2 + 0x45);
  param_3[0x50] = *(uint8_t *)(param_2 + 0x46);
  param_3[0x52] = *(uint8_t *)(param_2 + 0x47);
  param_3[0x4d] = *(uint8_t *)((int)param_2 + 0x89);
  param_3[0x4f] = *(uint8_t *)((int)param_2 + 0x8b);
  param_3[0x51] = *(uint8_t *)((int)param_2 + 0x8d);
  param_3[0x53] = *(uint8_t *)((int)param_2 + 0x8f);
  return;
}

/* @k10d dispatch_on_magic_id @ 0x104261d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

uint32_t dispatch_on_magic_id(cls_1059df50 *param_1,int param_2)

{
  if (param_2 == 0x10d0001) {
    set_flag_if_param_in_range((int)param_1,param_1->field_0x28);
  }
  return 0;
}

/* @k10d dispatch_virtual_message_with_state @ 0x104261e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

void dispatch_virtual_message_with_state(cls_1059df50 *param_1,int *param_2)

{
  uint16_t *puVar1;
  int iVar2;
  
  if ((param_2 != (int *)0x0) && (param_2[2] == 0x10e0001)) {
    puVar1 = (uint16_t *)param_2[1];
    param_1->field_0x28 = 0;
    init_object_with_two_flags_10426266((int)param_1,puVar1);
    param_1->field_0x28 = 1;
    init_object_with_two_flags_10426266((int)param_1,puVar1);
    if (*(char *)((int)puVar1 + 0x91) != '\0') {
      param_1->field_0x28 = 2;
      init_object_with_two_flags_10426266((int)param_1,puVar1);
      param_1->field_0x28 = 3;
      init_object_with_two_flags_10426266((int)param_1,puVar1);
    }
    param_1->field_0x28 = 0;
    iVar2 = *(int *)*param_2;
    (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0x10e0001,param_2[3]);
  }
  return;
}

/* @k10d empty_stub_10425fc8 @ 0x10425fc8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 101_parameter_event_handler (address-natural: after set_mode_and_timeout_value_10425f40 0x10425f40)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10425fc8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10425fca @ 0x10425fca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 101_parameter_event_handler (address-natural: after set_mode_and_timeout_value_10425f40 0x10425f40)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10425fca(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104261ce @ 0x104261ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 101_parameter_event_handler (address-natural: after return_true_constant_104261ca 0x104261ca)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104261ce(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d init_object_with_two_flags_10426266 @ 0x10426266
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Zeroes a stack buffer, sets two flag bytes to 1, and calls five helpers passing the
 *   buffer and object fields.
 * summary:
 *   The function initializes a local struct on the stack, setting _cfg_5c.uStack_5c and _cfg_5c.uStack_59
 *   to 1 and all other fields to 0. It then calls copy_exposure_param_block with param_1,
 *   param_2, and the stack buffer. It subsequently calls set_flag_bit_from_index twice,
 *   init_object_with_four_calls_104ef7b8, and set_bitmask_from_index, passing values from
 *   offsets 0x24 and 0x28 of param_1. Finally, it calls release_object_resources_104ef7f8
 *   with the value at offset 0x24 of param_1. The specific roles of the callees and the
 *   object structure are not determinable from the provided information.
 * @end */

void init_object_with_two_flags_10426266(int param_1,uint16_t *param_2)

{
  struct {
    uint8_t uStack_5c;
    uint8_t uStack_5b;
    uint8_t uStack_5a;
    uint8_t uStack_59;
    uint32_t uStack_58;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint32_t uStack_44;
    uint32_t uStack_40;
    uint32_t uStack_3c;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint8_t uStack_28;
    uint8_t uStack_27;
    uint8_t uStack_26;
    uint8_t uStack_25;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint8_t uStack_10;
    uint8_t uStack_f;
    uint8_t uStack_e;
    uint8_t uStack_d;
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_5c;
  _cfg_5c.uStack_5c = 1;
  _cfg_5c.uStack_59 = 1;
  _cfg_5c.uStack_5b = 0;
  _cfg_5c.uStack_5a = 0;
  _cfg_5c.uStack_58 = 0;
  _cfg_5c.uStack_54 = 0;
  _cfg_5c.uStack_52 = 0;
  _cfg_5c.uStack_50 = 0;
  _cfg_5c.uStack_4c = 0;
  _cfg_5c.uStack_48 = 0;
  _cfg_5c.uStack_44 = 0;
  _cfg_5c.uStack_40 = 0;
  _cfg_5c.uStack_3c = 0;
  _cfg_5c.uStack_38 = 0;
  _cfg_5c.uStack_36 = 0;
  _cfg_5c.uStack_34 = 0;
  _cfg_5c.uStack_32 = 0;
  _cfg_5c.uStack_30 = 0;
  _cfg_5c.uStack_2e = 0;
  _cfg_5c.uStack_2c = 0;
  _cfg_5c.uStack_2a = 0;
  _cfg_5c.uStack_28 = 0;
  _cfg_5c.uStack_27 = 0;
  _cfg_5c.uStack_26 = 0;
  _cfg_5c.uStack_25 = 0;
  _cfg_5c.uStack_24 = 0;
  _cfg_5c.uStack_20 = 0;
  _cfg_5c.uStack_1c = 0;
  _cfg_5c.uStack_18 = 0;
  _cfg_5c.uStack_14 = 0;
  _cfg_5c.uStack_10 = 0;
  _cfg_5c.uStack_f = 0;
  _cfg_5c.uStack_e = 0;
  _cfg_5c.uStack_d = 0;
  _cfg_5c.uStack_c = 0;
  _cfg_5c.uStack_b = 0;
  _cfg_5c.uStack_a = 0;
  _cfg_5c.uStack_9 = 0;
  copy_exposure_param_block(param_1,param_2,&_cfg_5c.uStack_5c);
  set_flag_bit_from_index(param_1,*(uint32_t *)(param_1 + 0x28));
  init_object_with_four_calls_104ef7b8(*(int *)(param_1 + 0x24),param_1 + 4,&_cfg_5c.uStack_5c);
  set_bitmask_from_index(param_1,*(uint32_t *)(param_1 + 0x28));
  set_flag_bit_from_index(param_1,*(uint32_t *)(param_1 + 0x28));
  release_object_resources_104ef7f8(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d init_object_with_two_helpers_1042619a @ 0x1042619a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on fields at offsets 0x2c and 8.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs two initialization
 *   steps. It first calls wait_flg_obj on the field at offset 0x2c with a zero argument. It
 *   then calls rtos_task_alloc_and_create on the field at offset 8 with arguments 0xf,
 *   0x1000, and 4. Finally, it returns 1. The specific roles of the callees and the object
 *   type are not determinable from the provided information.
 * @end */

uint32_t init_object_with_two_helpers_1042619a(cls_1059df50 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0xf,0x1000,4);
  return 1;
}

/* @k10d return_true_constant_104261ca @ 0x104261ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

uint32_t return_true_constant_104261ca(void)

{
  return 1;
}

/* @k10d select_two_parameter_values_by_index @ 0x1042666e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

void select_two_parameter_values_by_index(void *param_1,int param_2,uint16_t *param_3,uint16_t *param_4)

{
  uint16_t uVar1;
  
  if (param_2 == 1) {
    *param_3 = 0xbc0;
    uVar1 = 2000;
  }
  else if (param_2 == 2) {
    *param_3 = 0x720;
    uVar1 = 0x4c0;
  }
  else {
    *param_3 = 0xf20;
    uVar1 = 0xa20;
  }
  *param_4 = uVar1;
  return;
}

/* @k10d set_bitmask_from_index @ 0x104265b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Converts an index 0-3 into a single-bit mask and passes it to a helper function.
 * summary:
 *   The function maps input param_2 (0, 1, 2, or 3) to a bitmask value (1, 2, 4, or 8)
 *   respectively, returning 0 for any other value. It then calls eventflag_wai_flg with a
 *   pointer offset by 0x2c from param_1, the computed mask, a local zero-initialized
 *   variable, and a global data pointer. The return value is the value stored in the local
 *   variable by the callee.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t set_bitmask_from_index(int param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  if (param_2 == 0) {
    uVar1 = 1;
  }
  else if (param_2 == 1) {
    uVar1 = 2;
  }
  else if (param_2 == 2) {
    uVar1 = 4;
  }
  else {
    if (param_2 != 3) {
      return 0;
    }
    uVar1 = 8;
  }
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), uVar1, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  return uStack_c;
}

/* @k10d set_flag_bit_from_index @ 0x10426638
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Maps a 0-3 index to a 1,2,4,8 bitmask and writes it to an object field at offset 0x2c.
 * summary:
 *   The function converts param_2 into a single-bit mask (1,2,4,8) for valid indices 0-3
 *   and returns early for other values. It then calls eventflag_clr_flg with param_1 + 0x2c
 *   and the computed mask, suggesting it sets a specific bit in a 32-bit field within a
 *   structure. The caller init_object_with_two_flags_10426266 is not named, so the specific
 *   subsystem (e.g., exposure mode, status flags) cannot be determined from the provided
 *   context.
 * @end */

void set_flag_bit_from_index(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 1;
  }
  else if (param_2 == 1) {
    uVar1 = 2;
  }
  else if (param_2 == 2) {
    uVar1 = 4;
  }
  else {
    if (param_2 != 3) {
      return;
    }
    uVar1 = 8;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), uVar1);
  return;
}

/* @k10d set_flag_if_param_in_range @ 0x10426602
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

void set_flag_if_param_in_range(int param_1,int param_2)
{
  /* stock: param_2 0..3 raises bit 1 << param_2 (each case sets r5 in its branch delay slot) */
  if ((uint)param_2 <= 3) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1u << param_2);
  }
  return;
}

/* @k10d set_mode_and_timeout_value_10425f40 @ 0x10425f40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10425f86) overlaps instruction at (ram,0x10425f84)
    */

cls_1059dec8 * set_mode_and_timeout_value_10425f40(cls_1059dec8 *param_1,int param_2)

{
  int iVar1;
  cls_1059dec8 *pcVar2;
  
  *(int *)&param_1->field_0x14 = param_2;
  pcVar2 = param_1;
  if (param_2 == 0xc) {
    pcVar2 = (cls_1059dec8 *)get_or_init_sram_object_104248cc();
  }
  iVar1 = *(int *)&param_1->field_0x14;
  if ((((iVar1 == 7) || (iVar1 == 0)) || (iVar1 == 1)) || (iVar1 == 3)) {
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059dec8 *)0x0;
  }
  if ((*(int *)&param_1->field_0x14 == 0x19) || (*(int *)&param_1->field_0x14 == 9)) {
    param_1->field_0x22 = 0x50;
    pcVar2 = (cls_1059dec8 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x18) {
    param_1->field_0x22 = 0xb4;
    pcVar2 = (cls_1059dec8 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x2c) {
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059dec8 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 10) {
    param_1->field_0x22 = 200;
    pcVar2 = (cls_1059dec8 *)0x0;
  }
  return pcVar2;
}
