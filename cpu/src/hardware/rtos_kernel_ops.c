/* RTOSKernelOps (97 flat C RTOS kernel helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "hw_boot_init.h"
#include "rtos_kernel_ops.h"
#include "uitron.h"
#include "syscall_traps.h"

/* Stock 1.31 REALOS task-context syscalls enter their kernel-table/ready-bitmap critical
 * section with `andccr #0xef; nop` (mask IRQs) and restore `orccr #0x10` on every return.
 * Ghidra's C decompiler drops CCR instructions; wrapping the 22 affected syscalls below
 * restores exact stock atomicity against hardware ISRs mutating 0x6a003750/0x6a0036d0. */
static inline __attribute__((always_inline)) void rtos_irq_lock(void) {
#if defined(__FR30__) || defined(__fr30__)
  __asm__ volatile ("andccr #0xef\n\tnop" ::: "memory");
#endif
}
static inline __attribute__((always_inline)) void rtos_irq_unlock(void) {
#if defined(__FR30__) || defined(__fr30__)
  __asm__ volatile ("orccr #0x10" ::: "memory");
#endif
}

/* @k10d rtos_FUN_1000d486 @ 0x1000d486
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 000_rtos_kernel (address-natural: after act_tsk_framewrite 0x1000d424)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void rtos_FUN_1000d486(uint32_t *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar1;
  return;
}

/* @k10d rtos_FUN_100119d4 @ 0x100119d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 000_rtos_kernel (address-natural: after check_task_state_and_activate 0x1001194c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t rtos_FUN_100119d4(uint32_t param_1)

{
  uint32_t uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 4;
    break;
  case 3:
    uVar1 = 8;
    break;
  case 4:
    uVar1 = 0x10;
    break;
  case 5:
    uVar1 = 0x20;
    break;
  case 6:
    uVar1 = 0x40;
    break;
  case 7:
    uVar1 = 0x80;
    break;
  case 8:
    uVar1 = 0x100;
    break;
  case 9:
    uVar1 = 0x200;
    break;
  default:
    uVar1 = 0;
    break;
  case 0xd:
    uVar1 = 0x2000;
    break;
  case 0xe:
    uVar1 = 0x4000;
  }
  return uVar1;
}

/* @k10d rtos_act_tsk_framewrite @ 0x1000d424
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_tcb_field_0x24)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Stores the second argument into the memory location at offset 0x24 of the object
 *   pointed to by the first argument.
 * summary:
 *   This function performs a single 32-bit write to a field at offset 0x24 within a
 *   structure passed as the first argument. It is called by act_tsk, which is located in
 *   the rtos_kernel module. The specific role of the field at offset 0x24 is not
 *   determinable from the provided pseudocode alone.
 * @end */

void rtos_act_tsk_framewrite(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  return;
}

/* @k10d rtos_activate_timeout_queue_entry @ 0x10010e38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates an index and transitions a timeout queue entry from pending to active state.
 * summary:
 *   Checks that param_1 is within the bounds of DAT_10011d38 and that the entry at
 *   DAT_10011cf4 + index*0x1c is non-zero. If the entry's status word (offset -0xe) has bit
 *   2 clear, it calls insert_into_timeout_queue_10011644 if bit 1 is set, copies a value
 *   from offset -0xc to -0x14, calls insert_into_timeout_queue_1000fcd4, and sets bit 2 in
 *   the status word. Returns 0 on success, 0xffffffee for out-of-bounds, or 0xffffffd6 for
 *   null entry.
 * @end */

static uint32_t rtos_activate_timeout_queue_entry_locked(int entry_index)
{
  int entry_offset;
  int entry_ptr;
  uint32_t result;

  if ((entry_index < 1) || (DAT_10011d38/*ROM*/ < entry_index)) {
    result = E_ID;
  }
  else {
    entry_offset = (short)entry_index * 0x1c;
    entry_ptr = DAT_10011cf4/*ROM*/ + entry_offset;
    if (*(int *)(entry_ptr + -0x1c) == 0) {
      result = E_NOEXS;
    }
    else {
      if ((*(ushort *)(entry_ptr + -0xe) & 4) == 0) {
        if ((*(ushort *)(entry_ptr + -0xe) & 2) != 0) {
          rtos_insert_into_timeout_queue_10011644((int *)(entry_ptr + -0x1c));
        }
        *(uint32_t *)(DAT_10011cf4/*ROM*/ + entry_offset + -0x14) =
            *(uint32_t *)(DAT_10011cf4/*ROM*/ + entry_offset + -0xc);
        insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + entry_offset + -0x1c));
      }
      *(ushort *)(DAT_10011cf4/*ROM*/ + entry_offset + -0xe) =
          *(ushort *)(DAT_10011cf4/*ROM*/ + entry_offset + -0xe) | 2;
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_activate_timeout_queue_entry(int entry_index)
{
  rtos_irq_lock();
  uint32_t _r = rtos_activate_timeout_queue_entry_locked(entry_index);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_adjust_task_priority @ 0x10010028
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_adjust_task_priority(int caller_tcb_index, uint32_t caller_priority)

{
  int state_desc_addr;
  short next_tcb_index;
  int state_bit;
  int next_tcb_offset;

  /* Load the "next" pointer from the calling task's control block (offset 0x20) */
  next_tcb_index = *(short *)((short)caller_tcb_index * 0x44 + 0x6a001c08);
  while( true ) {
    /* Compute address into the per-task state descriptor table indexed by next_tcb_index */
    state_desc_addr = DAT_10011d04/*ROM*/ + next_tcb_index * 0xe;
    if (*(short *)(state_desc_addr + -6) != 2) {
      return;
    }
    /* Load the "next" pointer from the current task's state descriptor */
    next_tcb_index = *(short *)(state_desc_addr + -2);
    next_tcb_offset = (int)next_tcb_index;
    state_desc_addr = next_tcb_offset * 0x44;
    if ((*(byte *)(state_desc_addr + 0x6a001c06) & 2) != 0) {
      /* Task is on the ready list: compare priorities, swap if needed */
      if (*(short *)(state_desc_addr + 0x6a001c00) <= *(short *)(caller_tcb_index * 0x44 + 0x6a001c00)) {
        return;
      }
      ready_list_unlink(next_tcb_index);
      *(uint16_t *)(state_desc_addr + 0x6a001c00) = *(uint16_t *)(caller_tcb_index * 0x44 + 0x6a001c00);
      ready_list_insert(next_tcb_index);
      return;
    }
    if ((*(byte *)(state_desc_addr + 0x6a001c06) & 4) == 0) {
      /* Task is blocked: just update the stored priority */
      next_tcb_index = *(short *)(caller_tcb_index * 0x44 + 0x6a001c00);
      if (*(short *)(next_tcb_offset * 0x44 + 0x6a001c00) <= next_tcb_index) {
        return;
      }
      *(short *)(next_tcb_offset * 0x44 + 0x6a001c00) = next_tcb_index;
      return;
    }
    /* Task is in a queue: update priority, check state, possibly dequeue */
    next_tcb_index = *(short *)(caller_tcb_index * 0x44 + 0x6a001c00);
    if (*(short *)(state_desc_addr + 0x6a001c00) <= next_tcb_index) break;
    *(short *)(state_desc_addr + 0x6a001c00) = next_tcb_index;
    state_bit = test_task_state_bit((int)*(short *)(state_desc_addr + 0x6a001c08),*(uint8_t *)(state_desc_addr + 0x6a001c07));
    if (state_bit == 1) {
      rtos_remove_node_from_queue((int)*(short *)(state_desc_addr + 0x6a001c08),next_tcb_offset,1);
    }
    if (*(char *)(state_desc_addr + 0x6a001c07) != '\a') {
      return;
    }
    /* Follow the chain to the next task in the queue */
    next_tcb_index = *(short *)(state_desc_addr + 0x6a001c08);
  }
  return;
}

/* @k10d rtos_allocate_kernel_memory_block @ 0x1000dbd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_allocate_kernel_memory_block(uint requested_bytes, uint32_t *out_block_ptr)

{
  bool found;
  int class_idx;
  int class_shift;
  uint32_t ret;
  int *node;
  uint *size_word;
  uint node_bytes;
  uint rem_bytes;
  uint want_bytes;
  uint *grant_ptr;

  /* Align the requested size up to a 4-byte boundary (minimum 12). */
  if (requested_bytes < 0xd) {
    want_bytes = 0xc;
  }
  else {
    want_bytes = requested_bytes + 3 & 0xfffffffc;
  }

  found = false;
  class_idx = 0;
  class_shift = 0;

  /* Find the smallest size class (32 << shift) that fits the request. */
  do {
    if (want_bytes < (uint)(0x20 << ((byte)class_shift & 0x1f))) break;
    class_shift = class_shift + 3;
    class_idx = class_idx + 1;
  } while (class_shift < 0xf);

  /* Search free lists for size classes 0..5 for a block large enough. */
  if (class_idx < 6) {
    class_shift = class_idx << 3;
    do {
      node = *(int **)(class_shift + 0x6a000000);
      if (node != (int *)(class_shift + 0x6a000000)) {
        do {
          size_word = (uint *)(node + -1);
          node_bytes = *size_word * 4;
          if (want_bytes <= node_bytes) {
            found = true;
            break;
          }
          node = (int *)*node;
        } while (node != (int *)(class_shift + 0x6a000000));
      }
      if (found) break;
      class_idx = class_idx + 1;
      class_shift = class_shift + 8;
    } while (class_idx < 6);
  }

  if (found) {
    if (node_bytes < want_bytes + 0x10) {
      /* Block too small to split: use the entire block. */
      rtos_link_node_into_list(node);
      *size_word = *size_word | 0x80000000/*SDRAM*/;
      want_bytes = node_bytes;
      grant_ptr = size_word;
    }
    else {
      /* Split: carve off the requested portion, keep the remainder free. */
      rem_bytes = node_bytes - (want_bytes + 4);
      grant_ptr = (uint *)((int)node + rem_bytes);
      *grant_ptr = want_bytes >> 2 | 0x80000000/*SDRAM*/;
      *size_word = rem_bytes >> 2 | 0x40000000;
      grant_ptr[-1] = (uint)node;
      if ((0 < class_idx) && (rem_bytes < (uint)(0x20 << (((char)class_idx + -1) * '\x03' & 0x1fU)))) {
        rtos_link_node_into_list(node);
        rtos_insert_into_timeout_queue_1000fc34(node, rem_bytes);
      }
    }
    /* Mark the block header as in-use (OR in 0x40000000). */
    grant_ptr = grant_ptr + 1;
    *(uint *)(want_bytes + (int)grant_ptr) = *(uint *)(want_bytes + (int)grant_ptr) | 0x40000000;
    ret = 1;
    *out_block_ptr = (uintptr_t)(grant_ptr);
  }
  else {
    ret = 0;
  }
  return ret;
}

/* @k10d rtos_call_kernel_service_at_0x1000d3ce @ 0x1000fe60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_call_kernel_service_at_0x1000d3ce(void)

{
  /* Tail-call the RTOS kernel service entry at ROM 0x1000d3ce, then return 0. */
  clear_bit1_of_kernel_flag();
  return 0;
}

/* @k10d rtos_call_kernel_service_at_0x1000d3e8 @ 0x100114b0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Invokes a single kernel service routine at 0x1000d3e8 and returns zero.
 * summary:
 *   This function is a thin wrapper that calls the code pointer at 0x1000d3e8. It resides
 *   in the rtos_kernel module alongside other kernel-service routines. It returns 0 after
 *   the call completes. The specific role of the callee at 0x1000d3e8 is not identified in
 *   the provided context.
 * @end */

uint32_t rtos_call_kernel_service_at_0x1000d3e8(void)

{
  set_bit4_in_kernel_state_word();
  return 0;
}

/* @k10d rtos_call_kernel_service_with_args_1000d4f4 @ 0x1000d4f4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Builds a 16-byte argument block on the stack and invokes a kernel service via a
 *   function pointer.
 * summary:
 *   The function copies four 32-bit parameters into a local 16-byte buffer. It then calls
 *   the function pointer stored at DAT_10011c68, passing the buffer as the sole argument.
 *   Finally, it returns the 64-bit value located at offset 0x10 of the buffer, which was
 *   likely written by the callee. The specific kernel operation is unknown because the
 *   target function pointer is not resolved.
 * @end */

uint64_t rtos_call_kernel_service_with_args_1000d4f4(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint8_t *arg_block;
  uint8_t arg_block_buf[24];   /* 16B args + 8B return value at +0x10..+0x17 */

  arg_block = arg_block_buf;
  *(uint32_t *)(arg_block + 0)  = param_1;
  *(uint32_t *)(arg_block + 4)  = param_2;
  *(uint32_t *)(arg_block + 8)  = param_3;
  *(uint32_t *)(arg_block + 12) = param_4;
  (*pcRam10011c68)(arg_block);
  return *(uint64_t *)(arg_block + 0x10);
}

/* @k10d rtos_call_kernel_service_with_args_1000d50a @ 0x1000d50a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Invokes a kernel service routine via a function pointer, passing four arguments and
 *   returning an 8-byte result.
 * summary:
 *   The function copies four 32-bit parameters onto the stack and calls the routine stored
 *   at the global pointer pcRam10011c6c. It then returns the 64-bit value located at offset
 *   0x10 of the stack buffer, which likely holds the return value written by the callee.
 *   The specific kernel operation performed depends on the target of the function pointer,
 *   which is not resolved in the provided context.
 * @end */

