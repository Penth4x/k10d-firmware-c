/* ---------------------------------------------------------------------------
 * factory_test_host.c — FactoryTestHost (vtable 0x105a9ac8, 21 methods, Units 163+164)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_mgr.h"
#include "cpucom_poll_timeout.h"
#include "osd_blitter.h"
#include "osd_display_driver.h"
#include "factory_test_host.h"

/* @k10d factory_test_host_new @ 0x10470edc
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105a9ac8; returns param_1)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a9ac8 (vtable 0x105a9ac8, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105a9ac8; returns param_1
 * @end */
FactoryTestHost *factory_test_host_new(FactoryTestHost *self)
{
  if ((self != NULL) ||
      (self = (FactoryTestHost *)heap_alloc((void *)0x64), self != NULL)) {
    cls_1059e4e0_new((uint32_t *)self);
    cls_1059e478_new((uint32_t *)self + 1);
    cls_105a2c1c_new((cls_105a2c1c *)self->task_ctx);
    self->vtable = 0x105a9ac8/*ROM*/;
    self->iface_vtable = 0x105a9b00/*ROM*/;
    self->task_vtable = 0x105a9b18/*ROM*/;
    self->cpucom_poll = NULL;
    self->jig_pin_drv = NULL;
    self->dev_66 = 0;
    self->dev_71 = 0;
    self->dev_29 = 0;
    self->jig_bit_drv[0] = 0;
    self->jig_bit_drv[1] = 0;
    self->jig_bit_drv[2] = 0;
    self->jig_bit_drv[3] = 0;
    self->jig_bit_drv[4] = 0;
    self->cur_cmd = 0xff;
    self->pin_active = 0;
    self->unused_48 = 0;
    cls_105a2af8_new((cls_105a2af8 *)self->evflag);
    self->osd_drv = 0;
    self->osd_fb_a = NULL;
    self->osd_fb_b = NULL;
    self->led_drv = 0;
  }
  return self;
}

