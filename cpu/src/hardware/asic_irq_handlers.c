/* AsicIrqHandlers (7 flat ASIC IRQ-source handler funcs, consolidated from 262_event_dispatcher) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sys_irq_driver.h"
#include "asic_irq_regs.h"
#include "asic_irq_handlers.h"
#include "event_dispatcher_ops.h"

/* @k10d watch_counter_isr @ 0x104fae06
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed handle_watch_counter_irq)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Checks a status flag at offset 0x108, clears it if set, and conditionally posts an
 *   event via edsp_event_dispatcher.
 * summary:
 *   The function reads a pointer from param_1+0x108 and passes it to
 *   read_watch_counter_bit15 to check a status. If the status is non-zero, it calls
 *   write_watch_counter_register to clear/acknowledge the status. It then re-checks the
 *   status with clock_set_check; if still non-zero, it calls edsp_event_dispatcher with param_1,
 *   -0x7fffffed (0x80000013), and 1. The caller is an IRQ demultiplexer, suggesting this
 *   handles a specific hardware interrupt source, likely the watch-counter/RTC based on the
 *   event ID 0x80000013.
 * @end */
uint32_t asic_irq_handle_watch_counter(void *irq_obj)
{
  cls_105d4190 *obj = (cls_105d4190 *)irq_obj;
  int iVar1;
  uint32_t result;

  iVar1 = prime_sys_irq_read_40090006_2832((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
  result = 0;
  if (iVar1 != 0) {
    prime_sys_irq_write_40090006_2848((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
    iVar1 = prime_sys_irq_read_40090004_281c((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
    if (iVar1 != 0) {
      result = edsp_event_dispatcher(obj, -0x7fffffed, 1);
    }
  }
  return result;
}

/* @k10d check_and_acknowledge_irq_source_104fae56 @ 0x104fae56
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Checks a status flag at offset 0x108, clears it if set, and triggers a follow-up
 *   handler.
 * summary:
 *   The function reads a value from param_1+0x108 via check_bit15_of_dat_400d0006. If non-
 *   zero, it calls write_value_to_dat_400d0006 (likely an acknowledge/clear operation) and
 *   then check_bit15_of_dat_400d0004. If the second check is also non-zero, it calls
 *   edsp_event_dispatcher with arguments (param_1, 0x80000004, 1). The caller is an IRQ
 *   demultiplexer, suggesting this handles a specific interrupt source's status and
 *   dispatch.
 * @end */
uint32_t asic_irq_handle_400d(void *irq_obj)
{
  cls_105d4190 *obj = (cls_105d4190 *)irq_obj;
  int iVar1;
  uint32_t uVar2;

  iVar1 = prime_sys_irq_read_400d0006_2882((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
  uVar2 = 0;
  if (iVar1 != 0) {
    prime_sys_irq_write_400d0006_2898((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
    iVar1 = prime_sys_irq_read_400d0004_286c((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
    if (iVar1 != 0) {
      uVar2 = edsp_event_dispatcher(obj, -0x7fffffec, 1);
    }
  }
  return uVar2;
}

/* @k10d clock_rtc_handler @ 0x104faea6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_watch_counter_status)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads and clears a status word from a hardware block, then posts an event if the lower
 *   16 bits are non-zero.
 * summary:
 *   The function reads a value from an object field at offset 0x108 using
 *   rtc_read_reg_pair_0104, then writes that value back via store_two_bit_fields_to_globals
 *   (likely an acknowledge/clear operation). It reads a second value from the same field
 *   using rtc_read_reg_pair_0106, ANDs the two results, and masks to 16 bits. If the result
 *   is non-zero, it calls edsp_event_dispatcher with a constant argument (-0x7fffffeb, which is
 *   0x80000015) to post an event or signal. The caller is an IRQ demultiplexer, suggesting
 *   this handles a periodic or interrupt-driven status check for a hardware peripheral.
 * @end */
uint32_t asic_irq_handle_rtc(void *irq_obj)
{
  cls_105d4190 *rtc = (cls_105d4190 *)irq_obj;
  uint status_0104;
  uint status_0106;
  uint32_t result;

  status_0104 = prime_sys_irq_rtc_read_reg_pair_0104((PrimeSysIrqDriver *)(uintptr_t)(rtc->field_0x108));
  prime_sys_irq_write_401c0104_2930((PrimeSysIrqDriver *)(uintptr_t)(rtc->field_0x108), status_0104);
  status_0106 = prime_sys_irq_rtc_read_reg_pair_0106((PrimeSysIrqDriver *)(uintptr_t)(rtc->field_0x108));
  status_0104 = status_0104 & status_0106 & 0xffff;
  if (status_0104 == 0) {
    result = 0;
  }
  else {
    result = edsp_event_dispatcher(rtc, -0x7fffffeb, status_0104);
  }
  return result;
}

/* @k10d poll_and_ack_irq_source @ 0x104faef8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Checks an IRQ source status, acknowledges it if set, and triggers a follow-up handler.
 * summary:
 *   Reads a status flag via check_bit_15_of_dat_400e0016 from a pointer stored at offset
 *   0x108 of the input object. If the flag is non-zero, it calls set_dat_400e0016_to_8000
 *   to acknowledge/clear the source, then checks a second condition via
 *   test_bit15_of_dat_400e0014. If that second check passes, it invokes edsp_event_dispatcher
 *   with the object and constants -0x7fffffea (0x2) and 1. Returns 0 if no action was
 *   taken, or the result of edsp_event_dispatcher otherwise. The caller is a hardware IRQ source
 *   demultiplexer, suggesting this handles a specific interrupt source's status and
 *   dispatch.
 * @end */
uint32_t asic_irq_handle_400e(void *irq_obj)
{
  cls_105d4190 *obj = (cls_105d4190 *)irq_obj;
  int iVar1;
  uint32_t uVar2;

  iVar1 = prime_sys_irq_read_400e0016_297a((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
  uVar2 = 0;
  if (iVar1 != 0) {
    prime_sys_irq_write_400e0016_2990((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
    iVar1 = prime_sys_irq_read_400e0014_2964((PrimeSysIrqDriver *)(uintptr_t)(obj->field_0x108));
    if (iVar1 != 0) {
      uVar2 = edsp_event_dispatcher(obj, -0x7fffffea, 1);
    }
  }
  return uVar2;
}

/* @k10d check_and_acknowledge_irq_source_104faf48 @ 0x104faf48
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Checks an IRQ status flag, acknowledges it if set, and conditionally triggers a follow-
 *   up handler.
 * summary:
 *   Reads a status word from an object field at offset 0x108 via check_bit7_of_0x4007000c.
 *   If non-zero, it calls set_bit7_of_dat_4007000c to clear/acknowledge the status, then
 *   re-checks via check_bit15_of_0x4007000c. If still active, it invokes edsp_event_dispatcher
 *   with a large negative constant (-0x7fffffe9, likely a timeout or ID) and a flag of 1.
 *   Returns 0 or the result of the follow-up call. The caller is a hardware IRQ
 *   demultiplexer, suggesting this handles a specific interrupt source's status and
 *   acknowledgment.
 * @end */
uint32_t asic_irq_handle_4007(void *irq_obj)
{
  cls_105d4190 *obj = (cls_105d4190 *)irq_obj;
  int status;
  uint32_t result;

  status = asic_irq_4007_is_pending(obj->field_0x108);
  result = 0;
  if (status != 0) {
    asic_irq_4007_ack_pending(obj->field_0x108);
    status = asic_irq_4007_is_enabled(obj->field_0x108);
    if (status != 0) {
      result = edsp_event_dispatcher(obj, -0x7fffffe9, 1);
    }
  }
  return result;
}

/* @k10d read_and_ack_irq_status_104faf98 @ 0x104faf98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * @end */
uint32_t asic_irq_handle_4005(void *irq_obj)
{
  cls_105d4190 *obj = (cls_105d4190 *)irq_obj;
  uint raw_status;
  uint mask;
  uint32_t result;

  raw_status = asic_irq_4005_get_status(obj->field_0x108);
  asic_irq_4005_ack_status(obj->field_0x108, raw_status);
  mask = asic_irq_4005_get_mask(obj->field_0x108);
  raw_status = raw_status & mask & 0xffff;
  if (raw_status == 0) {
    result = 0;
  }
  else {
    result = edsp_event_dispatcher(obj, -0x7fffffe8, raw_status);
  }
  return result;
}

/* @k10d read_and_ack_irq_status_104fafea @ 0x104fafea
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads an IRQ status word from an object field, acknowledges it, and returns a masked
 *   status value if non-zero.
 * summary:
 *   The function reads a 32-bit value from offset 0x108 of the object pointed to by param_1
 *   using read_mmio_status_bits_10452a56. It then calls write_masked_value_to_400403f6 with
 *   the original value and the read value, likely to acknowledge or clear the status. It
 *   reads the field again via read_mmio_status_bits_10452a44, masks the result with the
 *   initial read value and 0xffff, and if non-zero, calls edsp_event_dispatcher with the object,
 *   a constant, and the masked value. The caller is an IRQ source dispatcher, suggesting
 *   this handles a specific interrupt source's status.
 * @end */
uint32_t asic_irq_handle_4004(void *irq_obj)
{
  cls_105d4190 *obj = (cls_105d4190 *)irq_obj;
  uint first_status;
  uint second_status;
  uint32_t dispatch_result;

  first_status = asic_irq_4004_get_status(obj->field_0x108);
  asic_irq_4004_ack_status(obj->field_0x108, first_status);
  second_status = asic_irq_4004_get_mask(obj->field_0x108);
  first_status = first_status & second_status & 0xffff;
  if (first_status == 0) {
    dispatch_result = 0;
  }
  else {
    dispatch_result = edsp_event_dispatcher(obj, -0x7fffffe7, first_status);
  }
  return dispatch_result;
}
