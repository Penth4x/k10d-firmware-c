/* ---------------------------------------------------------------------------
 * factory_test_host.c — FactoryTestHost (vtable 0x105a9ac8, 81 methods, Units 163-166)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_dispatch_139.h"
#include "settings_pair_mgr.h"
#include "exif_gui_font_ops.h"
#include "camera_model_info.h"
#include "calendar_date.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "sd_activity_led_driver.h"
#include "gpio_pin_driver.h"
#include "irq_driver_base.h"
#include "rtos_heap_pool.h"
#include "rtos_task.h"
#include "media_root_mgr.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "cpucom_mgr.h"
#include "cpucom_poll_timeout.h"
#include "osd_blitter.h"
#include "osd_display_driver.h"
#include "factory_test_host.h"
#include "rtc_clock.h"
#include "rtc_clock_mgr.h"
#include "service_ctrl.h"
#include "service_ctrl_mgr.h"
#include "cpucom_camera_channel.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_channel_mgr.h"
#include "service_registry.h"
#include "camera_mode_ops_b.h"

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
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)self + 1));
    rtos_task_new((RtosTask *)self->task_ctx);
    self->vtable = 0x105a9ac8/*ROM*/;
    self->iface_vtable = 0x105a9b00/*ROM*/;
    self->task_vtable = 0x105a9b18/*ROM*/;
    self->cpucom_poll = NULL;
    self->jig_pin_drv = NULL;
    self->jig_ack_drv = 0;
    self->jig_rdy_drv = 0;
    self->jig_result_drv = 0;
    self->jig_bit_drv[0] = 0;
    self->jig_bit_drv[1] = 0;
    self->jig_bit_drv[2] = 0;
    self->jig_bit_drv[3] = 0;
    self->jig_bit_drv[4] = 0;
    self->cur_cmd = 0xff;
    self->pin_active = 0;
    self->rdy_state = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->evflag));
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
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)self->evflag), 2);
    rtos_task_delete((RtosTask *)self->task_ctx, 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((void *)&self->iface_vtable), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((void *)&self->vtable), 0);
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

  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((void *)self->evflag), 0);
  rtos_task_alloc_and_create((RtosTask *)self->task_ctx, 0xf, 0x1000, 4);
  dev_reg = (void *)service_registry_get_instance();
  self->jig_pin_drv = (void *)(uintptr_t)service_registry_lookup(dev_reg, 0x72);
  self->jig_bit_drv[0] = service_registry_lookup(dev_reg, 0x47);
  self->jig_bit_drv[1] = service_registry_lookup(dev_reg, 0x48);
  self->jig_bit_drv[2] = service_registry_lookup(dev_reg, 0x49);
  self->jig_bit_drv[3] = service_registry_lookup(dev_reg, 0x4a);
  self->jig_bit_drv[4] = service_registry_lookup(dev_reg, 0x4b);
  self->jig_ack_drv = service_registry_lookup(dev_reg, 0x66);
  self->jig_rdy_drv = service_registry_lookup(dev_reg, 0x71);
  self->jig_result_drv = service_registry_lookup(dev_reg, 0x29);
  mgr = (int)(uintptr_t)cpucom_mgr_get_instance();
  self->cpucom_poll = *(void **)(mgr + 8);
  mgr = osd_blitter_get_sensor();
  self->osd_drv = *(uint32_t *)(mgr + 4);
  dev_reg = (void *)service_registry_get_instance();
  self->led_drv = service_registry_lookup(dev_reg, 0x8e);
  return 1;
}

/* @k10d factory_test_host_start @ 0x10471104
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * @end */
uint32_t factory_test_host_start(FactoryTestHost *self)
{
  factory_test_host_cfg_pin_input(self);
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
    rtos_event_flag_set((RtosEventFlag *)(void *)(self->evflag), 0x4);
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

  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->evflag), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->evflag), 1);
  factory_test_host_init_jig_pins(self);
  factory_test_host_alloc_osd(self);
  factory_test_host_clear_osd(self);
  factory_test_host_draw_text(self, 1, 2, (byte *)0x105a9b30/*ROM*/, 6, 0xff, 0);
  factory_test_host_set_cam_test_mode(self, 1);
  done_str = (void *)0x105a9b58/*ROM*/;
  frame_.saved_done_str = (void *)0x105a9b58/*ROM*/;
  do {
    cmd_id = (void *)(uintptr_t)factory_test_host_poll_cmd(self);
    factory_test_host_clear_osd(self);
    format_string_to_buffer_10545140(frame_.line_buf, (char *)0x105a9b44/*ROM*/, cmd_id, done_str);
    factory_test_host_draw_text(self, 3, 2, frame_.line_buf, 6, 0xff, 0);
    cpucom_poll_timeout_req_high((CpucomPollTimeout *)self->cpucom_poll);
    factory_test_host_send_cpucom_cmd(self, (uint8_t)(uintptr_t)cmd_id);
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
    factory_test_host_clear_ack_pin(self);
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
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evflag), 0x1);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->evflag), 2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->evflag), 2, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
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
    pin_set = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)self->jig_pin_drv);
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
    fb_a = (void *)(uintptr_t)mempool_get_block((RtosHeapPool *)sys_heap, (void *)0x96000, 0);
    self->osd_fb_a = fb_a;
    sys_heap = (void *)get_system_heap();
    fb_b = (void *)(uintptr_t)mempool_get_block((RtosHeapPool *)sys_heap, (void *)0x96000, 0);
    self->osd_fb_b = fb_b;
    if ((self->osd_fb_a != NULL) && (fb_b != NULL)) {
      osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)self->osd_drv,
                                          (uint32_t)(uintptr_t)self->osd_fb_a,
                                          (uint32_t)(uintptr_t)fb_b);
      osd_blitter_configure_readout((void *)(uintptr_t)self->osd_drv, 9, 0);
      factory_test_host_clear_osd(self);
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
  mempool_release_block((RtosHeapPool *)sys_heap, self->osd_fb_a);
  sys_heap = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)sys_heap, self->osd_fb_b);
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
    renderer = svc_font_blitter_get_instance();
    svc_font_draw_string(renderer, text, (uint16_t)col, (uint16_t)row, fb_addr,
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
      cur_val = factory_test_host_read_bus_bits(self);
    } while ((uint)self->cur_cmd == cur_val);
    check_kernel_call_success_10459fea(10);
    next_val = factory_test_host_read_bus_bits(self);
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
  factory_test_host_draw_text(self, 5, 2, (byte *)0x105a9b5c/*ROM*/, 6, 0xff, 0);
  switch ((uintptr_t)cmd_id) {
  case 0x0:
    factory_test_host_clear_result_pin(self);
    break;
  case 0x1:
    factory_test_host_test_10_rtc1(self);
    break;
  case 0x2:
    factory_test_host_test_12_eeprom(self);
    break;
  case 0x3:
    factory_test_host_test_11_sd_card(self, __frv_reg_unset(5), __frv_reg_unset(6), (void *)__frv_reg_unset(7));
    break;
  case 0x4:
    factory_test_host_test_16_cpu_port2(self);
    break;
  case 0x5:
    factory_test_host_test_15_cpu_port1(self);
    break;
  case 0x6:
    factory_test_host_test_13_sdram(self);
    break;
  case 0x7:
    factory_test_host_test_14_flash_memory(self);
    break;
  case 0x8:
    factory_test_host_test_24_dpu_in8(self);
    break;
  case 0x9:
    factory_test_host_test_23_dpu_in7(self);
    break;
  case 0xa:
    factory_test_host_test_21_dpu_in5(self);
    break;
  case 0xb:
    factory_test_host_test_22_dpu_in6(self);
    break;
  case 0xc:
    factory_test_host_test_17_dpu_in1(self);
    break;
  case 0xd:
    factory_test_host_test_18_dpu_in2(self);
    break;
  case 0xe:
    factory_test_host_test_20_dpu_in4(self);
    break;
  case 0xf:
    factory_test_host_test_19_dpu_in3(self);
    break;
  case 0x10:
  case 0x11:
    break;
  case 0x12:
    factory_test_host_test_37_eep_init(self);
    break;
  case 0x13:
    factory_test_host_test_38_rtc2(self);
    break;
  case 0x14:
    factory_test_host_test_33_sric_in2(self);
    break;
  case 0x15:
    factory_test_host_test_34_afe(self);
    break;
  case 0x16:
    factory_test_host_test_36_flash_init(self);
    break;
  case 0x17:
    factory_test_host_test_35_o300_sdled(self);
    break;
  case 0x18:
    factory_test_host_test_25_dpu_in9(self);
    break;
  case 0x19:
    factory_test_host_test_26_dpu_in10(self);
    break;
  case 0x1a:
    factory_test_host_test_28_dpu_out2(self);
    break;
  case 0x1b:
    factory_test_host_test_27_dpu_out1(self);
    break;
  case 0x1c:
    factory_test_host_test_32_sric_in1(self);
    break;
  case 0x1d:
    factory_test_host_test_31_sric_out2(self);
    break;
  case 0x1e:
    factory_test_host_test_29_dpu_analog(self);
    break;
  case 0x1f:
    factory_test_host_test_30_sric_out1(self);
    break;
  default:
    break;
  }
  return;
}