/* @k10d factory_test_host_delete @ 0x10470f92
 * name: verified (structural evidence: stores vtable 0x105a9ac8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a9ac8 (vtable 0x105a9ac8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a9ac8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void factory_test_host_delete(FactoryTestHost *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a9ac8/*ROM*/;
    self->iface_vtable = 0x105a9b00/*ROM*/;
    self->task_vtable = 0x105a9b18/*ROM*/;
    cls_105a2af8_delete((cls_105a2af8 *)self->evflag, 2);
    cls_105a2c1c_delete((cls_105a2c1c *)self->task_ctx, 0);
    reset_vtable_and_free_if_flagged_10428182((void *)&self->iface_vtable, 0);
    reset_vtable_and_free_if_flagged_10428264((void *)&self->vtable, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d factory_test_host_init @ 0x10471006
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting up internal state and populating fields with values
 *   from global configuration sources.
 * summary:
 *   The function calls two initialization helpers on sub-structures at offsets 0x4c and 8.
 *   It then retrieves a global object via get_or_init_sram_buffer_104277bc and uses
 *   read_table_entry_field to fetch multiple values (identified by hex keys like 0x72,
 *   0x47, etc.) which are stored into the object's fields at offsets 0x20 through 0x60. It
 *   also copies values from other global objects returned by cpucom_mgr_get_instance and
 *   osd_blitter_get_sensor. The function returns 1, likely indicating success.
 * @end */
uint32_t factory_test_host_init(FactoryTestHost *self)
{
  void *dev_reg;
  int mgr;

  wait_flg_obj((void *)self->evflag, 0);
  alloc_pool_and_init_task((cls_105a2c1c *)self->task_ctx, 0xf, 0x1000, 4);
  dev_reg = (void *)get_or_init_sram_buffer_104277bc();
  self->jig_pin_drv = (void *)(uintptr_t)read_table_entry_field(dev_reg, 0x72);
  self->jig_bit_drv[0] = read_table_entry_field(dev_reg, 0x47);
  self->jig_bit_drv[1] = read_table_entry_field(dev_reg, 0x48);
  self->jig_bit_drv[2] = read_table_entry_field(dev_reg, 0x49);
  self->jig_bit_drv[3] = read_table_entry_field(dev_reg, 0x4a);
  self->jig_bit_drv[4] = read_table_entry_field(dev_reg, 0x4b);
  self->dev_66 = read_table_entry_field(dev_reg, 0x66);
  self->dev_71 = read_table_entry_field(dev_reg, 0x71);
  self->dev_29 = read_table_entry_field(dev_reg, 0x29);
  mgr = (int)(uintptr_t)cpucom_mgr_get_instance();
  self->cpucom_poll = *(void **)(mgr + 8);
  mgr = osd_blitter_get_sensor();
  self->osd_drv = *(uint32_t *)(mgr + 4);
  dev_reg = (void *)get_or_init_sram_buffer_104277bc();
  self->led_drv = read_table_entry_field(dev_reg, 0x8e);
  return 1;
}

/* @k10d factory_test_host_start @ 0x10471104
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * @end */
uint32_t factory_test_host_start(FactoryTestHost *self)
{
  factory_test_host_cfg_pin_input((void *)self);
  return 1;
}

/* @k10d factory_test_host_stop @ 0x1047110e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 4) of class cls_105a9ac8. It contains no local
 *   logic other than calling factory_test_host_free_osd. The role of the callee is
 *   unknown, so the specific subsystem behavior cannot be determined.
 * @end */
void factory_test_host_stop(FactoryTestHost *self)
{
  factory_test_host_free_osd(self);
  return;
}

/* @k10d factory_test_host_on_event @ 0x10471116
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * @end */
uint32_t factory_test_host_on_event(FactoryTestHost *self, int event_id)
{
  if (event_id == 0x1070001) {
    set_flg_obj(self->evflag, 0x4);
  }
  return 0;
}

/* @k10d factory_test_host_task_loop @ 0x10471138
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Executes an infinite loop that processes events by calling helper functions and waiting
 *   for status flags.
 * summary:
 *   The function initializes several subsystems via callees and then enters a do-while loop
 *   that never terminates. Inside the loop, it retrieves a value, processes it with
 *   multiple helper calls, and waits in a sub-loop for a status check to return non-zero.
 *   It uses a local stack buffer to pass data to factory_test_host_draw_text with
 *   varying parameters (1, 3, 7).
 * @end */
void factory_test_host_task_loop(FactoryTestHost *self)
{
  void *cmd_id;
  int status;
  void *done_str;
  /* stock frame offsets 0x84..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t arg_words[2];
    uint8_t  pad_0_[32];
    void    *saved_done_str;
    uint8_t  line_buf[80];
  } frame_;

  eventflag_wai_flg(self->evflag, 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
  eventflag_clr_flg(self->evflag, 1);
  factory_test_host_init_jig_pins((int)(uintptr_t)self);
  factory_test_host_alloc_osd(self);
  factory_test_host_clear_osd(self);
  factory_test_host_draw_text(self, 1, 2, (byte *)0x105a9b30/*ROM*/, 6, 0xff, 0);
  factory_test_host_set_cam_test_mode((int)(uintptr_t)self, 1);
  done_str = (void *)0x105a9b58/*ROM*/;
  frame_.saved_done_str = (void *)0x105a9b58/*ROM*/;
  do {
    cmd_id = (void *)(uintptr_t)factory_test_host_poll_cmd(self);
    factory_test_host_clear_osd(self);
    format_string_to_buffer_10545140(frame_.line_buf, (char *)0x105a9b44/*ROM*/, cmd_id, done_str);
    factory_test_host_draw_text(self, 3, 2, frame_.line_buf, 6, 0xff, 0);
    cpucom_poll_timeout_req_high((CpucomPollTimeout *)self->cpucom_poll);
    factory_test_host_send_cpucom_cmd((int)(uintptr_t)self, (uint8_t)(uintptr_t)cmd_id);
    cpucom_poll_timeout_req_low((CpucomPollTimeout *)self->cpucom_poll);
    status = factory_test_host_needs_rdy_wait(self, cmd_id);
    if (status != 0) {
      status = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->cpucom_poll);
      while (status == 0) {
        check_kernel_call_success_10459fea(0x1);
        status = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->cpucom_poll);
      }
    }
    cpucom_poll_timeout_req_high((CpucomPollTimeout *)self->cpucom_poll);
    if (cmd_id != NULL) {
      factory_test_host_dispatch_cmd(self, cmd_id);
    }
    cpucom_poll_timeout_req_low((CpucomPollTimeout *)self->cpucom_poll);
    factory_test_host_clear_ack_pin((int)(uintptr_t)self);
    done_str = frame_.saved_done_str;
    factory_test_host_draw_text(self, 7, 2, (byte *)0x105a9b58/*ROM*/, 6, 0xff, 0);
  } while (true);
}