static uint64_t rtos_call_kernel_service_with_args_1000d50a_locked(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)
{
  uint8_t *puVar1;
  struct {   /* stock frame layout: SP-0x40 .. SP-0x20 (0x20 bytes) */
    uint8_t auStack_40[16];
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
  } _cfg_40;
  
  puVar1 = _cfg_40.auStack_40;
  _cfg_40.uStack_30 = param_1;
  _cfg_40.uStack_2c = param_2;
  _cfg_40.uStack_28 = param_3;
  _cfg_40.uStack_24 = param_4;
  (*pcRam10011c6c)(puVar1);
  return *(uint64_t *)(puVar1 + 0x10);
}

uint64_t rtos_call_kernel_service_with_args_1000d50a(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)
{
  rtos_irq_lock();
  uint64_t _r = rtos_call_kernel_service_with_args_1000d50a_locked(param_1, param_2, param_3, param_4);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_call_kernel_service_with_param @ 0x1000e9d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Invokes a kernel service routine at 0x1000d486 with the provided parameter and a fixed
 *   constant.
 * summary:
 *   The function takes a single pointer argument and passes it along with the constant
 *   0x6a0036c8 to a routine at 0x1000d486. It is located in the rtos_kernel module,
 *   suggesting it wraps a specific kernel operation. The return value is always 0.
 * @end */

static uint32_t rtos_call_kernel_service_with_param_locked(void *service_arg)
{
  rtos_FUN_1000d486((uint32_t *)(service_arg), (uint32_t *)(0x6a0036c8));
  return 0;
}

uint32_t rtos_call_kernel_service_with_param(void *service_arg)
{
  rtos_irq_lock();
  uint32_t _r = rtos_call_kernel_service_with_param_locked(service_arg);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_cancel_timeout_queue_entry @ 0x10010f50
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Removes a timeout queue entry by index, unlinking it from the list if it is in a
 *   pending state.
 * summary:
 *   Validates the index against DAT_10011d38 and accesses an array of 0x1c-byte structures
 *   at DAT_10011cf4. If the entry's status word is non-zero and specific bits (2 and 4) are
 *   set in the flags at offset -0xe, it calls insert_into_timeout_queue_10011644 to unlink
 *   the entry and updates the pointer at offset -0x1c. It then clears bit 1 of the flags
 *   and returns 0 on success, or error codes 0xffffffee (invalid index) and 0xffffffd6
 *   (invalid state).
 * @end */

static uint32_t rtos_cancel_timeout_queue_entry_locked(int entry_index)
{
  int entry_byte_offset;
  uint32_t result;
  int entry_base;

  if ((entry_index < 1) || (DAT_10011d38/*ROM*/ < entry_index)) {
    result = E_ID;
  }
  else {
    entry_byte_offset = (short)entry_index * 0x1c;
    entry_base = DAT_10011cf4/*ROM*/ + entry_byte_offset;
    if (*(int *)(entry_base + -0x1c) == 0) {
      result = E_NOEXS;
    }
    else {
      if (((*(ushort *)(entry_base + -0xe) & 4) == 0) && ((*(ushort *)(entry_base + -0xe) & 2) != 0)) {
        rtos_insert_into_timeout_queue_10011644((int *)(entry_base + -0x1c));
        *(int *)(DAT_10011cf4/*ROM*/ + entry_byte_offset + -0x1c) =
            DAT_10011cf4/*ROM*/ + entry_byte_offset + -0x1c;
      }
      *(ushort *)(DAT_10011cf4/*ROM*/ + entry_byte_offset + -0xe) =
          *(ushort *)(DAT_10011cf4/*ROM*/ + entry_byte_offset + -0xe) & 0xfffd;
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_cancel_timeout_queue_entry(int entry_index)
{
  rtos_irq_lock();
  uint32_t _r = rtos_cancel_timeout_queue_entry_locked(entry_index);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_switchD_1000fe8c__caseD_2 @ 0x1000fea2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed compute_index_offset)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes an array index by scaling param_1 by 10 and adding a base offset.
 * summary:
 *   The function performs a simple arithmetic calculation: it multiplies the input
 *   parameter by 10, subtracts 10, and adds the value of the global variable DAT_10011d14.
 *   It returns the resulting integer. No other functions are called, and no side effects
 *   are observed.
 * @end */

int rtos_switchD_1000fe8c__caseD_2(short param_1)

{
  return DAT_10011d14/*ROM*/ + param_1 * 10 + -10;
}

/* @k10d rtos_switchD_1000fe8c__caseD_3 @ 0x1000fe8e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed compute_array_element_offset)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes a byte offset into a 12-byte-stride array using a 16-bit index.
 * summary:
 *   The function takes a short index, multiplies it by 0xc (12), and adds the result to the
 *   base address DAT_10011d10. It subtracts 0xc, which is equivalent to adding (param_1 -
 *   1) * 12, suggesting it accesses the element at index param_1-1 in an array of 12-byte
 *   structures. No other side effects or kernel operations are visible.
 * @end */

int rtos_switchD_1000fe8c__caseD_3(short param_1)

{
  return DAT_10011d10/*ROM*/ + param_1 * 0xc + -0xc;
}

/* @k10d rtos_switchD_1000fe8c__caseD_6 @ 0x1000feb6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed compute_queue_slot_offset)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes a byte offset into a 16-byte-stride array using a base pointer and an index.
 * summary:
 *   The function takes an index (param_1), multiplies it by 0x10 (16), and adds it to the
 *   base address DAT_10011d08 minus 0x10. This is a standard array indexing calculation for
 *   a structure or queue entry that is 16 bytes in size. Given the module context of RTOS
 *   kernel services, this likely calculates the address of a specific task control block or
 *   queue node.
 * @end */

int rtos_switchD_1000fe8c__caseD_6(int param_1)

{
  return DAT_10011d08/*ROM*/ + param_1 * 0x10 + -0x10;
}

/* @k10d rtos_switchD_1000fe8c__caseD_7 @ 0x1000fec6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed compute_array_index_offset)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes an offset into a 14-byte-stride array using a base pointer and a short index.
 * summary:
 *   The function takes a short parameter and returns the address of an element in a
 *   structure array located at DAT_10011d04. Each element is 0xe (14) bytes in size, as
 *   indicated by the multiplication factor. It is a simple arithmetic helper likely used to
 *   access kernel data structures such as task control blocks or ready-list entries.
 * @end */

int rtos_switchD_1000fe8c__caseD_7(short param_1)

{
  return DAT_10011d04/*ROM*/ + param_1 * 0xe + -0xe;
}

/* @k10d rtos_check_kernel_flag_zero @ 0x1000e744
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Returns true if the 32-bit global DAT_6a003aa8 is zero.
 * summary:
 *   The function performs a single comparison of the global variable DAT_6a003aa8 against
 *   zero and returns the boolean result. It resides in the rtos_kernel module, suggesting
 *   it checks a kernel state flag, but the specific role of DAT_6a003aa8 is not
 *   determinable from the pseudocode alone. No other side effects or callees are present.
 * @end */

bool rtos_check_kernel_flag_zero(void)

{
  return DAT_6a003aa8 == 0;
}

/* @k10d rtos_check_task_state_and_activate @ 0x1001194c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

/* reached by a tail jump from check_task_state_transition (asm), which leaves the start argument in r5;
 * stock keeps it in r9 and passes it to cre_tsk_insert_setup */
static uint32_t rtos_check_task_state_and_activate_locked(int task_id, uint32_t stacd)
{
  int elem_offset;
  uint32_t result;

  if ((task_id < 1) || (DAT_10011d4a/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else {
    /* 68-byte task-control entries at 0x6a001be8;
       offset 0 = 16-bit state, offset 0x1e = 8-bit status */
    elem_offset = (short)task_id * 0x44;
    if (*(short *)(elem_offset + 0x6a001be8) == -2) {
      result = E_NOEXS;
    }
    else if (*(char *)(elem_offset + 0x6a001c06) == '\x10') {
      cre_tsk_insert_setup(task_id, stacd);
      result = 0;
    }
    else {
      result = E_OBJ;
    }
  }
  return result;
}

uint32_t rtos_check_task_state_and_activate(int task_id, uint32_t stacd)
{
  rtos_irq_lock();
  uint32_t _r = rtos_check_task_state_and_activate_locked(task_id, stacd);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_clear_flag_and_call_empty @ 0x1000e64e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_clear_flag_and_call_empty(void)

{
  DAT_6a003aa8 = 0;
  empty_kernel_stub_1000d320(task_ctx_table[0]);
  return;
}

/* @k10d rtos_clear_task_flag_bits @ 0x1000e1d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

static uint32_t rtos_clear_task_flag_bits_locked(int param_1,uint param_2)
{
  uint32_t uVar1;
  int iVar2;
  
  if ((param_1 < 1) || (DAT_10011d46/*ROM*/ < param_1)) {
    uVar1 = E_ID;
  }
  else {
    iVar2 = DAT_10011d10/*ROM*/ + (short)param_1 * 0xc;
    if (*(short *)(iVar2 + -0xc) == -2) {
      uVar1 = E_NOEXS;
    }
    else if (param_2 == 0xffffffff) {
      uVar1 = 0;
    }
    else {
      *(uint *)(iVar2 + -4) = *(uint *)(iVar2 + -4) & param_2;
      uVar1 = 0;
    }
  }
  return uVar1;
}

uint32_t rtos_clear_task_flag_bits(int param_1,uint param_2)
{
  rtos_irq_lock();
  uint32_t _r = rtos_clear_task_flag_bits_locked(param_1, param_2);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_compute_tcb_array_offset @ 0x1000fe70
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes a byte offset into a kernel TCB array based on a task ID and a per-field
 *   stride table.
 * summary:
 *   The function takes a task identifier (param_1) and a field selector (param_2) and
 *   returns an offset calculated as base + id * stride - stride. The base addresses
 *   (DAT_10011d14, etc.) and strides (10, 0xc, 0x1c, etc.) correspond to different fields
 *   within a Task Control Block structure. This is a standard µITRON/REALOS kernel helper
 *   for accessing specific TCB members (like priority, status, or stack pointer) from the
 *   global TCB array.
 * @end */

int rtos_compute_tcb_array_offset(int task_id, uint32_t field_sel)

{
  int field_addr;
  short task_id_s16;

  task_id_s16 = (short)task_id;
  switch (field_sel) {
  case 2:
    field_addr = DAT_10011d14/*ROM*/ + task_id_s16 * 10 + -10;
    break;
  case 3:
    field_addr = DAT_10011d10/*ROM*/ + task_id_s16 * 0xc + -0xc;
    break;
  case 4:
    field_addr = DAT_10011d0c/*ROM*/ + task_id_s16 * 0x1c + -0x1c;
    break;
  case 5:
    field_addr = DAT_10011d0c/*ROM*/ + task_id_s16 * 0x1c + -0x18;
    break;
  case 6:
    field_addr = DAT_10011d08/*ROM*/ + task_id * 0x10 + -0x10;
    break;
  case 7:
    field_addr = DAT_10011d04/*ROM*/ + task_id_s16 * 0xe + -0xe;
    break;
  case 8:
    field_addr = DAT_10011d00/*ROM*/ + task_id_s16 * 0x24 + -0x24;
    break;
  case 9:
    field_addr = DAT_10011d00/*ROM*/ + task_id_s16 * 0x24 + -0x20;
    break;
  default:
    field_addr = 0;
    break;
  case 0xd:
    field_addr = DAT_10011cfc/*ROM*/ + task_id_s16 * 0x18 + -0x18;
    break;
  case 0xe:
    field_addr = DAT_10011cf8/*ROM*/ + task_id * 0x20 + -0x20;
  }
  return field_addr;
}

/* @k10d rtos_copy_0x28c3_bytes_to_low_memory @ 0x10008134
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Copies 0x28c3 bytes from a source region to a destination region in low memory.
 * summary:
 *   The function performs a byte-wise copy of 0x28c3 (10435) bytes. The source address is
 *   calculated as iVar2 + 0x10009707, which resolves to the 0x1000xxxx ROM region. The
 *   destination address is calculated as iVar2 - 0x7fffe605, which resolves to the
 *   0x0000xxxx region (likely SDRAM or a specific low-memory buffer). It iterates from
 *   0x28c3 down to 1, copying one byte per iteration. No kernel primitives or camera-
 *   specific MMIO registers are accessed.
 * @end */

void rtos_copy_0x28c3_bytes_to_low_memory(void)

{
  int next_count;
  int remaining;

  remaining = 0x28c3;
  do {
    next_count = remaining - 1;
    *(uint8_t *)(remaining + -0x7fffe605) = *(uint8_t *)(remaining + 0x10009707/*ROM*/);
    remaining = next_count;
  } while (next_count != 0);
  return;
}

/* @k10d rtos_copy_564_bytes_to_sram @ 0x100080f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * Written by hand: copies the WHOLE RAM update flasher (cpu/src/000_ram_flasher, section FLASHER) from
 *   _ROM_FLASHER to RAM 0x80000448, FLASHER_MAX bytes (its flash slot at 0x10000200). Stock copied its own
 *   flasher in two pieces (0x234 + 0x137E bytes); after either routine every flasher routine is in RAM.
 * @end */
extern const uint8_t ROM_FLASHER[];   /* linker: ROM image of the FLASHER transfer section */
#define FLASHER_RUN 0x80000448u
#define FLASHER_MAX 0x15B4u               /* stock's flasher span 0x80000448..0x800019FB: its font + strings follow at 0x800019FC (copy_0x28c3_bytes_to_low_memory) */

void rtos_copy_564_bytes_to_sram(void)
{
  unsigned int n = FLASHER_MAX;
  do {
    n--;
    ((volatile uint8_t *)FLASHER_RUN)[n] = ROM_FLASHER[n];
  } while (n != 0);
}

/* @k10d rtos_copy_rodata_to_sram_10008114 @ 0x10008114
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Copies a 5000-byte block from ROM to SDRAM.
 * summary:
 *   Performs a byte-wise loop copying 0x137e bytes from the read-only data section at
 *   0x10008387 to the SDRAM location at 0x8000067b. This is a standard initialization
 *   routine for loading kernel data structures or lookup tables into writable memory. No
 *   other functions are called.
 * Written by hand: copies the WHOLE RAM update flasher (cpu/src/000_ram_flasher, section FLASHER) from
 *   _ROM_FLASHER to RAM 0x80000448, FLASHER_MAX bytes (its flash slot at 0x10000200). Stock copied its own
 *   flasher in two pieces (0x234 + 0x137E bytes); after either routine every flasher routine is in RAM.
 * @end */
extern const uint8_t ROM_FLASHER[];   /* linker: ROM image of the FLASHER transfer section */
#define FLASHER_RUN 0x80000448u
#define FLASHER_MAX 0x15B4u               /* stock's flasher span 0x80000448..0x800019FB: its font + strings follow at 0x800019FC (copy_0x28c3_bytes_to_low_memory) */

void rtos_copy_rodata_to_sram_10008114(void)
{
  unsigned int n = FLASHER_MAX;
  do {
    n--;
    ((volatile uint8_t *)FLASHER_RUN)[n] = ROM_FLASHER[n];
  } while (n != 0);
}

/* @k10d rtos_cre_tsk @ 0x1000f420
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed reset_tcb_dormant_state)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Initializes a task control block at a given index to a dormant state with specific
 *   status and priority fields.
 * summary:
 *   The function calculates the address of a TCB using param_1 * 0x44 as an offset into a
 *   global array at 0x6a001c00. It sets the status field (offset 0x1e) to 2 (DORMANT) and
 *   the priority (offset 0x22) to 3. It clears several other fields (offsets 0x16, 0x18,
 *   0x3c) and copies the value from offset 0x02 to offsets 0x00 and 0x04. This matches the
 *   standard µITRON/REALOS TCB initialization for a dormant task.
 * @end */

void rtos_cre_tsk(short param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x44;
  *(uint8_t *)(iVar1 + 0x6a001c06) = 2;
  *(uint8_t *)(iVar1 + 0x6a001c0a) = 3;
  *(uint32_t *)(iVar1 + 0x6a001c24) = 0;
  *(uint16_t *)(iVar1 + 0x6a001c16) = 0;
  *(uint16_t *)(iVar1 + 0x6a001c18) = 0;
  *(uint16_t *)(iVar1 + 0x6a001c00) = *(uint16_t *)(iVar1 + 0x6a001c02);
  *(uint16_t *)(iVar1 + 0x6a001c04) = *(uint16_t *)(iVar1 + 0x6a001c02);
  return;
}

/* @k10d rtos_dequeue_timeout_queue_entry @ 0x10010278
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Removes and returns the head entry from a kernel timeout queue, updating the queue
 *   pointers.
 * summary:
 *   Validates the index param_1 against the queue size in DAT_10011d42. If the queue is
 *   empty (head pointer equals the base at iVar1-8), it returns an error code 0xffffffce.
 *   Otherwise, it dereferences the head pointer, stores the entry value into *param_2, and
 *   advances the head pointer to the next entry or back to the base if the queue becomes
 *   empty. The source module is identified as rtos_kernel, and the logic matches a standard
 *   circular queue dequeue operation.
 * @end */

static uint32_t rtos_dequeue_timeout_queue_entry_locked(int slot_index, int *out_entry_ptr)
{
  int slot_base;
  uint32_t *head_ptr;
  uint32_t status;

  if ((slot_index < 1) || (DAT_10011d42/*ROM*/ < slot_index)) {
    status = E_ID;
  }
  else {
    slot_index = slot_index * 0x10;
    slot_base = DAT_10011d08/*ROM*/ + slot_index;
    if (*(short *)(slot_base + -0x10) == -2) {
      status = E_NOEXS;
    }
    else {
      head_ptr = *(uint32_t **)(slot_base + -8);
      if (head_ptr == (uint32_t *)(slot_base + -8)) {
        status = E_TMOUT;
      }
      else {
        *out_entry_ptr = (int)head_ptr;
        slot_base = DAT_10011d08/*ROM*/ + slot_index;
        if (head_ptr == *(uint32_t **)(slot_base + -4)) {
          *(int *)(slot_base + -4) = slot_base + -8;
        }
        *(uint32_t *)(DAT_10011d08/*ROM*/ + slot_index + -8) = *head_ptr;
        status = 0;
      }
    }
  }
  return status;
}

uint32_t rtos_dequeue_timeout_queue_entry(int slot_index, int *out_entry_ptr)
{
  rtos_irq_lock();
  uint32_t _r = rtos_dequeue_timeout_queue_entry_locked(slot_index, out_entry_ptr);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_dispatch_kernel_service_1000e6e0 @ 0x1000e6e0
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Indexes a kernel-service table by param_1 and calls the resulting routine.
 * summary:
 *   Computes an address at 0x6a001bf4 + param_1*0x44, loads the 32-bit value there, and
 *   invokes it via enqueue_timeout_event_1000d42e. The source module is the rtos_kernel int
 *   0x40 kernel-service routines, so this appears to be a dispatcher over a table of kernel
 *   service handlers. The callee enqueue_timeout_event_1000d42e is unnamed, so the exact
 *   service semantics are not determinable.
 * @end */

void rtos_dispatch_kernel_service_1000e6e0(short service_index)

{
  /* handler (+0xc) and timeout (+0x10 + +0x14) within each 0x44-byte kernel-service table entry */
  uint32_t handler = *(uint32_t *)(0x6a001bf4 + service_index * 0x44);
  uint32_t timeout = *(uint32_t *)(0x6a001bf8 + service_index * 0x44) + *(uint32_t *)(0x6a001bfc + service_index * 0x44);
  enqueue_timeout_event_1000d42e(handler,timeout);
  return;
}

/* @k10d rtos_dispatch_kernel_service_10010b10 @ 0x10010b10
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Forwards a kernel service call to a handler at 0x1000d486 with a fixed service ID.
 * summary:
 *   The function takes a single parameter and immediately calls an indirect function
 *   pointer at 0x1000d486, passing the constant 0x6a0036c8 as the first argument and the
 *   input parameter as the second. It returns 0 unconditionally. Given the module context
 *   (rtos_kernel) and the pattern of passing a specific ID (0x6a0036c8) to a dispatcher,
 *   this appears to be a wrapper for a specific µITRON/REALOS kernel service, though the
 *   exact service is not identifiable without the callee's definition.
 * @end */

static uint32_t rtos_dispatch_kernel_service_10010b10_locked(void *service_arg)
{
  rtos_FUN_1000d486((uint32_t *)(0x6a0036c8), (uint32_t *)(service_arg));
  return 0;
}

uint32_t rtos_dispatch_kernel_service_10010b10(void *service_arg)
{
  rtos_irq_lock();
  uint32_t _r = rtos_dispatch_kernel_service_10010b10_locked(service_arg);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_dispatch_kernel_service_100119d8 @ 0x100119d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Indirectly calls a kernel service routine selected by an index in param_1.
 * summary:
 *   The function uses param_1 as an index into the function pointer table PTR_FUN_10011db8
 *   and executes the pointed-to routine. It resides in the rtos_kernel module alongside
 *   other int 0x40 kernel-service routines. No other side effects or arguments are passed
 *   to the target function.
 * @end */

void rtos_dispatch_kernel_service_100119d8(int service_index)

{
    void (*target_fn)() = (&PTR_FUN_10011db8)[service_index];
    target_fn();
    return;
}

/* @k10d rtos_empty_kernel_stub_1000e77a @ 0x1000e77a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_empty_kernel_stub_1000e77a(void)

{
  return;
}

/* @k10d rtos_empty_stub_1000d3ca @ 0x1000d3ca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 000_rtos_kernel (address-natural: after set_byte_at_offset_0x2f 0x1000d340)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void rtos_empty_stub_1000d3ca(void)

{
  return;
}

/* @k10d rtos_ena_dsp @ 0x1000e5b2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_ready_queue)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Clears a scheduler flag and initializes the ready-queue structure at 0x6a003778 based
 *   on a global count.
 * summary:
 *   Calls clear_kernel_flag to clear a scheduler flag. Computes a value from DAT_10011d4a
 *   and conditionally calls store_word_to_pointer_1000d41a to write zero to 0x6a003778. The
 *   logic appears to initialize or reset the ready-queue structure during kernel setup.
 * @end */

void rtos_ena_dsp(void)

{
  int iVar1;
  int iVar2;
  
  clear_kernel_flag();
  iVar1 = (DAT_10011d4a/*ROM*/ + 1) * 8 + 3;
  iVar1 = (int)(((uint)(iVar1 >> 1) >> 0x1e) + iVar1) >> 2;
  if (-1 < iVar1) {
    iVar1 = iVar1 + -2;
    iVar2 = 0;
    if (2 < iVar1) {
      do {
        rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003778),0);
        rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a00377c),0);
        rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003780),0);
        iVar1 = iVar1 + -3;
        iVar2 = iVar2 + 0xc;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003778),0);
      iVar2 = iVar2 + 4;
    }
  }
  return;
}

/* @k10d rtos_get_task_state_by_id @ 0x100103b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Retrieves the state and associated data for a task identified by an index, returning an
 *   error code if invalid or terminated.
 * summary:
 *   The function validates the input index against a global count (DAT_10011d46) and checks
 *   the task state at DAT_10011d10. If the state is -2 (likely terminated), it returns
 *   0xffffffd6. If the state is -1 (likely inactive), it normalizes it to 0. It copies the
 *   state and a 4-byte value from the task control block into the output buffer (param_2)
 *   and returns 0 on success. This behavior is consistent with a µITRON/REALOS kernel
 *   service for querying task status.
 * @end */

static uint32_t rtos_get_task_state_by_id_locked(int param_1,short *param_2)
{
  int iVar1;
  short sVar2;
  uint32_t uVar3;
  
  if ((param_1 < 1) || (DAT_10011d46/*ROM*/ < param_1)) {
    uVar3 = E_ID;
  }
  else {
    iVar1 = (short)param_1 * 0xc;
    sVar2 = *(short *)(DAT_10011d10/*ROM*/ + iVar1 + -0xc);
    if (sVar2 == -2) {
      uVar3 = E_NOEXS;
    }
    else {
      if (sVar2 == -1) {
        sVar2 = 0;
      }
      *param_2 = sVar2;
      *(uint32_t *)(param_2 + 2) = *(uint32_t *)(DAT_10011d10/*ROM*/ + iVar1 + -4);
      uVar3 = 0;
    }
  }
  return uVar3;
}

uint32_t rtos_get_task_state_by_id(int param_1,short *param_2)
{
  rtos_irq_lock();
  uint32_t _r = rtos_get_task_state_by_id_locked(param_1, param_2);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_get_task_timeout_value @ 0x10010424
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Retrieves the timeout value for a specific task from the kernel's timeout queue.
 * summary:
 *   Validates the task ID against the range defined by DAT_10011d42. Accesses a 16-byte
 *   structure at DAT_10011d08 + id*0x10. If the status field (offset -0x10) is -2, returns
 *   an error (0xffffffd6). If -1, treats the timeout as 0. Otherwise, copies the timeout
 *   value to the output pointer and returns 0.
 * @end */

static uint32_t rtos_get_task_timeout_value_locked(int task_id, short *timeout_out)
{
  short status;
  int entry_base;
  int timeout_val;
  uint32_t result;

  if ((task_id < 1) || (DAT_10011d42/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else {
    /* status field: signed halfword at entry_base - 0x10 */
    status = *(short *)(DAT_10011d08/*ROM*/ + task_id * 0x10 - 0x10);
    if (status == -2) {
      result = E_NOEXS;
    }
    else {
      if (status == -1) {
        status = 0;
      }
      *timeout_out = status;
      entry_base = DAT_10011d08/*ROM*/ + task_id * 0x10;
      /* timeout field: 32-bit word at entry_base - 8 */
      timeout_val = *(int *)(entry_base - 8);
      if (timeout_val == entry_base - 8) {
        /* self-referencing sentinel: zero the 32-bit timeout slot */
        timeout_out[2] = 0;
        timeout_out[3] = 0;
      }
      else {
        *(int *)(timeout_out + 2) = timeout_val;
      }
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_get_task_timeout_value(int task_id, short *timeout_out)
{
  rtos_irq_lock();
  uint32_t _r = rtos_get_task_timeout_value_locked(task_id, timeout_out);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_get_timeout_queue_entry @ 0x10010498
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Retrieves a timeout queue entry by index, returning its value and associated data.
 * summary:
 *   Validates the index param_1 against the bounds stored in DAT_10011d48. If valid, it
 *   reads a short value from an array at DAT_10011d14. If the value is -2, it returns an
 *   error code (0xffffffd6). If the value is -1, it is treated as 0. The function writes
 *   the value to *param_2 and a 16-bit data field to *(param_2 + 2), returning 0 on
 *   success. The module context suggests this is part of the RTOS kernel's timeout queue
 *   management.
 * @end */

static uint32_t rtos_get_timeout_queue_entry_locked(int index, short *out_entry)
{
  int slot_offset;
  short status;
  uint32_t result;

  if ((index < 1) || (DAT_10011d48/*ROM*/ < index)) {
    result = E_ID;
  }
  else {
    slot_offset = (short)index * 10;
    status = *(short *)(DAT_10011d14/*ROM*/ + slot_offset - 10);
    if (status == -2) {
      result = E_NOEXS;
    }
    else {
      if (status == -1) {
        status = 0;
      }
      *out_entry = status;
      *(uint *)(out_entry + 2) = (uint)*(ushort *)(DAT_10011d14/*ROM*/ + slot_offset - 4);
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_get_timeout_queue_entry(int index, short *out_entry)
{
  rtos_irq_lock();
  uint32_t _r = rtos_get_timeout_queue_entry_locked(index, out_entry);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_heap_pool_free_block @ 0x10010660
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Frees a block from a heap pool by index, coalescing with adjacent free blocks and
 *   updating the free-list.
 * summary:
 *   Validates that param_1 is a pool index within DAT_10011d3a and that param_2 is a
 *   4-byte-aligned pointer within the pool's [start, end) range. It computes the block
 *   index, checks the free-list bitmap at DAT_10011cf8+idx*0x20-4, and if the block is
 *   allocated, marks it free, coalesces with the previous and next blocks if they are also
 *   free, and updates the linked list pointers. Calls process_task_timeout_queue (likely a
 *   kernel notification or accounting routine) before returning 0. Returns 0xffffffee
 *   (invalid index) or 0xffffffef (invalid pointer/misalignment) on error.
 * @end */

static uint32_t rtos_heap_pool_free_block_locked(int param_1,int *param_2)
{
  int iVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  uint32_t uVar6;
  int iVar7;
  
  if ((param_1 < 1) || (DAT_10011d3a/*ROM*/ < param_1)) {
    uVar6 = E_ID;
  }
  else {
    if (((uint)param_2 & 3) == 0) {
      iVar5 = param_1 * 0x20;
      iVar1 = DAT_10011cf8/*ROM*/ + iVar5;
      if (*(short *)(iVar1 + -0x20) == -2) {
        return E_NOEXS;
      }
      piVar3 = *(int **)(iVar1 + -8);
      if (((piVar3 <= param_2) && (param_2 < (int *)(*(int *)(iVar1 + -0x10) + (int)piVar3))) &&
         (iVar7 = ((int)param_2 - (int)piVar3) / *(int *)(iVar1 + -0xc),
         ((int)param_2 - (int)piVar3) % *(int *)(iVar1 + -0xc) == 0)) {
        uVar2 = *(uint *)(*(int *)(iVar1 + -4) + iVar7 * 4);
        if ((uVar2 & 0x80000000/*SDRAM*/) != 0) {
          uVar4 = uVar2 & 0x3fffffff;
          if ((uVar2 & 0x40000000) == 0) {
            *(uint32_t *)(*(int *)(DAT_10011cf8/*ROM*/ + iVar5 + -4) + iVar7 * 4) = 0;
            param_2 = (int *)param_2[-1];
            uVar4 = uVar4 + param_2[3];
            iVar7 = iVar7 - param_2[3];
          }
          else {
            *param_2 = DAT_10011cf8/*ROM*/ + iVar5 + -0x1c;
            param_2[1] = *(int *)(DAT_10011cf8/*ROM*/ + iVar5 + -0x18);
            **(uint32_t **)(DAT_10011cf8/*ROM*/ + iVar5 + -0x18) = (uintptr_t)(param_2);
            *(int **)(DAT_10011cf8/*ROM*/ + iVar5 + -0x18) = param_2;
            param_2[2] = iVar7;
          }
          iVar7 = iVar7 * 4;
          iVar1 = *(int *)(DAT_10011cf8/*ROM*/ + iVar5 + -4) + iVar7;
          if ((*(uint *)(iVar1 + uVar4 * 4) & 0x80000000/*SDRAM*/) == 0) {
            *(uint32_t *)(iVar1 + uVar4 * 4) = 0;
            iVar1 = DAT_10011cf8/*ROM*/ + iVar5;
            piVar3 = (int *)(uVar4 * *(int *)(iVar1 + -0xc) + (int)param_2);
            uVar4 = uVar4 + piVar3[3];
            if (*piVar3 == iVar1 + -0x1c) {
              *(int *)(iVar1 + -0x18) = piVar3[1];
            }
            else {
              *(int *)(*piVar3 + 4) = piVar3[1];
            }
            *(int *)piVar3[1] = *piVar3;
          }
          param_2[3] = uVar4;
          *(int **)((int)param_2 + uVar4 * *(int *)(DAT_10011cf8/*ROM*/ + iVar5 + -0xc) + -4) = param_2;
          *(uint *)(*(int *)(DAT_10011cf8/*ROM*/ + iVar5 + -4) + iVar7) = uVar4 | 0x40000000;
          iVar7 = *(int *)(DAT_10011cf8/*ROM*/ + iVar5 + -4) + iVar7;
          *(uint *)(uVar4 * 4 + iVar7) = *(uint *)(uVar4 * 4 + iVar7) & 0xbfffffff;
          process_task_timeout_queue(param_1);
          return 0;
        }
      }
    }
    uVar6 = E_PAR;
  }
  return uVar6;
}

uint32_t rtos_heap_pool_free_block(int param_1,int *param_2)
{
  rtos_irq_lock();
  uint32_t _r = rtos_heap_pool_free_block_locked(param_1, param_2);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_hw_init_runner @ 0x10008098
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed call_peripheral_init_table)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Sets two config words then invokes each function pointer in a small table before
 *   calling one final routine.
 * summary:
 *   Writes 0x10 to DAT_00000448 and 0xe7/0x1b to DAT_00000048/0x0000004e, then iterates
 *   over the function-pointer table starting at PTR_FUN_10011f6c up to 0x10011fe4, calling
 *   each entry with no arguments. After the loop it calls noop_stub. The table entries and
 *   the final callee are not named, so the specific subsystems initialized are not
 *   determinable from this code alone.
 * @end */

void rtos_hw_init_runner(void)

{
  void (*init_func)(void);
  void **table_ptr;
  void **table_end;

  DAT_00000448 = 0x10;
  /* B-12 width + truncated value: the ORIGINAL (0x100080a2) writes the Milbeaut reload-timer reload
   * register (0x48) and its CSR (0x4e) as 16-bit HALFWORDS: `ldi:20 #0x80e7,r13; sth r13,@0x48` and
   * `ldi:8 #0x1b,r13; sth r13,@0x4e`. The decompiler emitted BYTE stores and truncated the reload to
   * 0xe7 (dropped the 0x80 high byte). So the candidate wrote 0x48=0xe7 (wrong reload) and 0x4e=0x1b
   * into the HIGH byte of the 16-bit CSR, which `frn_timer_reg_written` reads as CSR=(0x4e<<8)|0x4f =
   * 0x1b00 -> cnte=bit1=0, trg=bit0=0 -> the reload timer never started -> vec24 (the system tick that
   * decrements dly_tsk timeouts) never fired -> every timed wait (the cpucom poll's dly_tsk(1)) blocked
   * forever -> set_flg(0x37) never fired -> mode-pump/menu deadlock. Write both as 16-bit halfwords so
   * CSR=0x001b (cnte+trg set) and reload=0x80e7, exactly as stock. */
  *(volatile uint16_t *)0x48 = 0x80e7;
  *(volatile uint16_t *)0x4e = 0x001b;

  table_ptr = (void **)&PTR_FUN_10011f6c;
  table_end = (void **)0x10011fe4;

  do {
    init_func = (void (*)(void))*table_ptr;
    table_ptr++;
    init_func();
  } while (table_ptr < table_end);

  noop_stub(0);
}

/* @k10d rtos_increment_timeout_counter @ 0x1000d498
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_increment_timeout_counter(int *param_1)

{
  uint uVar1;
  
  uVar1 = param_1[1];
  param_1[1] = uVar1 + 1;
  *param_1 = *param_1 + (uint)(0xfffffffe < uVar1);
  return;
}

/* @k10d rtos_initialize_queue_node @ 0x1000f904
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Initializes a 10-byte node in a linked list by setting pointers to null and copying two
 *   fields from a source structure.
 * summary:
 *   The function takes an index (param_1) and a source pointer (param_2). It calculates an
 *   offset into a global array at DAT_10011d04 using a stride of 0xe (14 bytes). It writes
 *   0xffff to the first two 16-bit fields (likely next/prev pointers), copies two 16-bit
 *   values from param_2 into the middle fields, and sets the last 16-bit field to 0. This
 *   pattern is consistent with initializing a node in a kernel data structure like a ready
 *   list or timeout queue.
 * @end */

void rtos_initialize_queue_node(short param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0xe;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -0xe) = 0xffff;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -0xc) = 0xffff;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -6) = *param_2;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -4) = param_2[1];
  *(uint16_t *)(iVar1 + DAT_10011d04/*ROM*/ + -2) = 0;
  return;
}

/* @k10d rtos_initialize_timeout_queue_node_1000f778 @ 0x1000f778
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_initialize_timeout_queue_node_1000f778(int param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x10;
  *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar1 + -0x10) = 0xffff;
  *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar1 + -0xe) = 0xffff;
  *(int *)(DAT_10011d08/*ROM*/ + iVar1 + -8) = DAT_10011d08/*ROM*/ + iVar1 + -8;
  *(int *)(DAT_10011d08/*ROM*/ + iVar1 + -4) = DAT_10011d08/*ROM*/ + iVar1 + -8;
  *(uint16_t *)(iVar1 + DAT_10011d08/*ROM*/ + -0xc) = *param_2;
  return;
}

/* @k10d rtos_initialize_timeout_queue_node_10010304 @ 0x10010304
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Populates a 13-word timeout queue node structure with default values from a static
 *   template.
 * summary:
 *   The function writes a sequence of 13 16-bit values into the memory block pointed to by
 *   param_1. It copies values from a static data region (DAT_10011d36 through DAT_10011d4c)
 *   and sets the second field to 0x7fff. Given the source module is the RTOS kernel and
 *   specifically handles timeout queues, this function likely initializes a node for the
 *   kernel's timeout management system. The 0x7fff value likely represents a maximum or
 *   invalid timeout value.
 * @end */

uint32_t rtos_initialize_timeout_queue_node_10010304(uint16_t *node)

{
  /* Copy 12 halfwords from the ROM template (0x10011d36..0x10011d4c, high-to-low)
   * into the node, with field[1] fixed to 0x7fff (max/invalid timeout). */
  node[0]  = DAT_10011d4c/*ROM*/;
  node[1]  = 0x7fff;
  node[2]  = DAT_10011d4a/*ROM*/;
  node[3]  = DAT_10011d48/*ROM*/;
  node[4]  = DAT_10011d46/*ROM*/;
  node[5]  = DAT_10011d44/*ROM*/;
  node[6]  = DAT_10011d42/*ROM*/;
  node[7]  = DAT_10011d40/*ROM*/;
  node[8]  = DAT_10011d3e/*ROM*/;
  node[9]  = DAT_10011d3c/*ROM*/;
  node[10] = DAT_10011d3a/*ROM*/;
  node[11] = DAT_10011d38/*ROM*/;
  node[12] = DAT_10011d36/*ROM*/;
  return 0;
}

/* @k10d rtos_insert_into_priority_queue @ 0x1000fdd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_insert_into_priority_queue(short param_1,short *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = (int)param_2[1];
  iVar3 = -1;
  if (iVar1 != -1) {
    do {
      iVar2 = iVar1;
      iVar1 = iVar2;
      if (*(short *)(iVar2 * 0x44 + 0x6a001c00) <= *(short *)(param_1 * 0x44 + 0x6a001c00)) break;
      iVar1 = (int)*(short *)(iVar2 * 0x44 + 0x6a001bea);
      iVar3 = iVar2;
    } while (iVar1 != -1);
  }
  if (iVar3 == -1) {
    param_2[1] = param_1;
  }
  else {
    *(short *)(iVar3 * 0x44 + 0x6a001bea) = param_1;
  }
  if (iVar1 == -1) {
    *param_2 = param_1;
  }
  else {
    *(short *)(iVar1 * 0x44 + 0x6a001be8) = param_1;
  }
  *(short *)(param_1 * 0x44 + 0x6a001be8) = (short)iVar3;
  *(short *)(param_1 * 0x44 + 0x6a001bea) = (short)iVar1;
  return;
}

/* @k10d rtos_insert_into_timeout_queue_1000e780 @ 0x1000e780
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a task control block into a kernel timeout queue using a doubly-linked list
 *   with priority flags.
 * summary:
 *   The function manipulates a linked list structure pointed to by param_1, using bit 30
 *   (0x40000000) and bit 31 (0x80000000) of the list header to determine insertion logic.
 *   It calls link_node_into_list to adjust list pointers and
 *   insert_into_timeout_queue_1000fc34 to finalize the insertion, consistent with
 *   µITRON/REALOS timeout queue management in the RTOS kernel module.
 * @end */

void rtos_insert_into_timeout_queue_1000e780(int param_1)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  
  puVar1 = (uint *)(param_1 + -4);
  uVar2 = *puVar1;
  puVar3 = (uint *)(param_1 + uVar2 * 4);
  if ((uVar2 & 0x40000000) == 0) {
    param_1 = *(uint32_t *)(param_1 + -8);
    puVar1 = (uint *)(param_1 + -4);
    *puVar1 = *puVar1 + (uVar2 * 4 + 4 >> 2);
    rtos_link_node_into_list((int *)param_1);
    uVar2 = *puVar3;
  }
  else {
    *puVar1 = uVar2 & 0x7fffffff;
    uVar2 = *puVar3;
  }
  if ((uVar2 & 0x80000000/*SDRAM*/) == 0) {
    *puVar1 = *puVar1 + (uVar2 * 4 + 4 >> 2);
    rtos_link_node_into_list((int *)(puVar3 + 1));
    uVar2 = *puVar1;
  }
  else {
    *puVar3 = uVar2 & 0xbfffffff;
    uVar2 = *puVar1;
  }
  rtos_insert_into_timeout_queue_1000fc34((int *)param_1,uVar2 << 2);
  *(int *)(param_1 + (*puVar1 - 1) * 4) = param_1;
  return;
}

/* @k10d rtos_insert_into_timeout_queue_1000f6b4 @ 0x1000f6b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_insert_into_timeout_queue_1000f6b4(short param_1,ushort *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x1c;
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar1 + -0x14) = *(uint32_t *)(param_2 + 8);
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar1 + -0xc) = *(uint32_t *)(param_2 + 6);
  *(ushort *)(DAT_10011cf4/*ROM*/ + iVar1 + -0xe) = *param_2;
  *(short *)(DAT_10011cf4/*ROM*/ + iVar1 + -0x10) = param_1;
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar1 + -8) = *(uint32_t *)(param_2 + 4);
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar1 + -4) = *(uint32_t *)(param_2 + 2);
  if ((*param_2 & 6) == 0) {
    *(int *)(DAT_10011cf4/*ROM*/ + iVar1 + -0x1c) = DAT_10011cf4/*ROM*/ + iVar1 + -0x1c;
  }
  else {
    insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + iVar1 + -0x1c));
  }
  return;
}