/* @k10d factory_test_host_init_jig_pins @ 0x1047176c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of seven helper functions, passing param_1 to most of them.
 * summary:
 *   The function first calls factory_test_host_cfg_bus_input with no arguments. It then calls
 *   cpucom_poll_timeout_req_low with the value at offset 0x1c of param_1. Finally, it calls
 *   six other functions (factory_test_host_clear_ack_pin through
 *   factory_test_host_cfg_result_output), each passing param_1 as an argument. The specific
 *   roles of these callees are unknown, so the function acts as a dispatcher or initializer
 *   sequence.
 * @end */
void factory_test_host_init_jig_pins(FactoryTestHost *self)

{
  factory_test_host_cfg_bus_input(self);
  cpucom_poll_timeout_req_low((CpucomPollTimeout *)self->cpucom_poll);
  factory_test_host_clear_ack_pin(self);
  factory_test_host_cfg_ack_output(self);
  factory_test_host_clear_rdy_pin(self);
  factory_test_host_cfg_rdy_input(self);
  factory_test_host_clear_result_pin(self);
  factory_test_host_cfg_result_output(self);
  return;
}

/* @k10d factory_test_host_cfg_pin_input @ 0x1047179e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two unnamed helper functions on the object pointer stored at offset 0x20 of the
 *   input object.
 * summary:
 *   The function takes an object pointer in param_1, dereferences the pointer at offset
 *   0x20, and passes it as the sole argument to two consecutive callees
 *   (clear_flag2_with_notify and clear_flag3_with_notify). It is called as virtual method
 *   slot 3 of class cls_105a9ac8. No camera-specific behavior is evident from the
 *   pseudocode or the unnamed callees.
 * @end */
void factory_test_host_cfg_pin_input(FactoryTestHost *self)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)self->jig_pin_drv);
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)self->jig_pin_drv);
  return;
}

/* @k10d factory_test_host_read_ack_pin @ 0x104717c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x24 of the input object to a single helper
 *   function.
 * summary:
 *   The function dereferences the input pointer, reads the value at offset 0x24, and passes
 *   it as the sole argument to test_flag_set. It performs no other operations or state
 *   modifications. The specific role of the helper and the object field is unknown.
 * @end */
void factory_test_host_read_ack_pin(FactoryTestHost *self)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  return;
}

/* @k10d factory_test_host_set_ack_pin @ 0x104717d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
void factory_test_host_set_ack_pin(FactoryTestHost *self)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  return;
}

/* @k10d factory_test_host_clear_ack_pin @ 0x104717e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
void factory_test_host_clear_ack_pin(FactoryTestHost *self)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  return;
}

/* @k10d factory_test_host_cfg_ack_input @ 0x104717f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two unnamed helper functions on the object pointer stored at offset 0x24 of the
 *   input structure.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x24 and passes it as the sole
 *   argument to clear_flag2_with_notify, then to clear_flag3_with_notify. No other
 *   operations, memory writes, or state changes are visible in the pseudocode. The specific
 *   roles of the two callees are unknown, so the camera subsystem cannot be determined.
 * @end */
void factory_test_host_cfg_ack_input(FactoryTestHost *self)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  return;
}

/* @k10d factory_test_host_cfg_ack_output @ 0x1047181c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on the object pointer stored at offset 0x24 of the input
 *   structure.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x24 and passes it as the sole
 *   argument to set_flag2_with_notify, then to clear_flag3_with_notify. It performs no
 *   other operations or state modifications. The specific roles of the callees are unknown,
 *   so the operation is described mechanically as sequential calls on a sub-object.
 * @end */
void factory_test_host_cfg_ack_output(FactoryTestHost *self)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_ack_drv));
  return;
}

/* @k10d factory_test_host_read_rdy_pin @ 0x10471840
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
uint factory_test_host_read_rdy_pin(FactoryTestHost *self)

{
  bool bVar1;
  
  bVar1 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  return (uint)bVar1;
}

/* @k10d factory_test_host_set_rdy_pin @ 0x10471852
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x28 of the object in param_1 to
 *   set_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x28 and passes that value as the sole argument to
 *   set_flag_with_notify. It performs no other operations and returns void. The role of
 *   set_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */
void factory_test_host_set_rdy_pin(FactoryTestHost *self)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  return;
}

/* @k10d factory_test_host_clear_rdy_pin @ 0x10471864
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
void factory_test_host_clear_rdy_pin(FactoryTestHost *self)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  return;
}

/* @k10d factory_test_host_cfg_rdy_input @ 0x10471876
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on the pointer stored at offset 0x28 of the given object.
 * summary:
 *   Reads the pointer at param_1 + 0x28 and passes it as the sole argument to
 *   clear_flag2_with_notify, then to clear_flag3_with_notify. No other state is touched and
 *   no return value is produced. The roles of the two callees are unknown, so the specific
 *   subsystem cannot be determined.
 * @end */
void factory_test_host_cfg_rdy_input(FactoryTestHost *self)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  return;
}

/* @k10d factory_test_host_cfg_rdy_output @ 0x1047189a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two unnamed helper functions on the object pointer stored at offset 0x28 of the
 *   input structure.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x28 and passes it as the sole
 *   argument to set_flag2_with_notify, then to clear_flag3_with_notify. No other
 *   operations, memory writes, or state changes are visible in the pseudocode. The specific
 *   roles of the callees and the subobject are unknown.
 * @end */
void factory_test_host_cfg_rdy_output(FactoryTestHost *self)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_rdy_drv));
  return;
}

/* @k10d factory_test_host_read_result_pin @ 0x104718be
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x2c of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x2c and passes that pointer to test_flag_set. The
 *   callee's role is unknown, so the specific operation (free, close, deactivate, etc.)
 *   cannot be determined. No other side effects are visible in this function.
 * @end */
void factory_test_host_read_result_pin(FactoryTestHost *self)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  return;
}

/* @k10d factory_test_host_set_result_pin @ 0x104718d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x2c of the input object to a single helper
 *   function.
 * summary:
 *   The function dereferences the input pointer, reads the 4-byte value at offset 0x2c, and
 *   passes it as the sole argument to set_flag_with_notify. It performs no other operations
 *   or side effects. The role of the helper and the struct field is unknown.
 * @end */
void factory_test_host_set_result_pin(FactoryTestHost *self)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  return;
}

/* @k10d factory_test_host_clear_result_pin @ 0x104718e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Releases or frees the object pointer stored at offset 0x2c of the given structure.
 * summary:
 *   The function dereferences the pointer located at param_1 + 0x2c and passes it to
 *   clear_flag_with_notify. Based on the pattern, clear_flag_with_notify likely performs a
 *   deallocation, termination, or cleanup operation on that sub-object. No other side
 *   effects or register manipulations are visible.
 * @end */
void factory_test_host_clear_result_pin(FactoryTestHost *self)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  return;
}

