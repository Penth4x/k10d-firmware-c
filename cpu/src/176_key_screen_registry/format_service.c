/* ---------------------------------------------------------------------------
 * format_service.c — FormatService (vtable 0x105ab560, 0x30 bytes: dispatches volume format across FatNullFormatter / Fat16Formatter / SdCardFormatter), 10 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_reply_buf.h"
#include "drive_mount_table.h"
#include "fat16_formatter.h"
#include "fat_null_formatter.h"
#include "sd_card_formatter.h"
#include "fat_formatter.h"
#include "format_service.h"

/* @k10d format_service_new @ 0x10481ac6
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105ab560; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab560 (vtable 0x105ab560, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105ab560; returns param_1
 * @end */
uint32_t * format_service_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    cls_1059e478_new(param_1 + 1);
    *param_1 = 0x105ab560/*ROM*/;
    param_1[1] = 0x105ab590/*ROM*/;
    param_1[2] = 0;
    param_1[6] = 0;
    dcf_reply_buf_new(param_1 + 7);
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
  }
  return param_1;
}

/* @k10d format_service_delete @ 0x10481b36
 * name: verified (structural evidence: stores vtable 0x105ab560 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab560 (vtable 0x105ab560): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab560 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void format_service_delete(cls_105ab560 *param_1, uint param_2)

{
  if (param_1 != (cls_105ab560 *)0x0) {
    param_1->field_0x0 = 0x105ab560/*ROM*/;
    param_1->field_0x4 = 0x105ab590/*ROM*/;
    dcf_reply_buf_delete(((char *)param_1 + 0x1c),2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d format_service_init @ 0x10481b92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores a value from param_2 at offset 8 and initializes three object pointers at
 *   offsets 0xc, 0x10, and 0x14.
 * summary:
 *   The function writes the first word of param_2 to offset 8 of the object pointed to by
 *   param_1. It then calls three constructor functions (fat_null_formatter_new, fat16_formatter_new,
 *   sd_card_formatter_new) with a null argument and stores the resulting pointers at offsets
 *   0xc, 0x10, and 0x14 respectively. It returns 1 upon completion. The specific roles of
 *   the initialized sub-objects are not determinable from the provided pseudocode and
 *   callees.
 * @end */
uint32_t format_service_init(void *param_1,uint32_t *param_2)

{
  int iVar1;
  
  *(uint32_t *)((int)param_1 + 8) = *param_2;
  iVar1 = fat_null_formatter_new((cls_105ab540 *)0x0);
  *(int *)((int)param_1 + 0xc) = iVar1;
  iVar1 = fat16_formatter_new((cls_105ab6a0 *)0x0);
  *(int *)((int)param_1 + 0x10) = iVar1;
  iVar1 = sd_card_formatter_new((cls_105ab6c0 *)0x0);
  *(int *)((int)param_1 + 0x14) = iVar1;
  return 1;
}

/* @k10d format_service_start @ 0x10481bcc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_start(void)

{
  return 1;
}

/* @k10d format_service_stop @ 0x10481bd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void format_service_stop(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x30)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x30) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x30)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x30) + 8) + iVar1,3);
  }
  return;
}

/* @k10d format_service_on_event @ 0x10481c14
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Dispatches on a two-value selector, storing a parameter at offset 0x28 or calling a
 *   helper.
 * summary:
 *   Checks param_2 against 0x51000 and 0x51001. For 0x51000 it writes param_3 to
 *   *(param_1+0x28). For 0x51001 it calls format_service_notify_progress with param_1
 *   and param_3. Returns 0. This is virtual slot 5 of cls_105ab560.
 * @end */
uint32_t format_service_on_event(int param_1,int param_2,uint32_t param_3)

{
  if (param_2 == 0x51000) {
    *(uint32_t *)(param_1 + 0x28) = param_3;
  }
  else if (param_2 == 0x51001) {
    format_service_notify_progress(param_1,param_3);
  }
  return 0;
}

/* @k10d format_service_run_format @ 0x10481c40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores a pointer in the object, initializes a sub-structure, and conditionally invokes
 *   a virtual method with a fixed parameter.
 * summary:
 *   The function writes param_2 to offset 0x18 of the object pointed to by param_1. It
 *   calls dcf_reply_buf_reset on the sub-structure at offset 0x1c and
 *   format_service_format_drive with param_3, using the result to set a flag at
 *   offset 0x1c to 1 or 0. If the pointer at offset 0x18 is non-null, it performs a virtual
 *   call to slot 2 (offset 0x14) with the value 0x50000 and the sub-structure pointer as
 *   arguments.
 * @end */
void format_service_run_format(int param_1,uint32_t param_2,uint32_t param_3)

{
  int *piVar1;
  int iVar2;
  uint32_t *puVar3;
  
  *(uint32_t *)(param_1 + 0x18) = param_2;
  puVar3 = (uint32_t *)(param_1 + 0x1c);
  dcf_reply_buf_reset(puVar3);
  iVar2 = format_service_format_drive(param_1,param_3);
  if (iVar2 == 0) {
    *puVar3 = 1;
  }
  else {
    *puVar3 = 0;
  }
  piVar1 = *(int **)(param_1 + 0x18);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x50000,puVar3);
  }
  return;
}

/* @k10d format_service_format_drive @ 0x10481c96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_format_drive(int param_1, uint32_t param_x1)

{
  struct {
    int iStack_18;
    int iStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;  /* +0x0e */
  } _cfg_18;
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar1 = drive_mount_table_get_dev(*(void **)(param_1 + 8),(uint8_t *)(param_x1));
  iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj + iVar1);
  if ((iVar2 == 0) ||
     (iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].adj + iVar1), iVar2 != 0)) {
    uVar3 = 0;
  }
  else {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1,0);
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      _cfg_18.uStack_10 = *(uint32_t *)(iVar1 + 0x14);
      _cfg_18.uStack_c = *(uint16_t *)(iVar1 + 0x18);
      _cfg_18.uStack_a = *(uint16_t *)(iVar1 + 0x1a);
      _cfg_18.iStack_14 = param_1 + 4;
      _cfg_18.iStack_18 = iVar1;
      uVar3 = format_service_get_formatter(param_1,*(uint32_t *)(iVar1 + 0x10));
      uVar3 = fat_formatter_format((FatFormatter *)(uintptr_t)((void*)(uVar3)), &_cfg_18.iStack_18);
    }
  }
  return uVar3;
}

/* @k10d format_service_notify_progress @ 0x10481d3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_notify_progress(int param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  
  *(uint32_t *)(param_1 + 0x1c) = 3;
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + param_2;
  piVar1 = *(int **)(param_1 + 0x18);
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
              ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x50000,(uint32_t *)(param_1 + 0x1c));
  }
  return uVar2;
}

/* @k10d format_service_get_formatter @ 0x10481d78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_get_formatter(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(param_1 + 0x14);
  }
  else if (param_2 == 1) {
    uVar1 = *(uint32_t *)(param_1 + 0x10);
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0xc);
  }
  return uVar1;
}