/* @k10d rtos_insert_into_timeout_queue_1000fc34 @ 0x1000fc34
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a node into a priority-based timeout queue at the position determined by its
 *   priority value.
 * summary:
 *   Calculates the queue index by finding the highest set bit in param_2 (priority). Uses
 *   the index to access a linked list head at 0x6a000000 + index*8. Performs a standard
 *   intrusive linked-list insertion by updating the head pointer, the new node's next/prev
 *   pointers, and the previous node's next pointer. Fits the rtos_kernel module's timeout-
 *   queue management role.
 * @end */

void rtos_insert_into_timeout_queue_1000fc34(int *node, uint priority)

{
  int bit_pos;
  int bucket_idx;
  int *head_slot;

  bucket_idx = 0;
  bit_pos = 0;
  do {
    if (priority < (uint)(0x20 << ((byte)bit_pos & 0x1f)))
      break;
    bit_pos = bit_pos + 3;
    bucket_idx = bucket_idx + 1;
  } while (bit_pos < 0xf);

  head_slot = (int *)(bucket_idx * 8 + 0x6a000000);
  *node = *head_slot;
  *head_slot = (int)node;
  *(int **)(*head_slot + 4) = node;
  node[1] = (int)head_slot;
  return;
}

/* @k10d rtos_insert_into_timeout_queue_1000fc60 @ 0x1000fc60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_insert_into_timeout_queue_1000fc60(short param_1,short param_2)

{
  int iVar1;
  int iVar2;
  uint16_t uVar3;
  
  iVar1 = param_1 * 0x44;
  if (*(short *)(iVar1 + 0x6a001bf0) == -1) {
    *(short *)(iVar1 + 0x6a001bf0) = param_2;
    uVar3 = 0xffff;
    iVar2 = DAT_10011d04/*ROM*/ + param_2 * 0xe;
  }
  else {
    *(short *)(*(short *)(iVar1 + 0x6a001bf2) * 0xe + DAT_10011d04/*ROM*/ + -10) = param_2;
    uVar3 = *(uint16_t *)(iVar1 + 0x6a001bf2);
    iVar2 = param_2 * 0xe + DAT_10011d04/*ROM*/;
  }
  *(uint16_t *)(iVar2 + -8) = uVar3;
  *(uint16_t *)(DAT_10011d04/*ROM*/ + param_2 * 0xe + -10) = 0xffff;
  *(short *)(iVar1 + 0x6a001bf2) = param_2;
  return;
}