/* @k10d factory_test_host_cfg_result_input @ 0x104718f4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two unnamed helper functions on the object pointer stored at offset 0x2c of the
 *   input structure.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x2c and passes it as the sole
 *   argument to clear_flag2_with_notify, then to clear_flag3_with_notify. No other
 *   operations, memory writes, or state changes are visible in the pseudocode. The specific
 *   roles of the callees and the subobject are unknown.
 * @end */
void factory_test_host_cfg_result_input(FactoryTestHost *self)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  return;
}

/* @k10d factory_test_host_cfg_result_output @ 0x10471918
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on the object pointer stored at offset 0x2c of the given
 *   structure.
 * summary:
 *   Reads a pointer from param_1 + 0x2c and passes it as the sole argument to
 *   set_flag2_with_notify, then to clear_flag3_with_notify. No other state is read or
 *   modified. The callees are unnamed, so the specific subsystem role cannot be determined
 *   from this code alone.
 * @end */
void factory_test_host_cfg_result_output(FactoryTestHost *self)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_result_drv));
  return;
}

/* @k10d factory_test_host_cfg_bus_input @ 0x1047193c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions on five pointers stored at offsets 0x30-0x40 of the input
 *   object.
 * summary:
 *   The function iterates over five consecutive pointer fields (0x30, 0x34, 0x38, 0x3c,
 *   0x40) in the object pointed to by param_1. For each pointer, it first calls
 *   clear_flag2_with_notify and then clear_flag3_with_notify. The specific roles of these
 *   callees are unknown, but the pattern suggests a cleanup or release sequence for five
 *   associated resources or sub-objects.
 * @end */
void factory_test_host_cfg_bus_input(FactoryTestHost *self)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[0]));
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[1]));
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[2]));
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[3]));
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[4]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[0]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[1]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[2]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[3]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[4]));
  return;
}

/* @k10d factory_test_host_cfg_bus_output @ 0x104719c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions on five pointers stored at offsets 0x30-0x40 of the input
 *   object.
 * summary:
 *   The function iterates over five pointer-sized fields (0x30, 0x34, 0x38, 0x3c, 0x40) of
 *   the object pointed to by param_1. For each pointer, it first calls
 *   set_flag2_with_notify and then clear_flag3_with_notify. The specific roles of these
 *   callees are unknown, but the pattern suggests a cleanup or release operation on a set
 *   of five associated resources or sub-objects.
 * @end */
void factory_test_host_cfg_bus_output(FactoryTestHost *self)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[0]));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[1]));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[2]));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[3]));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[4]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[0]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[1]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[2]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[3]));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[4]));
  return;
}

/* @k10d factory_test_host_read_bus_bits @ 0x10471a44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Builds a 5-bit status mask by testing four object fields via a helper predicate.
 * summary:
 *   The function reads four pointers from offsets 0x30, 0x34, 0x38, and 0x40 of the object
 *   in param_1. It calls test_flag_set on each pointer and sets bits 1, 2, 3, and 4 (values
 *   2, 4, 8, 0x10) in the return value if the helper returns true. The bit at offset 0x30
 *   is returned directly as bit 0. The specific meaning of the bits and the object type is
 *   not determinable from the provided context.
 * @end */
byte factory_test_host_read_bus_bits(FactoryTestHost *self)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  bool bVar6;
  
  bVar5 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[0]));
  bVar6 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[1]));
  if (bVar6) {
    bVar1 = 2;
  }
  else {
    bVar1 = 0;
  }
  bVar6 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[2]));
  if (bVar6) {
    bVar2 = 4;
  }
  else {
    bVar2 = 0;
  }
  bVar6 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[3]));
  if (bVar6) {
    bVar3 = 8;
  }
  else {
    bVar3 = 0;
  }
  bVar6 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->jig_bit_drv[4]));
  if (bVar6) {
    bVar4 = 0x10;
  }
  else {
    bVar4 = 0;
  }
  return bVar5 | bVar1 | bVar2 | bVar3 | bVar4;
}

/* @k10d factory_test_host_write_bus_bits @ 0x10471ad0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
void factory_test_host_write_bus_bits(FactoryTestHost *self,uint bits)

{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(self->jig_bit_drv[0]), (bits & 1) != 0);
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(self->jig_bit_drv[1]), (bits & 2) != 0);
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(self->jig_bit_drv[2]), (bits & 4) != 0);
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(self->jig_bit_drv[3]), (bits & 8) != 0);
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(self->jig_bit_drv[4]), (bits & 0x10) != 0);
  return;
}

/* @k10d factory_test_host_set_rdy_state @ 0x10471b4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
void factory_test_host_set_rdy_state(FactoryTestHost *self,uint32_t state)

{
  self->rdy_state = state;
  return;
}

/* @k10d factory_test_host_get_rdy_state @ 0x10471b52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
uint32_t factory_test_host_get_rdy_state(FactoryTestHost *self)

{
  return self->rdy_state;
}

/* @k10d factory_test_host_poll_rdy_edge @ 0x10471b58
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Polls a state function and a condition function, calling a delay and a dispatch helper
 *   based on specific state/condition combinations.
 * summary:
 *   The function calls factory_test_host_get_rdy_state to get a state value. If the state is 0 and
 *   factory_test_host_read_rdy_pin returns non-zero, it calls
 *   factory_test_host_led_on with 1000, re-checks
 *   factory_test_host_read_rdy_pin, and if still non-zero, calls
 *   factory_test_host_set_rdy_state with 1. It then repeats a similar check for state 1, where
 *   if factory_test_host_read_rdy_pin returns 0, it calls
 *   factory_test_host_led_on with 1000, re-checks, and if still 0,
 *   calls factory_test_host_set_rdy_state with 2. The specific camera subsystem is not
 *   identifiable from the provided callees.
 * @end */
void factory_test_host_poll_rdy_edge(FactoryTestHost *self)

{
  int iVar1;
  
  iVar1 = factory_test_host_get_rdy_state(self);
  if ((iVar1 == 0) && (iVar1 = factory_test_host_read_rdy_pin(self), iVar1 != 0)) {
    factory_test_host_led_on(self,1000);
    iVar1 = factory_test_host_read_rdy_pin(self);
    if (iVar1 != 0) {
      factory_test_host_set_rdy_state(self,1);
    }
  }
  iVar1 = factory_test_host_get_rdy_state(self);
  if ((iVar1 == 1) && (iVar1 = factory_test_host_read_rdy_pin(self), iVar1 == 0)) {
    factory_test_host_led_on(self,1000);
    iVar1 = factory_test_host_read_rdy_pin(self);
    if (iVar1 == 0) {
      factory_test_host_set_rdy_state(self,2);
    }
  }
  return;
}

