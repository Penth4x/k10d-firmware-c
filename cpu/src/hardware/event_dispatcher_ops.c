/* EventDispatcherOps (12 flat C event dispatcher / IRQ post helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sys_irq_driver.h"
#include "event_dispatcher_ops.h"

/* @k10d call_helper_with_fixed_args_104fb03c @ 0x104fb03c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer and two fixed constants, returning the helper's
 *   result.
 * summary:
 *   This is a thin wrapper that forwards param_1 to event_dispatcher along with the
 *   constants -0x7fffffe6 (0x8000001a) and 1, then returns the callee's return value. It is
 *   invoked by the verified hw_irq_source_demux, suggesting it handles a specific interrupt
 *   source, but the exact role of the callee is unknown.
 * @end */

uint32_t edsp_call_helper_with_fixed_args_104fb03c(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = edsp_event_dispatcher(param_1,-0x7fffffe6,1);
  return uVar1;
}

/* @k10d call_helper_with_fixed_args_104fb04c @ 0x104fb04c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Calls event_dispatcher with param_1 and two fixed constants, returning its result.
 * summary:
 *   Thin wrapper that forwards its single pointer argument to event_dispatcher along with
 *   the constants -0x7fffffe5 and 1. The return value of the callee is passed back to the
 *   caller. No other side effects are visible in this function.
 * @end */

uint32_t edsp_call_helper_with_fixed_args_104fb04c(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = edsp_event_dispatcher(param_1,-0x7fffffe5,1);
  return uVar1;
}

/* @k10d check_and_acknowledge_irq_source_104fac34 @ 0x104fac34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Checks an interrupt status flag, acknowledges it if set, and triggers a follow-up
 *   handler.
 * summary:
 *   Reads a pointer from offset 0x108 of the input object and passes it to
 *   test_bit15_of_dat_400a0032 to check a status condition. If the condition is true, it
 *   calls write_constant_to_mmio to acknowledge the interrupt and
 *   test_bit15_of_dat_400a0030 to re-check or verify the state. If the second check passes,
 *   it calls event_dispatcher with the object and specific constants (-0x7ffffff3, 1) to
 *   process the event. Returns 0 if no action was taken, or the result of the handler
 *   otherwise.
 * @end */