/* @k10d rtos_insert_into_timeout_queue_10010c18 @ 0x10010c18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

static uint32_t rtos_insert_into_timeout_queue_10010c18_locked(int param_1,int *param_2)
{
  short sVar1;
  short sVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  int iVar9;
  
  if ((param_1 < 1) || (DAT_10011d42/*ROM*/ < param_1)) {
    uVar8 = E_ID;
  }
  else {
    param_1 = param_1 * 0x10;
    iVar6 = DAT_10011d08/*ROM*/ + param_1;
    if (*(short *)(iVar6 + -0x10) == -2) {
      uVar8 = E_NOEXS;
    }
    else if (((*(ushort *)(iVar6 + -0xc) & 2) == 0) ||
            ((0 < *(short *)(param_2 + 1) && (*(short *)(param_2 + 1) <= *(short *)(iVar6 + -10)))))
    {
      sVar2 = *(short *)(iVar6 + -0x10);
      if (sVar2 == -1) {
        if ((*(ushort *)(iVar6 + -0xc) & 2) == 0) {
          **(uint32_t **)(iVar6 + -4) = (uintptr_t)(param_2);
          *param_2 = DAT_10011d08/*ROM*/ + param_1 + -8;
          *(int **)(DAT_10011d08/*ROM*/ + param_1 + -4) = param_2;
        }
        else {
          piVar3 = *(int **)(iVar6 + -8);
          piVar5 = (int *)(iVar6 + -8);
          if (piVar3 != piVar5) {
            do {
              piVar4 = piVar3;
              piVar3 = piVar4;
              if (*(short *)(param_2 + 1) < *(short *)(piVar4 + 1)) break;
              piVar3 = (int *)*piVar4;
              piVar5 = piVar4;
            } while (piVar3 != (int *)(DAT_10011d08/*ROM*/ + param_1 + -8));
          }
          if (piVar3 == (int *)(iVar6 + -8)) {
            *(int **)(iVar6 + -4) = param_2;
          }
          if (piVar5 == (int *)(DAT_10011d08/*ROM*/ + param_1 + -8)) {
            *(int **)(DAT_10011d08/*ROM*/ + param_1 + -8) = param_2;
          }
          else {
            *piVar5 = (int)param_2;
          }
          *param_2 = (int)piVar3;
        }
      }
      else {
        remove_task_from_timeout_queue_1001166c(sVar2);
        iVar6 = sVar2 * 0x44;
        sVar1 = *(short *)(iVar6 + 0x6a001be8);
        if (sVar1 == -1) {
          iVar7 = DAT_10011d08/*ROM*/ + param_1;
          iVar9 = -0xe;
        }
        else {
          iVar7 = sVar1 * 0x44 + 0x6a001be8;
          iVar9 = 2;
        }
        *(uint16_t *)(iVar9 + iVar7) = 0xffff;
        *(short *)(DAT_10011d08/*ROM*/ + param_1 + -0x10) = sVar1;
        if ((*(byte *)(iVar6 + 0x6a001c06) & 8) == 0) {
          *(uint8_t *)(iVar6 + 0x6a001c06) = 2;
          ready_list_insert(sVar2);
        }
        else {
          *(uint8_t *)(iVar6 + 0x6a001c06) = 8;
        }
        **(uint32_t **)(iVar6 + 0x6a001c10) = (uintptr_t)(param_2);
      }
      uVar8 = 0;
    }
    else {
      uVar8 = E_PAR;
    }
  }
  return uVar8;
}