/* @k10d factory_test_host_enter_if_active @ 0x10471286
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Calls a second helper on param_1 only when a first helper returns non-zero.
 * summary:
 *   Invokes factory_test_host_check_pin(param_1) and stores its char result. If the result is
 *   non-zero, it then invokes factory_test_host_trigger_and_wait(param_1). Both callees are
 *   unnamed, so the specific subsystem or operation cannot be determined from the code
 *   alone.
 * @end */
void factory_test_host_enter_if_active(FactoryTestHost *self)
{
  uint8_t active;

  active = factory_test_host_check_pin(self);
  if (active != 0) {
    factory_test_host_trigger_and_wait(self);
  }
  return;
}

/* @k10d factory_test_host_trigger_and_wait @ 0x1047129c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object located at offset 0x4c of the input structure by setting a
 *   flag and calling two setup routines.
 * summary:
 *   The function takes a pointer to a structure, calculates the address of a member at
 *   offset 0x4c, and passes it to three helper functions. It first calls set_flg_obj to set
 *   a flag, then calls eventflag_clr_flg with an argument of 2, and finally calls
 *   eventflag_wai_flg with arguments 2, NULL, and a global data pointer. The specific
 *   subsystem is not identifiable from the provided information.
 * @end */
void factory_test_host_trigger_and_wait(FactoryTestHost *self)
{
  set_flg_obj(self->evflag, 0x1);
  eventflag_clr_flg(self->evflag, 2);
  eventflag_wai_flg(self->evflag, 2, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d factory_test_host_check_pin @ 0x104712d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Reads and returns the byte at offset 0x45 of the object pointed to by param_1.
 * summary:
 *   The function returns the value stored at param_1 + 0x45. It first calls
 *   get_cached_high_nibble; if the result is 0xf0 or 0x10, it writes 0 to that offset
 *   before returning. Otherwise, it calls test_flag_set with the pointer at param_1 + 0x20,
 *   stores the boolean result at param_1 + 0x45, and returns it. The specific roles of the
 *   callees and the object structure are not determinable from the provided information.
 * @end */
uint8_t factory_test_host_check_pin(FactoryTestHost *self)
{
  int mode_nib;
  bool pin_set;

  mode_nib = get_cached_high_nibble();
  if ((mode_nib == 0xf0) || (mode_nib == 0x10)) {
    self->pin_active = 0;
  }
  else {
    pin_set = test_flag_set(self->jig_pin_drv);
    self->pin_active = pin_set ? 1 : 0;
  }
  return self->pin_active;
}

/* @k10d factory_test_host_led_on @ 0x1047131a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 6 of an object pointer stored at offset 0x64 of a sub-object at
 *   offset 0x60 of param_1.
 * summary:
 *   The function dereferences param_1 + 0x60 to get a sub-object pointer, then reads an
 *   object pointer from offset 4 of that sub-object. It performs a Cfront-style virtual
 *   call to slot 6 (offset 0x34) of that object, passing the this-adjusted pointer and
 *   param_2 as arguments. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */
void factory_test_host_led_on(FactoryTestHost *self, uint16_t led_id)
{
  vtbl_entry *vt = (vtbl_entry *)(uintptr_t)(*(uint32_t *)(self->led_drv + 4));
  (vt[6].fn)((int)self->led_drv + (int)vt[6].adj, led_id);
  return;
}

/* @k10d factory_test_host_led_off @ 0x10471338
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 164_sr_calibration (unit names are model-proposed)
 * @end */
void factory_test_host_led_off(FactoryTestHost *self, uint16_t led_id)
{
  vtbl_entry *vt = (vtbl_entry *)(uintptr_t)(*(uint32_t *)(self->led_drv + 4));
  (vt[7].fn)((int)self->led_drv + (int)vt[7].adj, led_id);
  return;
}

/* @k10d factory_test_host_alloc_osd @ 0x10471356
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 164_sr_calibration (unit names are model-proposed)
 * @end */
void factory_test_host_alloc_osd(FactoryTestHost *self)
{
  void *sys_heap;
  void *fb_a;
  void *fb_b;

  if ((self->osd_fb_a == NULL) && (self->osd_fb_b == NULL)) {
    sys_heap = (void *)get_system_heap();
    fb_a = (void *)(uintptr_t)mempool_get_block(sys_heap, (void *)0x96000, 0);
    self->osd_fb_a = fb_a;
    sys_heap = (void *)get_system_heap();
    fb_b = (void *)(uintptr_t)mempool_get_block(sys_heap, (void *)0x96000, 0);
    self->osd_fb_b = fb_b;
    if ((self->osd_fb_a != NULL) && (fb_b != NULL)) {
      osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)self->osd_drv,
                                          (uint32_t)(uintptr_t)self->osd_fb_a,
                                          (uint32_t)(uintptr_t)fb_b);
      osd_blitter_configure_readout((void *)(uintptr_t)self->osd_drv, 0, 0);
      osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)self->osd_drv);
    }
  }
  return;
}

