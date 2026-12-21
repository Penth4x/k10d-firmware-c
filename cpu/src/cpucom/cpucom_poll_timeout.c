/* ---------------------------------------------------------------------------
 * cpucom_poll_timeout.c — CpucomPollTimeout class (vtable 0x105a7df8, 0x3c bytes, 33 methods)
 *
 * Units 142 + 143 consolidated in ROM address order (0x10466a2a..0x10466ffa).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_mutex.h"
#include "gpio_pin_driver.h"
#include "ext_irq_pin_driver.h"
#include "irq_dispatcher.h"
#include "rtos_alarm.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"
#include "service_registry.h"

/* @k10d cpucom_poll_timeout_new @ 0x10466a2a
 * name: verified (structural evidence: heap_alloc(0x3c) when NULL; stores vtable 0x105a7df8; returns param_1)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7df8 (vtable 0x105a7df8, 0x3c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3c) when NULL; stores vtable 0x105a7df8; returns param_1
 * @end */
CpucomPollTimeout *cpucom_poll_timeout_new(CpucomPollTimeout *self)
{
  if ((self != (CpucomPollTimeout *)0x0) ||
      (self = (CpucomPollTimeout *)heap_alloc((void *)sizeof(CpucomPollTimeout)),
       self != (CpucomPollTimeout *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    irq_source_slot_new((IrqSourceSlot *)&self->irq_vtable);
    rtos_alarm_new((RtosAlarm *)&self->timer_id);
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)&self->listener_vtbl));
    self->vtable = 0x105a7df8/*ROM*/;
    self->irq_vtable = 0x105a7e40/*ROM*/;
    self->timer_vtable = 0x105a7e68/*ROM*/;
    self->listener_vtbl = 0x105a7e80/*ROM*/;
    self->gpio_rst = (void *)0x0;
    self->gpio_req = (void *)0x0;
    self->gpio_rdy = (void *)0x0;
    self->_unk_24 = 0;
    self->expired = 0;
    self->armed = 0;
    self->listener = (int *)0x0;
    self->lock = (uint32_t *)0x0;
    self->spi_driver = (CpucomSpiDriver *)0x0;
    self->ctrl_ch = (struct CpucomCtrlChannel *)0x0;
  }
  return self;
}

