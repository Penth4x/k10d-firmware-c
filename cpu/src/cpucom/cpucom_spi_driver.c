/* ---------------------------------------------------------------------------
 * cpucom_spi_driver.c — CpucomSpiDriver class (vtable 0x105a7d14, 0x28 bytes, 43 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_mutex.h"
#include "gpio_pin_driver.h"
#include "spi_port_driver.h"
#include "ext_irq_pin_driver.h"
#include "irq_dispatcher.h"
#include "cpucom_msg.h"
#include "cpucom_spi_driver.h"
#include "service_registry.h"

/* @k10d cpucom_spi_driver_new @ 0x104655d4
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105a7d14; returns param_1)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7d14 (vtable 0x105a7d14, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105a7d14; returns param_1
 * @end */
CpucomSpiDriver *cpucom_spi_driver_new(CpucomSpiDriver *self)
{
  if ((self != (CpucomSpiDriver *)0x0) ||
      (self = (CpucomSpiDriver *)heap_alloc((void *)sizeof(CpucomSpiDriver)),
       self != (CpucomSpiDriver *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    irq_source_slot_new((IrqSourceSlot *)&self->irq_vtable);
    self->vtable = 0x105a7d14/*ROM*/;
    self->irq_vtable = 0x105a7d44/*ROM*/;
    self->spi_hw = (void *)0x0;
    self->gpio_cs = (void *)0x0;
    self->gpio_req = (void *)0x0;
    self->timer_hw = (void *)0x0;
    self->error_code = 0;
    self->phase = 0;
    self->lock = (uint32_t *)0x0;
  }
  return self;
}

/* @k10d cpucom_spi_driver_delete @ 0x1046563c
 * name: verified (structural evidence: stores vtable 0x105a7d14 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7d14 (vtable 0x105a7d14): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7d14 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_spi_driver_delete(CpucomSpiDriver *self, uint flags)
{
  if (self != (CpucomSpiDriver *)0x0) {
    self->vtable = 0x105a7d14/*ROM*/;
    self->irq_vtable = 0x105a7d44/*ROM*/;
    irq_source_slot_delete((IrqSourceSlot *)&self->irq_vtable, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d cpucom_spi_driver_init @ 0x1046568a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a context object by resolving member pointers from a base object and
 *   invoking a setup method on one of them.
 * summary:
 *   This function is virtual slot 2 of class cls_105a7d14. It calls
 *   get_or_init_sram_buffer_104277bc to obtain a base object, then uses
 *   read_table_entry_field to retrieve member pointers at indices 0x45, 9, 0x8c, and 0xb6,
 *   storing them in the context at offsets 0x10, 0x14, 0x18, and 0xc. It performs a virtual
 *   call on the object at index 9, passing the context and the value 0xf. Finally, it
 *   zeroes fields at 0x1c and 0x20 and returns 1.
 * @end */
uint32_t cpucom_spi_driver_init(CpucomSpiDriver *self)
{
  void *dev_tbl;
  void *dev;

  dev_tbl = (void *)service_registry_get_instance();
  dev = (void *)service_registry_lookup(dev_tbl, 0x45);
  self->gpio_cs = dev;
  dev = (void *)service_registry_lookup(dev_tbl, 9);
  self->gpio_req = dev;
  (((vtbl_entry *)(*(int *)((char *)dev + 8)))[3].fn)
            ((char *)dev + ((vtbl_entry *)(*(int *)((char *)dev + 8)))[3].adj + 8, (cls_1059e408 *)&self->irq_vtable, 0xf);
  dev = (void *)service_registry_lookup(dev_tbl, 0x8c);
  self->timer_hw = dev;
  dev = (void *)service_registry_lookup(dev_tbl, 0xb6);
  self->spi_hw = dev;
  self->phase = 0;
  self->error_code = 0;
  return 1;
}

/* @k10d cpucom_spi_driver_stub_true @ 0x10465706
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 (true) with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a7d14, which resides in the cpucom_spi_driver module. No callees are
 *   invoked and no memory is accessed.
 * @end */
uint32_t cpucom_spi_driver_stub_true(void)
{
  return 1;
}

/* @k10d cpucom_spi_driver_stub_noop @ 0x1046570a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 142_cpucom_spi_driver (address-natural: after cpucom_spi_driver_stub_true 0x10465706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_spi_driver_stub_noop(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d cpucom_spi_driver_on_irq @ 0x1046570c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns 0 unless param_2 is 0xf, in which case calls virtual slot 2 of the object at
 *   param_1+4.
 * summary:
 *   This is virtual method slot 3 of class cls_105a7d14. It checks if the second argument
 *   equals 0xf; if so, it invokes virtual method slot 2 of the object located at param_1 +
 *   4 (via irq_source_slot_dispatch). Otherwise, it returns 0. The specific role of the 0xf
 *   condition and the target object is not determinable from the pseudocode alone.
 * @end */
uint32_t cpucom_spi_driver_on_irq(CpucomSpiDriver *self, int irq_num)
{
  uint32_t ret = 0;
  if (irq_num == 0xf) {
    ret = irq_source_slot_dispatch((IrqSourceSlot *)&self->irq_vtable, 0xf);
  }
  return ret;
}

/* @k10d cpucom_spi_driver_reset_hw @ 0x10465728
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Destroys the member objects of a class_105a7d14 instance by calling their cleanup and
 *   virtual methods.
 * summary:
 *   The function takes a pointer to a class_105a7d14 object (param_1) and systematically
 *   destroys its members. It calls call_kernel_with_short_id on the member at offset 0x24,
 *   then a series of functions on the member at offset 0xc. It also calls functions on
 *   members at offsets 0x10 and 0x14, including several virtual method calls on the object
 *   at offset 0x14 and a virtual call on the object at offset 0x18. Finally, it calls
 *   check_kernel_call_success_10459d88 on the member at offset 0x24. This pattern is
 *   consistent with a member-destruction routine for a complex object.
 * @end */
void cpucom_spi_driver_reset_hw(CpucomSpiDriver *self)
{
  int vtbl_ptr;

  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  spi_port_driver_reset_regs(self->spi_hw);
  spi_port_driver_pin1_set_input((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin1_set_gpio_mode((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_clear_data((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_set_output((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_set_gpio_mode((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin0_set_input(self->spi_hw);
  spi_port_driver_pin0_set_gpio_mode(self->spi_hw);
  spi_port_driver_disable_clock(self->spi_hw);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)self->gpio_cs);

  /* Virtual call: vtable entry [12] on gpio_req */
  vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  ((vtbl_entry *)vtbl_ptr)[12].fn((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[12].adj);

  ext_irq_pin_driver_pin_set_input(self->gpio_req);

  /* Virtual call: vtable entry [9] on gpio_req */
  vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  ((vtbl_entry *)vtbl_ptr)[9].fn((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[9].adj);

  /* Virtual call: vtable entry [16] on gpio_req */
  vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  ((vtbl_entry *)vtbl_ptr)[16].fn((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[16].adj);

  /* Virtual call: vtable entry [5] on timer_hw */
  vtbl_ptr = *(int *)((char *)self->timer_hw + 4);
  ((vtbl_entry *)vtbl_ptr)[5].fn((char *)self->timer_hw + (int)((vtbl_entry *)vtbl_ptr)[5].adj);

  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_spi_driver_shutdown_hw @ 0x10465834
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a virtual call on a sub-object, then calls nine helper functions with a member
 *   pointer.
 * summary:
 *   The function reads a pointer from param_1+0x14, dereferences it to get a vtable
 *   pointer, and invokes a virtual method (slot 12) on that sub-object. It then calls nine
 *   distinct helper functions (invoke_object_method_at_offset_0x14,
 *   call_subobject_method_at_offset_0x14_10440724, call_helper_on_field_0x18_1044080e,
 *   invoke_object_method_at_offset_0x18_1044087a, call_subroutine_on_field_0x18_104407d8,
 *   clear_low_bit_at_offset_0x20, call_helper_on_offset_0x10,
 *   call_subroutine_on_field_0x10, write_three_words_to_param), passing the value at
 *   param_1+0xc to each. The specific roles of these helpers are unknown, but the pattern
 *   suggests a multi-step cleanup or state transition sequence.
 * @end */
void cpucom_spi_driver_shutdown_hw(CpucomSpiDriver *self)
{
  int vtbl_ptr;

  vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  (((vtbl_entry *)vtbl_ptr)[12].fn)((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[12].adj);
  spi_port_driver_pin1_set_input((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin1_set_gpio_mode((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_clear_data((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_set_output((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_set_gpio_mode((SpiPortDriver *)self->spi_hw);
  spi_port_driver_disable_clock(self->spi_hw);
  spi_port_driver_pin0_set_input(self->spi_hw);
  spi_port_driver_pin0_set_gpio_mode(self->spi_hw);
  spi_port_driver_reset_regs(self->spi_hw);
}

/* @k10d cpucom_spi_driver_configure_hw @ 0x104658c2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of helper functions on a sub-object and then dispatches a virtual
 *   call based on a mode flag.
 * summary:
 *   The function takes a context object (param_1) and a mode flag (param_2). It calls seven
 *   helper functions (update_status_word_bits_10440498 through
 *   call_helper_on_field_0x18_104407ea) on a sub-object located at offset 0xc of the
 *   context. It then retrieves a pointer from offset 0x14 and performs a virtual call. If
 *   param_2 is 0, it calls virtual slot 12 (offset 0x64); otherwise, it calls virtual slot
 *   27 (offset 0x6c) with an argument of 1. The specific role of the helpers and the
 *   virtual target is not determinable from the provided pseudocode and callees.
 * @end */
void cpucom_spi_driver_configure_hw(CpucomSpiDriver *self, int enable)
{
  void *req;

  spi_port_driver_configure_mode(self->spi_hw, 0xa000);
  spi_port_driver_set_bit_order(self->spi_hw, 0x40);
  spi_port_driver_clear_ctrl_bit2(self->spi_hw);
  spi_port_driver_pin1_set_periph_mode((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin2_set_periph_mode((SpiPortDriver *)self->spi_hw);
  spi_port_driver_pin0_set_periph_mode(self->spi_hw);
  spi_port_driver_disable_clock(self->spi_hw);
  req = self->gpio_req;
  if (enable == 0) {
    (((vtbl_entry *)(*(int *)((char *)req + 4)))[12].fn)((char *)req + ((vtbl_entry *)(*(int *)((char *)req + 4)))[12].adj, 0x1);
  }
  else {
    (((vtbl_entry *)(*(int *)((char *)req + 4)))[13].fn)((char *)req + ((vtbl_entry *)(*(int *)((char *)req + 4)))[13].adj, 1);
  }
}

/* @k10d cpucom_spi_xfer @ 0x10465958
 * name: verified (structural evidence: emulator trace of every CPUCOM command)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Runs one CPUCOM command/response exchange with the companion chip over SPI: size
 *   negotiation, then byte exchange through data register 0x5c004043.
 * summary:
 *   VERIFIED: emulator trace of every CPUCOM command
 * @end */
uint32_t cpucom_spi_xfer(CpucomSpiDriver *self, CpucomMsg *tx_msg, CpucomMsg *rx_msg)
{
  uint total_len;
  uint8_t byte_val;
  bool ok;
  uint tx_len;
  byte rx_raw_len;
  uint8_t *rx_data;
  uint8_t *tx_data;
  uint idx;
  uint rx_len;
  int vtbl_ptr;

  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  (((vtbl_entry *)vtbl_ptr)[12].fn)((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[12].adj);
  cpucom_spi_set_phase(self, 0);
  cpucom_spi_set_error(self, 0);
  spi_start_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 1);
  cpucom_spi_timer_start(self, 0x32);
  byte_val = cpucom_msg_get_cmd(tx_msg);
  spi_write_byte(self->spi_hw, byte_val);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
  cpucom_spi_wait_handshake(self);
  byte_val = spi_read_byte(self->spi_hw);
  cpucom_msg_set_cmd(rx_msg, byte_val);
  cpucom_spi_wait_req_high(self);
  ok = cpucom_handshake_ok(self);
  if (ok) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
    cpucom_spi_set_phase(self, 2);
    tx_len = cpucom_msg_get_data_len(tx_msg);
    if (0xfe < tx_len) {
      tx_len = 0;
    }
    cpucom_spi_timer_start(self, 0x32);
    cpucom_spi_wait_req_low(self);
    ok = cpucom_handshake_ok(self);
    if (ok) {
      spi_write_byte(self->spi_hw, (char)tx_len);
      gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
      cpucom_spi_wait_handshake(self);
      rx_raw_len = spi_read_byte(self->spi_hw);
      rx_len = 0;
      if (rx_raw_len < 0xff) {
        rx_len = (uint)rx_raw_len;
      }
      cpucom_msg_set_data_len(rx_msg, rx_len);
      cpucom_spi_wait_req_high(self);
      cpucom_spi_set_phase(self, 3);
      tx_data = cpucom_msg_get_data_ptr(tx_msg);
      rx_data = cpucom_msg_get_data_ptr(rx_msg);
      total_len = rx_len;
      if (rx_len <= tx_len) {
        total_len = tx_len;
      }
      ok = cpucom_handshake_ok(self);
      idx = 0;
      if ((ok) && (total_len != 0)) {
        do {
          gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
          cpucom_spi_wait_req_low(self);
          ok = cpucom_handshake_ok(self);
          if (ok) {
            if (idx < tx_len) {
              byte_val = tx_data[idx];
            }
            else {
              byte_val = 0;
            }
            spi_write_byte(self->spi_hw, byte_val);
            gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
            cpucom_spi_wait_handshake(self);
            byte_val = spi_read_byte(self->spi_hw);
            if (idx < rx_len) {
              rx_data[idx] = byte_val;
            }
            cpucom_spi_wait_req_high(self);
          }
          cpucom_spi_inc_phase(self);
          ok = cpucom_handshake_ok(self);
          idx = idx + 1;
        } while ((ok) && (idx < total_len));
      }
    }
  }
  spi_port_driver_stop_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 0xffff);
  cpucom_spi_timer_stop(self);
  vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  (((vtbl_entry *)vtbl_ptr)[13].fn)((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[13].adj, 1);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
  return cpucom_spi_get_error(self);
}

/* @k10d cpucom_spi_transaction @ 0x10465b88
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed spi_command_data_exchange)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a command/response and bidirectional data exchange over an SPI-like channel
 *   using a context object.
 * summary:
 *   The function initializes the channel, sends a command byte, and reads a status byte. It
 *   then negotiates data sizes by sending an output length and reading an input length.
 *   Finally, it executes a loop to transfer data bytes in both directions, checking for
 *   completion status after each step.
 * @end */
uint32_t cpucom_spi_transaction(CpucomSpiDriver *self, uint cmd, const uint8_t *tx_buf, uint tx_len,
                                uint8_t *rx_cmd_out, uint8_t *rx_buf, uint *rx_len_out)
{
  uint total_len;
  uint8_t byte_val;
  bool ok;
  byte rx_raw_len;
  uint idx;
  uint rx_len;

  cpucom_spi_set_phase(self, 0);
  cpucom_spi_set_error(self, 0);
  spi_start_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 1);
  cpucom_spi_timer_start(self, 0x32);
  spi_write_byte(self->spi_hw, (char)cmd);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
  cpucom_spi_wait_handshake(self);
  byte_val = spi_read_byte(self->spi_hw);
  *rx_cmd_out = byte_val;
  cpucom_spi_wait_req_high(self);
  ok = cpucom_handshake_ok(self);
  if (ok) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
    cpucom_spi_set_phase(self, 2);
    if (0xfe < tx_len) {
      tx_len = 0;
    }
    cpucom_spi_timer_start(self, 0x32);
    cpucom_spi_wait_req_low(self);
    ok = cpucom_handshake_ok(self);
    if (ok) {
      spi_write_byte(self->spi_hw, (char)tx_len);
      gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
      cpucom_spi_wait_handshake(self);
      rx_raw_len = spi_read_byte(self->spi_hw);
      rx_len = 0;
      if (rx_raw_len < 0xff) {
        rx_len = (uint)rx_raw_len;
      }
      *rx_len_out = rx_len;
      cpucom_spi_wait_req_high(self);
      cpucom_spi_set_phase(self, 3);
      total_len = tx_len;
      if (tx_len < rx_len) {
        total_len = rx_len;
      }
      ok = cpucom_handshake_ok(self);
      idx = 0;
      if ((ok) && (total_len != 0)) {
        do {
          gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
          cpucom_spi_wait_req_low(self);
          ok = cpucom_handshake_ok(self);
          if (ok) {
            if (idx < tx_len) {
              byte_val = tx_buf[idx];
            }
            else {
              byte_val = 0;
            }
            spi_write_byte(self->spi_hw, byte_val);
            gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
            cpucom_spi_wait_handshake(self);
            byte_val = spi_read_byte(self->spi_hw);
            if (idx < rx_len) {
              rx_buf[idx] = byte_val;
            }
            cpucom_spi_wait_req_high(self);
          }
          cpucom_spi_inc_phase(self);
          ok = cpucom_handshake_ok(self);
          idx = idx + 1;
        } while ((ok) && (idx < total_len));
      }
    }
  }
  spi_port_driver_stop_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 0xffff);
  cpucom_spi_timer_stop(self);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
  /* the transaction status: stock returns what cpucom_spi_get_error returns (its last call) */
  return cpucom_spi_get_error(self);
}

/* @k10d cpucom_spi_write_block @ 0x10465d1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a multi-byte data transfer using a context object, polling for readiness
 *   before each byte exchange.
 * summary:
 *   The function initializes the context and associated sub-objects, then iterates up to
 *   param_4 times. In each iteration, it polls a status flag (cpucom_handshake_ok) and, if
 *   ready, writes a byte from param_3 and reads a response. It concludes by deinitializing
 *   the context and returning a status code from cpucom_spi_get_error.
 * @end */
uint32_t cpucom_spi_write_block(CpucomSpiDriver *self, uint32_t cmd, const uint8_t *tx_buf, uint len)
{
  bool ok;
  uint idx;

  cpucom_spi_set_phase(self, 0);
  cpucom_spi_set_error(self, 0);
  spi_start_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 1);
  cpucom_spi_timer_stop(self);
  spi_write_byte(self->spi_hw, (uint8_t)cmd);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
  cpucom_spi_wait_handshake(self);
  spi_read_byte(self->spi_hw);
  cpucom_spi_wait_req_high(self);
  cpucom_spi_set_phase(self, 3);
  ok = cpucom_handshake_ok(self);
  idx = 0;
  if ((ok) && (len != 0)) {
    do {
      gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
      cpucom_spi_wait_req_low(self);
      ok = cpucom_handshake_ok(self);
      if (ok) {
        spi_write_byte(self->spi_hw, tx_buf[idx]);
        gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
        cpucom_spi_wait_handshake(self);
        spi_read_byte(self->spi_hw);
        cpucom_spi_wait_req_high(self);
      }
      cpucom_spi_inc_phase(self);
      ok = cpucom_handshake_ok(self);
      idx = idx + 1;
    } while ((ok) && (idx < len));
  }
  spi_port_driver_stop_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 0xffff);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
  return cpucom_spi_get_error(self);
}

/* @k10d cpucom_spi_read_block @ 0x10465e16
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads up to param_4 bytes into a buffer by repeatedly triggering a transfer step and
 *   checking a readiness flag.
 * summary:
 *   The function initializes a context object (param_1) and its sub-objects at offsets 0xc
 *   and 0x10. It enters a loop that calls clear_flag_with_notify and cpucom_spi_wait_req_low,
 *   checks a status via cpucom_handshake_ok, and if ready, reads a byte from spi_read_byte
 *   into the buffer at param_3. It cleans up the context and returns a status code from
 *   cpucom_spi_get_error. The specific hardware or protocol (e.g., SPI, CPUCOM) is
 *   not identifiable from the pseudocode alone.
 * @end */
uint32_t cpucom_spi_read_block(CpucomSpiDriver *self, uint expected_cmd, uint8_t *rx_buf, uint len)
{
  byte rx_cmd;
  bool ok;
  uint8_t byte_val;
  uint idx;

  cpucom_spi_set_phase(self, 0);
  cpucom_spi_set_error(self, 0);
  spi_start_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 1);
  cpucom_spi_timer_stop(self);
  spi_write_byte(self->spi_hw, 0);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
  cpucom_spi_wait_handshake(self);
  rx_cmd = spi_read_byte(self->spi_hw);
  cpucom_spi_wait_req_high(self);
  ok = cpucom_handshake_ok(self);
  if (ok) {
    if (rx_cmd != expected_cmd) {
      cpucom_spi_set_error(self, 4);
    }
    cpucom_spi_set_phase(self, 3);
    ok = cpucom_handshake_ok(self);
    idx = 0;
    if ((ok) && (len != 0)) {
      do {
        gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
        cpucom_spi_wait_req_low(self);
        ok = cpucom_handshake_ok(self);
        if (ok) {
          spi_write_byte(self->spi_hw, 0);
          gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
          cpucom_spi_wait_handshake(self);
          byte_val = spi_read_byte(self->spi_hw);
          rx_buf[idx] = byte_val;
          cpucom_spi_wait_req_high(self);
        }
        cpucom_spi_inc_phase(self);
        ok = cpucom_handshake_ok(self);
        idx = idx + 1;
      } while ((ok) && (idx < len));
    }
  }
  spi_port_driver_stop_xfer(self->spi_hw);
  cpucom_spi_set_phase(self, 0xffff);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
  return cpucom_spi_get_error(self);
}

/* @k10d cpucom_spi_wait_req_low @ 0x10465f24
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_for_cpucom_byte_ready)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls the CPUCOM transaction context until the SPI channel is ready for the next byte
 *   transfer.
 * summary:
 *   Checks a flag in the transaction context (offset 0x14) via test_flag_clear_if_active.
 *   If active, it loops calling cpucom_spi_timer_expired to check status; if a condition is met,
 *   it calls cpucom_spi_has_error and cpucom_spi_set_error to handle completion or error states. Used by
 *   cpucom_spi_xfer to synchronize byte transfers over the SPI-like channel at 0x5c004040.
 * @end */
void cpucom_spi_wait_req_low(CpucomSpiDriver *self)
{
  bool waiting;
  int expired;

  waiting = ext_irq_pin_driver_pin_is_low(self->gpio_req);
  if (waiting) {
    do {
      expired = cpucom_spi_timer_expired(self);
      if (expired != 0) {
        if (cpucom_spi_has_error(self)) {
          return;
        }
        cpucom_spi_set_error(self, 1);
        return;
      }
      waiting = ext_irq_pin_driver_pin_is_low(self->gpio_req);
    } while (waiting);
  }
}

/* @k10d cpucom_spi_wait_req_high @ 0x10465f6a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_for_spi_transfer_complete)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls a transaction context flag until the SPI transfer completes or a timeout occurs.
 * summary:
 *   Checks the status flag at offset 0x14 of the transaction context. If active, it loops
 *   calling cpucom_spi_timer_expired (likely a timeout or progress check) and cpucom_spi_has_error
 *   (likely a completion check). If a timeout or error is detected, it calls cpucom_spi_set_error
 *   with argument 2 to set an error state before returning.
 * @end */
void cpucom_spi_wait_req_high(CpucomSpiDriver *self)
{
  bool waiting;
  int expired;

  waiting = ext_irq_pin_driver_pin_is_high(self->gpio_req);
  if (waiting) {
    do {
      expired = cpucom_spi_timer_expired(self);
      if (expired != 0) {
        if (cpucom_spi_has_error(self)) {
          return;
        }
        cpucom_spi_set_error(self, 2);
        return;
      }
      waiting = ext_irq_pin_driver_pin_is_high(self->gpio_req);
    } while (waiting);
  }
}

/* @k10d cpucom_spi_wait_handshake @ 0x10465fb0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_for_spi_transfer_complete)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls the SPI transaction context until the transfer is complete or a timeout occurs.
 * summary:
 *   Checks a status flag via gpio_dsp_ack_check on a pointer at offset 0xc of the
 *   transaction context. If active, it loops calling cpucom_spi_timer_expired to check for
 *   completion. If completion is detected, it calls cpucom_spi_has_error to verify success; if
 *   that fails, it calls cpucom_spi_set_error with argument 3 (likely a timeout/error code) and
 *   returns. This function is part of the CPUCOM SPI driver module.
 * @end */
void cpucom_spi_wait_handshake(CpucomSpiDriver *self)
{
  bool waiting;
  int expired;

  waiting = gpio_dsp_ack_check(self->spi_hw);
  if (waiting) {
    do {
      expired = cpucom_spi_timer_expired(self);
      if (expired != 0) {
        if (cpucom_spi_has_error(self)) {
          return;
        }
        cpucom_spi_set_error(self, 3);
        return;
      }
      waiting = gpio_dsp_ack_check(self->spi_hw);
    } while (waiting);
  }
}

/* @k10d cpucom_spi_hw_op_10_a @ 0x10465ff6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   call_helper_on_offset_0x10, then returns void. No other operations, flags, or side
 *   effects are visible in the pseudocode. The callee call_helper_on_offset_0x10 is not
 *   independently verified, so its exact role (e.g., free, close, or release) cannot be
 *   confirmed from this function alone.
 * @end */
void cpucom_spi_hw_op_10_a(CpucomSpiDriver *self)
{
  spi_port_driver_pin0_set_input(self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_10_b @ 0x10466008
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   call_subroutine_on_field_0x10, whose role is not verified. It acts as a one-line
 *   wrapper that hands off a single sub-object pointer. No other fields are touched and no
 *   return value is produced.
 * @end */
void cpucom_spi_hw_op_10_b(CpucomSpiDriver *self)
{
  spi_port_driver_pin0_set_gpio_mode(self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_18_a @ 0x1046601a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   call_helper_on_field_0x18_1044080e, whose role is not independently verified. No other
 *   operations, side effects, or camera-specific behavior are visible in the code. The
 *   module context suggests a driver, but the function itself only performs a single
 *   pointer pass-through.
 * @end */
void cpucom_spi_hw_op_18_a(CpucomSpiDriver *self)
{
  spi_port_driver_pin2_clear_data((SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_18_b @ 0x1046602c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   invoke_object_method_at_offset_0x18_10440820, then returns void. No other fields are
 *   touched and no other callees are invoked. The role of
 *   invoke_object_method_at_offset_0x18_10440820 is not independently verified, so the
 *   operation is described mechanically as releasing the stored pointer.
 * @end */
void cpucom_spi_hw_op_18_b(CpucomSpiDriver *self)
{
  spi_port_driver_pin2_set_data((SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_18_c @ 0x1046603e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   invoke_object_method_at_offset_0x18_1044087a, then returns. No other operations, flags,
 *   or side effects are visible in the pseudocode. The callee's role is not independently
 *   verified, so the specific subsystem (e.g., SPI transaction context) cannot be confirmed
 *   from this function alone.
 * @end */
void cpucom_spi_hw_op_18_c(CpucomSpiDriver *self)
{
  spi_port_driver_pin2_set_output((SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_18_d @ 0x10466050
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   call_subroutine_on_field_0x18_104407d8, which likely frees or releases the resource. No
 *   other operations are performed. The specific subsystem or resource type is not
 *   determinable from this function's code alone.
 * @end */
void cpucom_spi_hw_op_18_d(CpucomSpiDriver *self)
{
  spi_port_driver_pin2_set_gpio_mode((SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_18_e @ 0x10466062
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   call_helper_on_field_0x18_104407ea. No other operations, strings, or camera-specific
 *   behavior are visible in the code. The role of call_helper_on_field_0x18_104407ea is not
 *   verified, so the specific subsystem or resource type cannot be determined from this
 *   function alone.
 * @end */
void cpucom_spi_hw_op_18_e(CpucomSpiDriver *self)
{
  spi_port_driver_pin2_set_periph_mode((SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_14_a @ 0x10466074
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0xc of the given structure to a single callee.
 * summary:
 *   The function reads the 32-bit value at param_1 + 0xc and passes it as the sole argument
 *   to call_object_method_at_offset_0x14. No other operations are performed. The specific
 *   role of call_object_method_at_offset_0x14 is not verified, so the operation is
 *   described mechanically as releasing or processing the pointer value.
 * @end */
void cpucom_spi_hw_op_14_a(CpucomSpiDriver *self)
{
  spi_port_driver_pin1_is_low((const SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_read_status @ 0x10466086
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that value to
 *   call_subroutine_on_object_field, then returns. The callee's role is not verified, so
 *   the operation is described mechanically as releasing or processing the pointer field.
 *   No camera-specific or CPUcom-specific behavior is evident from this function's own
 *   code.
 * @end */
uint32_t cpucom_spi_hw_read_status(CpucomSpiDriver *self)
{
  return spi_port_driver_pin1_is_high((const SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_hw_op_14_b @ 0x10466098
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer stored at offset 0xc of the given object and passes it to a single
 *   callee.
 * summary:
 *   The function dereferences param_1 + 0xc and forwards that pointer to
 *   invoke_object_method_at_offset_0x14, then returns void. No other operations, flags, or
 *   side effects are visible in the pseudocode. The callee's exact behavior is not
 *   independently verified, so the specific resource being released cannot be confirmed
 *   from this function alone.
 * @end */
void cpucom_spi_hw_op_14_b(CpucomSpiDriver *self)
{
  spi_port_driver_pin1_set_input((SpiPortDriver *)self->spi_hw);
}

/* @k10d cpucom_spi_cs_deassert @ 0x104660aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three cleanup helpers on fields at offsets 0x24 and 0x10 of a passed-in
 *   structure.
 * summary:
 *   The function takes a pointer to an opaque structure. It passes the pointer at offset
 *   0x24 to call_kernel_with_short_id, the pointer at offset 0x10 to
 *   clear_flag_with_notify, and the pointer at offset 0x24 again to
 *   check_kernel_call_success_10459d88. The specific subsystem or resource type is not
 *   identifiable from the pseudocode alone, though the pattern suggests releasing or
 *   finalizing resources held by the object.
 * @end */
void cpucom_spi_cs_deassert(CpucomSpiDriver *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->gpio_cs);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_spi_cs_assert @ 0x104660da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions on fields at offsets 0x10 and 0x24 of a passed-in
 *   structure.
 * summary:
 *   Takes a single pointer argument and invokes call_kernel_with_short_id on the field at
 *   offset 0x24, set_flag_with_notify on the field at offset 0x10, and
 *   check_kernel_call_success_10459d88 on the field at offset 0x24. The pattern suggests a
 *   cleanup or destructor routine for a structure with at least two pointer members, but
 *   the specific subsystem or object type cannot be determined from the pseudocode alone.
 * @end */
void cpucom_spi_cs_assert(CpucomSpiDriver *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->gpio_cs);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_spi_cs_set_mode @ 0x1046610a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions on fields of a struct passed as the first argument.
 * summary:
 *   The function takes a struct pointer (param_1) and invokes three callees:
 *   call_kernel_with_short_id and check_kernel_call_success_10459d88 with the value at
 *   offset 0x24, and set_flag2_with_notify with the value at offset 0x10. The callees are
 *   not named, so their specific roles (e.g., release, reset, or signal) are not
 *   determinable from this code alone. The pattern suggests a cleanup or state-transition
 *   operation on a multi-field object, but the subsystem and exact semantics are unknown.
 * @end */
void cpucom_spi_cs_set_mode(CpucomSpiDriver *self)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->lock);
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)self->gpio_cs);
  rtos_mutex_unlock((RtosMutex *)(void *)self->lock);
}

/* @k10d cpucom_spi_req_is_low @ 0x1046613a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the boolean result of calling test_flag_clear_if_active on the pointer stored
 *   at offset 0x14 of the given object.
 * summary:
 *   The function dereferences param_1 + 0x14 to obtain a pointer and passes it to the
 *   helper test_flag_clear_if_active. It returns the boolean result of that call as an
 *   unsigned integer. The specific role of the flag or object is not determinable from the
 *   pseudocode alone, though it resides in the cpucom_spi_driver module.
 * @end */
uint cpucom_spi_req_is_low(CpucomSpiDriver *self)
{
  return (uint)ext_irq_pin_driver_pin_is_low(self->gpio_req);
}

/* @k10d cpucom_request_line_asserted @ 0x1046614c
 * name: verified (structural evidence: decomp + runtime: flag object reg 0x50000106 mask 0x02)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   True when the companion CPU's request line (GPIO 0x50000106 bit 0x02, flag object chain
 *   obj+0x14 -> +0x10c) is set; gates the poll started from the vector-31 handler.
 * summary:
 *   VERIFIED: decomp + runtime: flag object reg 0x50000106 mask 0x02
 * @end */
uint cpucom_request_line_asserted(CpucomSpiDriver *self)
{
  return (uint)ext_irq_pin_driver_pin_is_high(self->gpio_req);
}

/* @k10d cpucom_spi_req_clear @ 0x1046615e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of the input object to a single callee for
 *   release or cleanup.
 * summary:
 *   The function dereferences param_1+0x14 and forwards that pointer to
 *   clear_flag_if_active, whose role is not independently verified. It acts as a one-line
 *   wrapper that hands off a sub-object for deallocation or state reset. No camera-specific
 *   or CPUcom-specific behavior is evident from the code itself.
 * @end */
void cpucom_spi_req_clear(CpucomSpiDriver *self)
{
  ext_irq_pin_driver_pin_set_input(self->gpio_req);
}

/* @k10d cpucom_spi_req_disable_irq @ 0x10466170
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_spi_req_disable_irq(CpucomSpiDriver *self)
{
  int vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  (((vtbl_entry *)vtbl_ptr)[12].fn)((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[12].adj);
}

/* @k10d cpucom_spi_req_enable_irq @ 0x1046618c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_spi_req_enable_irq(CpucomSpiDriver *self)
{
  int vtbl_ptr = *(int *)((char *)self->gpio_req + 4);
  (((vtbl_entry *)vtbl_ptr)[13].fn)((char *)self->gpio_req + (int)((vtbl_entry *)vtbl_ptr)[13].adj, 1);
}

/* @k10d cpucom_handshake_ok @ 0x104661aa
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed cpucom_xfer_idle)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the CPUCOM transaction context at offset 0x1c is zero, indicating no
 *   active transfer.
 * summary:
 *   Checks a single 32-bit field in the transaction context structure passed as param_1.
 *   The caller cpucom_spi_xfer uses this to determine if the SPI channel is free or if a
 *   previous transfer has completed/aborted. The field at offset 0x1c likely holds a status
 *   code or pointer that is non-zero during an active exchange.
 * @end */
bool cpucom_handshake_ok(CpucomSpiDriver *self)
{
  return self->error_code == 0;
}

/* @k10d cpucom_spi_has_error @ 0x104661b8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_transaction_state_flag)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the 4-byte field at offset 0x1c of the given transaction context is
 *   non-zero.
 * summary:
 *   Reads a single int-sized field at offset 0x1c from the structure pointed to by param_1
 *   and returns a boolean indicating whether it is non-zero. The module context suggests
 *   param_1 is a CPUcom SPI transaction context, but the specific meaning of the 0x1c field
 *   is not determinable from this code alone. No side effects or callees.
 * @end */
bool cpucom_spi_has_error(CpucomSpiDriver *self)
{
  return self->error_code != 0;
}

/* @k10d cpucom_spi_get_error @ 0x104661c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 0x1c of a CPUcom transaction context
 *   structure.
 * summary:
 *   This is a trivial accessor that reads a single field from a structure passed in
 *   param_1. It is called by cpucom_spi_xfer and other functions in the cpucom_spi_driver
 *   module, suggesting it retrieves a specific member (likely a pointer, status, or data
 *   buffer reference) from the transaction context allocated by
 *   cpucom_ch_base_new. No side effects or complex logic are present.
 * @end */
uint32_t cpucom_spi_get_error(CpucomSpiDriver *self)
{
  return self->error_code;
}

/* @k10d cpucom_spi_set_error @ 0x104661cc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_cpucom_txn_status_code)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores a 16-bit status code into the transaction context at offset 0x1c, combining it
 *   with a high word from offset 0x20.
 * summary:
 *   Takes a transaction context pointer and a 16-bit code. If the code is zero, it writes 0
 *   to offset 0x1c. Otherwise, it reads the value at offset 0x20, shifts it left by 16
 *   bits, ORs it with the lower 16 bits of the input code, and writes the result to offset
 *   0x1c. This appears to update a status or result field in the CPUCOM SPI transaction
 *   structure.
 * @end */
void cpucom_spi_set_error(CpucomSpiDriver *self, uint code)
{
  uint32_t val;

  if (code == 0) {
    val = 0;
  }
  else {
    val = (self->phase * 0x10000U) + (code & 0xffffU);
  }
  self->error_code = val;
}

/* @k10d cpucom_spi_set_phase @ 0x104661e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_spi_set_phase(CpucomSpiDriver *self, uint32_t phase)
{
  self->phase = phase;
}

/* @k10d cpucom_spi_inc_phase @ 0x104661ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_spi_inc_phase(CpucomSpiDriver *self)
{
  self->phase = self->phase + 1;
}

/* @k10d cpucom_spi_timer_start @ 0x104661f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on an object stored within a transaction context,
 *   passing a parameter and zero arguments.
 * summary:
 *   The function dereferences a pointer at offset 0x18 of the input context to obtain an
 *   object pointer. It then invokes virtual slot 9 (offset 0x4c) of that object's vtable,
 *   passing the adjusted object pointer, the second input parameter, and two zeros. This is
 *   a standard Cfront virtual call idiom used to dispatch a method on the embedded object.
 * @end */
void cpucom_spi_timer_start(CpucomSpiDriver *self, uint32_t timeout_ms)
{
  int vtbl_ptr = *(int *)((char *)self->timer_hw + 4);
  (((vtbl_entry *)vtbl_ptr)[9].fn)
            ((char *)self->timer_hw + (int)((vtbl_entry *)vtbl_ptr)[9].adj, timeout_ms, 0, 0);
}

/* @k10d cpucom_spi_timer_stop @ 0x10466218
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_spi_timer_stop(CpucomSpiDriver *self)
{
  int vtbl_ptr = *(int *)((char *)self->timer_hw + 4);
  (((vtbl_entry *)vtbl_ptr)[5].fn)((char *)self->timer_hw + (int)((vtbl_entry *)vtbl_ptr)[5].adj);
}

/* @k10d cpucom_spi_timer_expired @ 0x10466234
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_transfer_complete_flag)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the transfer-complete status flag from a transaction object via a virtual call.
 * summary:
 *   The function retrieves a pointer to a transaction object from offset 0x18 of the input
 *   parameter. It then performs a virtual call to slot 10 (offset 0x54) of that object's
 *   vtable, passing the object as the 'this' pointer. The return value of this virtual call
 *   is returned directly to the caller. The module context suggests this is part of a CPU
 *   communication or SPI driver, likely checking if a data transfer has finished.
 * @end */
uint32_t cpucom_spi_timer_expired(CpucomSpiDriver *self)
{
  int vtbl_ptr = *(int *)((char *)self->timer_hw + 4);
  return (((vtbl_entry *)vtbl_ptr)[10].fn)((char *)self->timer_hw + (int)((vtbl_entry *)vtbl_ptr)[10].adj);
}