/* @k10d factory_test_host_wait_rdy_pulse @ 0x10471bba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
void factory_test_host_wait_rdy_pulse(FactoryTestHost *self,int blink_result)

{
  int iVar1;
  
  factory_test_host_set_rdy_state(self,0);
  factory_test_host_led_off(self,5);
  factory_test_host_set_ack_pin(self);
  iVar1 = factory_test_host_get_rdy_state(self);
  while (iVar1 != 2) {
    factory_test_host_poll_rdy_edge(self);
    if (blink_result != 0) {
      factory_test_host_set_result_pin(self);
      factory_test_host_led_on(self,500);
      factory_test_host_clear_result_pin(self);
      factory_test_host_led_on(self,500);
    }
    iVar1 = factory_test_host_get_rdy_state(self);
  }
  return;
}

/* @k10d factory_test_host_test_10_rtc1 @ 0x10471c18
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Reads two state bytes, transforms a local buffer, and issues a sequence of command
 *   updates via a helper.
 * summary:
 *   The function initializes a local buffer and calls factory_test_host_draw_text with
 *   specific parameters. It retrieves a pointer via
 *   rtc_clock_mgr_get_instance, processes data through
 *   alloc_and_init_small_struct_1045c524 and rtc_clock_hw_read_time, and reads
 *   two bytes via read_byte_at_offset_six and read_byte_at_offset_seven. These values are
 *   passed to format_string_to_buffer_10545140, followed by multiple calls to
 *   factory_test_host_draw_text with different command codes (4 and 5) and data
 *   pointers, suggesting a sequence of state updates or command transmissions.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void factory_test_host_test_10_rtc1(FactoryTestHost *self)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  byte bVar4;
  byte bVar5;
  uint16_t *puVar6;
  int iVar7;
  uint8_t *puVar8;
  uint16_t *puVar8_h;
  uint32_t auStackY_a0[4];   /* grown: written through an alias up to +16 */
  /* stock frame offsets 0x68..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_68[79];
    uint8_t auStack_19[9];
    uint16_t auStack_10[4];
  } frame_;
  puVar8 = (uint8_t *)auStackY_a0;
  puVar8_h = (uint16_t *)auStackY_a0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9b68/*ROM*/,6,0xff,'\0');
  iVar2 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar1 = *(int *)(iVar2 + 4);
  rtc_clock_set_epoch_default((RtcClock *)(uintptr_t)(iVar1));
  puVar8[3] = 0;
  puVar8[7] = 0;
  puVar8[0xb] = 0;
  puVar6 = frame_.auStack_10;
  puVar8[0xf] = 0;
  calendar_date_new(puVar6,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar8[3],puVar8[7],puVar8[0xb],puVar8[0xf]);
  iVar2 = 8;
  do {
    iVar7 = iVar2 + -1;
    frame_.auStack_19[iVar2] = ((uint8_t *)frame_.auStack_10)[iVar2 - 1];
    iVar2 = iVar7;
  } while (iVar7 != 0);
  rtc_clock_hw_read_time((RtcClock *)(uintptr_t)(iVar1), frame_.auStack_19 + 1);
  calendar_date_delete(frame_.auStack_19 + 1,2);
  uVar3 = rtc_clock_hw_write_time((RtcClock *)(uintptr_t)(iVar1), (uint16_t *)(uintptr_t)(puVar6));
  bVar4 = read_byte_at_offset_six(puVar6);
  bVar5 = read_byte_at_offset_seven(puVar6);
  format_string_to_buffer_10545140(frame_.auStack_68,&DAT_105a9b74/*ROM*/,(void *)(uint)bVar4,(void *)(uint)bVar5);
  puVar8_h[1] = 6;
  puVar8_h[3] = 0xff;
  puVar8[0xb] = 0;
  factory_test_host_draw_text(self,5,2,frame_.auStack_68,puVar8_h[1],puVar8_h[3],
               puVar8[0xb]);
  factory_test_host_wait_rdy_pulse(self,uVar3);
  puVar8_h[1] = 6;
  puVar8_h[3] = 0xff;
  puVar8[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9b8c/*ROM*/,puVar8_h[1],puVar8_h[3],
               puVar8[0xb]);
  puVar8_h[1] = 6;
  puVar8_h[3] = 0xff;
  puVar8[0xb] = 0;
  factory_test_host_draw_text(self,5,2,&DAT_105a9ba0/*ROM*/,puVar8_h[1],puVar8_h[3],
               puVar8[0xb]);
  calendar_date_delete(puVar6,2);
  return;
}

/* @k10d factory_test_host_test_11_sd_card @ 0x10471d7a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Queries a status code, optionally performs a lookup and object construction, then
 *   reports the result and four fixed status entries.
 * summary:
 *   The function retrieves a pointer via media_root_mgr_get_instance and calls
 *   sdfs_locked_mount to obtain a status code. If the code is non-zero, it initializes
 *   a temporary object (heap_alloc_one_byte_1045926e), extracts a value
 *   (get_kernel_object_id), constructs a buffer (format_string_to_buffer_10545140), and
 *   creates a temporary object (sd_file_info_new) before calling
 *   sdfs_locked_stat to update the status. It then reports the status via
 *   factory_test_host_wait_rdy_pulse and calls factory_test_host_draw_text four
 *   times with fixed parameters (6, 0xff, 0) and different data pointers, likely logging or
 *   updating status fields.
 * @end */
void factory_test_host_test_11_sd_card(FactoryTestHost *self,uint32_t unused2, uint32_t unused3, void *unused4)

{
  void *pvVar1;
  int iVar2;
  void *pvVar3;
  uint8_t *puVar4;
  uint16_t *puVar4_h;
  uint32_t auStack_a0[3];
  int iStack_84;
  uint8_t auStack_7c [80];
  cls_105ab468 cStack_2c;
  uint8_t uStack_9;
  
  puVar4 = (uint8_t *)auStack_a0;
  
  puVar4_h = (uint16_t *)auStack_a0;
  iVar2 = media_root_mgr_get_instance();
  pvVar1 = *(void **)(iVar2 + 0xc);
  iStack_84 = sdfs_locked_mount((SdFsLocked *)(uintptr_t)(pvVar1), &DAT_105a9bb4/*ROM*/);
  if (iStack_84 != 0) {
    camera_model_info_new((int)&uStack_9);
    pvVar3 = (void *)camera_model_info_get_model_id((uint32_t)(&uStack_9));
    format_string_to_buffer_10545140(auStack_7c,&DAT_105a9bb8/*ROM*/,pvVar3,unused4);
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&cStack_2c));
    iStack_84 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(pvVar1), auStack_7c, &cStack_2c);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&cStack_2c), 2);
    camera_model_info_delete(&uStack_9,2);
  }
  puVar4_h[1] = 6;
  puVar4_h[3] = 0xff;
  puVar4[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9bc8/*ROM*/,puVar4_h[1],puVar4_h[3],
               puVar4[0xb]);
  if (iStack_84 == 0) {
    puVar4_h[1] = 6;
    puVar4_h[3] = 0xff;
    puVar4[0xb] = 0;
    factory_test_host_draw_text(self,5,2,&DAT_105a9bd8/*ROM*/,puVar4_h[1],puVar4_h[3],
                 puVar4[0xb]);
  }
  factory_test_host_wait_rdy_pulse(self,iStack_84);
  puVar4_h[1] = 6;
  puVar4_h[3] = 0xff;
  puVar4[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9bec/*ROM*/,puVar4_h[1],puVar4_h[3],
               puVar4[0xb]);
  puVar4_h[1] = 6;
  puVar4_h[3] = 0xff;
  puVar4[0xb] = 0;
  factory_test_host_draw_text(self,5,2,&DAT_105a9c00/*ROM*/,puVar4_h[1],puVar4_h[3],
               puVar4[0xb]);
  return;
}

/* @k10d factory_test_host_test_12_eeprom @ 0x10471eae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data to param_1. The
 *   first call uses a static data pointer DAT_105a9c14 with hardcoded values (length 6,
 *   value 0xff, terminator 0). The second call uses a different static data pointer
 *   DAT_105a9c20 and values stored in a local stack buffer (length 6, value 0xff,
 *   terminator 0). It also calls factory_test_host_wait_rdy_pulse with param_1 and 0
 *   in between the two writes.
 * @end */
void factory_test_host_test_12_eeprom(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c14/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c20/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_13_sdram @ 0x10471f08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration records to a device via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data. The first call
 *   uses a static data pointer and fixed parameters. The second call constructs a 3-byte
 *   payload on the stack (values 6, 0xff, 0) and passes it to the same helper. It also
 *   queries a state via factory_test_host_run_sdram_selftest and passes a boolean result to
 *   factory_test_host_wait_rdy_pulse.
 * @end */
void factory_test_host_test_13_sdram(FactoryTestHost *self)

{
  int iVar1;
  uint8_t *puVar2;
  uint16_t *puVar2_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar2 = (uint8_t *)auStackY_20;
  
  puVar2_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c34/*ROM*/,6,0xff,'\0');
  iVar1 = factory_test_host_run_sdram_selftest(self);
  factory_test_host_wait_rdy_pulse(self,iVar1 == 7);
  puVar2_h[1] = 6;
  puVar2_h[3] = 0xff;
  puVar2[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c40/*ROM*/,puVar2_h[1],puVar2_h[3],
               puVar2[0xb]);
  return;
}

/* @k10d factory_test_host_test_14_flash_memory @ 0x10471f74
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two 6-byte configuration blocks to a peripheral via a shared write helper.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first three
 *   arguments (param_1, 4, 2) but different data pointers and trailing parameters. The
 *   first call uses a static data pointer and fixed values 6, 0xff, and 0. The second call
 *   constructs a small local struct on the stack with values 6, 0xff, and 0, and passes
 *   those to the same helper. It also calls service_ctrl_mgr_get_instance and
 *   check_flag_at_offset_0x14 to retrieve a value that is passed to
 *   factory_test_host_wait_rdy_pulse, which likely performs a related state update or
 *   transmission.
 * @end */
