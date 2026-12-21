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

void rtos_mailbox_new(RtosMailbox *self)
{
  if (self != (RtosMailbox *)0x0 ||
     (self = (RtosMailbox *)heap_alloc((void *)sizeof(RtosMailbox)), self != (RtosMailbox *)0x0)) {
    self->vtable = (uint32_t)&DAT_105a2b30;
    self->mbx_id = 0;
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

void rtos_mailbox_delete(RtosMailbox *self, uint flags)
{
  if ((self != (RtosMailbox *)0x0) &&
     (self->vtable = (uint32_t)&DAT_105a2b30/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d rtos_mailbox_init_default @ 0x10459856
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Creates the default mailbox with priority ceiling 3 / attr 2.
 * summary:
 *   One-line wrapper that calls rtos_mailbox_create with arguments (self, 0, 2, 3).
 * @end */

void rtos_mailbox_init_default(RtosMailbox *self)
{
  rtos_mailbox_create(self, 0, 2, 3);
  return;
}

/* @k10d rtos_mailbox_send @ 0x10459864
 * name: verified (structural evidence: decomp + emulator trace: the message is delivered to the CPUCOM task blocked in mbx_receive_message)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x18-byte message, packs a 32-bit payload at +8 and a 16-bit code at +4,
 *   sends it to the mailbox whose id is self->mbx_id via the kernel service at TBR+0x2fc;
 *   frees it if the send fails.
 * summary:
 *   VERIFIED: decomp + emulator trace: the message is delivered to the CPUCOM task blocked
 *   in mbx_receive_message
 * @end */

int rtos_mailbox_send(RtosMailbox *self, void *payload, uint32_t priority)
{
  RtosMbxPacket *msg;
  int send_result;
  int success;

  msg = (RtosMbxPacket *)heap_alloc((void *)sizeof(RtosMbxPacket));
  success = 0;
  if (msg != (RtosMbxPacket *)0x0) {
    /* pack 32-bit payload little-endian at msg->payload[0..3] (+0x08..+0x0b) */
    msg->payload[0] = (uint8_t)(uintptr_t)payload;
    msg->payload[1] = (uint8_t)((uint)payload >> 8);
    msg->payload[2] = (uint8_t)((uint)payload >> 16);
    msg->payload[3] = (uint8_t)((uint)payload >> 24);
    /* 16-bit priority code at +0x04 */
    msg->priority = (uint16_t)priority;
    /* zero the 32-bit header at +0x00 */
    msg->header = 0;
    /* send via kernel trap: mailbox id (sign-extended 16-bit) + msg pointer */
    send_result = __trap_insert_into_timeout_queue_10010c18((int)(short)self->mbx_id, (uint32_t *)msg);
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
 *   Blocks receiving from the mailbox whose id is self->mbx_id (kernel service at TBR+0x2fc),
 *   copies the 32-bit payload at +8 into *out_payload and frees the message; true on success.
 * summary:
 *   VERIFIED: decomp + emulator trace: the CPUCOM task waits here and wakes on
 *   rtos_mailbox_send
 * @end */

bool rtos_mailbox_recv_timed(RtosMailbox *self, uint32_t *out_payload, uint32_t timeout)
{
  int iVar1;
  RtosMbxPacket *msg;

  msg = (RtosMbxPacket *)0x0;
  *out_payload = 0;
  /* The timeout (realos_rcv_mbx param_3, r6) is this function's own 3rd argument (timeout,
   * incoming r6). Pass the actual parameter, which fcc preserves. */
  iVar1 = __trap_realos_rcv_mbx((int)(short)self->mbx_id, (int *)&msg, timeout);
  if ((iVar1 == 0) && (msg != (RtosMbxPacket *)0x0)) {
    *out_payload = CONCAT13(msg->payload[3],
                            CONCAT12(msg->payload[2],
                                     CONCAT11(msg->payload[1],
                                              msg->payload[0])));
    heap_free((void *)msg);
  }
  return iVar1 == 0;
}

/* @k10d rtos_mailbox_recv_poll @ 0x1045994c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Receives a message from the mailbox whose id is self->mbx_id, copies the 32-bit payload
 *   at offset +8 into *out_payload, and frees the message.
 * summary:
 *   Calls dequeue_timeout_queue_entry with the mailbox id and a pointer to a local variable
 *   that receives the message pointer. On success (return 0), if a message pointer was
 *   returned, it extracts the 4 bytes at offset 8 into *out_payload and calls heap_free on
 *   the message. Returns 1 on success, 0 on failure.
 * @end */

uint32_t rtos_mailbox_recv_poll(RtosMailbox *self, uint32_t *out_payload)
{
  int iVar1;
  uint32_t uVar2;
  RtosMbxPacket *msg;

  msg = (RtosMbxPacket *)0x0;
  *out_payload = 0;
  iVar1 = __trap_dequeue_timeout_queue_entry((int)(short)self->mbx_id, (int *)&msg);
  if (iVar1 == 0) {
    if (msg != (RtosMbxPacket *)0x0) {
      *out_payload = CONCAT13(msg->payload[3],
                              CONCAT12(msg->payload[2],
                                       CONCAT11(msg->payload[1],
                                                msg->payload[0])));
      heap_free((void *)msg);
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
uint32_t rtos_mailbox_has_pending(RtosMailbox *self)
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
  iVar2 = __trap_get_task_timeout_value((int)(short)self->mbx_id, (short *)&frame_.uStack_c);   /* stock: int #0x40, r12 = 0x10010424 */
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
 *   Creates a mailbox (acre_mbx when mailbox_id == 0, cre_mbx otherwise) and stores the ID
 *   in self->mbx_id.
 * summary:
 *   Writes the mailbox id into self->mbx_id. If the id is zero, calls
 *   allocate_free_task_slot with the packed 32-bit value (code_hi|code_lo) to create a new
 *   mailbox, storing the new id in self->mbx_id. If non-zero, calls
 *   validate_and_store_task_param with the 16-bit code and packed attribute word.
 * @end */

int rtos_mailbox_create(RtosMailbox *self, int mailbox_id, uint16_t code_hi, uint16_t code_lo)
{
  struct {
    uint16_t packed_code;
    uint16_t uStack_a;
    uint32_t uStack_8;
  } frame;
  int syscall_ret;
  int result;
  frame.uStack_8 = 0;
  *(uint32_t *)&frame.packed_code = CONCAT22(code_hi, code_lo);
  self->mbx_id = mailbox_id;
  if (mailbox_id == 0) {
    syscall_ret = __trap_allocate_free_task_slot(&frame.packed_code);
    if (0 < syscall_ret) {
      self->mbx_id = syscall_ret;
      return syscall_ret;
    }
  }
  else {
    syscall_ret = __trap_validate_and_store_task_param((int)(short)mailbox_id, &frame.packed_code);
  }
  result = 0;
  if (syscall_ret != 0) {
    result = -3;
  }
  return result;
}
