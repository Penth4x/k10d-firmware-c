/* CpucomCameraChannel (cls_105a7640, 0x48 B, 85 methods) — Companion CPUCOM Camera/Shooting Command Channel (0x80..0xd6). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_d1_packet.h"
#include "cpucom_be16_req.h"
#include "cpucom_camera_channel.h"
#include "cpucom_cam_cmd_handler.h"
#include "async_listener_slot.h"

/* @k10d cpucom_cam_channel_new @ 0x10462b3a
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105a7640; returns param_1)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7640 (vtable 0x105a7640, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x105a7640; returns param_1
 * @end */
CpucomCameraChannel *cpucom_cam_channel_new(CpucomCameraChannel *self)
{
  if ((self != NULL) ||
      (self = (CpucomCameraChannel *)heap_alloc((void *)sizeof(CpucomCameraChannel)), self != NULL)) {
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0x100, 0x100);
    self->vtable = 0x105a7640u/*ROM*/;
    self->reply_vtable = 0x105a76d0u/*ROM*/;
  }
  return self;
}

/* @k10d cpucom_cam_channel_delete @ 0x10462b80
 * name: verified (structural evidence: stores vtable 0x105a7640 to *this; heap_free(this) under (param_2 & 1))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7640 (vtable 0x105a7640): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7640 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_cam_channel_delete(CpucomCameraChannel *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7640u/*ROM*/;
    self->reply_vtable = 0x105a76d0u/*ROM*/;
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_cam_register_cmds @ 0x10462bc0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_cam_register_cmds(CpucomCameraChannel *self)
{
  int i;
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  for (i = 0; i < 79; i++) {
    cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)(self), (uint)*(byte *)(i * 2 + 0x105a7466/*ROM*/));
  }
}

/* @k10d cpucom_cam_cmd_0x80 @ 0x10462c28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a single initialization routine on the given object pointer with fixed default
 *   arguments.
 * summary:
 *   The function takes a single pointer argument and passes it, along with a pointer to the
 *   next element, zero, NULL, and zero, to cpucom_cam_send_cmd. It acts as a
 *   thin wrapper or convenience constructor for the object pointed to by param_1. No other
 *   side effects or memory operations are visible in this function itself.
 * @end */
void cpucom_cam_cmd_0x80(CpucomCameraChannel *self)
{
  cpucom_cam_send_cmd(self,self->reply_ctx,0,(void *)0x0,0);
  return;
}

/* @k10d cpucom_cam_cmd_0x81 @ 0x10462c46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 1, NULL, and 0.
 * summary:
 *   This function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer itself as the first argument, the
 *   next pointer as the second, the constant 1 as the third, a NULL pointer as the fourth,
 *   and 0 as the fifth. No other operations or side effects are visible in this function.
 * @end */
void cpucom_cam_cmd_0x81(CpucomCameraChannel *self)
{
  cpucom_cam_send_cmd(self,self->reply_ctx,1,(void *)0x0,0);
  return;
}

/* @k10d cpucom_cam_cmd_0x82 @ 0x10462c64
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Sets a boolean flag at offset 4 of the structure pointed to by param_1.
 * summary:
 *   The function calls cpucom_cam_send_cmd with the base pointer, a pointer to
 *   the second field (offset 4), a length of 2, and a local variable containing the boolean
 *   result of param_2 != 0. It returns the result of the callee. The role of
 *   cpucom_cam_send_cmd is unknown, but the arguments suggest a generic memory
 *   write or field update operation.
 * @end */
