/* @k10d mbx_send_message @ 0x10459864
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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"

int mbx_send_message(uint32_t *mailbox_id_ptr, void *payload, uint32_t priority)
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