void factory_test_host_test_14_flash_memory(FactoryTestHost *self)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t *puVar3;
  uint16_t *puVar3_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar3 = (uint8_t *)auStackY_20;
  
  puVar3_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c54/*ROM*/,6,0xff,'\0');
  iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  uVar2 = eeprom_svc_check_body_integrity((ServiceCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)));
  factory_test_host_wait_rdy_pulse(self,uVar2);
  puVar3_h[1] = 6;
  puVar3_h[3] = 0xff;
  puVar3[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c68/*ROM*/,puVar3_h[1],puVar3_h[3],
               puVar3[0xb]);
  return;
}

/* @k10d factory_test_host_test_15_cpu_port1 @ 0x10471fe2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration entries to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9c7c and
 *   &DAT_105a9c8c). It also calls factory_test_host_wait_rdy_pulse with param_1 and 0
 *   in between. The second call to factory_test_host_draw_text uses values (6, 0xff, 0)
 *   that are also stored on the stack, suggesting these are specific configuration values
 *   being written. The exact nature of the configuration (e.g., camera settings,
 *   calibration data) is not determinable from the pseudocode alone.
 * @end */
void factory_test_host_test_15_cpu_port1(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c7c/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9c8c/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_16_cpu_port2 @ 0x1047203c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9ca0 and
 *   &DAT_105a9cb0). It also calls factory_test_host_wait_rdy_pulse with param_1 and 0
 *   in between. The second call to factory_test_host_draw_text uses values (6, 0xff, 0)
 *   that are also stored on the stack, suggesting these are part of the record structure or
 *   parameters. The specific subsystem is not identifiable from the provided information.
 * @end */
void factory_test_host_test_16_cpu_port2(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ca0/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9cb0/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_17_dpu_in1 @ 0x10472096
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9cc4 and
 *   &DAT_105a9cd4). It also calls factory_test_host_wait_rdy_pulse with param_1 and 0
 *   in between. The second call to factory_test_host_draw_text uses values (6, 0xff, 0)
 *   that are also stored on the stack, suggesting these are length/value/flag parameters
 *   for the record being written. The specific subsystem is not identifiable from the
 *   provided information.
 * @end */
void factory_test_host_test_17_dpu_in1(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9cc4/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9cd4/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_18_dpu_in2 @ 0x104720f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 4-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9ce8 and DAT_105a9cf8) and identical parameters (4, 2). It also calls
 *   factory_test_host_wait_rdy_pulse with a zero argument between the two writes. The
 *   second write uses values stored on the stack (6, 0xff, 0) which match the constants
 *   used in the first call's data pointer context, suggesting a structured initialization
 *   or update of two related fields.
 * @end */