/* @k10d factory_test_host_free_osd @ 0x104713e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Releases two heap-allocated blocks stored in an object and nulls the pointers.
 * summary:
 *   Takes an object pointer, calls osd_display_driver_disable on the value at offset 0x54,
 *   then frees the blocks at offsets 0x58 and 0x5c via mempool_release_block on the system
 *   heap. Finally sets both pointers to zero. This is a cleanup/destructor routine for an
 *   object with two heap-allocated members.
 * @end */
void factory_test_host_free_osd(FactoryTestHost *self)
{
  void *sys_heap;

  osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)self->osd_drv);
  sys_heap = (void *)get_system_heap();
  mempool_release_block(sys_heap, self->osd_fb_a);
  sys_heap = (void *)get_system_heap();
  mempool_release_block(sys_heap, self->osd_fb_b);
  self->osd_fb_a = NULL;
  self->osd_fb_b = NULL;
  return;
}

/* @k10d factory_test_host_clear_osd @ 0x1047142a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Reads a value from param_1+0x54, transforms it via osd_display_driver_get_layer_b_fb, and
 *   writes the result back through osd_display_driver_clear_fb.
 * summary:
 *   The function dereferences the pointer at offset 0x54 of the object in param_1, passes
 *   it to osd_display_driver_get_layer_b_fb to compute a new value, and then calls osd_display_driver_clear_fb
 *   with the original pointer, the computed value, and the constant 1. It acts as a small
 *   accessor/updater for a specific field within a larger structure. The callees are not
 *   named, so the specific subsystem role is unknown.
 * @end */
void factory_test_host_clear_osd(FactoryTestHost *self)
{
  uint32_t fb_addr;

  fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)self->osd_drv);
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)self->osd_drv, (int)fb_addr, 1);
  return;
}

/* @k10d factory_test_host_set_osd_mode @ 0x10471452
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Branches on param_2 to either query and update a field at offset 0x54 or call a helper
 *   and reset the field.
 * summary:
 *   If param_2 is zero, it reads the value at param_1+0x54, passes it to
 *   osd_display_driver_get_layer_a_fb, and writes the result back via osd_display_driver_clear_fb. Otherwise, it
 *   calls factory_test_host_alloc_osd with param_1 and calls
 *   osd_blitter_configure_readout with the value at param_1+0x54 and two zeros. The
 *   function acts as a state toggle or mode switch based on the second argument.
 * @end */
void factory_test_host_set_osd_mode(FactoryTestHost *self, int enable_readout)
{
  uint32_t fb_addr;

  if (enable_readout == 0) {
    fb_addr = osd_display_driver_get_layer_a_fb((OsdDisplayDriver *)(uintptr_t)self->osd_drv);
    osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)self->osd_drv, (int)fb_addr, 0);
  }
  else {
    factory_test_host_alloc_osd(self);
    osd_blitter_configure_readout((void *)(uintptr_t)self->osd_drv, 0, 0);
  }
  return;
}