int cpucom_cam_cmd_0x82(CpucomCameraChannel *self,int arg1)
{
  int ret;
  uint8_t uStack_9;
  
  uStack_9 = arg1 != 0;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,2,&uStack_9,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x83 @ 0x10462c8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a second argument on the stack and forwards it to a helper function.
 * summary:
 *   Stores param_2 into a local stack variable, then calls cpucom_cam_send_cmd
 *   with param_1, param_1+1, the constant 3, a pointer to the stack variable, and 0.
 *   Returns the helper's result directly. The role of cpucom_cam_send_cmd is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
int cpucom_cam_cmd_0x83(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,3,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x84 @ 0x10462cb2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a second argument on the stack and forwards both to a helper function.
 * summary:
 *   Stores param_2 into a local stack variable and calls cpucom_cam_send_cmd
 *   with param_1, param_1+1, the constant 4, a pointer to the stack variable, and 0.
 *   Returns the helper's result directly. The role of cpucom_cam_send_cmd is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
int cpucom_cam_cmd_0x84(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,4,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x85_buf @ 0x10462cd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Passes a stack-stored parameter to cpucom_cam_send_cmd and returns its
 *   result.
 * summary:
 *   Stores param_2 on the stack, then calls cpucom_cam_send_cmd with param_1,
 *   param_1+1, the constant 5, a pointer to the stack value, and 0. Returns the callee's
 *   return value directly. No other side effects are visible.
 * @end */
int cpucom_cam_cmd_0x85_buf(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,5,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x85 @ 0x10462cfa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 5, param_2, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   cpucom_cam_send_cmd, adding the constant 5 as the third argument and 0 as
 *   the fifth. The return value of the callee is passed directly back to the caller. No
 *   other side effects or memory operations are visible in this function.
 * @end */
int cpucom_cam_cmd_0x85(CpucomCameraChannel *self,void *arg1)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,5,arg1,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x87 @ 0x10462d18
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs three parameters into a local buffer and passes them to a lower-level
 *   transmission routine.
 * summary:
 *   The function constructs a 3-byte payload on the stack from param_2 and the lower 16
 *   bits of param_3. It then calls cpucom_cam_send_cmd with param_1, a pointer
 *   to param_1+1, the constant 7, the stack buffer, and 0. The return value of the callee
 *   is returned directly. Without knowledge of cpucom_cam_send_cmd, the specific
 *   subsystem (e.g., SPI, UART, or companion chip) cannot be determined.
 * @end */
int cpucom_cam_cmd_0x87(CpucomCameraChannel *self,uint8_t arg1,uint32_t arg2)
{
  struct {
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_b;
  int ret;
  _cfg_b.uStack_a = (uint8_t)((uint)arg2 >> 8);
  _cfg_b.uStack_9 = (uint8_t)arg2;
  _cfg_b.uStack_b = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,7,&_cfg_b.uStack_b,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x88 @ 0x10462d42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes two bytes from param_2 into the second word of the structure pointed to by
 *   param_1 via a helper.
 * summary:
 *   The function places param_2 on the stack and calls cpucom_cam_send_cmd with
 *   param_1, param_1+1, a length of 8, a pointer to the stack variable, and 0. It returns
 *   the result of the helper call. The specific role of cpucom_cam_send_cmd is
 *   unknown, so the exact data being written cannot be determined.
 * @end */
int cpucom_cam_cmd_0x88(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,8,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x89 @ 0x10462d66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 9, NULL, and 0, returning
 *   the result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer as the first argument, the next
 *   pointer (param_1 + 1) as the second, the constant 9 as the third, a null pointer as the
 *   fourth, and 0 as the fifth. It returns the value from the callee directly. The specific
 *   role of cpucom_cam_send_cmd is unknown, so the subsystem cannot be
 *   determined.
 * @end */
int cpucom_cam_cmd_0x89(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,9,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x8a @ 0x10462d84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs two byte parameters into a stack buffer and passes it to a helper function.
 * summary:
 *   The function stores param_2 and param_3 into a local stack buffer. It then calls
 *   cpucom_cam_send_cmd with param_1, param_1+1, the constant 10, the stack
 *   buffer, and 0. The return value of the callee is returned directly. The specific role
 *   of the helper and the meaning of the constant 10 are unknown.
 * @end */
int cpucom_cam_cmd_0x8a(CpucomCameraChannel *self,uint8_t arg1,uint8_t arg2)
{
  int ret;
  uint8_t auStack_a[2];
  
  auStack_a[0] = arg1;
  auStack_a[1] = arg2;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,10,&auStack_a[0],0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x8b @ 0x10462da8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0xb, a stack
 *   pointer offset, and 0.
 * summary:
 *   The function stores param_2 on the stack, then invokes cpucom_cam_send_cmd
 *   with five arguments: param_1, param_1 + 1, the constant 0xb, a pointer to a stack
 *   location (offset by 3 bytes), and 0. It returns the result of that call directly. The
 *   specific role of cpucom_cam_send_cmd is unknown, so the behavior is
 *   described mechanically as a wrapper around that call.
 * @end */
int cpucom_cam_cmd_0x8b(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0xb,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x8c @ 0x10462dcc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a second argument on the stack and forwards it to a helper function.
 * summary:
 *   Stores param_2 into a local stack variable and passes a pointer to its third byte as
 *   the fourth argument to cpucom_cam_send_cmd. The first argument is passed as
 *   both the first and second parameters (param_1 and param_1+1), with 0xc as the third and
 *   0 as the fifth. Returns the result of the callee directly.
 * @end */
int cpucom_cam_cmd_0x8c(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0xc,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x8d @ 0x10462df0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Sets a boolean flag at offset 0xd in the structure pointed to by param_1.
 * summary:
 *   The function calls cpucom_cam_send_cmd with the base pointer, a pointer to
 *   offset 0xd, the value 0xd, a pointer to a local variable containing the boolean result
 *   of (param_2 != 0), and 0. It returns the result of the callee. The role of
 *   cpucom_cam_send_cmd is unknown, but the arguments suggest a generic field
 *   setter or property update operation.
 * @end */
int cpucom_cam_cmd_0x8d(CpucomCameraChannel *self,int arg1)
{
  int ret;
  uint8_t uStack_9;
  
  uStack_9 = arg1 != 0;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0xd,&uStack_9,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x8e @ 0x10462e1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs two parameters into a stack buffer and passes it to a helper function.
 * summary:
 *   The function constructs a small stack-allocated structure containing a boolean derived
 *   from param_2 and the raw value of param_3. It then calls cpucom_cam_send_cmd
 *   with param_1, a pointer to param_1+1, the constant 0xe, a pointer to this stack
 *   structure, and 0. The return value of the callee is returned directly. The specific
 *   role of cpucom_cam_send_cmd is unknown, so the subsystem cannot be
 *   determined.
 * @end */
int cpucom_cam_cmd_0x8e(CpucomCameraChannel *self,int arg1,uint8_t arg2)
{
  int ret;
  uint8_t auStack_a[2];
  
  auStack_a[0] = arg1 != 0;
  auStack_a[1] = arg2;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0xe,&auStack_a[0],0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x8f @ 0x10462e46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0xf, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments: the next pointer
 *   (param_1 + 1), the constant 0xf, a null pointer, and zero. It returns the callee's
 *   return value directly. No other side effects or state modifications are visible in this
 *   function.
 * @end */
int cpucom_cam_cmd_0x8f(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0xf,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x90 @ 0x10462e64
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x10, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments: the next pointer
 *   (param_1 + 1), the constant 0x10, a null pointer, and zero. It returns the callee's
 *   return value directly. No other side effects or global accesses are visible.
 * @end */
int cpucom_cam_cmd_0x90(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x10,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x91 @ 0x10462e7c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x11, NULL, and 0,
 *   returning its result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next pointer (param_1 +
 *   1) as the first two arguments, followed by the constant 0x11, a NULL pointer, and 0.
 *   The return value of the callee is returned directly. No other side effects or global
 *   accesses are visible.
 * @end */
int cpucom_cam_cmd_0x91(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x11,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x92 @ 0x10462e94
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs a 16-bit value from param_2 into a stack buffer and passes it to
 *   cpucom_cam_send_cmd with a fixed length of 0x12.
 * summary:
 *   The function extracts the low and high bytes of param_2 into local stack variables
 *   auStack_a[1] and auStack_a[0]. It then calls cpucom_cam_send_cmd with param_1,
 *   param_1 + 1, the constant 0x12, a pointer to the stack buffer, and param_3. The return
 *   value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the broader subsystem context cannot be
 *   determined.
 * @end */
int cpucom_cam_cmd_0x92(CpucomCameraChannel *self,uint32_t arg1,int arg2)
{
  int ret;
  uint8_t auStack_a[2];
  
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  auStack_a[1] = (uint8_t)arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x12,&auStack_a[0],arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x93 @ 0x10462eb6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Splits a 16-bit parameter into two bytes and passes them to a helper function.
 * summary:
 *   The function takes a pointer and a 16-bit value. It stores the low and high bytes of
 *   the value on the stack and calls cpucom_cam_send_cmd with the pointer, a
 *   pointer to the next element, the constant 0x13, a pointer to the stack bytes, and 0. It
 *   returns the result of the helper call.
 * @end */
int cpucom_cam_cmd_0x93(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)arg1;
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x13,&auStack_a[0],0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x94 @ 0x10462ed8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a second argument on the stack and forwards it to cpucom_cam_send_cmd
 *   with fixed offsets.
 * summary:
 *   Stores param_2 into a local stack slot, then calls cpucom_cam_send_cmd with
 *   param_1, param_1+1, 0x14, a pointer to the stack slot (offset +3), and 0. Returns the
 *   callee's result. No camera-specific behavior is evident from the pseudocode or the
 *   single unnamed callee.
 * @end */
int cpucom_cam_cmd_0x94(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x14,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x95 @ 0x10462ef6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x15, a stack pointer
 *   offset, and 0.
 * summary:
 *   The function stores param_2 on the stack and passes a pointer to it (offset by 3) as
 *   the fourth argument to cpucom_cam_send_cmd. It returns the result of that
 *   call directly. The specific role of cpucom_cam_send_cmd is unknown, so the
 *   behavior is described mechanically as a wrapper call with specific constant and pointer
 *   arguments.
 * @end */
int cpucom_cam_cmd_0x95(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x15,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x96 @ 0x10462f14
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Sets a boolean flag at offset 0x16 in the structure pointed to by param_1.
 * summary:
 *   The function calls cpucom_cam_send_cmd with the base pointer, a pointer to
 *   offset 0x16 (param_1 + 1), the offset value 0x16, a boolean derived from param_2, and
 *   0. It returns the result of the callee. The specific role of the flag or the structure
 *   is not determinable from the provided pseudocode and unknown callee.
 * @end */
int cpucom_cam_cmd_0x96(CpucomCameraChannel *self,int arg1)
{
  int ret;
  uint8_t uStack_9;
  
  uStack_9 = arg1 != 0;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x16,&uStack_9,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x97 @ 0x10462f38
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x17, a stack pointer,
 *   and 0, returning the result.
 * summary:
 *   The function stores param_2 on the stack and passes a pointer to it (offset by 3) as
 *   the fourth argument to cpucom_cam_send_cmd. It forwards the return value of
 *   the callee directly. The specific role of cpucom_cam_send_cmd is unknown, so
 *   the behavior is described mechanically as a wrapper call.
 * @end */
int cpucom_cam_cmd_0x97(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x17,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x98 @ 0x10462f56
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, size 0x18, null, and 0,
 *   returning the result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer itself, the next pointer (param_1
 *   + 1), the constant 0x18, a null pointer, and 0 as arguments. It returns the value
 *   returned by cpucom_cam_send_cmd directly. No other side effects or global
 *   accesses are visible in the pseudocode.
 * @end */
int cpucom_cam_cmd_0x98(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x18,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x99 @ 0x10462f6e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x19, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments: the next pointer
 *   (param_1 + 1), the constant 0x19, a null pointer, and zero. It returns the callee's
 *   return value directly. The specific role of cpucom_cam_send_cmd is unknown,
 *   so the camera subsystem cannot be determined.
 * @end */
int cpucom_cam_cmd_0x99(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x19,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x9a @ 0x10462f86
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x1a, NULL, and 0,
 *   returning its result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with a fixed set of constants (0x1a, NULL, 0). It
 *   returns the callee's return value directly. No other side effects or state
 *   modifications are visible in this function.
 * @end */
int cpucom_cam_cmd_0x9a(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x1a,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x9b @ 0x10462f9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes cpucom_cam_send_cmd with param_1, param_1+1, 0x1b, NULL, and 0,
 *   returning its result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments. It returns the value
 *   produced by the callee directly. No other side effects or memory accesses are visible
 *   in this function.
 * @end */
int cpucom_cam_cmd_0x9b(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x1b,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x9c @ 0x10462fb6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, a pointer offset by one, and a size of 0x1c.
 * summary:
 *   The function takes a single pointer argument and passes it, along with a pointer to the
 *   next element (param_1 + 1), the constant 0x1c, a null pointer, and zero, to
 *   cpucom_cam_send_cmd. It returns the result of that call directly. The
 *   specific role of the helper and the meaning of the 0x1c size are not determinable from
 *   the provided context.
 * @end */
int cpucom_cam_cmd_0x9c(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x1c,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x9d @ 0x10462fce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x1d, NULL, and 0,
 *   returning its result.
 * summary:
 *   This function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next integer as the first
 *   two arguments, followed by the constant 0x1d (29), a null pointer, and zero. The return
 *   value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the subsystem cannot be determined.
 * @end */
int cpucom_cam_cmd_0x9d(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x1d,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x9e @ 0x10462fe6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x1e, NULL, and 0,
 *   returning the result.
 * summary:
 *   This function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next integer in memory as
 *   the first two arguments, followed by the constant 0x1e (30), a null pointer, and zero.
 *   The return value of the callee is passed directly back to the caller.
 * @end */
int cpucom_cam_cmd_0x9e(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x1e,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0x9f @ 0x10462ffe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x1f, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments: the next pointer
 *   (param_1 + 1), the constant 0x1f (31), a NULL pointer, and 0. It returns the callee's
 *   return value directly. The specific role of cpucom_cam_send_cmd is unknown,
 *   so the wrapper's behavior is purely mechanical forwarding.
 * @end */
int cpucom_cam_cmd_0x9f(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x1f,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xa0 @ 0x10463016
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Passes a 16-bit value from param_2 to cpucom_cam_send_cmd along with param_1
 *   and fixed constants.
 * summary:
 *   The function stores the low and high bytes of param_2 into a local stack buffer. It
 *   then calls cpucom_cam_send_cmd with param_1, param_1+1, the constant 0x20, a
 *   pointer to the stack buffer, and 0. The return value of the callee is returned
 *   directly. The specific role of cpucom_cam_send_cmd is unknown, so the
 *   behavior is described mechanically.
 * @end */
int cpucom_cam_cmd_0xa0(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)arg1;
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x20,&auStack_a[0],0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xa1 @ 0x10463038
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into a local 2-byte buffer and passes it to
 *   cpucom_cam_send_cmd with fixed arguments.
 * summary:
 *   The function places the low and high bytes of param_2 into a stack buffer
 *   (auStack_a[0]/auStack_a[1]). It then calls cpucom_cam_send_cmd with param_1,
 *   param_1+1, the constant 0x21, a pointer to the stack buffer, and 0. The role of
 *   cpucom_cam_send_cmd is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */
void cpucom_cam_cmd_0xa1(CpucomCameraChannel *self,uint32_t arg1)
{
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)arg1;
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  cpucom_cam_send_cmd(self,self->reply_ctx,0x21,&auStack_a[0],0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa2 @ 0x1046305a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs a 16-bit value from param_2 onto the stack and passes it to
 *   cpucom_cam_send_cmd with a fixed 0x22 argument.
 * summary:
 *   The function stores the low and high bytes of param_2 into local stack variables
 *   auStack_a[1] and auStack_a[0]. It then calls cpucom_cam_send_cmd with param_1,
 *   param_1+1, the constant 0x22, a pointer to the stack variables, and 0. The callee
 *   cpucom_cam_send_cmd is not named, so the specific subsystem role is unknown.
 * @end */
void cpucom_cam_cmd_0xa2(CpucomCameraChannel *self,uint32_t arg1)
{
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)arg1;
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  cpucom_cam_send_cmd(self,self->reply_ctx,0x22,&auStack_a[0],0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa3 @ 0x1046307c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x23, NULL, and 0.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer itself as the first argument, the
 *   next pointer as the second, the constant 0x23 as the third, a NULL pointer as the
 *   fourth, and 0 as the fifth. No other operations or side effects are visible in this
 *   function.
 * @end */
void cpucom_cam_cmd_0xa3(CpucomCameraChannel *self)
{
  cpucom_cam_send_cmd(self,self->reply_ctx,0x23,(void *)0x0,0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa4 @ 0x10463094
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 139_cpucom_dispatch (address-natural: after cpucom_cam_cmd_0xa3 0x1046307c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_cam_cmd_0xa4(CpucomCameraChannel *self,uint32_t arg1)
{
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  cpucom_cam_send_cmd(self,self->reply_ctx,0x24,(void *)((int)&uStack_4 + 3),0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa5 @ 0x104630b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 139_cpucom_dispatch (address-natural: after cpucom_cam_cmd_0xa4 0x10463096)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int cpucom_cam_cmd_0xa5(CpucomCameraChannel *self,uint32_t arg1)
{
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  return cpucom_cam_send_cmd(self,self->reply_ctx,0x25,(void *)((int)&uStack_4 + 3),0);
}

/* @k10d cpucom_cam_cmd_0xa6 @ 0x104630d0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs a 16-bit value from param_2 into a local buffer and passes it to
 *   cpucom_cam_send_cmd with a fixed length of 0x26.
 * summary:
 *   The function stores the low and high bytes of param_2 into a stack buffer. It then
 *   calls cpucom_cam_send_cmd with param_1, param_1+1, the constant 0x26, the
 *   pointer to the stack buffer, and 0. The specific role of cpucom_cam_send_cmd
 *   is unknown, so the broader subsystem context cannot be determined.
 * @end */
void cpucom_cam_cmd_0xa6(CpucomCameraChannel *self,uint32_t arg1)
{
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)arg1;
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  cpucom_cam_send_cmd(self,self->reply_ctx,0x26,&auStack_a[0],0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa7 @ 0x104630f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Stores param_2 on the stack and calls cpucom_cam_send_cmd with param_1, a
 *   derived pointer, 0x27, and a stack address.
 * summary:
 *   The function places its second argument into a local stack variable. It then invokes
 *   cpucom_cam_send_cmd, passing param_1 as the first argument, param_1+1 as the
 *   second, the constant 0x27 as the third, a pointer to the stack variable (offset by 3)
 *   as the fourth, and 0 as the fifth. The role of cpucom_cam_send_cmd is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
void cpucom_cam_cmd_0xa7(CpucomCameraChannel *self,uint32_t arg1)
{
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  cpucom_cam_send_cmd(self,self->reply_ctx,0x27,(char *)((int)&uStack_4 + 3),0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa8 @ 0x10463110
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, a pointer offset by 4, a size of
 *   0x28, a stack pointer, and 0.
 * summary:
 *   The function stores param_2 on the stack and then invokes
 *   cpucom_cam_send_cmd. The arguments passed are param_1, param_1 + 1 (which is
 *   +4 bytes), the constant 0x28, a pointer to the stack location of param_2 (adjusted by 3
 *   bytes), and 0. The role of cpucom_cam_send_cmd is unknown, so the specific
 *   behavior is a wrapper around that call.
 * @end */
void cpucom_cam_cmd_0xa8(CpucomCameraChannel *self,uint32_t arg1)
{
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  cpucom_cam_send_cmd(self,self->reply_ctx,0x28,(char *)((int)&uStack_4 + 3),0);
  return;
}

/* @k10d cpucom_cam_cmd_0xa9 @ 0x1046312e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x29, NULL, and 0,
 *   returning its result.
 * summary:
 *   This function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next integer in memory as
 *   the first two arguments, followed by the constant 0x29, a null pointer, and zero. The
 *   return value of the callee is returned directly to the caller.
 * @end */
int cpucom_cam_cmd_0xa9(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x29,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb0 @ 0x10463146
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, its next element, and fixed constants 0x2a, 0,
 *   and 0.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   cpucom_cam_send_cmd. It passes the pointer as the first argument, the
 *   pointer incremented by one as the second argument, and the constants 0x2a, 0, and 0 as
 *   the remaining arguments. It returns the result of this call directly. The specific role
 *   of cpucom_cam_send_cmd is unknown, so the subsystem cannot be determined.
 * @end */
int cpucom_cam_cmd_0xb0(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x2a,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb1 @ 0x1046315e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs four parameters into a stack buffer and passes it to a helper function.
 * summary:
 *   The function takes four parameters and packs them into a local stack buffer. It then
 *   calls cpucom_cam_send_cmd with the first parameter, a pointer to the second
 *   parameter, the constant 0x2b, a pointer to the packed stack buffer, and 0. The return
 *   value of the callee is returned directly. The specific role of the packed data and the
 *   callee is not determinable from the provided context.
 * @end */
int cpucom_cam_cmd_0xb1(CpucomCameraChannel *self,uint32_t arg1,uint32_t arg2,uint32_t arg3)
{
  struct {
    uint8_t uStack_e;
    uint8_t uStack_d;
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_e;
  int ret;
  _cfg_e.uStack_e = (uint8_t)((uint)arg1 >> 8);
  _cfg_e.uStack_d = (uint8_t)arg1;
  _cfg_e.uStack_9 = (uint8_t)arg3;
  _cfg_e.uStack_c = (uint8_t)((uint)arg2 >> 8);
  _cfg_e.uStack_a = (uint8_t)((uint)arg3 >> 8);
  _cfg_e.uStack_b = _cfg_e.uStack_d;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x2b,&_cfg_e.uStack_e,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb2 @ 0x1046318e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x2c, NULL, and 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with a fixed offset pointer (param_1 + 1), the
 *   constant 0x2c (44), a NULL pointer, and 0. It returns the callee's return value
 *   directly. The role of cpucom_cam_send_cmd is unknown, so the specific
 *   subsystem cannot be determined.
 * @end */
int cpucom_cam_cmd_0xb2(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x2c,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb3 @ 0x104631a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs four byte parameters into a stack buffer and passes it to a helper function.
 * summary:
 *   The function stores param_2 through param_5 into a local stack array. It then calls
 *   cpucom_cam_send_cmd with param_1, param_1+1, the constant 0x2d, a pointer to
 *   the stack buffer, and 0. The caller is cpucom_cam_cmd_handler_dispatch. The specific role
 *   of the helper and the meaning of the constant 0x2d are not determinable from the
 *   provided context.
 * @end */
int cpucom_cam_cmd_0xb3(CpucomCameraChannel *self,uint8_t arg1,uint8_t arg2,uint8_t arg3, uint8_t arg4)
{
  struct {
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_c;
  _cfg_c.uStack_9 = arg4;
  _cfg_c.uStack_c = arg1;
  _cfg_c.uStack_b = arg2;
  _cfg_c.uStack_a = arg3;
  return cpucom_cam_send_cmd(self,self->reply_ctx,0x2d,&_cfg_c.uStack_c,0);
}

/* @k10d cpucom_cam_cmd_0xb4 @ 0x104631ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, a pointer offset by one, and a small constant.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   cpucom_cam_send_cmd. It passes the original pointer as the first argument,
 *   the pointer incremented by one (param_1 + 1) as the second argument, the constant 0x2e
 *   as the third, a null pointer as the fourth, and zero as the fifth. It returns the
 *   result of this call directly. The specific role of the helper and the meaning of the
 *   constant 0x2e are not determinable from this code alone.
 * @end */
int cpucom_cam_cmd_0xb4(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x2e,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb5 @ 0x104631e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x2f, NULL, and 0,
 *   returning the result.
 * summary:
 *   This function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next integer in memory as
 *   the first two arguments, followed by the constant 0x2f (47), a null pointer, and zero.
 *   The return value of the callee is returned directly to the caller.
 * @end */
int cpucom_cam_cmd_0xb5(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x2f,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb6 @ 0x104631fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, its next element, and fixed constants 0x30, 0,
 *   and 0.
 * summary:
 *   This function is a thin wrapper that invokes cpucom_cam_send_cmd. It passes
 *   param_1 as the first argument, param_1 + 1 as the second, and the constants 0x30, NULL,
 *   and 0 as the remaining arguments. It returns the result of the callee directly. The
 *   specific role of the callee is unknown, so the wrapper's behavior is described
 *   mechanically.
 * @end */
int cpucom_cam_cmd_0xb6(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x30,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb7 @ 0x10463212
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes cpucom_cam_send_cmd with param_1, param_1+1, 0x31, NULL, and 0,
 *   returning the result.
 * summary:
 *   The function is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd along with four fixed arguments. It returns the value
 *   produced by the callee directly. No other side effects or memory accesses are visible
 *   in this function.
 * @end */
int cpucom_cam_cmd_0xb7(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x31,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb8 @ 0x1046322a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value from param_2 into a buffer at offset 0x32 via a helper function.
 * summary:
 *   The function splits the 32-bit param_2 into two bytes (low and high) and stores them on
 *   the stack. It then calls cpucom_cam_send_cmd with param_1, param_1+1, the
 *   offset 0x32 (decimal 50), the stack address containing the bytes, and 0. The return
 *   value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, but the pattern suggests a generic memory or
 *   buffer write operation at a fixed offset.
 * @end */
int cpucom_cam_cmd_0xb8(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint8_t auStack_a[2];
  
  auStack_a[1] = (uint8_t)arg1;
  auStack_a[0] = (uint8_t)((uint)arg1 >> 8);
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x32,&auStack_a[0],0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xb9 @ 0x1046324c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
int cpucom_cam_cmd_0xb9(CpucomCameraChannel *self,uint32_t arg1,uint32_t arg2)
{
  struct {
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_c;
  int ret;
  _cfg_c.uStack_c = (uint8_t)((uint)arg1 >> 8);
  _cfg_c.uStack_b = (uint8_t)arg1;
  _cfg_c.uStack_a = (uint8_t)((uint)arg2 >> 8);
  _cfg_c.uStack_9 = (uint8_t)arg2;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x33,&_cfg_c.uStack_c,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xba @ 0x10463276
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Packs two 16-bit values from parameters into a 6-byte stack buffer and passes it to a
 *   helper.
 * summary:
 *   The function extracts the low and high bytes of param_2 and param_3, along with the low
 *   and high bytes of param_4, and arranges them into a local stack buffer. It then calls
 *   cpucom_cam_send_cmd with param_1, param_1+1, a size of 0x34 (52), the stack
 *   buffer, and 0. The specific role of the data being packed is not determinable from the
 *   pseudocode alone.
 * @end */
int cpucom_cam_cmd_0xba(CpucomCameraChannel *self,uint32_t arg1,uint32_t arg2,uint32_t arg3)
{
  struct {
    uint8_t uStack_e;
    uint8_t uStack_d;
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_e;
  int ret;
  _cfg_e.uStack_e = (uint8_t)((uint)arg1 >> 8);
  _cfg_e.uStack_c = (uint8_t)((uint)arg2 >> 8);
  _cfg_e.uStack_d = (uint8_t)arg1;
  _cfg_e.uStack_9 = (uint8_t)arg3;
  _cfg_e.uStack_b = (uint8_t)arg2;
  _cfg_e.uStack_a = (uint8_t)((uint)arg3 >> 8);
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x34,&_cfg_e.uStack_e,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xbb @ 0x104632a8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x35, NULL, and 0,
 *   returning the result.
 * summary:
 *   This is a thin wrapper that forwards its single pointer argument to
 *   cpucom_cam_send_cmd. It passes the pointer and the next element (param_1 +
 *   1) as the first two arguments, along with the constant 0x35 (53), a NULL pointer, and
 *   0. The return value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
int cpucom_cam_cmd_0xbb(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x35,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xbc @ 0x104632c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, its next element, and fixed constants 0x36, 0,
 *   and 0.
 * summary:
 *   This function is a thin wrapper that invokes cpucom_cam_send_cmd. It passes
 *   param_1 as the first argument, param_1 + 1 as the second, and the constants 0x36, 0,
 *   and 0 as the remaining arguments. It returns the result of the callee directly. The
 *   specific role of the operation is unknown because the callee's behavior is not
 *   described.
 * @end */
int cpucom_cam_cmd_0xbc(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x36,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xbd @ 0x104632d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer, its next element, and fixed constants 0x37, 0,
 *   and 0.
 * summary:
 *   This function is a thin wrapper that invokes cpucom_cam_send_cmd. It passes
 *   param_1 as the first argument, param_1 + 1 as the second, and the constants 0x37, NULL,
 *   and 0 as the remaining arguments. It returns the result of the callee directly. The
 *   specific role of the callee is unknown, so the behavior is described mechanically.
 * @end */
int cpucom_cam_cmd_0xbd(CpucomCameraChannel *self)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x37,(void *)0x0,0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xbe @ 0x104632f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with a zeroed local flag and a value from
 *   cpucom_be16_req_data_ptr.
 * summary:
 *   Initializes a local 4-byte variable to 0. Calls cpucom_be16_req_data_ptr to
 *   obtain a pointer. Calls cpucom_cam_send_cmd passing param_1, param_1+1,
 *   0x38, the pointer from cpucom_be16_req_data_ptr, and the zeroed local variable.
 *   Returns the result of cpucom_cam_send_cmd.
 * @end */
int cpucom_cam_cmd_0xbe(CpucomCameraChannel *self, uint32_t arg1)
{
  void *tx_ptr;
  int ret;
  int *rx_slot;
  uint8_t local_10 [4];
  
  rx_slot = (int *)local_10;
  tx_ptr = (void *)cpucom_be16_req_data_ptr((CpucomBe16Req *)(uintptr_t)(arg1));
  *rx_slot = 0;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x38,tx_ptr,*rx_slot);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xbf @ 0x10463316
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0x39, a stack-
 *   derived pointer, and 0.
 * summary:
 *   The function constructs a small stack frame holding param_2 and passes a pointer to it
 *   (offset by 3) as the fourth argument to cpucom_cam_send_cmd. It also passes
 *   param_1 and param_1+1 as the first two arguments, along with the constant 0x39 and 0.
 *   The return value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the subsystem is not determinable.
 * @end */
int cpucom_cam_cmd_0xbf(CpucomCameraChannel *self,uint32_t arg1)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x39,(char *)((int)&uStack_4 + 3),0);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc0 @ 0x10463334
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x3a, NULL, and param_2,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards two arguments to cpucom_cam_send_cmd,
 *   inserting the constant 0x3a and a NULL pointer as the third and fourth arguments. The
 *   return value of the callee is passed directly back to the caller. No other side effects
 *   or state modifications are visible in this function.
 * @end */
int cpucom_cam_cmd_0xc0(CpucomCameraChannel *self,int arg1)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x3a,(void *)0x0,arg1);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc1 @ 0x1046334c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x3b, NULL, and param_2,
 *   returning its result.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   cpucom_cam_send_cmd. It passes param_1 as the first argument, param_1 + 1 as
 *   the second, the constant 0x3b as the third, a NULL pointer as the fourth, and param_2
 *   as the fifth. The return value of cpucom_cam_send_cmd is returned directly.
 *   The specific role of cpucom_cam_send_cmd is unknown, so the camera subsystem
 *   context cannot be determined.
 * @end */
int cpucom_cam_cmd_0xc1(CpucomCameraChannel *self,int arg1)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x3b,(void *)0x0,arg1);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc2 @ 0x10463364
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x3c, NULL, and param_2,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards two arguments to cpucom_cam_send_cmd,
 *   inserting the constant 0x3c as the third argument and NULL as the fourth. The return
 *   value of the callee is passed directly back to the caller. No other side effects or
 *   state modifications are visible in this function.
 * @end */
int cpucom_cam_cmd_0xc2(CpucomCameraChannel *self,int arg1)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x3c,(void *)0x0,arg1);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc3 @ 0x1046337c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a 0x3d-length buffer, then combines two stack bytes into a ushort
 *   result.
 * summary:
 *   Invokes cpucom_cam_send_cmd with param_1, param_1+1, length 0x3d, a null
 *   pointer, and a 2-byte stack buffer. If that call returns non-zero, it calls
 *   cpucom_ch_base_pack_u16 with param_1 and the two stack bytes, storing the
 *   resulting ushort into *param_2. Returns the status from the first helper. The specific
 *   subsystem is not identifiable from the pseudocode alone.
 * @end */
int cpucom_cam_cmd_0xc3(CpucomCameraChannel *self,ushort *arg1)
{
  int ret;
  ushort packed;
  byte auStack_a[2];
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x3d,(void *)0x0,(int)&auStack_a[0]);
  if (ret != 0) {
    packed = cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), (ushort)auStack_a[1], (ushort)auStack_a[0]);
    *arg1 = packed;
  }
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc4 @ 0x104633ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on param_2 and passes the result to
 *   cpucom_cam_send_cmd.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointed to by param_2,
 *   using the vtable offset 0x2c and this-adjustment from 0x28. The return value of this
 *   virtual call is stored on the stack and then passed as the fifth argument to
 *   cpucom_cam_send_cmd, along with param_1, param_1+1, the constant 0x3e, and a
 *   NULL pointer. The specific role of the virtual method and the callee is not
 *   determinable from the provided context.
 * @end */
void cpucom_cam_cmd_0xc4(CpucomCameraChannel *self,int *arg1)
{
  uint32_t val;
  int *rx_slot;
  uint32_t auStack_10[1];
  
  rx_slot = (int *)auStack_10;
  val = (((vtbl_entry*)(*arg1))[5].fn)((int)((vtbl_entry*)(*arg1))[5].adj + (int)arg1,arg1);
  *rx_slot = val;
  cpucom_cam_send_cmd(self,self->reply_ctx,0x3e,(void *)0x0,*rx_slot);
  return;
}

/* @k10d cpucom_cam_cmd_0xc5 @ 0x104633ec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 4 of param_2 and passes the result to
 *   cpucom_cam_send_cmd with fixed arguments.
 * summary:
 *   Performs a Cfront-style virtual call on param_2 using vtable offset 0x2c and this-
 *   adjustment from 0x28. The return value is stored in a local and passed as the fifth
 *   argument to cpucom_cam_send_cmd, along with param_1, param_1+1, 0x3f, and
 *   NULL. No camera-specific subsystem is identifiable from the available information.
 * @end */
void cpucom_cam_cmd_0xc5(CpucomCameraChannel *self,int *arg1)
{
  uint32_t val;
  int *rx_slot;
  uint8_t local_10 [4];
  
  rx_slot = (int *)local_10;
  val = (((vtbl_entry*)(*arg1))[5].fn)((int)((vtbl_entry*)(*arg1))[5].adj + (int)arg1,arg1);
  *rx_slot = val;
  cpucom_cam_send_cmd(self,self->reply_ctx,0x3f,(void *)0x0,*rx_slot);
  return;
}

/* @k10d cpucom_cam_cmd_0xc6 @ 0x1046341e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on param_2 and passes the result to
 *   cpucom_cam_send_cmd.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointed to by param_2,
 *   using the vtable offset 0x2c and this-adjustment from 0x28. The return value of this
 *   virtual call is stored in a local variable and then passed as the fifth argument to
 *   cpucom_cam_send_cmd, along with param_1, param_1+1, 0x40, and 0x0. The
 *   specific subsystem is not identifiable from the provided pseudocode and callees.
 * @end */
void cpucom_cam_cmd_0xc6(CpucomCameraChannel *self,int *arg1)
{
  uint32_t val;
  int *rx_slot;
  uint8_t local_10 [4];
  
  rx_slot = (int *)local_10;
  val = (((vtbl_entry*)(*arg1))[5].fn)((int)((vtbl_entry*)(*arg1))[5].adj + (int)arg1,arg1);
  *rx_slot = val;
  cpucom_cam_send_cmd(self,self->reply_ctx,0x40,(void *)0x0,*rx_slot);
  return;
}

/* @k10d cpucom_cam_cmd_0xc7 @ 0x10463450
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, 0x41, NULL, and param_2,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards two parameters to cpucom_cam_send_cmd,
 *   inserting the constant 0x41 and a NULL pointer as the third and fourth arguments. The
 *   return value of the callee is passed directly back to the caller. No other side effects
 *   or state modifications are visible in this function.
 * @end */
int cpucom_cam_cmd_0xc7(CpucomCameraChannel *self,int arg1)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x41,(void *)0x0,arg1);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc8 @ 0x10463468
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0x42, a stack
 *   pointer, and param_3.
 * summary:
 *   This function is a thin wrapper that constructs a stack argument (param_2) and invokes
 *   cpucom_cam_send_cmd. It passes the first argument twice (as the first and
 *   second parameters, with the second offset by 4 bytes), a fixed constant 0x42, a pointer
 *   to the stack variable, and the third argument. The return value of the callee is
 *   returned directly. The specific role of cpucom_cam_send_cmd is unknown, so
 *   the camera subsystem context cannot be determined.
 * @end */
int cpucom_cam_cmd_0xc8(CpucomCameraChannel *self,uint32_t arg1,int arg2)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x42,(char *)((int)&uStack_4 + 3),arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xc9 @ 0x10463484
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0x43, a stack
 *   pointer, and param_3.
 * summary:
 *   The function constructs a stack frame containing param_2 and passes a pointer to it
 *   (adjusted by 3) as the fourth argument to cpucom_cam_send_cmd. It also
 *   passes param_1 and param_1+1 as the first two arguments, along with the constant 0x43
 *   and param_3. The return value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the mechanical behavior is a wrapper
 *   call.
 * @end */
int cpucom_cam_cmd_0xc9(CpucomCameraChannel *self,uint32_t arg1,int arg2)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x43,(char *)((int)&uStack_4 + 3),arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xca @ 0x104634a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Reads a two-byte value from a device interface and stores it in the output parameter.
 * summary:
 *   The function calls cpucom_cam_send_cmd with a buffer size of 0x44 and
 *   pointers to local stack variables. If the call succeeds, it calls
 *   cpucom_ch_base_pack_u16 with the two bytes read from the stack and stores the
 *   resulting ushort in *param_3. The specific device or subsystem is not identifiable from
 *   the provided pseudocode and unknown callees.
 * @end */
int cpucom_cam_cmd_0xca(CpucomCameraChannel *self,uint32_t arg1,ushort *arg2)
{
  int ret;
  ushort packed;
  /* stock frame offsets 0xe..0x0: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    byte auStack_e[2];
    uint8_t pad_1_[8];
    uint32_t uStack_4;
  } frame_;
  frame_.uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x44,(char *)((int)&frame_.uStack_4 + 3),(int)&frame_.auStack_e[0]);
  if (ret != 0) {
    packed = cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), (ushort)frame_.auStack_e[1], (ushort)frame_.auStack_e[0]);
    *arg2 = packed;
  }
  return ret;
}

/* @k10d cpucom_cam_cmd_0xcb @ 0x104634e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Queries a two-byte value from a device interface using a 0x45 command and stores it in
 *   the output parameter.
 * summary:
 *   The function calls cpucom_cam_send_cmd with a command code of 0x45 and a
 *   boolean flag derived from param_2. If the query succeeds, it calls
 *   cpucom_ch_base_pack_u16 to process two bytes (auStack_e[1] and auStack_e[0]) and stores
 *   the resulting ushort in *param_3. The specific device or subsystem is not identifiable
 *   from the provided pseudocode and unknown callees.
 * @end */
int cpucom_cam_cmd_0xcb(CpucomCameraChannel *self,int arg1,ushort *arg2)
{
  int ret;
  ushort packed;
  /* stock frame offsets 0xe..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    byte auStack_e[2];
    uint8_t pad_1_[3];
    uint8_t uStack_9;
  } frame_;
  frame_.uStack_9 = arg1 != 0;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x45,&frame_.uStack_9,(int)&frame_.auStack_e[0]);
  if (ret != 0) {
    packed = cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), (ushort)frame_.auStack_e[1], (ushort)frame_.auStack_e[0]);
    *arg2 = packed;
  }
  return ret;
}

/* @k10d cpucom_cam_cmd_0xcc @ 0x10463530
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a single byte on the stack and forwards it with a fixed constant to a helper
 *   function.
 * summary:
 *   The function stores param_2 into a local stack variable and calls
 *   cpucom_cam_send_cmd with param_1, param_1+1, the constant 0x46, a pointer to
 *   the stack byte, and param_3. It returns the helper's result directly. No camera-
 *   specific behavior is evident from the pseudocode or the single unnamed callee.
 * @end */
int cpucom_cam_cmd_0xcc(CpucomCameraChannel *self,uint8_t arg1,int arg2)
{
  int ret;
  uint8_t uStack_9;
  
  uStack_9 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x46,&uStack_9,arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xcf @ 0x1046354a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a call to cpucom_cam_send_cmd, passing a stack-allocated pointer as
 *   the fourth argument.
 * summary:
 *   The function stores param_2 on the stack and passes a pointer to it (offset by 3) as
 *   the fourth argument to cpucom_cam_send_cmd. It also passes param_1,
 *   param_1+1, the constant 0x47, and param_3. The return value of the callee is returned
 *   directly. The specific role of cpucom_cam_send_cmd is unknown, so the
 *   wrapper's purpose is purely mechanical.
 * @end */
int cpucom_cam_cmd_0xcf(CpucomCameraChannel *self,uint32_t arg1,int arg2)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x47,(char *)((int)&uStack_4 + 3),arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd0 @ 0x10463566
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1, param_1+1, size 0x48, null, and param_2, returning the
 *   result.
 * summary:
 *   This function is a thin wrapper that invokes cpucom_cam_send_cmd with a
 *   fixed set of arguments: the first parameter, a pointer one element past it, a constant
 *   size of 0x48 (72), a null pointer, and the second parameter. It returns the value from
 *   the callee directly. The specific role of the operation is not determinable from the
 *   pseudocode alone as the callee's purpose is unknown.
 * @end */
int cpucom_cam_cmd_0xd0(CpucomCameraChannel *self,int arg1)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x48,(void *)0x0,arg1);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd1 @ 0x1046357e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper with param_1, a derived pointer, a constant, and two computed
 *   values.
 * summary:
 *   The function calls cpucom_d1_packet_tx_ptr and cpucom_d1_packet_rx_ptr to
 *   obtain two values. It stores the result of cpucom_d1_packet_rx_ptr in a local
 *   variable and passes it, along with the result of cpucom_d1_packet_tx_ptr,
 *   param_1, param_1+1, and the constant 0x49, to cpucom_cam_send_cmd. The
 *   return value of cpucom_cam_send_cmd is returned directly. The specific roles
 *   of the callees are unknown, so the mechanical behavior is a wrapper around a five-
 *   argument call.
 * @end */
int cpucom_cam_cmd_0xd1(CpucomCameraChannel *self,void *arg1)
{
  void *tx_ptr;
  int ret;
  int *rx_slot;
  uint8_t local_18 [4];
  
  rx_slot = (int *)local_18;
  tx_ptr = (void *)cpucom_d1_packet_tx_ptr((CpucomD1Packet *)(uintptr_t)((uint32_t)arg1));
  ret = (uint32_t)(uintptr_t)cpucom_d1_packet_rx_ptr((CpucomD1Packet *)(uintptr_t)((int)arg1));
  *rx_slot = ret;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x49,tx_ptr,*rx_slot);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd2 @ 0x104635aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the first argument, a pointer offset by one, a constant length of
 *   0x4a, and the remaining two parameters.
 * summary:
 *   This function is a thin wrapper that forwards its three parameters to
 *   cpucom_cam_send_cmd. It passes param_1 as the first argument, param_1 + 1 as
 *   the second argument, the constant 0x4a (74) as the third argument, and passes param_2
 *   and param_3 through unchanged. It returns the result of the callee directly.
 * @end */
int cpucom_cam_cmd_0xd2(CpucomCameraChannel *self,void *arg1,int arg2)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x4a,arg1,arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd3 @ 0x104635c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the first argument, a pointer offset by one, a size of 0x4b, and
 *   two additional parameters.
 * summary:
 *   This function acts as a thin wrapper around cpucom_cam_send_cmd. It passes
 *   param_1 as the first argument, param_1 + 1 as the second argument, the constant 0x4b as
 *   the third, and forwards param_2 and param_3. It returns the result of the callee
 *   directly. The specific role of the callee is unknown, so the behavior is described
 *   mechanically.
 * @end */
int cpucom_cam_cmd_0xd3(CpucomCameraChannel *self,void *arg1,int arg2)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x4b,arg1,arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd4 @ 0x104635d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing the first argument twice (as base and base+1) with a fixed 0x4c
 *   length and two extra parameters.
 * summary:
 *   The function is a thin wrapper that invokes cpucom_cam_send_cmd with param_1
 *   as the first argument, param_1+1 as the second, the constant 0x4c as the third, and
 *   param_2/param_3 as the fourth and fifth arguments. It returns the helper's result
 *   directly. No other side effects or globals are touched.
 * @end */
int cpucom_cam_cmd_0xd4(CpucomCameraChannel *self,void *arg1,int arg2)
{
  int ret;
  
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x4c,arg1,arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd5 @ 0x104635ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Wraps a call to cpucom_cam_send_cmd, passing param_1 twice, a constant 0x4d,
 *   a stack pointer, and param_3.
 * summary:
 *   The function stores param_2 on the stack and passes a pointer to it (adjusted by 3
 *   bytes) as the fourth argument to cpucom_cam_send_cmd. It also passes param_1
 *   as both the first and second arguments (param_1 and param_1+1) and the constant 0x4d as
 *   the third. The return value of the callee is returned directly. The specific role of
 *   cpucom_cam_send_cmd is unknown, so the subsystem is not identifiable.
 * @end */
int cpucom_cam_cmd_0xd5(CpucomCameraChannel *self,uint32_t arg1,int arg2)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x4d,(char *)((int)&uStack_4 + 3),arg2);
  return ret;
}

/* @k10d cpucom_cam_cmd_0xd6 @ 0x10463608
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_cam_send_cmd with param_1, param_1+1, constant 0x4e, a stack
 *   pointer, and param_3.
 * summary:
 *   This function is a thin wrapper that constructs a stack argument (param_2) and invokes
 *   cpucom_cam_send_cmd. It passes the first argument twice (as the first and
 *   second parameters, with the second offset by 4 bytes), a fixed constant 0x4e, a pointer
 *   to the stack variable, and the third argument. The return value of the callee is
 *   returned directly. The specific role of cpucom_cam_send_cmd is unknown, so
 *   the camera subsystem context cannot be determined.
 * @end */
int cpucom_cam_cmd_0xd6(CpucomCameraChannel *self,uint32_t arg1,int arg2)
{
  int ret;
  uint32_t uStack_4;
  
  uStack_4 = arg1;
  ret = cpucom_cam_send_cmd(self,self->reply_ctx,0x4e,(char *)((int)&uStack_4 + 3),arg2);
  return ret;
}

/* @k10d cpucom_cam_dispatch_reply @ 0x10463624
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
char cpucom_cam_dispatch_reply(CpucomCameraChannel *self, char cmd_byte)
{
  char idx = 0;
  char match = 79;
  int off;
  for (off = 0; off < 0x9e; off += 2) {
    if (cmd_byte == *(char *)(off + 0x105a7466/*ROM*/)) {
      match = idx;
      break;
    }
    idx++;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return match;
}

/* @k10d cpucom_cam_noop_stub @ 0x10463668
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 139_cpucom_dispatch (address-natural: after cpucom_cam_dispatch_reply 0x10463624)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_cam_noop_stub(uint32_t arg)
{
  /* bare ret in stock: r4 returns unchanged */
  return arg;
}

/* @k10d cpucom_cam_send_cmd @ 0x1046366a
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Issues a command byte selected by an index to a device handle and waits for a
 *   completion status.
 * summary:
 *   The function checks a precondition via set_pointer_and_clear_flag. If true, it selects
 *   a command byte from a table using param_3, sends it via cpucom_msg_set_cmd and
 *   cpucom_msg_set_data_len, and performs several setup calls (cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id). It then waits for a result
 *   via cpucom_ch_base_submit_msg and handles the outcome with twai_flg_obj and a
 *   conditional virtual call. The specific device and command semantics are not
 *   identifiable from the provided context.
 * @end */
int cpucom_cam_send_cmd(CpucomCameraChannel *self, void *reply_ctx, int cmd_idx, void *tx_data, int rx_buf)
{
  int ok = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    int tbl_off = cmd_idx * 2;
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_bytes(self, tx_data, (int)DAT_105a73c9[tbl_off]);
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), *(uint8_t *)(tbl_off + 0x105a73c8/*ROM*/));
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a73c9[tbl_off]);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1060000);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
    ok = (int)cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ok != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 2, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      if (rx_buf != 0) {
        const vtbl_entry *vt = *(const vtbl_entry *const *)self;
        vt[6].fn((uint8_t *)self + vt[6].adj, rx_buf,
                 DAT_105a7467[*(int *)(DAT_105a7504/*ROM*/ + cmd_idx * 4) * 2]);
      }
    }
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
  return ok;
}