uint32_t rtos_insert_into_timeout_queue_10010c18(int param_1,int *param_2)
{
  rtos_irq_lock();
  uint32_t _r = rtos_insert_into_timeout_queue_10010c18_locked(param_1, param_2);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_insert_into_timeout_queue_10011644 @ 0x10011644
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a task control block into a kernel timeout queue by updating the head pointer
 *   and linking the node.
 * summary:
 *   The function takes a pointer to a task control block (param_1) and a queue head pointer
 *   (*param_1). It updates a counter at offset 8 of the queue head (unless it is a sentinel
 *   value) and performs a standard singly-linked list insertion by setting the new node's
 *   next pointer and updating the head. This is consistent with the rtos_kernel module's
 *   timeout-queue management.
 * @end */

void rtos_insert_into_timeout_queue_10011644(int *node)

{
  uint8_t *head = (uint8_t *)*node;

  if (head != (uint8_t *)&DAT_6a0036bc) {
    *(int *)(head + 8) = *(int *)(head + 8) + node[2];
  }
  *(int *)((int)*node + 4) = node[1];
  *(int *)node[1] = *node;
  return;
}

/* @k10d rtos_insert_timeout_queue_node @ 0x1000f668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_insert_timeout_queue_node(short param_1,ushort *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x18;
  *(int *)(DAT_10011cf0/*ROM*/ + iVar1 + -0x18) = DAT_10011cf0/*ROM*/ + iVar1 + -0x18;
  *(uint32_t *)(DAT_10011cf0/*ROM*/ + iVar1 + -8) = *(uint32_t *)(param_2 + 4);
  *(short *)(DAT_10011cf0/*ROM*/ + iVar1 + -0xc) = param_1;
  *(ushort *)(DAT_10011cf0/*ROM*/ + iVar1 + -10) = *param_2 | 8;
  *(uint32_t *)(iVar1 + DAT_10011cf0/*ROM*/ + -4) = *(uint32_t *)(param_2 + 2);
  return;
}

/* @k10d rtos_iterate_virtual_callback_table @ 0x1000f4a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Iterates over a table of virtual function pointers and invokes each with a fixed first
 *   argument.
 * summary:
 *   The function reads a count from DAT_10011d18 and a base pointer from PTR_DAT_10011cb8.
 *   It loops through the table, calling each entry at offset 8 with arguments (2, param_1,
 *   param_2, and a value from offset 4 of the table). After the loop, it enters an infinite
 *   loop, suggesting it may be a task entry point or a blocking dispatcher. The module
 *   context indicates this is part of the RTOS kernel services.
 * @end */

void rtos_iterate_virtual_callback_table(uint32_t callback_arg1, uint32_t callback_arg2)

{
  int entry_index;
  int entry_byte_offset;

  entry_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    entry_byte_offset = 0;
    do {
      /* each record is 0xc bytes; fn pointer at +8, shared arg at +4 of first record */
      (*(code *)*(uint32_t *)((char *)PTR_DAT_10011cb8 + entry_byte_offset + 8))
                (2, callback_arg1, callback_arg2,
                 *(uint32_t *)((char *)PTR_DAT_10011cb8 + 4));
      entry_index = entry_index + 1;
      entry_byte_offset = entry_byte_offset + 0xc;
    } while (entry_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}

/* @k10d rtos_iterate_virtual_object_array @ 0x1000f4f0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of virtual objects and calls a virtual method on each, then
 *   enters an infinite loop.
 * summary:
 *   The function reads a count from DAT_10011d18 and a base pointer from PTR_DAT_10011cb8.
 *   It loops through the array, calling a virtual function (slot 1) on each object with
 *   arguments (1, 0, 0, base_ptr+4). After the loop, it enters an infinite do-while loop,
 *   effectively halting execution. No specific camera subsystem or RTOS primitive is
 *   identifiable from the pseudocode alone.
 * @end */

void rtos_iterate_virtual_object_array(void)

{
  int elem_offset;
  int loop_count;

  loop_count = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    elem_offset = 0;
    do {
      /* Original loads callee directly from base+elem_offset+8 (ldi:8 #0x8,r13 / ld @(r13,r12),r12) */
      (*(code *)*(uint32_t *)((char *)PTR_DAT_10011cb8 + elem_offset + 8))(
          1, 0, 0, *(uint32_t*)((char*)PTR_DAT_10011cb8 + 4));
      loop_count = loop_count + 1;
      elem_offset = elem_offset + 0xc;
    } while (loop_count < DAT_10011d18/*ROM*/);
  }
  __halt();
}