/* @k10d factory_test_host_draw_text @ 0x10471496
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Builds a local parameter struct with fixed constants and dispatches it to one of two
 *   callees based on a flag.
 * summary:
 *   The function initializes a 24-byte local structure using a value derived from param_1
 *   (via osd_display_driver_get_layer_b_fb) and fixed constants 0x280 and 0x1e0. It branches on
 *   param_7: if zero, it calls actuator_drive with the struct and other parameters;
 *   otherwise, it sets a flag byte in the struct and calls osd_display_driver_draw_text_grid.
 *   The caller is a virtual method, suggesting this is part of an object's interface, but
 *   the specific subsystem is not identifiable from the code.
 * @end */
void factory_test_host_draw_text(FactoryTestHost *self, uint32_t row, uint32_t col,
                                 byte *text, uint16_t fg_color, uint16_t bg_color,
                                 char use_grid)
{
  uint32_t fb_addr;
  uint32_t renderer;

  fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)self->osd_drv);
  if (use_grid == '\0') {
    renderer = get_or_init_sram_block_105343c4();
    actuator_drive(renderer, text, (uint16_t)col, (uint16_t)row, fb_addr,
                   0x280, 0x1e0, fg_color, bg_color);
  }
  else {
    osd_display_driver_draw_text_grid(self->osd_drv, text, (short)col, (short)row, fb_addr,
                                      0x280, 0x1e0, fg_color, bg_color, (uint8_t)use_grid);
  }
  return;
}

/* @k10d factory_test_host_poll_cmd @ 0x1047152e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Polls a value from a helper until it stabilizes, then stores it at offset 0x44 of the
 *   object.
 * summary:
 *   The function repeatedly calls factory_test_host_read_bus_bits(param_1) until the returned value
 *   differs from the current value at param_1+0x44. It then calls
 *   check_kernel_call_success_10459fea(10), re-reads the value, and calls
 *   factory_test_host_is_valid_cmd(param_1, value) until the value remains stable and
 *   factory_test_host_is_valid_cmd returns non-zero. Finally, it writes the stable value to
 *   param_1+0x44 and returns it. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
uint factory_test_host_poll_cmd(FactoryTestHost *self)
{
  uint cur_val;
  uint next_val;
  int valid;

  do {
    do {
      cur_val = factory_test_host_read_bus_bits((int)(uintptr_t)self);
    } while ((uint)self->cur_cmd == cur_val);
    check_kernel_call_success_10459fea(10);
    next_val = factory_test_host_read_bus_bits((int)(uintptr_t)self);
    valid = (int)factory_test_host_is_valid_cmd(self, next_val);
  } while ((cur_val != next_val) || (valid == 0));
  self->cur_cmd = (uint8_t)next_val;
  return next_val;
}

/* @k10d factory_test_host_needs_rdy_wait @ 0x1047156a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Returns 1 if param_2 matches one of a hardcoded set of mode identifiers, else 0.
 * summary:
 *   The function performs a switch on param_2 against a specific list of integer values
 *   (2,4,5,8-0xf,0x14,0x18-0x1f) and returns 1 for matches or 0 otherwise. It is called as
 *   virtual method slot 6 of class cls_105a9ac8. No other callees are present, and the
 *   specific meaning of the mode identifiers is not determinable from the pseudocode alone.
 * @end */
uint32_t factory_test_host_needs_rdy_wait(FactoryTestHost *self, void *cmd_id)
{
  uint32_t res;

  (void)self;
  switch ((uintptr_t)cmd_id) {
  case 0x2:
  case 0x4:
  case 0x5:
  case 0x8:
  case 0x9:
  case 0xa:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x14:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
    res = 1;
    break;
  default:
    res = 0;
  }
  return res;
}

/* @k10d factory_test_host_is_valid_cmd @ 0x10471586
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 164_sr_calibration (unit names are model-proposed)
 * @end */