void factory_test_host_test_18_dpu_in2(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ce8/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9cf8/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_19_dpu_in3 @ 0x1047214a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data blocks of length
 *   6. The first call uses a static data pointer (DAT_105a9d0c) and a value of 0xff. The
 *   second call uses a different static data pointer (DAT_105a9d1c) and values stored on
 *   the stack (6, 0xff, 0). It also calls factory_test_host_wait_rdy_pulse with the
 *   first parameter and 0 in between the two writes.
 * @end */
void factory_test_host_test_19_dpu_in3(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d0c/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d1c/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_20_dpu_in4 @ 0x104721a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data from two
 *   different source addresses (DAT_105a9d30 and DAT_105a9d40) into the object pointed to
 *   by param_1. It uses a local stack buffer to hold parameters (length 6, value 0xff,
 *   terminator 0) for the second write. It also calls
 *   factory_test_host_wait_rdy_pulse with param_1 and 0, likely to reset or
 *   initialize a state within the object between the two writes.
 * @end */
void factory_test_host_test_20_dpu_in4(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d30/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d40/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_21_dpu_in5 @ 0x104721fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration entries to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9d54 and
 *   &DAT_105a9d64). Between the calls, it invokes factory_test_host_wait_rdy_pulse
 *   with param_1 and 0. The second call to factory_test_host_draw_text uses values
 *   stored on the stack (6, 0xff, 0) which mirror the likely contents of the data pointers.
 *   The specific subsystem is not identifiable from the provided information.
 * @end */
void factory_test_host_test_21_dpu_in5(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d54/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d64/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_22_dpu_in6 @ 0x10472258
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2). The first call uses a static data pointer
 *   &DAT_105a9d78 and hardcoded values (6, 0xff, 0). The second call uses &DAT_105a9d88 and
 *   values stored in a local stack buffer (6, 0xff, 0). It also calls
 *   factory_test_host_wait_rdy_pulse with param_1 and 0 between the two writes. The
 *   specific subsystem is not identifiable from the provided context.
 * @end */
void factory_test_host_test_22_dpu_in6(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d78/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d88/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_23_dpu_in7 @ 0x104722b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data blocks. The
 *   first call uses a static data pointer (DAT_105a9d9c) and hardcoded values (length 6,
 *   value 0xff, terminator 0). The second call uses a different static data pointer
 *   (DAT_105a9dac) and values stored in a local stack buffer (length 6, value 0xff,
 *   terminator 0). It also calls factory_test_host_wait_rdy_pulse with the target
 *   object and 0 between the writes. The specific subsystem is not identifiable from the
 *   provided context.
 * @end */
void factory_test_host_test_23_dpu_in7(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9d9c/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9dac/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_24_dpu_in8 @ 0x1047230c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9dc0 and
 *   &DAT_105a9dd0). It also calls factory_test_host_wait_rdy_pulse once with param_1
 *   and 0. The second call to factory_test_host_draw_text uses values stored on the
 *   stack (6, 0xff, 0) which match the constants used in the first call's data pointer
 *   context, suggesting it is writing similar or related configuration data. The specific
 *   subsystem is not identifiable from the pseudocode alone.
 * @end */
void factory_test_host_test_24_dpu_in8(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9dc0/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9dd0/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_25_dpu_in9 @ 0x10472366
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the parameter object and
 *   a fixed set of arguments (4, 2, pointer to data, 6, 0xff, 0). Between the calls, it
 *   invokes factory_test_host_wait_rdy_pulse with the object and 0. The second call
 *   uses values stored on the stack that mirror the constants used in the first call. The
 *   specific data pointers (DAT_105a9de4, DAT_105a9df4) likely contain the configuration
 *   values being written.
 * @end */
void factory_test_host_test_25_dpu_in9(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9de4/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9df4/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_26_dpu_in10 @ 0x104723c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data from static
 *   addresses DAT_105a9e08 and DAT_105a9e18 into the object pointed to by param_1. Between
 *   the writes, it calls factory_test_host_wait_rdy_pulse with a zero argument. The
 *   second write uses parameters (6, 0xff, 0) which are also stored on the stack,
 *   suggesting a specific record format or header.
 * @end */
void factory_test_host_test_26_dpu_in10(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e08/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e18/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_27_dpu_out1 @ 0x10472420
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9e2c and
 *   &DAT_105a9e3c). It also calls factory_test_host_wait_rdy_pulse once with param_1
 *   and 0. The second call to factory_test_host_draw_text uses values (6, 0xff, 0) that
 *   are also stored on the stack, suggesting these are part of the record structure or
 *   parameters. The specific subsystem is not identifiable from the provided information.
 * @end */
void factory_test_host_test_27_dpu_out1(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e2c/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e3c/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_28_dpu_out2 @ 0x10472480
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), passing pointers to two different data blocks
 *   (DAT_105a9e50 and DAT_105a9e60) and associated values. It also calls
 *   factory_test_host_wait_rdy_pulse once with param_1 and 0. The second call to
 *   factory_test_host_draw_text uses values stored on the stack (6, 0xff, 0) which are
 *   explicitly set before the call. The specific subsystem is not identifiable from the
 *   provided pseudocode and callees.
 * @end */
void factory_test_host_test_28_dpu_out2(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e50/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e60/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_29_dpu_analog @ 0x104724e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration entries to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9e74 and
 *   &DAT_105a9e84). It also calls factory_test_host_wait_rdy_pulse with param_1 and 0
 *   in between. The second call to factory_test_host_draw_text uses values stored on
 *   the stack (6, 0xff, 0) as its last three arguments, which appear to be metadata or
 *   flags associated with the data being written. The specific subsystem is not
 *   identifiable from the provided information.
 * @end */
void factory_test_host_test_29_dpu_analog(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e74/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e84/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_30_sric_out1 @ 0x10472540
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9e98 and
 *   &DAT_105a9ea8). Between the calls, it invokes factory_test_host_wait_rdy_pulse
 *   with param_1 and 0. The second call to factory_test_host_draw_text uses values (6,
 *   0xff, 0) that are also stored on the stack, suggesting these are the record contents or
 *   parameters. The specific subsystem is not identifiable from the provided information.
 * @end */
void factory_test_host_test_30_sric_out1(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9e98/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ea8/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_31_sric_out2 @ 0x104725a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data structures to
 *   param_1. The first call uses a static data pointer DAT_105a9ebc with hardcoded values
 *   (length 6, value 0xff, terminator 0). The second call uses a different static data
 *   pointer DAT_105a9ecc and values stored on the stack (length 6, value 0xff, terminator
 *   0). It also calls factory_test_host_wait_rdy_pulse with param_1 and 0 in between
 *   the writes. The specific subsystem is not identifiable from the provided context.
 * @end */
void factory_test_host_test_31_sric_out2(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ebc/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ecc/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_32_sric_in1 @ 0x10472600
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration entries to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9ee0 and
 *   &DAT_105a9ef0) and values (6, 0xff, 0). It also calls
 *   factory_test_host_wait_rdy_pulse with param_1 and 0 in between. The values 6,
 *   0xff, and 0 are staged on the stack before the second call. The specific subsystem is
 *   not identifiable from the provided context.
 * @end */
void factory_test_host_test_32_sric_in1(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ee0/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ef0/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_33_sric_in2 @ 0x10472660
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two configuration records to a target object via a helper function.
 * summary:
 *   Calls factory_test_host_draw_text twice with different data pointers (DAT_105a9f04
 *   and DAT_105a9f14) and parameters. Calls factory_test_host_wait_rdy_pulse in
 *   between. The second call uses values stored on the stack (6, 0xff, 0).
 * @end */
void factory_test_host_test_33_sric_in2(FactoryTestHost *self)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text(self,4,2,(void *)&DAT_105a9f04/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(self,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text(self,4,2,(void *)&DAT_105a9f14/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}

/* @k10d factory_test_host_test_34_afe @ 0x104726c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration blocks via factory_test_host_draw_text and toggles a
 *   virtual object state.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f28 and DAT_105a9f34) and parameters. Between these calls, it retrieves an
 *   object pointer, accesses a virtual method at offset 0x154, and calls it with arguments
 *   1 and 0, likely to enable and then disable a state or mode. It also calls
 *   factory_test_host_wait_rdy_pulse with param_1 and 0.
 * @end */
void factory_test_host_test_34_afe(FactoryTestHost *self)

{
  void *pvVar1;
  int iVar2;
  uint8_t *puVar3;
  uint16_t *puVar3_h;
  uint32_t auStackY_2c[3];   /* grown: written through an alias up to +12 */
  
  puVar3 = (uint8_t *)auStackY_2c;
  
  puVar3_h = (uint16_t *)auStackY_2c;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f28/*ROM*/,6,0xff,'\0');
  pvVar1 = (void *)service_registry_get_instance();
  iVar2 = service_registry_lookup(pvVar1,0xb8);
  (((vtbl_entry*)(*(int *)(iVar2 + 4)))[42].fn)(((vtbl_entry*)(*(int *)(iVar2 + 4)))[42].adj + iVar2,1);
  factory_test_host_wait_rdy_pulse(self,0);
  (((vtbl_entry*)(*(int *)(iVar2 + 4)))[42].fn)(iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 4)))[42].adj,0);
  puVar3_h[1] = 6;
  puVar3_h[3] = 0xff;
  puVar3[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f34/*ROM*/,puVar3_h[1],puVar3_h[3],
               puVar3[0xb]);
  return;
}

/* @k10d factory_test_host_test_35_o300_sdled @ 0x1047276a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration blocks to a device via factory_test_host_draw_text,
 *   interleaved with state updates and a helper call.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f48 and DAT_105a9f5c) and parameters. Between these calls, it invokes
 *   get_or_init_sram_buffer_104277bc, read_table_entry_field,
 *   call_subroutine_on_field_16_104ea70a, factory_test_host_alloc_osd,
 *   factory_test_host_set_osd_mode, factory_test_host_wait_rdy_pulse, and
 *   factory_test_host_clear_osd, which appear to manage state or resources related to
 *   param_1. The second call to factory_test_host_draw_text uses values stored on the
 *   stack (6, 0xff, 0).
 * @end */
void factory_test_host_test_35_o300_sdled(FactoryTestHost *self)

{
  void *pvVar1;
  uint8_t *puVar2;
  uint16_t *puVar2_h;
  uint32_t auStackY_28[3];   /* grown: written through an alias up to +12 */
  
  puVar2 = (uint8_t *)auStackY_28;
  
  puVar2_h = (uint16_t *)auStackY_28;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f48/*ROM*/,6,0xff,'\0');
  pvVar1 = (void *)service_registry_get_instance();
  pvVar1 = (void *)service_registry_lookup(pvVar1,0xcd);
  sd_activity_led_driver_on((SdActivityLedDriver *)(void *)(pvVar1));
  factory_test_host_alloc_osd(self);
  factory_test_host_set_osd_mode(self,1);
  factory_test_host_wait_rdy_pulse(self,0);
  factory_test_host_set_osd_mode(self,0);
  factory_test_host_clear_osd(self);
  sd_activity_led_driver_off((SdActivityLedDriver *)(void *)(pvVar1));
  puVar2_h[1] = 6;
  puVar2_h[3] = 0xff;
  puVar2[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f5c/*ROM*/,puVar2_h[1],puVar2_h[3],
               puVar2[0xb]);
  return;
}

/* @k10d factory_test_host_test_36_flash_init @ 0x10472824
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration packets via factory_test_host_draw_text and updates a state
 *   object retrieved from service_ctrl_mgr_get_instance.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f70 and DAT_105a9f80) and parameters. Between the calls, it retrieves a
 *   pointer from service_ctrl_mgr_get_instance, extracts a sub-pointer, and
 *   passes it to a series of state-update functions (deactivate_app_mode_context,
 *   invoke_virtual_method_one_arg, invoke_virtual_method_one, call_single_helper_1046d812).
 *   It also calls check_kernel_call_success_10459fea and
 *   factory_test_host_wait_rdy_pulse. The specific subsystem is not identifiable from
 *   the available callee names.
 * @end */
void factory_test_host_test_36_flash_init(FactoryTestHost *self)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t *puVar3;
  uint16_t *puVar3_h;
  uint32_t auStackY_28[3];   /* grown: written through an alias up to +12 */
  
  puVar3 = (uint8_t *)auStackY_28;
  
  puVar3_h = (uint16_t *)auStackY_28;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f70/*ROM*/,6,0xff,'\0');
  iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  uVar2 = *(uint32_t *)(iVar1 + 4);
  svc_usr_dat_clear_reset_all((ServiceCtrl *)(uintptr_t)(uVar2));
  check_kernel_call_success_10459fea(0x5);
  svc_set_debug_mode_flag((ServiceCtrl *)(uintptr_t)(uVar2),1);
  svc_set_cfdoor_open_flag((ServiceCtrl *)(uintptr_t)(uVar2),1);
  svc_settings_sync_all_entry((ServiceCtrl *)(uintptr_t)(uVar2));
  factory_test_host_wait_rdy_pulse(self,1);
  puVar3_h[1] = 6;
  puVar3_h[3] = 0xff;
  puVar3[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f80/*ROM*/,puVar3_h[1],puVar3_h[3],
               puVar3[0xb]);
  return;
}

/* @k10d factory_test_host_test_37_eep_init @ 0x104728ce
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration packets to a peripheral, optionally including a computed
 *   payload.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f94 and a stack buffer). Between the calls, it conditionally constructs a
 *   payload using format_string_to_buffer_10545140 and passes it to
 *   factory_test_host_wait_rdy_pulse. It also calls
 *   check_kernel_call_success_10459fea(1000), likely a delay or timeout. The specific
 *   subsystem is not identifiable from the available callee names.
 * @end */
void factory_test_host_test_37_eep_init(FactoryTestHost *self)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  void *puVar4;
  uint8_t *puVar5;
  uint16_t *puVar5_h;
  uint32_t auStackY_88[3];   /* grown: written through an alias up to +12 */
  /* stock frame offsets 0x5c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[83];
    uint8_t uStack_9;
  } frame_;
  puVar5 = (uint8_t *)auStackY_88;
  puVar5_h = (uint16_t *)auStackY_88;
  puVar4 = &DAT_105a9f94/*ROM*/;
  factory_test_host_draw_text(self,4,2,&DAT_105a9f94/*ROM*/,6,0xff,'\0');
  iVar1 = media_root_mgr_get_instance();
  iVar2 = sdfs_locked_mount((SdFsLocked *)(uintptr_t)(*(void **)(iVar1 + 0xc)), &DAT_105a9fa4/*ROM*/);
  iVar1 = 0;
  if (iVar2 != 0) {
    iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    iVar1 = *(int *)(iVar1 + 4);
    camera_model_info_new((int)&frame_.uStack_9);
    pvVar3 = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.uStack_9));
    format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105a9fa8/*ROM*/,pvVar3,puVar4);
    iVar1 = eeprom_svc_load_verify_body_csv((ServiceCtrl *)(uintptr_t)(iVar1),(int)frame_.auStack_5c,0);
    camera_model_info_delete(&frame_.uStack_9,2);
  }
  factory_test_host_wait_rdy_pulse(self,iVar1);
  check_kernel_call_success_10459fea(0x3e8);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9fb8/*ROM*/,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  return;
}