/* @k10d rtos_kernel_cyclic_tick_isr @ 0x1000e55c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed broadcast_kernel_event_and_wait)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Iterates over a table of function pointers to broadcast a kernel event, then enters an
 *   infinite loop.
 * summary:
 *   The function checks a count in DAT_10011d18 and, if non-zero, loops through an array of
 *   pointers at PTR_DAT_10011cb8. For each entry, it calls a function pointer with
 *   arguments (4, 0, 0, value_at_ptr+4). After the loop, it executes an infinite do-while
 *   loop, effectively halting the current execution context. The prior notes suggest this
 *   is a kernel ISR or event handler, but the infinite loop at the end is characteristic of
 *   a system halt or a specific wait state rather than a standard interrupt return.
 * @end */

void rtos_kernel_cyclic_tick_isr(void)

{
  int entry_byte_offset;
  int entry_index;

  entry_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    entry_byte_offset = 0;
    do {
      /* Each 12-byte entry: [0]=unknown, [1]=shared 4th arg, [2]=fn pointer */
      ((vtbl_entry *)((char *)PTR_DAT_10011cb8 + entry_byte_offset))[1].fn(
        4, 0, 0, *(uint32_t *)((char *)PTR_DAT_10011cb8 + 4));
      entry_index = entry_index + 1;
      entry_byte_offset = entry_byte_offset + 0xc;
    } while (entry_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}

/* @k10d rtos_kernel_panic @ 0x1000f460
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed report_rtos_error_and_hang)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Iterates over registered error handlers to report an error code, then enters an
 *   infinite loop.
 * summary:
 *   The function checks a count at DAT_10011d18 and, if non-zero, calls a series of
 *   function pointers from the table at PTR_DAT_10011cb8, passing 0x10, the two input
 *   parameters, and a value from the table. After the loop, it executes an infinite do-
 *   while loop, effectively halting the processor. This behavior is consistent with a
 *   kernel panic or fatal error handler in the RTOS kernel module.
 * @end */

void rtos_kernel_panic(uint32_t error_code, uint32_t error_detail)

{
  int handler_index;
  int entry_offset;

  handler_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    entry_offset = 0;
    do {
      /* handler fn is at table_base + entry_offset + 8 (12-byte stride);
         4th arg is the shared field at table_base + 4 */
      ((vtbl_entry*)((char*)PTR_DAT_10011cb8 + entry_offset))[1].fn
                (0x10, error_code, error_detail,
                 *(uint32_t *)((char*)PTR_DAT_10011cb8 + 4));
      handler_index = handler_index + 1;
      entry_offset = entry_offset + 0xc;
    } while (handler_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}

/* @k10d rtos_kernel_sched_setup @ 0x1000e59c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_kernel_dispatch_state)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Sets a global flag and initializes a memory region by writing zeros to a calculated
 *   number of slots.
 * summary:
 *   The function sets DAT_6a003aa8 to 1, then calls set_byte_at_offset_0x2f and
 *   clear_kernel_flag. It calculates a count based on DAT_10011d4a and uses
 *   store_word_to_pointer_1000d41a to write zeros to memory starting at 0x6a003778,
 *   effectively clearing a queue or buffer structure.
 * @end */

void rtos_kernel_sched_setup(void)

{
  int iVar1;
  int iVar2;
  
  DAT_6a003aa8 = 1;
  rtos_set_byte_at_offset_0x2f();
  clear_kernel_flag();
  iVar1 = (DAT_10011d4a/*ROM*/ + 1) * 8 + 3;
  iVar1 = (int)(((uint)(iVar1 >> 1) >> 0x1e) + iVar1) >> 2;
  if (-1 < iVar1) {
    iVar1 = iVar1 + -2;
    iVar2 = 0;
    if (2 < iVar1) {
      do {
        rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003778),0);
        rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a00377c),0);
        rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003780),0);
        iVar1 = iVar1 + -3;
        iVar2 = iVar2 + 0xc;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      rtos_store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003778),0);
      iVar2 = iVar2 + 4;
    }
  }
  return;
}

/* @k10d rtos_kernel_sig_sem @ 0x10010b38
 * name: verified (structural evidence: d313: disassembly (same sem table 0x10011d14; waiter head -1 -> count path, else dequeue via 0x1001166c))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   uITRON sig_sem service: wake the first waiting task or increment the semaphore count.
 * summary:
 *   VERIFIED: d313: disassembly (same sem table 0x10011d14; waiter head -1 -> count path,
 *   else dequeue via 0x1001166c)
 * @end */