/* @k10d cpucom_poll_timeout_delete @ 0x10466ace
 * name: verified (structural evidence: stores vtable 0x105a7df8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7df8 (vtable 0x105a7df8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7df8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_poll_timeout_delete(CpucomPollTimeout *self, uint flags)
{
  if (self != (CpucomPollTimeout *)0x0) {
    self->vtable = 0x105a7df8/*ROM*/;
    self->irq_vtable = 0x105a7e40/*ROM*/;
    self->timer_vtable = 0x105a7e68/*ROM*/;
    self->listener_vtbl = 0x105a7e80/*ROM*/;
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)&self->listener_vtbl), 0);
    rtos_alarm_delete((RtosAlarm *)&self->timer_id, 0);
    irq_source_slot_delete((IrqSourceSlot *)&self->irq_vtable, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d cpucom_poll_timeout_init @ 0x10466b4c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Populates a context object's fields with values retrieved from a global state object
 *   and triggers a virtual callback.
 * summary:
 *   This function is virtual method slot 2 of class cls_105a7df8. It retrieves a global
 *   object via get_or_init_sram_buffer_104277bc and uses read_table_entry_field to extract
 *   values at indices 0x44, 0x46, and 8, storing them at offsets 0x18, 0x1c, and 0x20 of
 *   the input object. It then invokes a virtual method (slot 3) on the object stored at
 *   offset 0x20 and calls rtos_alarm_create on offset 0xc before returning 1. The
 *   specific subsystem (e.g., CPUcom) is not confirmed by the code itself.
 * @end */
uint32_t cpucom_poll_timeout_init(CpucomPollTimeout *self)
{
  void *dev_tbl;
  void *dev;

  dev_tbl = (void *)service_registry_get_instance();
  self->gpio_rst = (void *)service_registry_lookup(dev_tbl, 0x44);
  self->gpio_req = (void *)service_registry_lookup(dev_tbl, 0x46);
  dev = (void *)service_registry_lookup(dev_tbl, 8);
  self->gpio_rdy = dev;
  (((vtbl_entry *)(*(int *)((char *)dev + 8)))[3].fn)
            ((char *)dev + 8 + (int)((vtbl_entry *)(*(int *)((char *)dev + 8)))[3].adj, (cls_1059e408 *)&self->irq_vtable, 0xe);
  rtos_alarm_create((RtosAlarm *)&self->timer_id);
  return 1;
}

/* @k10d cpucom_poll_timeout_stub_true @ 0x10466bba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a7df8, which resides in the cpucom_spi_driver module. No callees are
 *   invoked and no memory is accessed.
 * @end */
uint32_t cpucom_poll_timeout_stub_true(void)
{
  return 1;
}

/* @k10d cpucom_poll_timeout_stub_noop @ 0x10466bbe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 142_cpucom_spi_driver (address-natural: after cpucom_poll_timeout_stub_true 0x10466bba)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_poll_timeout_stub_noop(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d cpucom_poll_timeout_on_irq @ 0x10466bc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks if param_2 equals 0xe and calls invoke_virtual_slot_3_on_member_10466ffa with
 *   param_1 if true, otherwise returns 0.
 * summary:
 *   This function acts as a simple event or command dispatcher. It tests the second
 *   argument against the constant 0xe (14). If the condition is met, it invokes the callee
 *   invoke_virtual_slot_3_on_member_10466ffa, passing the first argument (likely an object
 *   pointer or context) to it. If the condition is not met, it returns 0 immediately. The
 *   function is part of the cpucom_spi_driver module, suggesting it handles a specific SPI
 *   transaction or control event type.
 * @end */
uint32_t cpucom_poll_timeout_on_irq(CpucomPollTimeout *self, int irq_num)
{
  if (irq_num == 0xe) {
    /* B-3v: original loads r5=0x40001 (the forwarded event) before this call (asm 0x10466bca). */
    cpucom_timeout_notify_listener(self, 0x40001, 0);
  }
  return 0;
}

/* @k10d cpucom_poll_timeout_stub_one @ 0x10466bd4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 142_cpucom_spi_driver (address-natural: after cpucom_poll_timeout_on_irq 0x10466bc0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_poll_timeout_stub_one(void)
{
  return 1;
}

/* @k10d cpucom_poll_timeout_on_ctrl_cmd @ 0x10466bd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_poll_timeout_on_ctrl_cmd(CpucomPollTimeout *self, int cmd)
{
  if (cmd == 0xb0007) {
    /* B-3v: original loads r5=0x40003 (the forwarded event) before this call (asm 0x10466be6). */
    cpucom_timeout_notify_listener(self, 0x40003, 0);
  }
  return 1;
}

/* @k10d cpucom_poll_timeout_reset_hw @ 0x10466bf0
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Releases and resets member objects of a transaction context structure.
 * summary:
 *   The function takes a pointer to a context object and calls release/destroy functions on
 *   members at offsets 0x18, 0x1c, and 0x30. It invokes virtual methods on the object at
 *   offset 0x20 (slots 2, 5, and 10) and calls clear_flag_if_active on that same member.
 *   The pattern is consistent with a cleanup routine for a multi-member context object, but
 *   the specific subsystem (e.g., CPUcom) is not verifiable from the code alone.
 * @end */
