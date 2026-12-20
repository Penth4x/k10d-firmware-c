/* ---------------------------------------------------------------------------
 * dcf_req_router.c — DcfReqRouter (vtable 0x105aac00, 0x18 bytes, derives DcfReqHandler: routes DCF commands between media/host/fallback handlers), 30 functions (Unit 168)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_req_handler.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_status_ctx.h"
#include "dcf_req_router.h"

/* @k10d dcf_req_router_new @ 0x1047d15e
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105aac00; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aac00 (vtable 0x105aac00, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105aac00; returns param_1
 * @end */
uint32_t * dcf_req_router_new(cls_105aac00 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    dcf_req_handler_new((DcfReqHandler *)param_1);
    *param_1 = 0x105aac00/*ROM*/;
    param_1[1] = 0;
    param_1[3] = 0;
    dcf_req_handler_new((DcfReqHandler *)(param_1 + 4));
    param_1[5] = 0;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d dcf_req_router_delete @ 0x1047d1b2
 * name: verified (structural evidence: stores vtable 0x105aac00 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aac00 (vtable 0x105aac00): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aac00 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_req_router_delete(cls_105aac00 *param_1, uint param_2)

{
  if (param_1 != (cls_105aac00 *)0x0) {
    param_1->field_0x0 = 0x105aac00/*ROM*/;
    dcf_req_handler_delete((DcfReqHandler *)&param_1->base_105aacd8,2);
    dcf_req_handler_delete((DcfReqHandler *)&param_1->member_105aacd8_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dcf_req_router_init @ 0x1047d1f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 32-bit word from offset 8 of a helper's return value into the object at offset
 *   0x14.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer, reads the 32-bit value
 *   at offset 8 of that structure, and stores it into the calling object at offset 0x14.
 *   Returns 1 unconditionally. This is virtual slot 2 of cls_105aac00.
 * @end */
uint32_t dcf_req_router_init(cls_105aac00 *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x14 = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d dcf_req_router_start @ 0x1047d214
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_req_router_start(void)

{
  return 1;
}

/* @k10d dcf_req_router_stop @ 0x1047d218
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 168_settings_manager (address-natural: after dcf_req_router_start 0x1047d214)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dcf_req_router_stop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dcf_req_router_cmd_0x10000 @ 0x1047d21a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via a helper and invokes its virtual method slot 5 with two
 *   parameters.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and a value from param_3+0xc to obtain an
 *   object pointer. Performs a Cfront-style virtual call on slot 5 (offset 0x2c) of that
 *   object, passing the this-adjusted pointer, param_2, and param_3. The specific subsystem
 *   is not identifiable from the available information.
 * @end */
void dcf_req_router_cmd_0x10000(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,*(uint32_t *)(param_3 + 0xc));
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10001 @ 0x1047d244
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via a helper and invokes virtual slot 6 with two parameters.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and the value at param_3+0xc to obtain an
 *   object pointer. Performs a Cfront-style virtual call on slot 6 (offset 0x34) of that
 *   object, passing the this-adjusted object pointer, param_2, and param_3. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
void dcf_req_router_cmd_0x10001(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,*(uint32_t *)(param_3 + 0xc));
  (((vtbl_entry*)(*piVar1))[6].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[6].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10002 @ 0x1047d26e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via a helper and invokes virtual slot 7 with two arguments.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and a field at param_3+0xc to obtain an
 *   object pointer. Then performs a Cfront-style virtual call to slot 7 (offset 0x3c) on
 *   that object, passing the this-adjusted pointer, param_2, and param_3. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
void dcf_req_router_cmd_0x10002(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,*(uint32_t *)(param_3 + 0xc));
  (((vtbl_entry*)(*piVar1))[7].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[7].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10003 @ 0x1047d298
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via a helper and invokes a virtual method on it with two parameters.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and a value from param_3+0xc to obtain an
 *   object pointer. Then performs a Cfront-style virtual call to slot 8 (offset 0x44) of
 *   that object, passing the this-adjusted pointer, param_2, and param_3. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
void dcf_req_router_cmd_0x10003(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,*(uint32_t *)(param_3 + 0xc));
  (((vtbl_entry*)(*piVar1))[8].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[8].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10004 @ 0x1047d2c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10004(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint32_t auStack_18[1];
  
  puVar4 = (uint32_t *)auStack_18;
  piVar3 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  sVar1 = *(short *)(*piVar3 + 0x48);
  pcVar2 = *(code **)(*piVar3 + 0x4c);
  *puVar4 = param_5;
  (*pcVar2)((int)piVar3 + (int)sVar1,param_2,param_3,param_4,*puVar4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10005 @ 0x1047d2fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10005(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint32_t auStack_18[1];
  
  puVar4 = (uint32_t *)auStack_18;
  piVar3 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  sVar1 = *(short *)(*piVar3 + 0x50);
  pcVar2 = *(code **)(*piVar3 + 0x54);
  *puVar4 = param_5;
  (*pcVar2)((int)piVar3 + (int)sVar1,param_2,param_3,param_4,*puVar4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10006 @ 0x1047d332
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10006(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint32_t auStack_1c[2];
  
  puVar4 = (uint32_t *)auStack_1c;
  piVar3 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  sVar1 = *(short *)(*piVar3 + 0x58);
  pcVar2 = *(code **)(*piVar3 + 0x5c);
  *puVar4 = param_5;
  puVar4[1] = param_6;
  (*pcVar2)((int)piVar3 + (int)sVar1,param_2,param_3,param_4,*puVar4,puVar4[1]);
  return;
}

/* @k10d dcf_req_router_cmd_0x10007 @ 0x1047d36e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10007(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint32_t auStack_18[1];
  
  puVar4 = (uint32_t *)auStack_18;
  piVar3 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  sVar1 = *(short *)(*piVar3 + 0x60);
  pcVar2 = *(code **)(*piVar3 + 100);
  *puVar4 = param_5;
  (*pcVar2)((int)piVar3 + (int)sVar1,param_2,param_3,param_4,*puVar4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10009 @ 0x1047d3a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10009(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[13].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[13].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10008_a @ 0x1047d3d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10008_a(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[14].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[14].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10008_b @ 0x1047d3fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10008_b(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[15].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[15].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10032 @ 0x1047d42a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves two objects via helper functions and invokes a virtual method on each with the
 *   same two parameters.
 * summary:
 *   The function calls dcf_req_router_get_host_handler and dcf_req_router_get_media_or_fallback to obtain object
 *   pointers. It then performs Cfront-style virtual calls on each object, using vtable
 *   offsets 0x8c and 0x84 respectively, passing param_2 and param_3 as arguments. The this-
 *   pointer is adjusted by the short value stored at vtable offsets 0x88 and 0x80.
 * @end */
void dcf_req_router_cmd_0x10032(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_get_host_handler(param_1);
  (((vtbl_entry*)(*piVar1))[17].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[17].adj,param_2,param_3);
  piVar1 = (int *)dcf_req_router_get_media_or_fallback(param_1,param_3);
  (((vtbl_entry*)(*piVar1))[16].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[16].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10033 @ 0x1047d46e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10033(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_get_media_or_fallback(param_1,param_3);
  (((vtbl_entry*)(*piVar1))[17].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[17].adj,param_2,param_3);
  piVar1 = (int *)dcf_req_router_get_host_handler(param_1);
  (((vtbl_entry*)(*piVar1))[16].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[16].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10034 @ 0x1047d4b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10034(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[18].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[18].adj,param_2,param_3);
  return;
}

/* @k10d dcf_req_router_cmd_0x10036 @ 0x1047d4da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10036(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[19].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[19].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x1000a @ 0x1047d506
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object from a helper and invokes a virtual method with four arguments.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and param_3 to obtain a pointer to an
 *   object. Reads a this-adjustment (short) and a function pointer from offsets 0xa8 and
 *   0xac of the object. Invokes the virtual method with the adjusted this pointer and
 *   params 2-4. param_5 is stored on the stack but not used in the call.
 * @end */
void dcf_req_router_cmd_0x1000a(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint32_t auStack_18[1];
  
  puVar4 = (uint32_t *)auStack_18;
  piVar3 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  sVar1 = *(short *)(*piVar3 + 0xa8);
  pcVar2 = *(code **)(*piVar3 + 0xac);
  *puVar4 = param_5;
  (*pcVar2)((int)piVar3 + (int)sVar1,param_2,param_3,param_4,*puVar4);
  return;
}

/* @k10d dcf_req_router_cmd_0x1000b @ 0x1047d53e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object via a helper and invokes virtual method slot 45 with three
 *   parameters.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and param_3 to obtain an object pointer.
 *   Uses the Cfront virtual call idiom to invoke virtual slot 45 (offset 0xb4) on the
 *   returned object, passing the this-adjusted object pointer along with param_2, param_3,
 *   and param_4. The specific subsystem is not identifiable from the available information.
 * @end */
void dcf_req_router_cmd_0x1000b(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[22].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[22].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x1000c @ 0x1047d56a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x1000c(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint32_t auStack_18[1];
  
  puVar4 = (uint32_t *)auStack_18;
  piVar3 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  sVar1 = *(short *)(*piVar3 + 0xb8);
  pcVar2 = *(code **)(*piVar3 + 0xbc);
  *puVar4 = param_5;
  (*pcVar2)((int)piVar3 + (int)sVar1,param_2,param_3,param_4,*puVar4);
  return;
}

/* @k10d dcf_req_router_cmd_0x1000d @ 0x1047d5a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x1000d(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[24].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[24].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x1000e @ 0x1047d5ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object pointer and invokes a virtual method at vtable offset 0xcc with
 *   three arguments.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and param_3 to obtain an object pointer.
 *   Extracts the vtable from the object's first word and the this-adjustment from offset
 *   200 (0xc8). Invokes the virtual function at vtable slot 0xcc (slot 20) with the
 *   adjusted object pointer and params 2, 3, and 4. The specific subsystem is not
 *   identifiable from the available information.
 * @end */
void dcf_req_router_cmd_0x1000e(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[25].fn)
            ((int)piVar1 + (int)*(short *)(*piVar1 + 200),param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x10035 @ 0x1047d5fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x10035(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[20].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[20].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_cmd_0x1000f @ 0x1047d626
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_router_cmd_0x1000f(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[26].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[26].adj,param_2,param_3,param_4);
  return;
}

/* @k10d dcf_req_router_select_handler @ 0x1047d652
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state value via a helper and branches to one of two handlers based on the
 *   result.
 * summary:
 *   The function calls cpucom_status_ctx_get_field with the value at offset 0x14 of param_1
 *   and argument 1. If the result is 2, it calls cpucom_status_ctx_get_field again with
 *   argument 5. If that second call does not return 1, it invokes dcf_req_router_get_host_handler
 *   with param_1; otherwise, it invokes dcf_req_router_get_media_or_fallback with param_1 and param_2. The
 *   return value is passed through from the selected handler.
 * @end */
int dcf_req_router_select_handler(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), 1);
  if ((iVar1 == 2) && (iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((void *)(*(uint32_t *)(param_1 + 0x14))), 5), iVar1 != 1)) {
    iVar1 = dcf_req_router_get_host_handler((void *)param_1);
  }
  else {
    iVar1 = dcf_req_router_get_media_or_fallback((void *)param_1,param_2);
  }
  return iVar1;
}

/* @k10d dcf_req_router_get_media_or_fallback @ 0x1047d690
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
int dcf_req_router_get_media_or_fallback(void *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 < 1) {
    iVar1 = *(int *)((int)param_1 + param_2 * 4 + 8);
  }
  else {
    iVar1 = (int)param_1 + 0x10;
  }
  return iVar1;
}

/* @k10d dcf_req_router_get_host_handler @ 0x1047d6a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 0xc of the structure pointed to by param_1.
 * summary:
 *   This is a trivial accessor that dereferences param_1 + 0xc and returns the result in
 *   r4. It has no callees and performs no side effects. The specific meaning of the field
 *   at offset 0xc cannot be determined from this function alone without knowledge of the
 *   structure layout.
 * @end */
uint32_t dcf_req_router_get_host_handler(void *param_1)

{
  return *(uint32_t *)((int)param_1 + 0xc);
}