static uint32_t rtos_kernel_sig_sem_locked(int sem_index)
{
  int sem_entry_offset;
  short task_link;
  short waiter_head;
  int waiter_head_int;
  int sem_entry_base;
  uint32_t result;
  int store_offset;

  if ((sem_index < 1) || (DAT_10011d48/*ROM*/ < sem_index)) {
    result = E_ID;
  }
  else {
    sem_entry_offset = (short)sem_index * 10;
    sem_entry_base = DAT_10011d14/*ROM*/ + sem_entry_offset;
    waiter_head = *(short *)(sem_entry_base + -10);
    waiter_head_int = (int)waiter_head;
    if (waiter_head_int == -2) {
      result = E_NOEXS;
    }
    else {
      if (waiter_head_int == -1) {
        /* No waiter queued: increment semaphore count.
           field_0x0a (offset -4) is the count; field_0x0c (offset -2) is the limit. */
        if (*(short *)(sem_entry_base + -4) == *(short *)(sem_entry_base + -2)) {
          return E_QOVR;
        }
        *(short *)(sem_entry_base + -4) = *(short *)(sem_entry_base + -4) + 1;
      }
      else {
        /* Wake the first waiting task (waiter_head is a task ID). */
        remove_task_from_timeout_queue_1001166c(waiter_head);
        waiter_head_int = waiter_head_int * 0x44;
        task_link = *(short *)(waiter_head_int + 0x6a001be8);
        if (task_link == -1) {
          /* Task has no successor in the wait chain: unlink from sem slot. */
          sem_entry_base = DAT_10011d14/*ROM*/ + sem_entry_offset;
          store_offset = -8;
        }
        else {
          /* Splice successor into the sem slot's waiter position. */
          sem_entry_base = task_link * 0x44 + 0x6a001be8;
          store_offset = 2;
        }
        *(uint16_t *)(store_offset + sem_entry_base) = 0xffff;
        *(short *)(DAT_10011d14/*ROM*/ + sem_entry_offset + -10) = task_link;
        if ((*(byte *)(waiter_head_int + 0x6a001c06) & 8) == 0) {
          *(uint8_t *)(waiter_head_int + 0x6a001c06) = 2;
          ready_list_insert(waiter_head);
        }
        else {
          *(uint8_t *)(waiter_head_int + 0x6a001c06) = 8;
        }
      }
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_kernel_sig_sem(int sem_index)
{
  rtos_irq_lock();
  uint32_t _r = rtos_kernel_sig_sem_locked(sem_index);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_kernel_stub_noop @ 0x1000e70c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_kernel_stub_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d rtos_link_node_into_list @ 0x10011b7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_link_node_into_list(int *node_pair)

{
  int *node;
  int *next_node;

  node = (int *)*node_pair;
  next_node = (int *)node_pair[1];
  node[1] = (int)next_node;
  *next_node = (int)node;
  return;
}

/* @k10d rtos_query_kernel_state_flag @ 0x10010d98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Returns a boolean indicating whether a kernel state condition is true by calling a
 *   helper and testing its result.
 * summary:
 *   The function calls check_kernel_flag_bit5 and returns true if the result is non-zero,
 *   false otherwise. It acts as a simple boolean wrapper around the callee's return value.
 *   No other side effects or state modifications are visible in this function.
 * @end */

bool rtos_query_kernel_state_flag(void)

{
  int flag_result;

  flag_result = check_kernel_flag_bit5();
  return flag_result != 0;
}

/* @k10d rtos_ready_list_insert_spin @ 0x1000f530
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed idle_task_spin)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Infinite loop that keeps the CPU in a low-power idle state when no other task is ready
 *   to run.
 * summary:
 *   The function consists solely of an infinite do-while loop with no body, performing no
 *   memory accesses or kernel service calls. It is located in the rtos_kernel module and is
 *   consistent with the standard idle task implementation in µITRON/REALOS kernels, which
 *   spins when the ready list is empty. Prior analysis notes confirm this address
 *   (0x1000f530) is the hottest PC when the camera is in a clean idle state.
 * @end */

void rtos_ready_list_insert_spin(void)

{
  __halt();
}

/* @k10d rtos_remove_node_from_queue @ 0x1000dcf4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Unlinks a node from a doubly-linked list and updates the head pointer if necessary.
 * summary:
 *   The function retrieves a node pointer via compute_tcb_array_offset and manipulates the
 *   'next' and 'prev' pointers (offsets 0x0 and 0x2) to remove it from the list. It updates
 *   the list head (DAT_10011c80) if the removed node was the first element. It calls
 *   ready_list_insert or insert_into_priority_queue depending on a status flag, likely to
 *   handle task termination or state changes after removal.
 * @end */

void rtos_remove_node_from_queue(int tcb_array_base, uint32_t tcb_index, int requeue_flag)

{
  int tcb_offset;
  short old_next;
  short prev_index;
  short next_index;
  short *node;

  tcb_offset = ((uint16_t)tcb_index) * 0x44;
  node = (short *)rtos_compute_tcb_array_offset(tcb_array_base, (uint)*(byte *)(tcb_offset + 0x6a001c07));
  if (node != (short *)0x0) {
    old_next = *node;
    prev_index = *(short *)(tcb_offset + 0x6a001bea);
    next_index = *(short *)(tcb_offset + 0x6a001be8);
    if (next_index == -1) {
      node[1] = prev_index;
    }
    else {
      *(short *)(next_index * 0x44 + 0x6a001bea) = prev_index;
    }
    if (prev_index == -1) {
      *node = next_index;
    }
    else {
      *(short *)(prev_index * 0x44 + 0x6a001be8) = next_index;
    }
    if (*(char *)(tcb_offset + 0x6a001c06) == '\x02') {
      ready_list_insert(((uint16_t)tcb_index));
      next_index = *node;
    }
    else {
      if (requeue_flag == 1) {
        rtos_insert_into_priority_queue(((uint16_t)tcb_index), node);
      }
      next_index = *node;
    }
    if ((next_index != old_next) && (next_index != -1)) {
      if (*(char *)(tcb_offset + 0x6a001c07) == '\x0e') {
        (*PTR_FUN_10011c84)(tcb_array_base);
      }
      else if (*(char *)(tcb_offset + 0x6a001c07) == '\b') {
        (*DAT_10011c80/*ROM*/)(tcb_array_base);
      }
    }
  }
  return;
}

/* @k10d rtos_remove_node_from_timeout_queue_1000e46c @ 0x1000e46c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

static uint32_t rtos_remove_node_from_timeout_queue_1000e46c_locked(int node_index)
{
  int node_byte_offset;
  int node_addr;
  int prev_ptr;
  uint32_t result;

  if ((node_index < 1) || (DAT_10011d38/*ROM*/ < node_index)) {
    result = E_ID;
  }
  else {
    node_byte_offset = (short)node_index * 0x1c;
    node_addr = DAT_10011cf4/*ROM*/ + node_byte_offset;
    prev_ptr = *(int *)(node_addr + -0x1c);
    if (prev_ptr == 0) {
      result = E_NOEXS;
    }
    else {
      if (*(int *)(node_addr + -0x1c) != node_addr + -0x1c) {
        rtos_insert_into_timeout_queue_10011644((int *)(node_addr + -0x1c));
      }
      *(uint32_t *)(DAT_10011cf4/*ROM*/ + node_byte_offset + -0x1c) = 0;
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_remove_node_from_timeout_queue_1000e46c(int node_index)
{
  rtos_irq_lock();
  uint32_t _r = rtos_remove_node_from_timeout_queue_1000e46c_locked(node_index);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_remove_task_from_timeout_queue_100115c4 @ 0x100115c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Removes a task from the kernel timeout queue and updates the queue's head pointer if it
 *   was the first entry.
 * summary:
 *   The function clears a link field in a queue node (DAT_10011d04 + offset), calls two
 *   helper functions (update_timeout_queue_entry, dequeue_timeout_entry) likely for list
 *   manipulation or task state updates, and then checks if the removed task was the head of
 *   the queue (indicated by a -1 marker and index comparison). If so, it calls
 *   ready_list_unlink and ready_list_insert to update the queue head and possibly wake the
 *   scheduler. The module context (rtos_kernel, timeout-queue code) strongly supports this
 *   interpretation.
 * @end */

void rtos_remove_task_from_timeout_queue_100115c4(uint32_t task_index, uint32_t queue_slot)

{
  int task_base;
  
  *(uint16_t *)(DAT_10011d04/*ROM*/ + ((uint16_t)queue_slot) * 0xe + -2) = 0;
  rtos_update_timeout_queue_entry(((uint16_t)task_index),((uint16_t)queue_slot));
  dequeue_timeout_entry(((uint16_t)queue_slot));
  task_base = ((uint16_t)task_index) * 0x44;
  if ((*(short *)(task_base + 0x6a001bf0) == -1) &&
     (*(short *)(task_base + 0x6a001c00) < *(short *)(task_base + 0x6a001c04))) {
    ready_list_unlink(((uint16_t)task_index));
    *(uint16_t *)(task_base + 0x6a001c00) = *(uint16_t *)(task_base + 0x6a001c04);
    ready_list_insert(((uint16_t)task_index));
  }
}

/* @k10d rtos_reschedule_raise_dicr @ 0x1000d4e2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_kernel_flag_one)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Sets the global variable at 0x10011c5c to 1.
 * summary:
 *   The function performs a single write operation, assigning the value 1 to the global
 *   variable DAT_10011c5c. It resides in the rtos_kernel module, suggesting it sets a
 *   kernel-level state or flag, but the specific meaning of this flag is not determinable
 *   from the pseudocode alone.
 * @end */

void rtos_reschedule_raise_dicr(void)

{
  *DAT_10011c5c/*ROM*/ = 1;
  return;
}

/* @k10d rtos_return_constant_0x10 @ 0x10011a08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x10(void)

{
  return 0x10;
}

/* @k10d rtos_return_constant_0x100 @ 0x100119fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x100(void)

{
  return 0x100;
}

/* @k10d rtos_return_constant_0x20 @ 0x10011a0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x20(void)

{
  return 0x20;
}

/* @k10d rtos_return_constant_0x200 @ 0x10011a02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x200(void)

{
  return 0x200;
}

/* @k10d rtos_return_constant_0x2000 @ 0x10011a16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x2000(void)

{
  return 0x2000;
}

/* @k10d rtos_return_constant_0x40 @ 0x100119f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x40(void)

{
  return 0x40;
}

/* @k10d rtos_return_constant_0x4000 @ 0x10011a10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x4000(void)

{
  return 0x4000;
}

/* @k10d rtos_return_constant_0x80 @ 0x100119f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_0x80(void)

{
  return 0x80;
}

/* @k10d rtos_return_constant_eight_100119ec @ 0x100119ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_eight_100119ec(void)

{
  return 8;
}

/* @k10d rtos_return_constant_four @ 0x100119f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_four(void)

{
  return 4;
}

/* @k10d rtos_return_constant_two @ 0x100119e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_constant_two(void)

{
  return 2;
}

/* @k10d rtos_return_one_constant_100119e4 @ 0x100119e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_one_constant_100119e4(void)

{
  return 1;
}

/* @k10d rtos_return_zero_stub_10011a1c @ 0x10011a1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_return_zero_stub_10011a1c(void)

{
  return 0;
}

/* @k10d rtos_rtos_can_dispatch @ 0x1000e758
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_dispatch_allowed)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Returns true if the RTOS dispatcher is permitted to run based on a kernel flag or a
 *   global state byte.
 * summary:
 *   Calls rtos_dispatch_allowed_chk and checks if the result is non-zero or if the global
 *   DAT_6a003aa8 is non-zero. This function acts as a gate for scheduler operations, likely
 *   checking if the kernel is in a state where task dispatching is allowed. It is called by
 *   several kernel services including the semaphore wait function.
 * @end */

bool rtos_rtos_can_dispatch(void)

{
  int iVar1;
  
  iVar1 = rtos_dispatch_allowed_chk();
  return iVar1 != 0 || DAT_6a003aa8 != '\0';
}

/* @k10d rtos_set_byte_at_offset_0x2f @ 0x1000d340
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_set_byte_at_offset_0x2f(void)

{
  *(uint8_t *)(DAT_10011c60/*ROM*/ + 0x2f) = 0x10;
  return;
}

/* @k10d rtos_setup_task_stack @ 0x1000e66c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_task_stack_frame)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes a task's initial stack pointer from its stack base and size, stores it in a
 *   per-task array, and initializes the stack frame via a callee.
 * summary:
 *   The function takes a task index (param_1) and a size/offset (param_2). It calculates an
 *   offset (index * 0x44) into a task control block array at 0x6a001bf8, reads the stack
 *   base and size, and computes the initial stack pointer (base + size - 0x50). This
 *   pointer is stored in an array at 0x6a0018c0. Finally, it calls task_frame_init with the
 *   stack base, the computed initial pointer, and param_2, likely to set up the initial
 *   register context (PSW, etc.) on the stack. This is consistent with a task creation or
 *   activation routine in a µITRON-like RTOS.
 * @end */

void rtos_setup_task_stack(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t *puVar2;
  
  iVar1 = (short)param_1 * 0x44;
  puVar2 = (uint32_t *)(*(int *)(iVar1 + 0x6a001bf8) + *(int *)(iVar1 + 0x6a001bfc) + -0x50);
  task_ctx_table[param_1] = puVar2;
  rtos_task_frame_init(*(uint32_t *)(iVar1 + 0x6a001bf4),puVar2,param_2);
  return;
}

/* @k10d rtos_store_value_in_kernel_table_slot @ 0x10010db0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates an index and writes param_2 into a 0x18-byte table entry after checking a
 *   pointer field.
 * summary:
 *   Bounds-checks param_1 against DAT_10011d36 and computes an offset into the table at
 *   DAT_10011cf0. If the entry's first word is non-zero and not self-referential, it calls
 *   insert_into_timeout_queue_10011644, stores param_2 at offset -0x10, and calls
 *   insert_into_timeout_queue_1000fcd4 on the entry base. Returns 0 on success or error
 *   codes 0xffffffee/0xffffffd6 on failure. The module context suggests this is a kernel-
 *   service routine, but the specific subsystem role is not determinable from the
 *   pseudocode alone.
 * @end */

static uint32_t rtos_store_value_in_kernel_table_slot_locked(int entry_index, uint32_t value_to_store)
{
  int entry_offset;
  uint32_t result;
  int entry_base;

  if ((entry_index < 1) || (DAT_10011d36/*ROM*/ < entry_index)) {
    result = E_ID;
  }
  else {
    entry_offset = (short)entry_index * 0x18;
    entry_base = DAT_10011cf0/*ROM*/ + entry_offset;
    if (*(int *)(entry_base + -0x18) == 0) {
      result = E_NOEXS;
    }
    else {
      if (*(int *)(entry_base + -0x18) != entry_base + -0x18) {
        rtos_insert_into_timeout_queue_10011644((int *)(entry_base + -0x18));
      }
      *(uint32_t *)(DAT_10011cf0/*ROM*/ + entry_offset + -0x10) = value_to_store;
      insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf0/*ROM*/ + entry_offset + -0x18));
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_store_value_in_kernel_table_slot(int entry_index, uint32_t value_to_store)
{
  rtos_irq_lock();
  uint32_t _r = rtos_store_value_in_kernel_table_slot_locked(entry_index, value_to_store);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_store_word_to_pointer_1000d41a @ 0x1000d41a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

__attribute__((noinline))
void rtos_store_word_to_pointer_1000d41a(uint32_t *param_1,uint32_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d rtos_svc_raise_dicr_thunk @ 0x1000e644
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed reset_flag_and_dispatch)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Clears a global flag and invokes two kernel service routines in sequence.
 * summary:
 *   The function calls reschedule_raise_dicr, sets the global variable DAT_6a003aa8 to 0,
 *   and then calls empty_kernel_stub_1000d320. It is located in the rtos_kernel module,
 *   suggesting it performs a specific kernel state transition or service request. The exact
 *   roles of the callees are not provided, so the specific kernel operation is not
 *   determinable.
 * @end */

void rtos_svc_raise_dicr_thunk(void)

{
  rtos_reschedule_raise_dicr();
  DAT_6a003aa8 = 0;
  empty_kernel_stub_1000d320(task_ctx_table[0]);
  return;
}

/* @k10d rtos_task_exit_stub @ 0x1000d4be
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed task_termination_handler)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Invokes a cleanup callback for each registered item and then enters an infinite loop to
 *   terminate the task.
 * summary:
 *   Calls rtos_sched_start_gate, then iterates through a table at PTR_DAT_10011cb8 up to
 *   the count in DAT_10011d18, calling a virtual-like function pointer for each entry.
 *   Finally, it enters an infinite loop, consistent with a task termination handler in a
 *   µITRON/REALOS kernel context.
 * @end */

void rtos_task_exit_stub(void)
{
  int entry_index;
  int table_offset;
  
  __trap_rtos_sched_start_gate();
  entry_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    table_offset = 0;
    do {
      uint32_t *table_base = (uint32_t *)PTR_DAT_10011cb8;
      ((vtbl_entry *)((char *)table_base + table_offset))[1].fn(1, 0, 0, table_base[1]);
      entry_index = entry_index + 1;
      table_offset = table_offset + 0xc;
    } while (entry_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}

/* @k10d rtos_task_frame_init @ 0x1000d3fe
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_task_context_frame)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Populates a task context frame with entry point, exit stub, argument, and initial
 *   processor status.
 * summary:
 *   Writes four fields into the memory block pointed to by param_2: the entry PC (param_1)
 *   at offset 0, a constant 0x1f0030 at offset 1, the address of task_exit_stub at offset
 *   2, and param_3 at offset 9. The constant 0x1f0030 matches the FR60Lite PS register
 *   format for user mode with interrupts enabled. This function is part of the RTOS kernel
 *   module and prepares the initial stack frame for a new task.
 * @end */

void rtos_task_frame_init(uint32_t param_1,uint32_t *param_2,uint32_t param_3)

{
  param_2[9] = param_3;
  *param_2 = param_1;
  param_2[2] = (uint32_t)rtos_task_exit_stub;
  param_2[1] = 0x1f0030;
  return;
}

/* @k10d rtos_terminate_task_chain @ 0x1001155c
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Walks a linked list of task IDs and calls two kernel routines to remove each entry.
 * summary:
 *   Reads a short ID from an array indexed by param_1, then iterates a linked list (stride
 *   0xe, next pointer at offset -10) until -1. For each ID it clears a 2-byte field at
 *   DAT_10011d04+id*0xe-2, calls rtos_update_timeout_queue_entry(param_1, id), and calls
 *   dequeue_timeout_entry(id). The module is the RTOS kernel, so this is likely a task or
 *   resource teardown loop, but the exact kernel object is not confirmed by the callees.
 * @end */

void rtos_terminate_task_chain(short param_1)

{
  int iVar1;
  short sVar2;
  
  sVar2 = *(short *)(param_1 * 0x44 + 0x6a001bf0);
  while (sVar2 != -1) {
    iVar1 = sVar2 * 0xe;
    *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar1 + -2) = 0;
    rtos_update_timeout_queue_entry(param_1,sVar2);
    dequeue_timeout_entry(sVar2);
    sVar2 = *(short *)(iVar1 + DAT_10011d04/*ROM*/ + -10);
  }
  return;
}

/* @k10d rtos_terminate_task_if_flag_set @ 0x10011834
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Checks bit 15 of a task control block field and calls a termination routine if set.
 * summary:
 *   The function takes a task ID (param_1) and indexes into a kernel data structure at
 *   offset 0x6a001c1a with a stride of 0x44. It tests bit 15 (0x8000) of the 16-bit value
 *   at that location. If the bit is set, it retrieves a pointer from offset 0x6a001bf8
 *   (same stride) and passes it to insert_into_timeout_queue_1000e780. Given the module is
 *   rtos_kernel and the stride/offsets match typical task control block layouts, this
 *   likely handles task termination or cleanup based on a status flag.
 * @end */

void rtos_terminate_task_if_flag_set(short task_id)
{
  /* TCB array base + per-task stride (0x44 = 68 bytes) */
  int tcb = 0x6a001be8 + task_id * 0x44;

  if ((*(ushort *)(tcb + 0x32) & 0x8000) != 0) {
    rtos_insert_into_timeout_queue_1000e780(*(int *)(tcb + 0x10));
  }
}

/* @k10d rtos_update_timeout_queue_entry @ 0x10011b88
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Updates a timeout queue entry by writing a new timeout value and clearing the
 *   corresponding slot in a parallel array.
 * summary:
 *   The function takes an index (param_1) and a new timeout value (param_2). It reads the
 *   current timeout and associated ID from a queue structure at 0x6a001bf0. Depending on
 *   whether the current timeout or ID is -1 (invalid), it updates the timeout array and
 *   clears the ID array at the appropriate index (param_2 or the old ID). This is
 *   consistent with managing a timeout queue in an RTOS kernel, where entries are added,
 *   removed, or updated.
 * @end */

void rtos_update_timeout_queue_entry(short param_1,short param_2)

{
  short sVar1;
  short sVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = DAT_10011d04/*ROM*/;
  psVar4 = (short *)(param_1 * 0x44 + 0x6a001bf0);
  iVar6 = param_2 * 0xe + DAT_10011d04/*ROM*/;
  sVar1 = *(short *)(iVar6 + -10);
  sVar2 = *(short *)(iVar6 + -8);
  iVar5 = (int)sVar1;
  iVar6 = (int)sVar2;
  if (iVar5 == -1) {
    if (iVar6 == -1) {
      *psVar4 = -1;
    }
    else {
      *(short *)(param_1 * 0x44 + 0x6a001bf2) = sVar2;
      *(uint16_t *)(iVar6 * 0xe + iVar3 + -10) = 0xffff;
    }
  }
  else if (iVar6 == -1) {
    *psVar4 = sVar1;
    *(uint16_t *)(iVar5 * 0xe + iVar3 + -8) = 0xffff;
  }
  else {
    *(short *)(iVar6 * 0xe + DAT_10011d04/*ROM*/ + -10) = sVar1;
    *(short *)(iVar5 * 0xe + DAT_10011d04/*ROM*/ + -8) = sVar2;
  }
  return;
}

/* @k10d rtos_validate_and_dispatch_event @ 0x1000e3d8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates an event descriptor and dispatches it if the target slot is in a ready state.
 * summary:
 *   Checks that param_1 is a valid index within the range defined by DAT_10011d48. It
 *   verifies that the event descriptor at param_2 has a zero type field and valid range
 *   parameters. If the corresponding slot in the array at DAT_10011d14 is marked as -2
 *   (likely 'empty' or 'ready'), it calls write_task_control_block_entry to process the
 *   event. Returns 0 on success or specific error codes (0xffffffee, 0xffffffd7,
 *   0xffffffef, 0xfffffff5) on failure.
 * @end */

static uint32_t rtos_validate_and_dispatch_event_locked(int param_1,ushort *param_2)
{
  uint uVar1;
  uint32_t uVar2;
  
  if ((param_1 < 1) || (DAT_10011d48/*ROM*/ < param_1)) {
    uVar2 = E_ID;
  }
  else if ((*param_2 & 0xfffe) == 0) {
    if ((((*(uint *)(param_2 + 2) < 0x10000) && (uVar1 = *(uint *)(param_2 + 4), uVar1 != 0)) &&
        (uVar1 < 0x10000)) && (*(uint *)(param_2 + 2) <= uVar1)) {
      if (*(short *)((short)param_1 * 10 + DAT_10011d14/*ROM*/ + -10) == -2) {
        rtos_write_task_control_block_entry((short)param_1,param_2);
        uVar2 = 0;
      }
      else {
        uVar2 = E_OBJ;
      }
    }
    else {
      uVar2 = E_PAR;
    }
  }
  else {
    uVar2 = E_RSATR;
  }
  return uVar2;
}

uint32_t rtos_validate_and_dispatch_event(int param_1,ushort *param_2)
{
  rtos_irq_lock();
  uint32_t _r = rtos_validate_and_dispatch_event_locked(param_1, param_2);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_validate_and_dispatch_task_request @ 0x10011860
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and request parameters, then dispatches to a handler or
 *   initialization routine.
 * summary:
 *   Checks if param_1 is within the range defined by DAT_10011d4a and validates fields in
 *   the param_2 structure (flags, indices, alignment). If valid, it checks a status word at
 *   an offset from param_1; if -2, it calls allocate_kernel_memory_block and
 *   initialize_task_control_block, or cre_tsk_insert_setup based on a flag bit. Returns
 *   specific error codes (0xffffffee, 0xffffffef, etc.) for various validation failures.
 * @end */

static uint32_t rtos_validate_and_dispatch_task_request_locked(int task_index, ushort *req)
{
  int table_offset;
  uint32_t result;
  int alloc_ret;
  uint32_t task_handle;

  if ((task_index < 1) || (DAT_10011d4a/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else if ((*req & 0xfffd) == 0) {
    if (((((short)req[6] < 1) || (DAT_10011d4c/*ROM*/ < (short)req[6])) ||
        (task_handle = *(uint *)(req + 10), (task_handle & 3) != 0)) ||
       ((*(uint *)(req + 8) < 0x60 || ((*(uint *)(req + 8) & 3) != 0)))) {
      result = E_PAR;
    }
    else {
      /* 16-bit table stride: (short)task_index * 0x44, truncated to 16 bits by mulh/MDL */
      table_offset = (short)task_index * 0x44;
      if (*(short *)(table_offset + 0x6a001be8) == -2) {
        if ((task_handle == 0) &&
            (alloc_ret = rtos_allocate_kernel_memory_block(*(uint *)(req + 8), &task_handle),
             alloc_ret != 1)) {
          result = E_NOMEM;
        }
        else {
          initialize_task_control_block((short)task_index, req, task_handle);
          if ((*req & 2) == 0) {
            *(uint8_t *)(table_offset + 0x6a001c06) = 0x10;
            result = 0;
          }
          else {
            cre_tsk_insert_setup(task_index, task_handle);
            result = 0;
          }
        }
      }
      else {
        result = E_OBJ;
      }
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}

uint32_t rtos_validate_and_dispatch_task_request(int task_index, ushort *req)
{
  rtos_irq_lock();
  uint32_t _r = rtos_validate_and_dispatch_task_request_locked(task_index, req);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_validate_and_lock_task_slot @ 0x10010edc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and ensures its control block is in a locked/active state before
 *   returning success.
 * summary:
 *   Checks if param_1 is within the range [1, DAT_10011d36]. It calculates an offset into a
 *   table at DAT_10011cf0 (stride 0x18) and checks the value at offset -0x18. If that value
 *   is 0, it returns an error (0xffffffd6). If it is not equal to its own address, it calls
 *   insert_into_timeout_queue_10011644 and sets it to its own address (a self-referential
 *   lock). Returns 0 on success.
 * @end */

static uint32_t rtos_validate_and_lock_task_slot_locked(int task_index)
{
  uint32_t result;
  int slot_offset;
  int slot_base;

  if ((task_index < 1) || (DAT_10011d36/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else {
    slot_offset = (short)task_index * 0x18;
    slot_base = DAT_10011cf0/*ROM*/ + slot_offset;
    if (*(int *)(slot_base + -0x18) == 0) {
      result = E_NOEXS;
    }
    else {
      if (*(int *)(slot_base + -0x18) != slot_base + -0x18) {
        rtos_insert_into_timeout_queue_10011644((int *)(slot_base + -0x18));
        slot_offset = DAT_10011cf0/*ROM*/ + slot_offset;
        *(int *)(slot_offset + -0x18) = slot_offset + -0x18;
      }
      result = 0;
    }
  }
  return result;
}

uint32_t rtos_validate_and_lock_task_slot(int task_index)
{
  rtos_irq_lock();
  uint32_t _r = rtos_validate_and_lock_task_slot_locked(task_index);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_validate_and_store_task_param @ 0x1000e2b0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and parameter flags, then stores a value into a task control
 *   block field.
 * summary:
 *   Checks that param_1 is within the range defined by DAT_10011d42 and that the low bits
 *   of *param_2 are zero. If valid, it accesses an entry in an array at DAT_10011d08
 *   (stride 0x10) and checks a status field at offset -0x10 for the value -2. If the status
 *   is -2 and bit 1 of *param_2 is set, it stores param_2[1] into the field at offset -0x10
 *   after checking it is >= 1. Finally, it calls initialize_timeout_queue_node_1000f778
 *   with the original arguments. Returns specific error codes (0xffffffee, 0xffffffef,
 *   0xffffffd7, 0xfffffff5) for various validation failures.
 * @end */

static uint32_t rtos_validate_and_store_task_param_locked(int task_index, ushort *flags_and_value)
{
  uint32_t result;
  int tcb_entry;

  if ((task_index < 1) || (DAT_10011d42/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else if ((*flags_and_value & 0xfffc) == 0) {
    tcb_entry = DAT_10011d08/*ROM*/ + task_index * 0x10;
    if (*(short *)(tcb_entry + -0x10) == -2) {
      if ((*flags_and_value & 2) != 0) {
        if ((short)flags_and_value[1] < 1) {
          return E_PAR;
        }
        *(ushort *)(tcb_entry + -10) = flags_and_value[1];
      }
      rtos_initialize_timeout_queue_node_1000f778(task_index, flags_and_value);
      result = 0;
    }
    else {
      result = E_OBJ;
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}

uint32_t rtos_validate_and_store_task_param(int task_index, ushort *flags_and_value)
{
  rtos_irq_lock();
  uint32_t _r = rtos_validate_and_store_task_param_locked(task_index, flags_and_value);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_validate_task_id_and_flag @ 0x1000e23c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Checks a task ID against a global bound and a flag word, returning kernel error codes
 *   or calling a helper.
 * summary:
 *   The function validates param_1 against DAT_10011d46 and checks the low bits of
 *   *param_2. If the ID is out of range it returns 0xffffffee (E_ID). If the flag is zero,
 *   it indexes a table at DAT_10011d10 with stride 0xc; if the entry is -2, it calls
 *   write_timeout_queue_node and returns 0 (E_OK), otherwise it returns 0xffffffd7 (E_OBJ).
 *   If the flag is non-zero, it returns 0xfffffff5 (E_PARA). The source module is
 *   identified as rtos_kernel, and the error codes match standard µITRON/REALOS kernel
 *   service return values.
 * @end */

static uint32_t rtos_validate_task_id_and_flag_locked(int param_1,ushort *param_2)
{
  uint32_t uVar1;
  
  if ((param_1 < 1) || (DAT_10011d46/*ROM*/ < param_1)) {
    uVar1 = E_ID;
  }
  else if ((*param_2 & 0xfff8) == 0) {
    if (*(short *)((short)param_1 * 0xc + DAT_10011d10/*ROM*/ + -0xc) == -2) {
      rtos_write_timeout_queue_node((short)param_1,param_2);
      uVar1 = 0;
    }
    else {
      uVar1 = E_OBJ;
    }
  }
  else {
    uVar1 = E_RSATR;
  }
  return uVar1;
}

uint32_t rtos_validate_task_id_and_flag(int param_1,ushort *param_2)
{
  rtos_irq_lock();
  uint32_t _r = rtos_validate_task_id_and_flag_locked(param_1, param_2);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_validate_task_request @ 0x1000e344
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and request flags, returning specific error codes or dispatching
 *   a valid request.
 * summary:
 *   Checks if param_1 is within the range defined by DAT_10011d40. If valid, it inspects
 *   the flags in *param_2; if the lower 12 bits are zero, it checks a specific sub-
 *   condition involving param_2[1] and DAT_10011d4c. If the state at DAT_10011d04 +
 *   param_1*0xe is -2, it calls initialize_queue_node. Returns 0 on success or negative
 *   error codes (0xffffffee, 0xffffffef, 0xffffffd7, 0xfffffff5) on failure.
 * @end */

static uint32_t rtos_validate_task_request_locked(int task_id, ushort *req_flags)
{
  uint32_t result;

  if ((task_id < 1) || (DAT_10011d40/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else if ((*req_flags & 0xfffc) == 0) {
    if ((*req_flags == 3) && (((short)req_flags[1] < 1 || (DAT_10011d4c/*ROM*/ < (short)req_flags[1])))) {
      result = E_PAR;
    }
    else if (*(short *)((short)task_id * 0xe + DAT_10011d04/*ROM*/ + -0xe) == -2) {
      rtos_initialize_queue_node((short)task_id, req_flags);
      result = 0;
    }
    else {
      result = E_OBJ;
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}

uint32_t rtos_validate_task_request(int task_id, ushort *req_flags)
{
  rtos_irq_lock();
  uint32_t _r = rtos_validate_task_request_locked(task_id, req_flags);
  rtos_irq_unlock();
  return _r;
}

/* @k10d rtos_write_task_control_block_entry @ 0x1000f94c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_write_task_control_block_entry(short param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 10;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar1 + -10) = 0xffff;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar1 + -8) = 0xffff;
  *(short *)(DAT_10011d14/*ROM*/ + iVar1 + -4) = (short)*(uint32_t *)(param_2 + 2);
  *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar1 + -6) = *param_2;
  *(short *)(iVar1 + DAT_10011d14/*ROM*/ + -2) = (short)*(uint32_t *)(param_2 + 4);
  return;
}

/* @k10d rtos_write_timeout_queue_node @ 0x1000f73c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_write_timeout_queue_node(short param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0xc;
  *(uint16_t *)(DAT_10011d10/*ROM*/ + iVar1 + -0xc) = 0xffff;
  *(uint16_t *)(DAT_10011d10/*ROM*/ + iVar1 + -10) = 0xffff;
  *(uint16_t *)(DAT_10011d10/*ROM*/ + iVar1 + -8) = *param_2;
  *(uint32_t *)(iVar1 + DAT_10011d10/*ROM*/ + -4) = *(uint32_t *)(param_2 + 2);
  return;
}

/* @k10d rtos_zero_if_flag_set @ 0x1000e76c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

uint32_t rtos_zero_if_flag_set(uint32_t param_1)

{
  if (DAT_6a003aa8 == '\0') {
    param_1 = 0;
  }
  return param_1;
}

/* @k10d rtos_zero_two_word_struct @ 0x1000d4ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */

void rtos_zero_two_word_struct(uint32_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  return;
}

/* @k10d FUN_1000e6a6 @ 0x1000e6a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (routed from 999_unassigned by VA neighborhood)
 * @end */

void __attribute__((noinline)) rtos_empty_kernel_stub_1000e6a6(void)

{
  return;
}

/* @k10d FUN_1000e762 @ 0x1000e762
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (routed from 999_unassigned by VA neighborhood)
 * @end */

bool __attribute__((noinline)) rtos_check_flag_or_global_1000e762(int param_1)

{
  return param_1 != 0 || DAT_6a003aa8 != '\0';
}