uint32_t cpucom_poll_timeout_reset_hw(CpucomPollTimeout *self)
{
  void *rdy;
  int *vtbl;

  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_req);
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)self->gpio_req);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_rst);
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)self->gpio_rst);

  rdy = self->gpio_rdy;
  vtbl = *(int **)((char *)rdy + 4);
  ((vtbl_entry *)vtbl)[12].fn((void *)((char *)rdy + (int)((vtbl_entry *)vtbl)[12].adj));

  ext_irq_pin_driver_pin_set_input(self->gpio_rdy);

  rdy = self->gpio_rdy;
  vtbl = *(int **)((char *)rdy + 4);
  ((vtbl_entry *)vtbl)[9].fn((void *)((char *)rdy + (int)((vtbl_entry *)vtbl)[9].adj));

  rdy = self->gpio_rdy;
  vtbl = *(int **)((char *)rdy + 4);
  ((vtbl_entry *)vtbl)[16].fn((void *)((char *)rdy + (int)((vtbl_entry *)vtbl)[16].adj));

  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
  return 1;
}

/* @k10d cpucom_execute_transaction @ 0x10466c94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a full SPI transaction sequence on the companion chip, including setup, data
 *   transfer, and line-clear wait.
 * summary:
 *   Calls a series of setup functions (cpucom_poll_timeout_reset_hw,
 *   cpucom_poll_timeout_req_high, cpucom_poll_timeout_rst_high) to prepare the
 *   transaction context. Invokes cpucom_wait_line_set with a 1000ms timeout
 *   to initiate the transfer, then signals completion via cpucom_spi_driver_configure_hw on a
 *   field at offset 0x34. If the initial transfer did not succeed (iVar1 != 0), it calls
 *   cpucom_wait_line_clear to ensure the handshake line is clear before returning the
 *   status.
 * @end */
int cpucom_execute_transaction(CpucomPollTimeout *self)
{
  int err;

  cpucom_poll_timeout_reset_hw(self);
  cpucom_poll_timeout_req_high(self);
  cpucom_poll_timeout_rst_high(self);
  err = (int)cpucom_wait_line_set(self, 1000);
  cpucom_spi_driver_configure_hw(self->spi_driver, 1);
  cpucom_poll_timeout_rst_low(self);
  if (err == 0) {
    err = (int)cpucom_wait_line_clear(self, 1000);
  }
  return err;
}

/* @k10d cpucom_poll_timeout_rst_low @ 0x10466cd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three helpers on two fields of a context struct to release or clean up its
 *   resources.
 * summary:
 *   The function takes a pointer to a context structure and calls three helper functions.
 *   It first calls call_kernel_with_short_id with the value at offset 0x30, then calls
 *   clear_flag_with_notify with the value at offset 0x18, and finally calls
 *   check_kernel_call_success_10459d88 with the value at offset 0x30. The pattern of
 *   calling cleanup functions on different fields of the context suggests this is a
 *   destructor or release function for a generic context object. The specific subsystem is
 *   not determinable from the pseudocode alone.
 * @end */
void cpucom_poll_timeout_rst_low(CpucomPollTimeout *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_rst);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_poll_timeout_rst_high @ 0x10466d06
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three cleanup helpers on specific fields of a passed-in struct.
 * summary:
 *   Takes a pointer to a struct and calls call_kernel_with_short_id on the field at offset
 *   0x30, set_flag_with_notify on the field at offset 0x18, and
 *   check_kernel_call_success_10459d88 on the field at offset 0x30. The sequence suggests
 *   releasing or resetting resources associated with these struct members. The specific
 *   subsystem or data type is not identifiable from the pseudocode alone.
 * @end */
void cpucom_poll_timeout_rst_high(CpucomPollTimeout *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_rst);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_poll_timeout_rst_test_low @ 0x10466d36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_poll_timeout_rst_test_low(CpucomPollTimeout *self)
{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)self->gpio_rst);
}

/* @k10d cpucom_poll_timeout_rst_test_high @ 0x10466d48
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0x18 of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0x18 and forwards that pointer to test_flag_set,
 *   whose role is not verified. It acts as a one-line wrapper around that callee for the
 *   field at offset 0x18. No other fields are touched and no other side effects are
 *   visible.
 * @end */
