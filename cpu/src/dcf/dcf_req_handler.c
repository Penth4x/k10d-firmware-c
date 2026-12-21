/* ---------------------------------------------------------------------------
 * dcf_req_handler.c — DcfReqHandler (vtable 0x105aacd8, 0x04 bytes: base DCF command/event request handler), 28 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "dcf_reply_buf.h"
#include "dcf_req_handler.h"

/* @k10d dcf_req_handler_new @ 0x1047d6ac
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105aacd8; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aacd8 (vtable 0x105aacd8, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105aacd8; returns param_1
 * @end */
DcfReqHandler *dcf_req_handler_new(DcfReqHandler *self)

{
  if ((self != (DcfReqHandler *)0x0) ||
     (self = (DcfReqHandler *)heap_alloc((void *)sizeof(DcfReqHandler)), self != (DcfReqHandler *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105aacd8/*ROM*/;
  }
  return self;
}

/* @k10d dcf_req_handler_delete @ 0x1047d6e0
 * name: verified (structural evidence: stores vtable 0x105aacd8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aacd8 (vtable 0x105aacd8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aacd8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_req_handler_delete(DcfReqHandler *self, uint flags)

{
  if (self != (DcfReqHandler *)0x0) {
    self->vtable = 0x105aacd8/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d dcf_req_handler_init @ 0x1047d716
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 168_settings_manager (address-natural: after dcf_req_handler_delete 0x1047d6e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dcf_req_handler_init(void)

{
  return 1;
}

/* @k10d dcf_req_handler_start @ 0x1047d71a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 168_settings_manager (address-natural: after dcf_req_handler_delete 0x1047d6e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dcf_req_handler_start(void)

{
  return 1;
}

/* @k10d dcf_req_handler_stop @ 0x1047d71e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 168_settings_manager (address-natural: after dcf_req_handler_delete 0x1047d6e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
DcfReqHandler *dcf_req_handler_stop(DcfReqHandler *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
}

/* @k10d dcf_req_handler_cmd_0x10000 @ 0x1047d720
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function passing the two input arguments and the constant 0x10000.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10000 as a third argument.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */
void dcf_req_handler_cmd_0x10000(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10000);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10001 @ 0x1047d72c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the given parameters and a fixed flag value of 0x10001.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10001 as a third parameter.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */
void dcf_req_handler_cmd_0x10001(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10001);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10002 @ 0x1047d738
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the two input arguments and a fixed constant 0x10002.
 * summary:
 *   The function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10002 as a third argument.
 *   No local state is modified and no other side effects are visible. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */
void dcf_req_handler_cmd_0x10002(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10002);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10003 @ 0x1047d744
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first two arguments and a constant third argument of
 *   0x10003.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10003 as the third argument.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */
void dcf_req_handler_cmd_0x10003(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10003);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10004 @ 0x1047d750
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first two arguments and a fixed third argument of
 *   0x10004.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10004 as the third argument.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */
void dcf_req_handler_cmd_0x10004(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10004);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10005 @ 0x1047d760
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x10005.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the literal 0x10005 as the third parameter. No
 *   other operations, side effects, or state changes are visible in this function. The role
 *   of dcf_req_handler_reply_unsupported and the meaning of 0x10005 are not determinable
 *   from the provided information.
 * @end */
void dcf_req_handler_cmd_0x10005(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10005);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10006 @ 0x1047d770
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards two arguments to a helper function with a fixed third parameter of 0x10006.
 * summary:
 *   This function is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing
 *   param_1 and param_2 through unchanged and supplying the constant 0x10006 as the third
 *   argument. It performs no other operations or side effects. The specific role of the
 *   helper and the meaning of the constant are not determinable from this code alone.
 * @end */
void dcf_req_handler_cmd_0x10006(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10006);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10007 @ 0x1047d780
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to a helper function with a third constant argument of
 *   0x10007.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the constant 0x10007 as the third parameter. No
 *   other operations, side effects, or state changes are visible in this function itself.
 *   The role of the callee and the meaning of the 0x10007 flag are not determinable from
 *   the provided information.
 * @end */
void dcf_req_handler_cmd_0x10007(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10007);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10009 @ 0x1047d790
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x10009.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the literal 0x10009 as the third parameter. No
 *   other operations, side effects, or state changes are visible in this function itself.
 *   The role of dcf_req_handler_reply_unsupported and the meaning of 0x10009 are not
 *   determinable from the provided information.
 * @end */
void dcf_req_handler_cmd_0x10009(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10009);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10008_a @ 0x1047d79c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with the two input arguments and a fixed constant 0x10008.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10008 as a third argument.
 *   No other operations, side effects, or state changes are visible in this function
 *   itself. The role of the underlying helper is not described, so the camera subsystem
 *   cannot be determined from this code alone.
 * @end */
void dcf_req_handler_cmd_0x10008_a(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10008);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10008_b @ 0x1047d7a8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first two arguments and a constant third argument of
 *   0x10008.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10008 as a third argument.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */
void dcf_req_handler_cmd_0x10008_b(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10008);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10032 @ 0x1047d7b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x10032.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the fixed value 0x10032 as the third parameter.
 *   No other operations, side effects, or state changes are visible in this function. The
 *   role of dcf_req_handler_reply_unsupported and the meaning of 0x10032 are not
 *   determinable from the provided information.
 * @end */
void dcf_req_handler_cmd_0x10032(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10032);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10033 @ 0x1047d7c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x10033.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the immediate value 0x10033 as the third
 *   parameter. No other operations, side effects, or state changes are visible in this
 *   function itself. The role of the callee and the meaning of the constant are not
 *   determinable from the provided information.
 * @end */
void dcf_req_handler_cmd_0x10033(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10033);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10034 @ 0x1047d7cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument 0x10034.
 * summary:
 *   This is a thin wrapper that passes param_1 and param_2 through to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x10034 as a third parameter.
 *   No other operations, side effects, or state changes are visible in this function. The
 *   role of dcf_req_handler_reply_unsupported is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
void dcf_req_handler_cmd_0x10034(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10034);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10036 @ 0x1047d7d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x10036.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the fixed value 0x10036 as the third parameter.
 *   No other operations, side effects, or state changes are visible in this function
 *   itself. The role of dcf_req_handler_reply_unsupported and the meaning of 0x10036 are not
 *   determinable from the provided information.
 * @end */
void dcf_req_handler_cmd_0x10036(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10036);
  return;
}

/* @k10d dcf_req_handler_cmd_0x10035 @ 0x1047d7e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument 0x10035.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the immediate value 0x10035 as the third
 *   parameter. No other operations, side effects, or state changes are visible in this
 *   function. The role of dcf_req_handler_reply_unsupported and the meaning of 0x10035 are
 *   not determinable from the provided information.
 * @end */
void dcf_req_handler_cmd_0x10035(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x10035);
  return;
}