/* @k10d factory_test_host_test_38_rtc2 @ 0x104729c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration blocks via factory_test_host_draw_text, compares two values
 *   from alloc_and_init_small_struct_1045c524 objects, and reports the result.
 * summary:
 *   The function initializes two local structures using
 *   alloc_and_init_small_struct_1045c524 with parameters from DAT_105a5c18. It sends a
 *   block with ID 4 and another with ID 5 using factory_test_host_draw_text, passing
 *   data from DAT_105a9fcc and a buffer prepared by format_string_to_buffer_10545140. It
 *   then compares values retrieved via read_byte_at_offset_six and
 *   read_byte_at_offset_seven from the two structures. The comparison result (0 or 1) is
 *   passed to factory_test_host_wait_rdy_pulse. Finally, it sends two more blocks
 *   with IDs 4 and 5 using data from DAT_105a9ff0 and DAT_105aa004, and cleans up the local
 *   structures with free_heap_if_flag_set_1045c56c.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void factory_test_host_test_38_rtc2(FactoryTestHost *self)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  uint32_t uVar4;
  uint8_t *puVar5;
  uint16_t *puVar5_h;
  uint32_t auStackY_a8[4];   /* grown: written through an alias up to +16 */
  /* stock frame offsets 0x68..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_68[80];
    uint16_t auStack_18[4];
    uint16_t auStack_10[4];
  } frame_;
  puVar5 = (uint8_t *)auStackY_a8;
  puVar5_h = (uint16_t *)auStackY_a8;
  factory_test_host_draw_text(self,4,2,&DAT_105a9fcc/*ROM*/,6,0xff,'\0');
  iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  iVar1 = *(int *)(iVar1 + 4);
  puVar5[3] = 0;
  puVar5[7] = 0;
  puVar5[0xb] = 0;
  puVar5[0xf] = 0;
  calendar_date_new(frame_.auStack_18,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],puVar5[0xf]);
  iVar1 = rtc_clock_hw_write_time((RtcClock *)(uintptr_t)(iVar1), (uint16_t *)(uintptr_t)(frame_.auStack_18));
  bVar2 = read_byte_at_offset_six(frame_.auStack_18);
  bVar3 = read_byte_at_offset_seven(frame_.auStack_18);
  format_string_to_buffer_10545140(frame_.auStack_68,&DAT_105a9fd8/*ROM*/,(void *)(uint)bVar2,(void *)(uint)bVar3);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text(self,5,2,frame_.auStack_68,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  puVar5[3] = 0;
  puVar5[7] = 0;
  puVar5[0xb] = 0;
  puVar5[0xf] = 0;
  calendar_date_new(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar5[3],puVar5[7],puVar5[0xb],puVar5[0xf]);
  if (iVar1 == 0) {
LAB_10472af8:
    uVar4 = 0;
  }
  else {
    bVar2 = read_byte_at_offset_six(frame_.auStack_18);
    bVar3 = read_byte_at_offset_six(frame_.auStack_10);
    if (bVar2 <= bVar3) {
      bVar2 = read_byte_at_offset_seven(frame_.auStack_18);
      bVar3 = read_byte_at_offset_seven(frame_.auStack_10);
      if (bVar2 <= bVar3) goto LAB_10472af8;
    }
    uVar4 = 1;
  }
  factory_test_host_wait_rdy_pulse(self,uVar4);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text(self,4,2,&DAT_105a9ff0/*ROM*/,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  puVar5_h[1] = 6;
  puVar5_h[3] = 0xff;
  puVar5[0xb] = 0;
  factory_test_host_draw_text(self,5,2,&DAT_105aa004/*ROM*/,puVar5_h[1],puVar5_h[3],
               puVar5[0xb]);
  calendar_date_delete(frame_.auStack_10,2);
  calendar_date_delete(frame_.auStack_18,2);
  return;
}

/* @k10d factory_test_host_run_sdram_selftest @ 0x10472b6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint factory_test_host_run_sdram_selftest(FactoryTestHost *self)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  void *pvVar7;
  uint uVar8;
  int iVar9;
  void *puVar10;
  void *pvVar11;
  uint uVar12;
  uint8_t *puVar13;
  uint16_t *puVar13_h;
  uint32_t auStack_3c[3];
  
  puVar13 = (uint8_t *)auStack_3c;
  
  puVar13_h = (uint16_t *)auStack_3c;
  pvVar11 = (void *)(0x1001000 - _DAT_105a9824/*ROM*/);
  pvVar7 = (void *)get_system_heap();
  uVar8 = mempool_get_block((RtosHeapPool *)pvVar7,pvVar11,0);
  if ((uVar8 & 0xfffff) != 0) {
    uVar8 = (uVar8 & 0xfff00000) + 0x100000;
  }
  uVar12 = 7;
  uVar6 = 0;
  do {
    uVar5 = 0;
    cVar2 = DAT_105a988c[uVar6];
    iVar3 = 0;
    do {
      *(char *)(uVar8 + *(int *)(DAT_105a9824/*ROM*/ + iVar3)) = cVar2;
      uVar5 = uVar5 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar5 < 0x18);
    uVar5 = 0;
    iVar3 = 0;
    do {
      if (*(char *)(uVar8 + *(int *)(DAT_105a9824/*ROM*/ + iVar3)) != cVar2) {
        uVar12 = uVar12 & 0xfffffffe;
        break;
      }
      uVar5 = uVar5 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar5 < 0x18);
    uVar6 = uVar6 + 1;
  } while ((uVar6 < 4) && (uVar12 == 7));
  check_kernel_call_success_10459fea(0x3e8);
  factory_test_host_clear_osd(self);
  puVar13_h[1] = 5;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,0,3,&DAT_105aa018/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,2,0,&DAT_105aa028/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  if (uVar12 == 7) {
    uVar6 = 0;
    do {
      *(char *)(uVar8 + 0x1000000 + uVar6) = (char)uVar6;
      uVar6 = uVar6 + 1;
    } while (uVar6 < 0x1000);
    uVar6 = 0;
    do {
      if ((uint)*(byte *)(uVar8 + 0x1000000 + uVar6) != (uVar6 & 0xff)) {
        uVar12 = 6;
        break;
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < 0x1000);
  }
  check_kernel_call_success_10459fea(0x3e8);
  factory_test_host_clear_osd(self);
  puVar13_h[1] = 5;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,0,3,&DAT_105aa040/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,2,0,&DAT_105aa050/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  uVar6 = 0;
  if (uVar12 == 7) {
    iVar3 = 0;
    do {
      uVar5 = 0;
      sVar1 = *(short *)(DAT_105a98c8/*ROM*/ + iVar3);
      iVar4 = 0;
      do {
        uVar5 = uVar5 + 1;
        *(short *)(uVar8 + *(int *)(DAT_105a9890/*ROM*/ + iVar4)) = sVar1;
        iVar4 = iVar4 + 4;
      } while (uVar5 < 0xc);
      uVar5 = 0;
      iVar4 = 0;
      do {
        if (*(short *)(uVar8 + *(int *)(DAT_105a9890/*ROM*/ + iVar4)) != sVar1) {
          uVar12 = uVar12 & 0xfffffffd;
          break;
        }
        uVar5 = uVar5 + 1;
        iVar4 = iVar4 + 4;
      } while (uVar5 < 0xc);
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 2;
    } while ((uVar6 < 4) && (uVar12 == 7));
  }
  check_kernel_call_success_10459fea(0x3e8);
  factory_test_host_clear_osd(self);
  puVar13_h[1] = 5;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,0,3,&DAT_105aa064/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,2,0,&DAT_105aa074/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  if (uVar12 == 7) {
    uVar6 = 0;
    iVar3 = 0;
    do {
      *(short *)(uVar8 + 0x1000000 + iVar3) = (short)uVar6;
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 2;
    } while (uVar6 < 0x800);
    uVar6 = 0;
    iVar3 = 0;
    do {
      if ((uint)*(ushort *)(uVar8 + 0x1000000 + iVar3) != (uVar6 & 0xffff)) {
        uVar12 = 5;
        break;
      }
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 2;
    } while (uVar6 < 0x800);
  }
  check_kernel_call_success_10459fea(0x3e8);
  factory_test_host_clear_osd(self);
  puVar13_h[1] = 5;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,0,3,&DAT_105aa08c/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,2,0,&DAT_105aa09c/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  uVar6 = 0;
  if (uVar12 == 7) {
    iVar3 = 0;
    do {
      uVar5 = 0;
      iVar9 = *(int *)(DAT_105a9908/*ROM*/ + iVar3);
      iVar4 = 0;
      do {
        uVar5 = uVar5 + 1;
        *(int *)(uVar8 + *(int *)(DAT_105a98d0/*ROM*/ + iVar4)) = iVar9;
        iVar4 = iVar4 + 4;
      } while (uVar5 < 0xc);
      uVar5 = 0;
      iVar4 = 0;
      do {
        if (*(int *)(uVar8 + *(int *)(DAT_105a98d0/*ROM*/ + iVar4)) != iVar9) {
          uVar12 = uVar12 & 0xfffffffb;
          break;
        }
        uVar5 = uVar5 + 1;
        iVar4 = iVar4 + 4;
      } while (uVar5 < 0xc);
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 4;
    } while ((uVar6 < 4) && (uVar12 == 7));
  }
  check_kernel_call_success_10459fea(0x3e8);
  factory_test_host_clear_osd(self);
  puVar13_h[1] = 5;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,0,3,&DAT_105aa0b4/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,2,0,&DAT_105aa0c4/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  if (uVar12 == 7) {
    uVar6 = 0;
    iVar3 = 0;
    do {
      *(uint *)(uVar8 + 0x1000000 + iVar3) = uVar6;
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar6 < 0x400);
    uVar6 = 0;
    iVar3 = 0;
    do {
      if (*(uint *)(uVar8 + 0x1000000 + iVar3) != uVar6) {
        uVar12 = 3;
        break;
      }
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar6 < 0x400);
  }
  check_kernel_call_success_10459fea(0x3e8);
  factory_test_host_clear_osd(self);
  puVar13_h[1] = 5;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,0,3,&DAT_105aa0dc/*ROM*/,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  if ((uVar12 & 1) == 1) {
    puVar10 = &DAT_105aa0ec/*ROM*/;
  }
  else {
    puVar10 = &DAT_105aa104/*ROM*/;
  }
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,2,1,puVar10,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  if ((uVar12 & 2) == 2) {
    puVar10 = &DAT_105aa11c/*ROM*/;
  }
  else {
    puVar10 = &DAT_105aa134/*ROM*/;
  }
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,3,1,puVar10,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  if ((uVar12 & 4) == 4) {
    puVar10 = &DAT_105aa14c/*ROM*/;
  }
  else {
    puVar10 = &DAT_105aa164/*ROM*/;
  }
  puVar13_h[1] = 4;
  puVar13_h[3] = 0xff;
  puVar13[0xb] = 0;
  factory_test_host_draw_text(self,4,1,puVar10,puVar13_h[1],puVar13_h[3],
               puVar13[0xb]);
  return uVar12;
}