void cpucom_poll_timeout_rst_test_high(CpucomPollTimeout *self)
{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)self->gpio_rst);
}

/* @k10d cpucom_poll_timeout_req_low @ 0x10466d5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Releases three sub-objects stored in a structure by calling three cleanup helpers.
 * summary:
 *   The function takes a pointer to a structure and calls three helpers:
 *   call_kernel_with_short_id and check_kernel_call_success_10459d88 on the value at offset
 *   0x30, and clear_flag_with_notify on the value at offset 0x1c. This pattern is
 *   consistent with a destructor or cleanup routine that frees or deactivates member
 *   objects. The specific subsystem is not determinable from the pseudocode alone.
 * @end */
void cpucom_poll_timeout_req_low(CpucomPollTimeout *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_req);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_poll_timeout_req_high @ 0x10466d8a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes three cleanup routines on specific fields of a passed structure.
 * summary:
 *   The function takes a pointer to a structure and calls call_kernel_with_short_id and
 *   check_kernel_call_success_10459d88 on the pointer stored at offset 0x30, and
 *   set_flag_with_notify on the pointer stored at offset 0x1c. It is a virtual method (slot
 *   6) in class cls_105a9ac8. The specific resources being released are unknown as the
 *   callees are unnamed.
 * @end */
void cpucom_poll_timeout_req_high(CpucomPollTimeout *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_req);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_poll_timeout_req_test_low @ 0x10466dba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_poll_timeout_req_test_low(CpucomPollTimeout *self)
{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)self->gpio_req);
}

/* @k10d cpucom_poll_timeout_req_test_high @ 0x10466dcc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0x1c of the given structure and passes it to a
 *   single callee.
 * summary:
 *   The function dereferences param_1 + 0x1c and forwards that pointer to test_flag_set,
 *   whose role is not verified. It acts as a one-line wrapper that hands off a field of an
 *   unknown structure to a helper. No other side effects or camera-specific behavior are
 *   visible in the pseudocode.
 * @end */
void cpucom_poll_timeout_req_test_high(CpucomPollTimeout *self)
{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)self->gpio_req);
}

/* @k10d cpucom_poll_timeout_rdy_is_low @ 0x10466dde
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a boolean status by calling a helper on the object's field at offset 0x20.
 * summary:
 *   The function takes an object pointer, dereferences the pointer stored at offset 0x20,
 *   and passes it to test_flag_clear_if_active. It returns the boolean result of that call.
 *   Given the module context (cpucom_spi_driver), this likely checks a state or validity
 *   flag of a transaction context or related structure.
 * @end */
uint cpucom_poll_timeout_rdy_is_low(CpucomPollTimeout *self)
{
  return (uint)ext_irq_pin_driver_pin_is_low(self->gpio_rdy);
}

/* @k10d cpucom_poll_timeout_rdy_is_high @ 0x10466df0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a boolean indicating whether the transaction context pointer at offset 0x20 is
 *   valid.
 * summary:
 *   Extracts a pointer from offset 0x20 of the input structure and passes it to
 *   test_flag_set_if_active. The result of that call is returned as a boolean. Given the
 *   module context (cpucom_spi_driver) and the neighbor
 *   'cpucom_ch_base_new', this likely validates a transaction context
 *   object before use.
 * @end */
uint cpucom_poll_timeout_rdy_is_high(CpucomPollTimeout *self)
{
  return (uint)ext_irq_pin_driver_pin_is_high(self->gpio_rdy);
}

/* @k10d cpucom_poll_timeout_rdy_disable_irq @ 0x10466e02
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored within a transaction context structure.
 * summary:
 *   The function retrieves a pointer from param_1 + 0x20, then accesses an object at offset
 *   4 within that structure. It performs a virtual call on that object using the vtable
 *   entry at offset 100 (0x64), passing the object pointer adjusted by a this-adjustment
 *   value found at offset 0x60. The module context suggests this is part of the CPUCOM SPI
 *   driver, likely invoking a callback or state transition on a transaction object.
 * @end */
