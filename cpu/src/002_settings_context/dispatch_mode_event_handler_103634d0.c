/* @k10d dispatch_mode_event_handler_103634d0 @ 0x103634d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 002_settings_context (unit names are model-proposed)
 * purpose:
 *   Processes a mode/event code from param_2, updating object state fields and invoking
 *   virtual methods or helper functions based on the code value.
 * summary:
 *   The function branches on the first integer in param_2. For code 1, it stores the second
 *   parameter at offset 0x20c and, if a flag at 0x204 is clear, calls virtual slot 15 of an
 *   object pointer at offset 0x70, then calls virtual slot 14 with the result. For code 4,
 *   it validates the second parameter against a set of allowed values (0, 1, 3, 7, 10, 12,
 *   41) and either updates state fields at offsets 0x14, 0x15, and 0x16 and 0x210, or calls
 *   invoke_callback_at_8000439c or forward_param_to_global_offset. Codes 2 and others are
 *   ignored.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_event_handler_103634d0(cls_105575b0 *ctx, int *event)

{
  int event_code;
  int *sub_obj;
  uint sub_code;
  uint32_t rom_param;
  int sub_obj_vtbl;

  event_code = *event;
  if (event_code == 1) {
    ctx->field_0x20c = event[1];
    if (ctx->field_0x204 != 0) {
      return;
    }
    sub_obj = (int *)ctx->field_0x70;
    if (sub_obj == (int *)0x0) {
      return;
    }
    event_code = (((vtbl_entry *)(*sub_obj))[25].fn)((int)*(short *)(*sub_obj + 200) + (int)sub_obj);
    if (event_code == 0) {
      return;
    }
    sub_obj_vtbl = *(int *)ctx->field_0x70;
    (((vtbl_entry *)(sub_obj_vtbl))[24].fn)((int)ctx->field_0x70 + (int)((vtbl_entry *)(sub_obj_vtbl))[24].adj,
                                            event_code + -1);
    return;
  }
  if (event_code == 2) {
    return;
  }
  if (event_code != 4) {
    return;
  }
  sub_code = event[1];
  rom_param = _DAT_105bb5f4/*ROM*/;
  if (sub_code != 7) {
    if (sub_code < 8) {
      if (((sub_code != 0) && (sub_code != 1)) && (sub_code != 3)) {
        return;
      }
    }
    else if (sub_code != 10) {
      if (sub_code == 0xc) {
        if (ctx->field_0x204 == 0) {
          ctx->field_0x14 = 1;
          ctx->field_0x15 = 1;
        }
        if (ctx->field_0x16 == '\0') {
          return;
        }
        ctx->field_0x210 = event[1];
        invoke_callback_at_8000439c();
        return;
      }
      if (sub_code != 0x29) {
        return;
      }
      if (ctx->field_0x16 != '\0') {
        ctx->field_0x210 = 0x29;
        return;
      }
      if (DAT_800043a1/*SDRAM*/ != '\0') {
        rom_param = _DAT_105bb5f8/*ROM*/;
      }
      goto LAB_103635ea;
    }
  }
  if (ctx->field_0x16 != '\0') {
    ctx->field_0x210 = sub_code;
    return;
  }
LAB_103635ea:
  forward_param_to_global_offset(ctx, rom_param);
  return;
}