/* @k10d factory_test_host_send_cpucom_cmd @ 0x1047304c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a global object, configures a timer-like sub-object at offset 0x4c, and
 *   invokes a stored function pointer with a flag.
 * summary:
 *   The function calls cpucom_channel_mgr_get_instance to get a base pointer, extracts
 *   a function pointer from offset 0x28 and a sub-object pointer from offset 0x14. It
 *   initializes a field at param_1+0x4c, calls helpers write_byte_to_virtual_object and
 *   cpucom_cmd02_channel_send with the sub-object, sets a flag via twai_flg_obj, calls
 *   check_kernel_call_success_10459fea with 200, and finally executes the stored function
 *   pointer with param_2. The caller is a virtual method, suggesting this is part of an
 *   object-oriented timer or event dispatch mechanism.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t factory_test_host_send_cpucom_cmd(FactoryTestHost *self,uint8_t cmd_id)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  uVar3 = *(uint32_t *)(iVar1 + 0x28);
  piVar2 = *(int **)(iVar1 + 0x14);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->evflag), 4);
  write_byte_to_virtual_object(piVar2,0,1);
  cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(piVar2), (char *)&self->iface_vtable);
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->evflag), 4, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  check_kernel_call_success_10459fea(0xc8);
  cpucom_cam_cmd_0xa4((CpucomCameraChannel *)(uintptr_t)((int *)(uVar3)), (uint32_t)(cmd_id));
  return 0;
}

/* @k10d factory_test_host_exit_cam_test_mode @ 0x104730cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
uint32_t factory_test_host_exit_cam_test_mode(FactoryTestHost *self)

{
  factory_test_host_set_cam_test_mode(self,0);
  return 0;
}

/* @k10d factory_test_host_set_cam_test_mode @ 0x104730d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a context pointer if param_2 is zero, otherwise calls a different
 *   helper.
 * summary:
 *   Retrieves a pointer from cpucom_channel_mgr_get_instance. If param_2 is 0, it
 *   passes the value at offset 0x28 of that pointer to cpucom_cam_cmd_0x81.
 *   Otherwise, it calls cpucom_cam_cmd_0x80 with no arguments. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
void factory_test_host_set_cam_test_mode(FactoryTestHost *self,int enable)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  if (enable == 0) {
    cpucom_cam_cmd_0x81((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))));
  }
  else {
    cpucom_cam_cmd_0x80((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))));
  }
  return;
}

/* @k10d factory_test_iface_base_delete @ 0x10473108
 * name: verified (structural evidence: stores vtable 0x105a9920 to *this; heap_free(this) under (param_2 & 1))
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a9920 (vtable 0x105a9920): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a9920 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void factory_test_iface_base_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x105a9920/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a9a90/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d factory_test_task_base_delete @ 0x1047314a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
void factory_test_task_base_delete(void *self_raw, uint flags)
{
  if ((self_raw != NULL) && (*(uint32_t *)((char *)self_raw + 8) = 0x105a9ab8/*ROM*/, (flags & 1) != 0)) {
    heap_free(self_raw);
  }
  return;
}