/* @k10d dcf_req_handler_cmd_0x1000a @ 0x1047d7f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x1000a.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the literal 0x1000a as the third parameter. No
 *   other operations, side effects, or state changes are visible in this function itself.
 *   The role of the callee is unknown, so the camera subsystem cannot be inferred.
 * @end */
void dcf_req_handler_cmd_0x1000a(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x1000a);
  return;
}

/* @k10d dcf_req_handler_cmd_0x1000b @ 0x1047d800
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument of 0x1000b.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 through unchanged and supplying the literal 0x1000b as the third parameter. No
 *   other operations, side effects, or state changes are visible in this function itself.
 *   The role of dcf_req_handler_reply_unsupported is unknown, so the camera subsystem cannot
 *   be determined from this code alone.
 * @end */
void dcf_req_handler_cmd_0x1000b(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x1000b);
  return;
}

/* @k10d dcf_req_handler_cmd_0x1000c @ 0x1047d80c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a fixed third
 *   parameter of 0x1000c.
 * summary:
 *   This is a thin wrapper that passes param_1 and param_2 through to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x1000c as the third argument.
 *   No other operations, side effects, or state changes are visible in this function. The
 *   role of dcf_req_handler_reply_unsupported is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
void dcf_req_handler_cmd_0x1000c(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x1000c);
  return;
}

/* @k10d dcf_req_handler_cmd_0x1000d @ 0x1047d81c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards two arguments to a helper, appending the constant 0x1000d as a third
 *   parameter.
 * summary:
 *   This function is a thin wrapper that calls dcf_req_handler_reply_unsupported with
 *   param_1, param_2, and the immediate value 0x1000d. It performs no other operations and
 *   returns void. The role of the callee and the meaning of the constant are not
 *   determinable from the provided information.
 * @end */
void dcf_req_handler_cmd_0x1000d(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x1000d);
  return;
}

/* @k10d dcf_req_handler_cmd_0x1000e @ 0x1047d828
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dcf_req_handler_reply_unsupported with a third constant
 *   argument 0x1000e.
 * summary:
 *   This is a thin wrapper that calls dcf_req_handler_reply_unsupported, passing param_1 and
 *   param_2 unchanged and appending the constant 0x1000e as a third parameter. No other
 *   operations, side effects, or state changes are visible in this function itself. The
 *   role of dcf_req_handler_reply_unsupported is unknown, so the camera subsystem cannot be
 *   determined from this code alone.
 * @end */
void dcf_req_handler_cmd_0x1000e(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x1000e);
  return;
}

/* @k10d dcf_req_handler_cmd_0x1000f @ 0x1047d834
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the first two arguments and a fixed third argument of 0x1000f.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   dcf_req_handler_reply_unsupported, appending the constant 0x1000f as the third
 *   parameter. No other operations or side effects are visible in the pseudocode.
 * @end */
void dcf_req_handler_cmd_0x1000f(DcfReqHandler *self, int *resp_sink)

{
  dcf_req_handler_reply_unsupported(self, resp_sink, 0x1000f);
  return;
}

/* @k10d dcf_req_handler_reply_unsupported @ 0x1047d840
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
void dcf_req_handler_reply_unsupported(DcfReqHandler *self, int *resp_sink, uint32_t cmd_id)

{
  uint32_t auStack_1c[2];
  (void)self;

  dcf_reply_buf_new((DcfReplyBuf *)&auStack_1c[0]);
  auStack_1c[0] = 1;
  auStack_1c[1] = 0x14;
  (((vtbl_entry*)(*resp_sink))[2].fn)((int)((vtbl_entry*)(*resp_sink))[2].adj + (int)resp_sink,cmd_id,&auStack_1c[0])
  ;
  dcf_reply_buf_delete((DcfReplyBuf *)&auStack_1c[0],2);
  return;
}