void cpucom_poll_timeout_rdy_disable_irq(CpucomPollTimeout *self)
{
  int vtbl_ptr = *(int *)((char *)self->gpio_rdy + 4);
  (((vtbl_entry *)vtbl_ptr)[12].fn)((char *)self->gpio_rdy + (int)((vtbl_entry *)vtbl_ptr)[12].adj);
}

/* @k10d cpucom_poll_timeout_rdy_set_edge @ 0x10466e1e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dispatches a command to an object via a virtual call, selecting the method based on
 *   param_2.
 * summary:
 *   The function retrieves a vtable pointer from the object at param_1+0x20 and invokes one
 *   of four virtual methods (slots 7, 8, 9, or 10) depending on the value of param_2 (0, 1,
 *   3, or default). After the conditional dispatch, it unconditionally calls virtual slot
 *   13 with an argument of 1. The specific subsystem (e.g., CPUCOM) is not confirmed by the
 *   code itself, only by the module context.
 * @end */
void cpucom_poll_timeout_rdy_set_edge(CpucomPollTimeout *self, int mode)
{
  int vtbl_ptr;

  if (mode == 0) {
    vtbl_ptr = *(int *)((char *)self->gpio_rdy + 4);
    (((vtbl_entry *)vtbl_ptr)[7].fn)((char *)self->gpio_rdy + (int)((vtbl_entry *)vtbl_ptr)[7].adj, mode);
  }
  else if (mode == 1) {
    vtbl_ptr = *(int *)((char *)self->gpio_rdy + 4);
    (((vtbl_entry *)vtbl_ptr)[8].fn)((char *)self->gpio_rdy + (int)((vtbl_entry *)vtbl_ptr)[8].adj, mode);
  }
  else if (mode == 3) {
    vtbl_ptr = *(int *)((char *)self->gpio_rdy + 4);
    (((vtbl_entry *)vtbl_ptr)[10].fn)((char *)self->gpio_rdy + (int)((vtbl_entry *)vtbl_ptr)[10].adj, mode);
  }
  else {
    vtbl_ptr = *(int *)((char *)self->gpio_rdy + 4);
    (((vtbl_entry *)vtbl_ptr)[9].fn)((char *)self->gpio_rdy + (int)((vtbl_entry *)vtbl_ptr)[9].adj, mode);
  }
  vtbl_ptr = *(int *)((char *)self->gpio_rdy + 4);
  (((vtbl_entry *)vtbl_ptr)[13].fn)((char *)self->gpio_rdy + (int)((vtbl_entry *)vtbl_ptr)[13].adj, 1);
}

/* @k10d cpucom_wait_line_set @ 0x10466eb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls a flag at param_1+0x20, calling a helper each iteration, until a status byte is
 *   non-zero or the flag clears.
 * summary:
 *   Calls initialize_object_with_optional_param to initialize, then loops while
 *   test_flag_clear_if_active on the pointer at param_1+0x20 is true. Each iteration calls
 *   check_kernel_call_success_10459fea(1) and checks read_byte_at_offset_0x28; if non-zero,
 *   it sets the return value to 1 and breaks. Finally calls check_and_clear_object_state
 *   and returns the status.
 * @end */
uint32_t cpucom_wait_line_set(CpucomPollTimeout *self, int timeout_ms)
{
  bool waiting;
  char expired;
  uint32_t status = 0;

  cpucom_timeout_start(self, timeout_ms);
  waiting = ext_irq_pin_driver_pin_is_low(self->gpio_rdy);
  if (waiting) {
    do {
      check_kernel_call_success_10459fea(1);  /* B-3d: original sets r4=1 (1-tick yield) */
      expired = cpucom_timeout_is_expired(self);
      if (expired != '\0') {
        status = 1;
        break;
      }
      waiting = ext_irq_pin_driver_pin_is_low(self->gpio_rdy);
    } while (waiting);
  }
  cpucom_timeout_stop(self);
  return status;
}

