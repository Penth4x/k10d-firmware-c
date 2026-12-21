#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_mailbox.h"

/* @k10d rtos_mailbox_new @ 0x1045980e
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a2b30; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2b30 (vtable 0x105a2b30, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a2b30; returns param_1
 * @end */

void rtos_mailbox_new(cls_105a2b30 *self)

{
  if (self != 0 || (self = (cls_105a2b30 *)heap_alloc((void *)8), self != 0)) {
    self->field_0x4 = (uint32_t)&DAT_105a2b30;
    self->field_0x0 = 0;
  }
}

/* @k10d rtos_mailbox_delete @ 0x10459834
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105a2b30: resets the vtable pointer and frees the
 *   object when the heap flag is set.
 * summary:
 *   Sets the object's vtable pointer (offset +4) to the class vtable at 0x105a2b30, then
 *   calls heap_free on the object if param_2 & 1 is set. This is virtual slot 1 of
 *   cls_105a2b30 and is invoked by the deleting destructors of cls_1059f088, cls_105a2b50,
 *   and cls_105a7d6c as a base-class cleanup step. The object is 0x8 bytes with no other
 *   members to destroy.
 * @end */

void rtos_mailbox_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(void **)((int)param_1 + 4) = &DAT_105a2b30/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d rtos_mailbox_init_default @ 0x10459856
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sends a mailbox message with a 32-bit payload of 0 and a 16-bit code of 3 to the
 *   mailbox whose id is in *param_1.
 * summary:
 *   One-line wrapper that calls rtos_mailbox_create with arguments (param_1, 0,
 *   2, 3). It sits in the rtos_wrappers_and_heap module alongside verified rtos_mailbox_send
 *   and mbx_receive_message, and is invoked as virtual slot 2 of two classes and from a
 *   constructor, consistent with a mailbox send operation. The exact semantics of the
 *   second and third arguments to rtos_mailbox_create are not independently
 *   verified.
 * @end */

void rtos_mailbox_init_default(int *mailbox_id)

{
  rtos_mailbox_create(mailbox_id, 0, 2, 3);
  return;
}

/* @k10d rtos_mailbox_send @ 0x10459864
 * name: verified (structural evidence: decomp + emulator trace: the message is delivered to the CPUCOM task blocked in mbx_receive_message)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x18-byte message, packs a 32-bit payload at +8 and a 16-bit code at +4,
 *   sends it to the mailbox whose id is *param_1 via the kernel service at TBR+0x2fc; frees
 *   it if the send fails.
 * summary:
 *   VERIFIED: decomp + emulator trace: the message is delivered to the CPUCOM task blocked
 *   in mbx_receive_message
 * @end */

int rtos_mailbox_send(uint32_t *mailbox_id_ptr, void *payload, uint32_t priority)
{
  uint32_t *msg;
  int send_result;
  int success;

  msg = (uint32_t *)heap_alloc((void *)0x18);
  success = 0;
  if (msg != (uint32_t *)0x0) {
    /* pack 32-bit payload big-endian at msg+8..msg+11 */
    *(uint8_t *)((int)msg + 8)  = (uint8_t)(uintptr_t)payload;
    *(uint8_t *)((int)msg + 9)  = (uint8_t)((uint)payload >> 8);
    *(uint8_t *)((int)msg + 10) = (uint8_t)((uint)payload >> 16);
    *(uint8_t *)((int)msg + 11) = (uint8_t)((uint)payload >> 24);
    /* 16-bit priority code at msg+4 */
    *(uint16_t *)((int)msg + 4) = (uint16_t)priority;
    /* zero the 32-bit header at msg+0 */
    *msg = 0;
    /* send via kernel trap: mailbox id (sign-extended 16-bit) + msg pointer */
    send_result = __trap_insert_into_timeout_queue_10010c18((int)(short)*mailbox_id_ptr, msg);
    success = 1;
    if (send_result != 0) {
      success = 0;
    }
  }
  if (success == 0) {
    heap_free((void *)msg);
  }
  return success;
}

/* @k10d rtos_mailbox_recv_timed @ 0x104598e8
 * name: verified (structural evidence: decomp + emulator trace: the CPUCOM task waits here and wakes on rtos_mailbox_send)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Blocks receiving from the mailbox whose id is *param_1 (kernel service at TBR+0x2fc),
 *   copies the 32-bit payload at +8 into *param_2 and frees the message; true on success.
 * summary:
 *   VERIFIED: decomp + emulator trace: the CPUCOM task waits here and wakes on
 *   rtos_mailbox_send
 * @end */

bool rtos_mailbox_recv_timed(uint32_t *param_1, uint32_t *param_2, uint32_t param_x2)