uint32_t edsp_check_and_acknowledge_irq_source_104fac34(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = prime_sys_irq_read_400a0032_256a((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar2 = 0;
  if (iVar1 != 0) {
    prime_sys_irq_write_400a0032_2580((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
    iVar1 = prime_sys_irq_read_400a0030_2554((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
    if (iVar1 != 0) {
      uVar2 = edsp_event_dispatcher(param_1,-0x7ffffff3,1);
    }
  }
  return uVar2;
}

/* @k10d clock_tick_post_a @ 0x104fa8d6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_watch_counter_status)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads and clears a 16-bit status word from a watch-counter/RTC I/O block via helper
 *   functions.
 * summary:
 *   The function retrieves a value from the object field at offset 0x108 using
 *   read_mmio_word_masked_104520b0, then calls write_gpio_key_port with that value (likely
 *   an acknowledge/clear operation). It then reads another value via
 *   read_mmio_word_masked_1045209e, ANDs the two results with 0xffff, and if non-zero,
 *   calls event_dispatcher with the masked value. The caller is an IRQ demux for the watch-
 *   counter source, consistent with the 0x40090000 watch-counter/RTC I/O region in the
 *   brief.
 * @end */

uint32_t edsp_clock_tick_post_a(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar1 = prime_sys_irq_read_40128004_20b0((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_40128004_20c2((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_40128002_209e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = edsp_event_dispatcher(param_1,-0x7fffffff,uVar1);
  }
  return uVar3;
}

/* @k10d clock_tick_post_c @ 0x104fa97a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed poll_ten_timer_status_flags)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads ten timer status flags from a control block and posts an event for each flag that
 *   is set.
 * summary:
 *   The function iterates over ten distinct timer channels, each identified by a pair of
 *   helper functions (e.g.,
 *   read_mmio_word_masked_10452196/write_masked_value_to_dat_4000c212) that read and clear
 *   a status word from the object at offset 0x108. It masks the result with 0xffff and, if
 *   non-zero, calls event_dispatcher with a unique negative ID (from -0x7ffffffd to
 *   -0x7ffffff4) to post an event. The caller is an IRQ demultiplexer, suggesting these are
 *   hardware timer interrupt sources being serviced and re-posted to the event system.
 * @end */

uint32_t edsp_clock_tick_post_c(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar1 = prime_sys_irq_read_4000c212_2196((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c212_21a8((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c210_211e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffffd,uVar1);
  }
  uVar1 = prime_sys_irq_read_4000c312_21b8((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c312_21ca((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c310_2140((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffffc,uVar1);
  }
  uVar1 = prime_sys_irq_read_4000c412_21da((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c412_21ec((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c410_2162((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffffb,uVar1);
  }
  uVar1 = prime_sys_irq_read_4000c512_21fc((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c512_220e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c510_2184((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffffa,uVar1);
  }
  uVar1 = prime_sys_irq_read_4000c612_2338((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c612_2374((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c610_2240((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff9,uVar1);
  }
  uVar1 = prime_sys_irq_read_4000c712_2396((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c712_23d2((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c710_229e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff8,uVar1);
  }
  uVar1 = prime_sys_irq_read_4000c812_23f4((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_4000c812_2430((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_4000c810_22fc((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff7,uVar1);
  }
  uVar1 = prime_sys_irq_read_40000006_24c4((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_40000006_24d4((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_40000006_2464((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff6,uVar1);
  }
  uVar1 = prime_sys_irq_read_40004006_24ea((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_40004006_24fa((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_40004006_248a((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff5,uVar1);
  }
  uVar1 = prime_sys_irq_read_40008006_2514((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_40008006_2524((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_40008006_24b0((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff4,uVar1);
  }
  return uVar3;
}

/* @k10d event_dispatcher @ 0x104fb05c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_event_to_handlers)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Scans a table of 8 event-handler pairs and invokes the matching handler's virtual
 *   method for the given event ID.
 * summary:
 *   Iterates through 8 entries in a structure starting at param_1. For each entry, it
 *   checks if the event ID at offset 0x88+4*i matches param_2. If it matches and the
 *   handler object pointer at offset 8+4*i is non-null, it calls virtual slot 2 (vtable
 *   offset 0x14) on that object, passing the adjusted this pointer, the event ID, and
 *   param_3. The return value of the last matching handler call is returned.
 * @end */

uint32_t edsp_event_dispatcher(cls_105d4190 *obj, int event_id, uint32_t event_data)

{
  int *handler;
  uint32_t result;
  int byte_offset;
  int remaining;

  result = 0;
  remaining = 7;
  byte_offset = 0;
  do {
    if ((*(int *)((int)obj + byte_offset + 0x88) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 8), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    if ((*(int *)((int)obj + byte_offset + 0x8c) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 0xc), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    if ((*(int *)((int)obj + byte_offset + 0x90) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 0x10), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    if ((*(int *)((int)obj + byte_offset + 0x94) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 0x14), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    remaining = remaining + -1;
    byte_offset = byte_offset + 0x10;
  } while (-1 < remaining);
  return result;
}

/* @k10d imgp_irq_post @ 0x104fa928
 * name: verified (structural evidence: d313: decompile; dispatcher 0x104f94a0 case 0x13; with the qemu model each engine completion arrives here; old name clock_tick_post_b was wrong)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Interrupt source 0x13 (vector 35) body: read and clear 0x40060032 masked by 0x40060030
 *   and dispatch hardware event 0x80000002 with the bits.
 * summary:
 *   VERIFIED: d313: decompile; dispatcher 0x104f94a0 case 0x13; with the qemu model each
 *   engine completion arrives here; old name clock_tick_post_b was wrong
 * @end */

uint32_t edsp_imgp_irq_post(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar1 = prime_sys_irq_imgp_irq_status((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_imgp_irq_clear((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_imgp_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffffe,uVar1);
  }
  return uVar3;
}

/* @k10d invoke_vtable_slot_by_flag_104fa86a @ 0x104fa86a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual call on an object pointer, selecting between two vtable slots
 *   based on a boolean flag.
 * summary:
 *   The function reads an object pointer from offset 0x110 of param_1. It then performs a
 *   virtual call using the Cfront idiom. If param_2 is 0, it calls virtual slot 10 (offset
 *   0x54); otherwise, it calls virtual slot 9 (offset 0x4c). The 'this' pointer is adjusted
 *   by a short value stored at the corresponding offset minus 4. No specific camera
 *   subsystem behavior is evident from the code alone.
 * @end */

void edsp_invoke_vtable_slot_by_flag_104fa86a(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x110);
  if (param_2 == 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].adj,param_2);
  }
  else {
    (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj,param_2);
  }
  return;
}

/* @k10d invoke_vtable_slot_by_flag_104fa8a0 @ 0x104fa8a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual call on an object pointer stored at offset 0x114, selecting slot
 *   11 or 10 based on param_2.
 * summary:
 *   The function reads an object pointer from param_1 + 0x114. It then performs a Cfront-
 *   style virtual call using the vtable pointer at offset 4 of that object. If param_2 is
 *   0, it calls virtual slot 11 (offset 0x54); otherwise, it calls virtual slot 10 (offset
 *   0x4c). The 'this' pointer is adjusted by the short value stored at the corresponding
 *   offset minus 4 (0x50 or 0x48). No specific camera subsystem behavior is evident from
 *   the pseudocode alone.
 * @end */

void edsp_invoke_vtable_slot_by_flag_104fa8a0(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x114);
  if (param_2 == 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].adj,param_2);
  }
  else {
    (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj,param_2);
  }
  return;
}

/* @k10d poll_three_irq_status_words @ 0x104fac84
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads three status words from an object at offset 0x108, clears them, and reports any
 *   pending bits via a callback.
 * summary:
 *   The function performs three sequential read-clear-check cycles on a pointer stored at
 *   param_1+0x108. For each cycle, it reads a status word, writes it back (likely to clear
 *   the interrupt), reads a mask, and if the masked result is non-zero, calls
 *   event_dispatcher with a distinct negative constant (-0x7ffffff2, -0x7ffffff1,
 *   -0x7ffffff0) and the pending bits. The caller is an IRQ demultiplexer, suggesting this
 *   handles a specific hardware block's interrupt sources.
 * @end */

uint32_t edsp_poll_three_irq_status_words(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar1 = prime_sys_irq_read_40030ff6_25b0((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_40030ff6_25c2((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_40030ff4_259e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff2,uVar1);
  }
  uVar1 = prime_sys_irq_read_40030402_25f8((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_write_40030402_2608((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_read_40030402_25e4((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 != 0) {
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff1,uVar1);
  }
  uVar1 = prime_sys_irq_read_4003000f_2644((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  if (uVar1 != 0) {
    prime_sys_irq_write_4003000f_264e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
    uVar2 = prime_sys_irq_read_4003000e_263a((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
    uVar3 = edsp_event_dispatcher(param_1,-0x7ffffff0,uVar2 & uVar1 & 0xff);
  }
  return uVar3;
}

/* @k10d rescon0_irq_post @ 0x104fad62
 * name: verified (structural evidence: d313: decompile; dispatcher 0x104f94a0 case 0x17; old name read_and_dispatch_timer_event was wrong)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Interrupt source 0x17 (vector 39) body: read and clear resolution converter 0 status,
 *   dispatch hardware event 0x80000011.
 * summary:
 *   VERIFIED: d313: decompile; dispatcher 0x104f94a0 case 0x17; old name
 *   read_and_dispatch_timer_event was wrong
 * @end */

uint32_t edsp_rescon0_irq_post(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar1 = prime_sys_irq_rescon0_irq_status((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_rescon0_irq_clear((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_rescon0_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = edsp_event_dispatcher(param_1,-0x7fffffef,uVar1);
  }
  return uVar3;
}

/* @k10d rescon1_irq_post @ 0x104fadb4
 * name: verified (structural evidence: d313: decompile; dispatcher case 0x18; with the qemu model each rescon1 completion arrives here)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Interrupt source 0x18 (vector 40) body: read and clear resolution converter 1 status,
 *   dispatch hardware event 0x80000012.
 * summary:
 *   VERIFIED: d313: decompile; dispatcher case 0x18; with the qemu model each rescon1
 *   completion arrives here
 * @end */

uint32_t edsp_rescon1_irq_post(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar1 = prime_sys_irq_rescon1_irq_status((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  prime_sys_irq_rescon1_irq_clear((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)),uVar1);
  uVar2 = prime_sys_irq_rescon1_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x108)));
  uVar1 = uVar1 & uVar2 & 0xffff;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = edsp_event_dispatcher(param_1,-0x7fffffee,uVar1);
  }
  return uVar3;
}