/* @k10d cpucom_wait_line_clear @ 0x10466f00
 * name: verified (structural evidence: emulator: the inverse-of-request handshake model kept this set, hanging task 7)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Waits (no timeout) for the companion handshake line GPIO 0x50000106 bit 0x01 to be
 *   clear, polling via obj+0x20 flag; used by the capture task start-up (0x10506bc0).
 * summary:
 *   VERIFIED: emulator: the inverse-of-request handshake model kept this set, hanging task
 *   7
 * @end */
uint32_t cpucom_wait_line_clear(CpucomPollTimeout *self, int timeout_ms)
{
  bool waiting;
  char expired;
  uint32_t status = 0;

  cpucom_timeout_start(self, timeout_ms);
  waiting = ext_irq_pin_driver_pin_is_high(self->gpio_rdy);
  if (waiting) {
    do {
      check_kernel_call_success_10459fea(0x1);
      expired = cpucom_timeout_is_expired(self);
      if (expired != '\0') {
        status = 2;
        break;
      }
      waiting = ext_irq_pin_driver_pin_is_high(self->gpio_rdy);
    } while (waiting);
  }
  cpucom_timeout_stop(self);
  return status;
}

/* @k10d cpucom_timeout_on_expire @ 0x10466f6e
 * name: verified (on timer expiry: mark expired + notify listener with event 0x40002)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_on_expire(CpucomPollTimeout *self)
{
  self->expired = 1;
  cpucom_timeout_notify_listener(self, 0x40002, 0);
}

/* @k10d cpucom_timeout_start @ 0x10466f8c
 * name: verified (clear expired, optionally arm + allocate timer)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_start(CpucomPollTimeout *self, int duration)
{
  cpucom_timeout_clear_expired(self);
  if (duration != -1) {
    self->armed = 1;
    rtos_alarm_start((RtosAlarm *)&self->timer_id, duration);
  }
}

/* @k10d cpucom_timeout_stop @ 0x10466fb4
 * name: verified (if armed, release timer + disarm)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_stop(CpucomPollTimeout *self)
{
  if (self->armed != '\0') {
    rtos_alarm_stop((RtosAlarm *)&self->timer_id);
    self->armed = 0;
  }
}

/* @k10d cpucom_timeout_is_expired @ 0x10466fd8
 * name: verified (read expired flag at +0x28)
 * unit: 143_ui_task5_state
 * @end */
uint8_t cpucom_timeout_is_expired(CpucomPollTimeout *self)
{
  return self->expired;
}

/* @k10d cpucom_timeout_mark_expired @ 0x10466fde
 * name: verified (set expired flag at +0x28 = 1)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_mark_expired(CpucomPollTimeout *self)
{
  self->expired = 1;
}

/* @k10d cpucom_timeout_clear_expired @ 0x10466fe6
 * name: verified (clear expired flag at +0x28 = 0)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_clear_expired(CpucomPollTimeout *self)
{
  self->expired = 0;
}

/* @k10d cpucom_timeout_is_armed @ 0x10466fee
 * name: verified (read armed flag at +0x29)
 * unit: 143_ui_task5_state
 * @end */
uint8_t cpucom_timeout_is_armed(CpucomPollTimeout *self)
{
  return self->armed;
}

/* @k10d cpucom_timeout_set_armed @ 0x10466ff4
 * name: verified (set armed flag at +0x29)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_set_armed(CpucomPollTimeout *self, uint8_t value)
{
  self->armed = value;
}

/* @k10d cpucom_timeout_notify_listener @ 0x10466ffa
 * name: verified (notify listener via vtable slot 3 on +0x2c with exact 3-arg arity)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_notify_listener(CpucomPollTimeout *self, uint32_t event, uint32_t arg3)
{
  int *listener = self->listener;

  if (listener != NULL) {
    listener_on_event(listener, event, arg3);
  }
}