{
  int iVar1;
  int iStack_c;
  
  iStack_c = 0;
  *param_2 = 0;
  /* The timeout (realos_rcv_mbx param_3, r6) is this function's own 3rd argument (param_x2,
   * incoming r6). The decompiler wrote (uint32_t)param_x2 (a RAW r6 read) instead of the named
   * param; fcc clobbers r6 with the `*param_2 = 0` work above, so the trap received 0 (poll,
   * E_TMOUT) instead of the caller's -1 (TMO_FEVR = block forever). With 0 the CPUCOM task
   * busy-retries on every timer tick instead of blocking, so the idle task never runs and the
   * app tasks that feed its mailbox never produce -> whole-boot handover deadlock. Pass the
   * actual parameter, which fcc preserves. */
  iVar1 = __trap_realos_rcv_mbx((int)(short)*param_1,&iStack_c, param_x2);
  if ((iVar1 == 0) && (iStack_c != 0)) {
    *param_2 = CONCAT13(*(uint8_t *)(iStack_c + 0xb),
                        CONCAT12(*(uint8_t *)(iStack_c + 10),
                                 CONCAT11(*(uint8_t *)(iStack_c + 9),
                                          *(uint8_t *)(iStack_c + 8))));
    heap_free((void *)(iStack_c));
  }
  return iVar1 == 0;
}

/* @k10d rtos_mailbox_recv_poll @ 0x1045994c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Receives a message from the mailbox whose id is *param_1, copies the 32-bit payload at
 *   offset +8 into *param_2, and frees the message.
 * summary:
 *   Calls dequeue_timeout_queue_entry with the mailbox id and a pointer to a local variable
 *   that receives the message pointer. On success (return 0), if a message pointer was
 *   returned, it extracts the 4 bytes at offset 8 into *param_2 and calls heap_free on the
 *   message. Returns 1 on success, 0 on failure. This is the receive counterpart to
 *   rtos_mailbox_send in the same RTOS wrapper module.
 * @end */

uint32_t rtos_mailbox_recv_poll(uint32_t *param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iStack_c;
  
  iStack_c = 0;
  *param_2 = 0;
  iVar1 = __trap_dequeue_timeout_queue_entry((int)(short)*param_1,&iStack_c);
  if (iVar1 == 0) {
    if (iStack_c != 0) {
      *param_2 = CONCAT13(*(uint8_t *)(iStack_c + 0xb),
                          CONCAT12(*(uint8_t *)(iStack_c + 10),
                                   CONCAT11(*(uint8_t *)(iStack_c + 9),
                                            *(uint8_t *)(iStack_c + 8))));
      heap_free((void *)(iStack_c));
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d rtos_mailbox_has_pending @ 0x104599ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after rtos_mailbox_recv_poll 0x1045994c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t rtos_mailbox_has_pending(uint32_t *param_1)

{
  uint32_t uVar1;
  int iVar2;
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_c;
    int iStack_8;
  } frame_;
  frame_.uStack_c = 0;
  frame_.iStack_8 = 0;
  iVar2 = __trap_get_task_timeout_value((int)(short)*param_1,(short *)&frame_.uStack_c);   /* stock: int #0x40, r12 = 0x10010424 */
  uVar1 = 0;
  if ((iVar2 == 0) && (frame_.iStack_8 != 0)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d rtos_mailbox_create @ 0x104599dc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sends a 16-bit code and 32-bit payload to a mailbox, creating the mailbox first if the
 *   id is zero.
 * summary:
 *   Writes the mailbox id (param_2) into *param_1. If the id is zero, it calls
 *   allocate_free_task_slot with the packed 32-bit value (param_3|param_4) to create a new
 *   mailbox, storing the new id in *param_1. If the id is non-zero, it calls
 *   validate_and_store_task_param with the 16-bit code (param_2) and the packed payload.
 *   Returns the result of the kernel call, or -3 if the call failed (non-zero return).
 * @end */

int rtos_mailbox_create(int *mailbox_id_ptr,int mailbox_id,uint16_t code_hi,uint16_t code_lo)

{
  struct {
    uint16_t packed_code;
    uint16_t uStack_a;
    uint32_t uStack_8;
  } frame;
  int syscall_ret;
  int result;
  frame.uStack_8 = 0;
  *(uint32_t *)&frame.packed_code = CONCAT22(code_hi,code_lo);
  *mailbox_id_ptr = mailbox_id;
  if (mailbox_id == 0) {
    syscall_ret = __trap_allocate_free_task_slot(&frame.packed_code);
    if (0 < syscall_ret) {
      *mailbox_id_ptr = syscall_ret;
      return syscall_ret;
    }
  }
  else {
    syscall_ret = __trap_validate_and_store_task_param((int)(short)mailbox_id,&frame.packed_code);
  }
  result = 0;
  if (syscall_ret != 0) {
    result = -3;
  }
  return result;
}