uint32_t factory_test_host_is_valid_cmd(FactoryTestHost *self, uint32_t cmd_id)
{
  uint32_t res;

  (void)self;
  res = 0;
  switch (cmd_id) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
    res = 1;
  default:
    break;
  }
  return res;
}

/* @k10d factory_test_host_dispatch_cmd @ 0x1047159e
 * name: model (proposed by the local model from the decompile, confidence 0.92)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of ~30 handler functions based on a case index passed as the second
 *   argument.
 * summary:
 *   First calls factory_test_host_draw_text with a fixed set of parameters including
 *   the address 0x105a9b5c. Then switches on param_2 (cast to a pointer) and calls a unique
 *   handler function for each case value from 0x0 to 0x1f, with cases 0x10 and 0x11 being
 *   no-ops. The caller is identified as virtual method slot 6 of class cls_105a9ac8,
 *   confirming this is a virtual dispatch implementation. No camera-specific subsystem is
 *   identifiable from the pseudocode or callees.
 * @end */
void factory_test_host_dispatch_cmd(FactoryTestHost *self, void *cmd_id)
{
  int self_addr = (int)(uintptr_t)self;

  factory_test_host_draw_text(self, 5, 2, (byte *)0x105a9b5c/*ROM*/, 6, 0xff, 0);
  switch ((uintptr_t)cmd_id) {
  case 0x0:
    factory_test_host_clear_result_pin(self_addr);
    break;
  case 0x1:
    factory_test_host_test_10_rtc1(self_addr);
    break;
  case 0x2:
    factory_test_host_test_12_eeprom(self_addr);
    break;
  case 0x3:
    factory_test_host_test_11_sd_card(self_addr, __frv_reg_unset(5), __frv_reg_unset(6), (void *)__frv_reg_unset(7));
    break;
  case 0x4:
    factory_test_host_test_16_cpu_port2(self_addr);
    break;
  case 0x5:
    factory_test_host_test_15_cpu_port1(self_addr);
    break;
  case 0x6:
    factory_test_host_test_13_sdram(self_addr);
    break;
  case 0x7:
    factory_test_host_test_14_flash_memory(self_addr);
    break;
  case 0x8:
    factory_test_host_test_24_dpu_in8(self_addr);
    break;
  case 0x9:
    factory_test_host_test_23_dpu_in7(self_addr);
    break;
  case 0xa:
    factory_test_host_test_21_dpu_in5(self_addr);
    break;
  case 0xb:
    factory_test_host_test_22_dpu_in6(self_addr);
    break;
  case 0xc:
    factory_test_host_test_17_dpu_in1(self_addr);
    break;
  case 0xd:
    factory_test_host_test_18_dpu_in2(self_addr);
    break;
  case 0xe:
    factory_test_host_test_20_dpu_in4(self_addr);
    break;
  case 0xf:
    factory_test_host_test_19_dpu_in3(self_addr);
    break;
  case 0x10:
  case 0x11:
    break;
  case 0x12:
    factory_test_host_test_37_eep_init(self_addr);
    break;
  case 0x13:
    factory_test_host_test_38_rtc2(self_addr);
    break;
  case 0x14:
    factory_test_host_test_33_sric_in2(self_addr);
    break;
  case 0x15:
    factory_test_host_test_34_afe(self_addr);
    break;
  case 0x16:
    factory_test_host_test_36_flash_init(self_addr);
    break;
  case 0x17:
    factory_test_host_test_35_o300_sdled(self_addr);
    break;
  case 0x18:
    factory_test_host_test_25_dpu_in9(self_addr);
    break;
  case 0x19:
    factory_test_host_test_26_dpu_in10(self_addr);
    break;
  case 0x1a:
    factory_test_host_test_28_dpu_out2(self_addr);
    break;
  case 0x1b:
    factory_test_host_test_27_dpu_out1(self_addr);
    break;
  case 0x1c:
    factory_test_host_test_32_sric_in1(self_addr);
    break;
  case 0x1d:
    factory_test_host_test_31_sric_out2(self_addr);
    break;
  case 0x1e:
    factory_test_host_test_29_dpu_analog(self_addr);
    break;
  case 0x1f:
    factory_test_host_test_30_sric_out1(self_addr);
    break;
  default:
    break;
  }
  return;
}
