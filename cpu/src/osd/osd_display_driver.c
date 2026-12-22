/* ---------------------------------------------------------------------------
 * osd_display_driver.c — OsdDisplayDriver (vtable 0x105b3fbc, 34 methods, Units 192+193)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_blocks_b.h"
#include "mode_state_ctrl_107.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "gpio_pin_driver.h"
#include "img_proc_subsys_mgr.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "rtos_msg_task.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "osd_blitter.h"
#include "osd_display_driver.h"
#include "service_registry.h"
#include "lcd_timing_driver.h"
#include "osd_layer_regs_driver.h"
#include "spi_reg_driver.h"

/* @k10d osd_display_driver_new @ 0x1048f268
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b3fbc; returns param_1)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3fbc (vtable 0x105b3fbc, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b3fbc; returns param_1
 * @end */
OsdDisplayDriver *osd_display_driver_new(OsdDisplayDriver *self)
{
  if ((self != NULL) ||
      (self = (OsdDisplayDriver *)heap_alloc((void *)0x38), self != NULL)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)self));
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self + 1));
    self->vtable = 0x105b3fbc/*ROM*/;
    self->iface_vtable = 0x105b3fec/*ROM*/;
    self->dev_registry = NULL;
    self->lcd_panel_drv = 0;
    self->disp_ctrl_drv = 0;
    self->disp_layer_drv = 0;
    self->settings_store = 0;
    self->tv_cable_det = 0;
    self->backlight_ctl = NULL;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->dma_evflag));
    self->blitter_mgr = 0;
    self->dma_queue = 0;
    self->tv_standard = 0;
    self->output_mode = 0;
    self->lcd_active = 0;
    self->display_on = 0;
  }
  return self;
}

/* @k10d osd_display_driver_delete @ 0x1048f2f6
 * name: verified (structural evidence: stores vtable 0x105b3fbc to *this; heap_free(this) under (param_2 & 1))
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3fbc (vtable 0x105b3fbc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3fbc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void osd_display_driver_delete(OsdDisplayDriver *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105b3fbc/*ROM*/;
    self->iface_vtable = 0x105b3fec/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)self->dma_evflag), 2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((void *)&self->iface_vtable), 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d osd_display_driver_wait_idle @ 0x1048f352
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Calls a helper to write zero to the object field at offset 0x24 and returns 1.
 * summary:
 *   This is virtual slot 3 of cls_105b3fbc. It passes the address of the member at offset
 *   0x24 to wait_flg_obj with a second argument of 0, then returns 1. The specific role of
 *   wait_flg_obj is unknown, so the exact semantic effect (e.g., clearing a flag, resetting
 *   a timer, or invalidating a state) cannot be determined from the provided information.
 * @end */
uint32_t osd_display_driver_wait_idle(OsdDisplayDriver *self)
{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((void *)self->dma_evflag), 0);
  return 1;
}

/* @k10d osd_display_driver_init @ 0x1048f36a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Populates a 0x38-byte object structure with pointers and values from various
 *   subsystems.
 * summary:
 *   The function writes to multiple offsets of the object pointed to by param_1. It calls
 *   get_or_init_sram_buffer_104277bc and get_or_create_singleton_object_104fb12e to obtain
 *   base pointers, then uses read_table_entry_field to retrieve specific fields (indices
 *   0xa9, 0xa2, 0xa3, 0x30, 0x4c) from the first pointer. It also reads from a pointer at
 *   offset 0x2c and a pointer returned by camera_settings_mgr_get_instance. Finally,
 *   it calls three functions (clear_four_status_flags, reset_object_fields_to_defaults,
 *   call_subroutine_with_zero) with the retrieved pointers as arguments and sets two byte
 *   fields at the end of the structure.
 * @end */
uint32_t osd_display_driver_init(OsdDisplayDriver *self)
{
  void *dev_reg;
  int mgr;

  dev_reg = (void *)service_registry_get_instance();
  self->dev_registry = dev_reg;
  mgr = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  self->blitter_mgr = mgr;
  self->lcd_panel_drv = service_registry_lookup(self->dev_registry, 0xa9);
  self->disp_ctrl_drv = service_registry_lookup(self->dev_registry, 0xa2);
  self->disp_layer_drv = service_registry_lookup(self->dev_registry, 0xa3);
  self->backlight_ctl = (void *)(uintptr_t)service_registry_lookup(self->dev_registry, 0x30);
  self->tv_cable_det = service_registry_lookup(self->dev_registry, 0x4c);
  self->dma_queue = *(uint32_t *)(self->blitter_mgr + 0x18);
  mgr = camera_settings_mgr_get_instance();
  self->settings_store = *(uint32_t *)(mgr + 0x10);
  lcd_timing_soft_reset(self->disp_ctrl_drv);
  osd_layer_reset_defaults(self->disp_layer_drv);
  lcd_timing_disable_output(self->disp_ctrl_drv);
  self->output_mode = 2;
  self->tv_standard = 0;
  return 1;
}

/* @k10d osd_display_driver_stub_noop @ 0x1048f438
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 192_sr_cal_transfer (address-natural: after osd_display_driver_init 0x1048f36a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t osd_display_driver_stub_noop(uint32_t self_raw)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self_raw;
}

/* @k10d osd_display_driver_on_dma_done @ 0x1048f43a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Sets a flag in the object at offset 0x24 if the event code is 0xa00003 or 0xa00001.
 * summary:
 *   Checks if param_2 matches either 0xa00003 or 0xa00001. If so, calls set_flg_obj on the
 *   memory location at param_1 + 0x24. Returns 0. This is virtual slot 2 of cls_105b3fbc.
 * @end */
uint32_t osd_display_driver_on_dma_done(OsdDisplayDriver *self, int event_code)
{
  /* B-15 merged-case fix (d328): original disasm (0x1048f43a) raises a DIFFERENT bit each:
   * 0xa00003->0x10000, 0xa00001->0x20000. */
  if (event_code == 0xa00003) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->dma_evflag), 0x10000);
  }
  else if (event_code == 0xa00001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->dma_evflag), 0x20000);
  }
  return 0;
}

/* @k10d osd_display_driver_fill_rect @ 0x1048f478
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Initializes an object at param_1 by setting fields and calling four helper functions
 *   with a 0x10000 size argument.
 * summary:
 *   The function writes several parameters into a local stack structure and then calls
 *   eventflag_clr_flg, rtos_msg_task_send, eventflag_wai_flg, and
 *   virtual_destructor_free_10428222. It passes a pointer to param_1 + 0x24 and the
 *   constant 0x10000 to the first and fourth callees. The final call to
 *   virtual_destructor_free_10428222 is a virtual method slot 1 call on an object at
 *   &DAT_1059e4d0.
 * @end */
void osd_display_driver_fill_rect(OsdDisplayDriver *self, uint32_t dst_addr,
                                  uint16_t fill_val, uint16_t width,
                                  uint16_t height, uint16_t stride)
{
  uint32_t *evflag;
  struct {   /* stock frame layout: the callee reads past owner */
    int       owner;
    uint32_t *payload_ptr;
    uint32_t  cmd_code;
    uint32_t  flags;
    void     *msg_vtable;
    uint32_t  dst;
    uint16_t  w;
    uint16_t  h;
    uint16_t  row_stride;
    uint16_t  pad_12;
    uint16_t  pad_10;
    uint16_t  val;
    uint32_t  wait_out;
  } _cfg_30;

  _cfg_30.msg_vtable = &DAT_1059e4d0/*ROM*/;
  _cfg_30.payload_ptr = &_cfg_30.dst;
  _cfg_30.pad_12 = 0;
  _cfg_30.pad_10 = 0;
  _cfg_30.flags = 0;
  _cfg_30.h = height;
  _cfg_30.row_stride = stride;
  _cfg_30.wait_out = 0;
  _cfg_30.cmd_code = 0xa00003;
  evflag = self->dma_evflag;
  _cfg_30.owner = (int)(uintptr_t)self;
  _cfg_30.dst = dst_addr;
  _cfg_30.w = width;
  _cfg_30.val = fill_val;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(evflag), 0x10000);
  rtos_msg_task_send((RtosMsgTask *)((int)self->dma_queue + 8), &_cfg_30.owner, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(evflag), 0x10000, (uint32_t *)(void *)(&_cfg_30.wait_out), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(evflag), 0x10000);
  virtual_destructor_free_10428222(&_cfg_30.owner, 2);
  return;
}

/* @k10d osd_display_driver_blit_plane @ 0x1048f526
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Builds a stack message struct and invokes virtual slot 1 of class cls_1059e4d0.
 * summary:
 *   The function constructs a local structure on the stack, initializing fields with the
 *   passed parameters and constants like 0xa00001. It calls several unnamed helper
 *   functions (eventflag_clr_flg, rtos_msg_task_send, eventflag_wai_flg) which likely
 *   perform setup or synchronization on the object at param_1 + 0x24. Finally, it calls
 *   virtual_destructor_free_10428222, which is verified to be virtual method slot 1 of
 *   cls_1059e4d0, passing the stack structure as the argument.
 * @end */
void osd_display_driver_blit_plane(OsdDisplayDriver *self, uint32_t src_addr,
                                   uint32_t dst_addr, uint16_t width,
                                   uint16_t height, uint16_t src_stride,
                                   uint16_t dst_stride)
{
  uint32_t *evflag;
  struct {   /* stock frame layout: the callee reads past owner */
    int       owner;
    uint32_t *payload_ptr;
    uint32_t  cmd_code;
    uint32_t  flags;
    void     *msg_vtable;
    uint32_t  addrs[2];
    uint16_t  w;
    uint16_t  h;
    uint16_t  s_stride;
    uint16_t  d_stride;
    uint16_t  pad_14;
    uint16_t  pad_12;
    uint16_t  pad_10;
    uint16_t  pad_0e;
    uint32_t  wait_out;
  } _cfg_38;

  _cfg_38.msg_vtable = &DAT_1059e4d0/*ROM*/;
  _cfg_38.pad_14 = 0;
  _cfg_38.pad_12 = 0;
  _cfg_38.pad_10 = 0;
  _cfg_38.pad_0e = 0;
  _cfg_38.flags = 0;
  _cfg_38.h = height;
  _cfg_38.s_stride = src_stride;
  _cfg_38.payload_ptr = &_cfg_38.addrs[0];
  _cfg_38.d_stride = dst_stride;
  _cfg_38.wait_out = 0;
  _cfg_38.cmd_code = 0xa00001;
  evflag = self->dma_evflag;
  _cfg_38.owner = (int)(uintptr_t)self;
  _cfg_38.addrs[0] = src_addr;
  _cfg_38.addrs[1] = dst_addr;
  _cfg_38.w = width;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(evflag), 0x20000);
  rtos_msg_task_send((RtosMsgTask *)((int)self->dma_queue + 8), &_cfg_38.owner, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(evflag), 0x20000, (uint32_t *)(void *)(&_cfg_38.wait_out), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(evflag), 0x20000);
  virtual_destructor_free_10428222(&_cfg_38.owner, 2);
  return;
}

/* @k10d osd_display_driver_init_lcd_panel @ 0x1048f5dc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Configures display layer parameters and enables output by writing to a display
 *   controller object.
 * summary:
 *   The function initializes a local lookup table, refreshes the settings working copy if a
 *   flag is set, and performs a virtual call on an object at param_1+0xc. It then calls a
 *   series of functions (copy_bytes_into_struct_offset through clamp_and_write_byte_field)
 *   that appear to configure display layers or channels, using a value derived from setting
 *   0x98. Finally, it calls check_kernel_call_success_10459fea with a timeout or delay
 *   value of 100.
 * @end */
void osd_display_driver_init_lcd_panel(OsdDisplayDriver *self)
{
  int tmp;
  uint32_t cal_addr;
  bool dirty;
  void *panel;
  signed char bright_tbl[15];

  bright_tbl[0] = -7;
  bright_tbl[1] = -6;
  bright_tbl[2] = -5;
  bright_tbl[3] = -4;
  bright_tbl[4] = -3;
  bright_tbl[5] = -2;
  bright_tbl[6] = -1;
  bright_tbl[7] = 0;
  bright_tbl[8] = 1;
  bright_tbl[9] = 2;
  bright_tbl[10] = 3;
  bright_tbl[11] = 4;
  bright_tbl[12] = 5;
  bright_tbl[13] = 6;
  bright_tbl[14] = 7;
  tmp = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(tmp + 4), 7);
  cal_addr = return_sram_address_10436cf4();
  dirty = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(uintptr_t)self->settings_store));
  if (dirty) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(uintptr_t)self->settings_store));
  }
  tmp = *(int *)(self->lcd_panel_drv + 4);
  (((vtbl_entry *)(tmp))[3].fn)((int)self->lcd_panel_drv + (int)((vtbl_entry *)(tmp))[3].adj, 0);
  panel = (void *)(uintptr_t)self->lcd_panel_drv;
  tmp = add_four_to_param(cal_addr);
  spi_reg_driver_load_shadow((SpiRegDriver *)panel, (const uint8_t *)(uintptr_t)tmp, 0x5d);
  spi_reg_driver_upload_shadow((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
  spi_reg_driver_set_reg20_bit5((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv, 0);
  spi_reg_driver_set_panel_power((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv, 1);
  spi_reg_driver_panel_on((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
  cal_addr = self->lcd_panel_drv;
  tmp = setting_get((CameraSettingsStore *)(uintptr_t)((int)self->settings_store), 0x98);
  spi_reg_driver_set_brightness_offset((SpiRegDriver *)(uintptr_t)cal_addr, (int)bright_tbl[tmp]);
  check_kernel_call_success_10459fea(0x64);
  return;
}

/* @k10d osd_display_driver_set_brightness @ 0x1048f6fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at param_1+0xc to clamp_and_write_byte_field and returns.
 * summary:
 *   Single-instruction wrapper that dereferences the field at offset 0xc of the object
 *   pointed to by param_1 and forwards it as the sole argument to
 *   clamp_and_write_byte_field. No other side effects or state changes are visible in the
 *   pseudocode. The caller at 0x1052b7f2 invokes this wrapper, but the callee's role is
 *   unknown, so the camera subsystem cannot be inferred.
 * @end */
void osd_display_driver_set_brightness(OsdDisplayDriver *self, uint32_t level)
{
  spi_reg_driver_set_brightness_offset((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv, (int)level);
  return;
}

/* @k10d osd_display_driver_clear_fb @ 0x1048f70c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed copy_three_calibration_regions)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Copies three fixed-size data regions to offset destinations using a helper function.
 * summary:
 *   The function calls osd_display_driver_fill_rect up to four times to transfer data
 *   blocks. It conditionally copies a 0x140-byte block to param_2 + 0x70800 if param_3 is
 *   non-zero. It then unconditionally copies a 0x280-byte block to param_2, followed by two
 *   0x140-byte blocks to param_2 + 0x4b000 and param_2 + 0x5dc00. The helper
 *   osd_display_driver_fill_rect appears to handle the actual memory or register
 *   transfer with size and offset parameters.
 * @end */
void osd_display_driver_clear_fb(OsdDisplayDriver *self, int fb_base, int clear_alpha)
{
  if (clear_alpha != 0) {
    osd_display_driver_fill_rect(self, (uint32_t)(fb_base + 0x70800), 0, 0x140, 0x1e0, 0x140);
  }
  osd_display_driver_fill_rect(self, (uint32_t)fb_base, 0, 0x280, 0x1e0, 0x280);
  osd_display_driver_fill_rect(self, (uint32_t)(fb_base + 0x4b000), 0x80, 0x140, 0xf0, 0x140);
  osd_display_driver_fill_rect(self, (uint32_t)(fb_base + 0x5dc00), 0x80, 0x140, 0xf0, 0x140);
  return;
}

/* @k10d osd_display_driver_clear_planes @ 0x1048f79a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Calls a helper up to four times with computed offsets and fixed dimension pairs to
 *   configure regions.
 * summary:
 *   The function calls osd_display_driver_fill_rect up to four times. If param_6 is
 *   non-zero, it first calls the helper with param_5 and dimensions 0x140x0x1e0. It then
 *   issues three more calls using param_2, param_2+param_3, and param_2+param_3+param_4 as
 *   the second argument, with varying flags (0, 0x80) and dimensions (0x280x0x1e0,
 *   0x140x0xf0, 0x140x0xf0). The helper's specific target is unknown, but the pattern
 *   suggests configuring multiple contiguous regions or buffers.
 * @end */
void osd_display_driver_clear_planes(OsdDisplayDriver *self, int y_base,
                                     int u_off, int v_off,
                                     uint32_t alpha_base, char clear_alpha)
{
  if (clear_alpha != '\0') {
    osd_display_driver_fill_rect(self, alpha_base, 0, 0x140, 0x1e0, 0x140);
  }
  osd_display_driver_fill_rect(self, (uint32_t)y_base, 0, 0x280, 0x1e0, 0x280);
  osd_display_driver_fill_rect(self, (uint32_t)(y_base + u_off), 0x80, 0x140, 0xf0, 0x140);
  osd_display_driver_fill_rect(self, (uint32_t)(y_base + u_off + v_off), 0x80, 0x140, 0xf0, 0x140);
  return;
}

/* @k10d osd_display_driver_enable @ 0x1048f826
 * name: verified (structural evidence: emulator: runs on the UI "show" request (0x104924e6 code 0x80 -> 0x104927f6 -> 0x1052b904); the earlier SR-actuator reading was wrong)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Configures and enables display output based on object state flags.
 * summary:
 *   Checks a status value from read_display_controller_status_bits; if not 0xc000, calls
 *   one of two setup functions (reset_display_layer_registers_10445262 or
 *   reset_display_layer_registers_104452ba) based on a flag at offset 0x34, then calls
 *   call_helper_with_0x4000_10445e54. Based on a flag at offset 0x35, either calls
 *   set_flag_with_notify or a sequence of osd_display_driver_init_lcd_panel,
 *   call_single_helper_with_param_104436da, and clear_flag_with_notify. Finally sets a flag
 *   at offset 0x37 to 1.
 * @end */
void osd_display_driver_enable(OsdDisplayDriver *self)
{
  int status;

  status = lcd_timing_read_output_status(self->disp_ctrl_drv);
  if (status != 0xc000) {
    if (self->tv_standard == 1) {
      osd_layer_configure_interlaced_640x480(self->disp_layer_drv);
    }
    else {
      osd_layer_configure_progressive_640x480(self->disp_layer_drv);
    }
    lcd_timing_enable_output(self->disp_ctrl_drv);
  }
  if (self->output_mode == 1) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->backlight_ctl);
  }
  else {
    osd_display_driver_init_lcd_panel(self);
    spi_reg_driver_reset_pin_high((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->backlight_ctl);
  }
  self->display_on = 1;
  return;
}

/* @k10d osd_display_driver_disable @ 0x1048f8ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Turns off display output by clearing state flags and calling subsystem shutdown
 *   routines based on a mode byte.
 * summary:
 *   Checks byte at offset 0x35 of the state object. If set, calls two getters and a setter
 *   (osd_display_driver_clear_fb) with values 1 and 0. Otherwise, calls a series of functions on
 *   pointers at offsets 0xc and 0x10, including a check for value 0xc000. Finally, clears
 *   the byte at offset 0x37. Called by display_off_locked.
 * @end */
void osd_display_driver_disable(OsdDisplayDriver *self)
{
  int status;
  uint32_t fb_addr;

  if (self->output_mode == 1) {
    fb_addr = osd_display_driver_get_layer_b_fb(self);
    osd_display_driver_clear_fb(self, (int)fb_addr, 1);
    fb_addr = osd_display_driver_get_layer_a_fb(self);
    osd_display_driver_clear_fb(self, (int)fb_addr, 0);
  }
  else {
    spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
    spi_reg_driver_panel_off((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
    spi_reg_driver_set_panel_power((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv, 0);
    check_kernel_call_success_10459fea(0x32);
    status = lcd_timing_read_output_status(self->disp_ctrl_drv);
    if (status == 0xc000) {
      osd_layer_disable_layers_ab(self->disp_layer_drv);
      check_kernel_call_success_10459fea(0x14);
      lcd_timing_disable_output(self->disp_ctrl_drv);
    }
  }
  self->display_on = 0;
  return;
}

/* @k10d osd_display_driver_is_on @ 0x1048f948
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Reads the display-on status byte at offset 0x37 of a display object.
 * summary:
 *   Returns the byte at param_1 + 0x37. Used by display_on_locked and display_off_locked to
 *   check whether the display output is currently enabled before toggling it.
 * @end */
uint8_t osd_display_driver_is_on(OsdDisplayDriver *self)
{
  return self->display_on;
}

/* @k10d osd_display_driver_is_lcd_mode @ 0x1048f94e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 192_sr_cal_transfer (address-natural: after osd_display_driver_is_on 0x1048f948)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool osd_display_driver_is_lcd_mode(OsdDisplayDriver *self)
{
  return self->output_mode == 2;
}

/* @k10d osd_display_driver_set_layer_a_fb @ 0x1048f95c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * @end */
void osd_display_driver_set_layer_a_fb(OsdDisplayDriver *self, uint fb_addr)
{
  osd_layer_a_set_frame(self->disp_layer_drv, fb_addr);
  return;
}

/* @k10d osd_display_driver_set_layer_b_fb @ 0x1048f96e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * @end */
void osd_display_driver_set_layer_b_fb(OsdDisplayDriver *self, int fb_addr)
{
  display_set_layer_b_frame(self->disp_layer_drv, fb_addr);
  return;
}

/* @k10d osd_display_driver_set_layer_a_regs @ 0x1048f980
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at offset 0x14 of param_1 and passes it as the sole argument to
 *   set_three_parameters.
 * summary:
 *   A one-line wrapper that dereferences a field at offset 0x14 of the object pointed to by
 *   param_1 and forwards it to an unknown callee. No other side effects or state changes
 *   are visible in the pseudocode. The role of the callee and the meaning of the offset are
 *   not determinable from the provided information.
 * @end */
void osd_display_driver_set_layer_a_regs(OsdDisplayDriver *self, uint32_t arg1,
                                         uint32_t arg2, uint32_t arg3)
{
  osd_layer_a_set_planes(self->disp_layer_drv, arg1, arg2, arg3);
  return;
}

/* @k10d osd_display_driver_set_layer_b_regs @ 0x1048f992
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Forwards its five arguments unchanged to a single callee at 0x1044538e.
 * summary:
 *   The function takes an object pointer (param_1) and four additional values, then calls
 *   write_display_layer_b_registers with the field at offset 0x14 of the object plus the
 *   four parameters. It performs no other computation, memory access, or state change. The
 *   callee's role is unknown, so the subsystem cannot be determined.
 * @end */
void osd_display_driver_set_layer_b_regs(OsdDisplayDriver *self, uint arg1,
                                         uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
  osd_layer_b_set_planes(self->disp_layer_drv, arg1, arg2, arg3, arg4);
  return;
}

/* @k10d osd_display_driver_enable_layers @ 0x1048f9ac
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed call_helper_with_offset_0x14)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x14 to call_two_param_helpers and returns.
 * summary:
 *   The function dereferences the 4-byte field at offset 0x14 of the object pointed to by
 *   param_1 and passes it as the sole argument to call_two_param_helpers. No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   call_two_param_helpers is unknown, so the specific subsystem cannot be determined from
 *   this code alone.
 * @end */
void osd_display_driver_enable_layers(OsdDisplayDriver *self, uint32_t mask)
{
  (void)mask;
  osd_layer_b_enable_default_alpha(self->disp_layer_drv);
  return;
}

/* @k10d osd_display_driver_get_layer_b_fb @ 0x1048f9be
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Reads a value from an unknown helper and sets its most significant bit before
 *   returning.
 * summary:
 *   Calls read_dat_40040328_masked to obtain a 32-bit value. Performs a bitwise OR with
 *   0x80000000 to force the sign bit (bit 31) to 1. Returns the modified value. The
 *   specific subsystem or register accessed by the callee is not identifiable from this
 *   function's code alone.
 * @end */
uint osd_display_driver_get_layer_b_fb(OsdDisplayDriver *self)
{
  uint raw_addr;

  (void)self;
  raw_addr = osd_layer_b_read_y_base();
  return raw_addr | 0x80000000/*SDRAM*/;
}

/* @k10d osd_display_driver_get_layer_a_fb @ 0x1048f9d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from an object offset and returns it with the top bit forced to 1.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x14 and passes it to
 *   read_masked_register_40040308. It then ORs the returned value with 0x80000000 to set
 *   the most significant bit before returning the result. The specific role of the data at
 *   offset 0x14 and the behavior of read_masked_register_40040308 are not provided, so the
 *   camera subsystem context is unknown.
 * @end */
uint osd_display_driver_get_layer_a_fb(OsdDisplayDriver *self)
{
  uint raw_addr;

  raw_addr = osd_layer_a_read_y_base(self->disp_layer_drv);
  return raw_addr | 0x80000000/*SDRAM*/;
}

/* @k10d osd_display_driver_get_layer_a_rect @ 0x1048f9f2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Initializes a 16-byte context structure on the stack using helper functions and a mode-
 *   dependent size pair, then copies it to the destination pointer.
 * summary:
 *   The function sets up a local 16-byte structure (apppuStack_40) by calling a series of
 *   initialization helpers (allocate_and_init_widget, alloc_and_zero_two_words_1045bc0e,
 *   alloc_and_zero_two_words_1045c3bc, store_two_words_to_memory,
 *   copy_eight_bytes_1045bf68). It reads a mode byte from param_2+0x34 to select a pair of
 *   size values (0x280/0x1e0, 0x500/0x2f8, or 0/0) and passes them to
 *   write_two_words_to_memory. After calling copy_and_dispatch_two_params and several
 *   finalization helpers (free_heap_if_flagged_1045c402,
 *   free_heap_block_if_flagged_1045bc54, destroy_text_widget), it copies the resulting
 *   16-byte structure from the stack to the memory location pointed to by param_1. The
 *   specific subsystem is not identifiable from the provided callees or code.
 * @end */
void osd_display_driver_get_layer_a_rect(void *out_rect, OsdDisplayDriver *self)
{
  uint8_t mode_sel;
  uint32_t out_width;
  uint32_t out_height;
  int off;
  int idx;
  uint32_t ***ctx_arr[9];
  uint32_t heap_pair_a[2];
  uint32_t heap_pair_b[2];

  ctx_arr[0] = (uint32_t ***)(ctx_arr + 5);
  gui_bounds_new_default((GuiBounds *)(void *)(uintptr_t)((uint32_t *)ctx_arr[0]));
  gui_point_new_default((GuiPoint *)(void *)heap_pair_a);
  gui_size_new_default((GuiSize *)(void *)heap_pair_b);
  gui_point_set((GuiPoint *)(void *)heap_pair_a, 0, 0);
  gui_bounds_set_origin((GuiBounds *)(void *)(uintptr_t)((uint32_t *)ctx_arr[0]), (const GuiPoint *)(const void *)heap_pair_a);

  mode_sel = self->tv_standard;
  if ((mode_sel == 0) || (mode_sel == 1)) {
    out_width  = 0x280;
    out_height = 0x1e0;
  }
  else if (mode_sel == 2) {
    out_width  = 0x500;
    out_height = 0x2f8;
  }
  else {
    out_width  = 0;
    out_height = 0;
  }

  gui_size_set((GuiSize *)(void *)heap_pair_b, out_width, out_height);
  gui_bounds_set_size((GuiBounds *)(void *)(uintptr_t)(ctx_arr[0]), (const GuiSize *)(const void *)heap_pair_b);

  off = 0x10;
  do {
    idx = off - 4;
    *(uint32_t *)((int)ctx_arr + off) = *(uint32_t *)((int)ctx_arr + off + 0x10);
    off = idx;
  } while (idx != 0);

  gui_size_delete((GuiSize *)(void *)heap_pair_b, 2);
  gui_point_delete((GuiPoint *)(void *)heap_pair_a, 2);
  gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(ctx_arr[0]), 2);

  off = 0x10;
  do {
    idx = off - 4;
    *(uint32_t *)(idx + (int)out_rect) = *(uint32_t *)((int)ctx_arr + off);
    off = idx;
  } while (idx != 0);
  return;
}

/* @k10d osd_display_driver_get_layer_b_rect @ 0x1048fad4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Constructs a 16-byte configuration structure on the stack based on a mode byte and
 *   copies it to the destination pointer.
 * summary:
 *   The function initializes a local 16-byte structure using several helper routines
 *   (allocate_and_init_widget, alloc_and_zero_two_words_1045bc0e,
 *   alloc_and_zero_two_words_1045c3bc). It reads a byte from param_2+0x34 to select
 *   specific parameters (0x280/0x1e0 or 0x500/0x2f8) which are passed to
 *   write_two_words_to_memory. Finally, it copies the resulting 16-byte block from the
 *   stack to the memory location pointed to by param_1.
 * @end */
void osd_display_driver_get_layer_b_rect(void *out_rect, OsdDisplayDriver *self)
{
  uint8_t mode_sel;
  uint32_t out_width;
  uint32_t out_height;
  int loop_next;
  int loop_idx;
  uint32_t ***cfg_local[9];
  uint32_t buf_a[2];
  uint32_t buf_b[2];

  cfg_local[0] = (uint32_t ***)&cfg_local[5];
  gui_bounds_new_default((GuiBounds *)(void *)(uintptr_t)((uint32_t *)cfg_local[0]));
  gui_point_new_default((GuiPoint *)(void *)buf_a);
  gui_size_new_default((GuiSize *)(void *)buf_b);
  gui_point_set((GuiPoint *)(void *)buf_a, 0, 0);
  gui_bounds_set_origin((GuiBounds *)(void *)(uintptr_t)((uint32_t *)cfg_local[0]), (const GuiPoint *)(const void *)buf_a);

  mode_sel = self->tv_standard;
  if ((mode_sel == 0) || (mode_sel == 1)) {
    out_width = 0x280;
    out_height = 0x1e0;
  }
  else if (mode_sel == 2) {
    out_width = 0x500;
    out_height = 0x2f8;
  }
  else {
    out_width = 0;
    out_height = 0;
  }

  gui_size_set((GuiSize *)(void *)buf_b, out_width, out_height);
  gui_bounds_set_size((GuiBounds *)(void *)(uintptr_t)(cfg_local[0]), (const GuiSize *)(const void *)buf_b);

  loop_idx = 0x10;
  do {
    loop_next = loop_idx + -4;
    *(uint32_t *)((int)cfg_local + loop_idx) = *(uint32_t *)((int)cfg_local + loop_idx + 0x10);
    loop_idx = loop_next;
  } while (loop_next != 0);

  gui_size_delete((GuiSize *)(void *)buf_b, 2);
  gui_point_delete((GuiPoint *)(void *)buf_a, 2);
  gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(cfg_local[0]), 2);

  loop_idx = 0x10;
  do {
    loop_next = loop_idx + -4;
    *(uint32_t *)(loop_next + (int)out_rect) = *(uint32_t *)((int)cfg_local + loop_idx);
    loop_idx = loop_next;
  } while (loop_next != 0);
  return;
}

/* @k10d osd_display_driver_poll_tv_out @ 0x1048fbb6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Transitions the Shake Reduction (SR) state machine based on settings and status flags.
 * summary:
 *   The function checks a state byte at offset 0x35 and updates it to 1 or 2 based on the
 *   result of read_display_controller_status_bits and setting_get. It calls various helper
 *   functions (FUN_10445xxx) that likely control the SR mechanism or related hardware, and
 *   refreshes the settings working copy. The prior analysis note identifies this as an SR
 *   state machine, which aligns with the state transitions and the use of settings
 *   (setting_get).
 * @end */
void osd_display_driver_poll_tv_out(OsdDisplayDriver *self)
{
  bool flag;
  int status;

  if (self->output_mode != 3) {
    flag = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(uintptr_t)self->settings_store));
    if (flag) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(uintptr_t)self->settings_store));
    }
    flag = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->tv_cable_det));
    if (flag) {
      if (self->lcd_active == 0) {
        self->lcd_active = 1;
        status = lcd_timing_read_output_status(self->disp_ctrl_drv);
        if (status == 0xc000) {
          osd_layer_disable_layers_ab(self->disp_layer_drv);
          lcd_timing_disable_output(self->disp_ctrl_drv);
        }
        if (self->display_on != 0) {
          lcd_timing_configure_mode_1(self->disp_ctrl_drv);
          self->tv_standard = 0;
          self->output_mode = 2;
          osd_layer_latch_output_mode_4000(self->disp_layer_drv);
          osd_layer_configure_progressive_640x480(self->disp_layer_drv);
          lcd_timing_enable_output(self->disp_ctrl_drv);
          osd_display_driver_init_lcd_panel(self);
          spi_reg_driver_reset_pin_high((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
        }
        gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->backlight_ctl);
      }
    }
    else {
      if (self->lcd_active != 0) {
        spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
        spi_reg_driver_panel_off((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
        spi_reg_driver_set_panel_power((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv, 0);
        check_kernel_call_success_10459fea(0x32);
      }
      self->lcd_active = 0;
      status = lcd_timing_read_output_status(self->disp_ctrl_drv);
      if (status == 0xc000) {
        osd_layer_disable_layers_ab(self->disp_layer_drv);
        lcd_timing_disable_output(self->disp_ctrl_drv);
      }
      status = setting_get((CameraSettingsStore *)(uintptr_t)((int)self->settings_store), 0xaa);
      if (status == 1) {
        lcd_timing_configure_pal(self->disp_ctrl_drv);
        osd_layer_latch_output_mode_8000(self->disp_layer_drv);
        self->output_mode = 1;
        self->tv_standard = 1;
      }
      else {
        lcd_timing_configure_lcd_ntsc(self->disp_ctrl_drv);
        osd_layer_latch_output_mode_8000(self->disp_layer_drv);
        self->output_mode = 1;
        self->tv_standard = 0;
      }
      if (self->tv_standard == 1) {
        osd_layer_configure_interlaced_640x480(self->disp_layer_drv);
      }
      else {
        osd_layer_configure_progressive_640x480(self->disp_layer_drv);
      }
      lcd_timing_enable_output(self->disp_ctrl_drv);
      gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->backlight_ctl);
    }
  }
  return;
}

/* @k10d osd_display_driver_configure_output @ 0x1048fd96
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_settings_mode_update)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Refreshes settings and routes to one of four update handlers based on object state and
 *   setting 0xaa.
 * summary:
 *   The function first checks a condition on the object at offset 0x18 and refreshes the
 *   settings working copy if true. It then evaluates a second condition on the object at
 *   offset 0x1c to set a flag at offset 0x36. Depending on the flag and the value of
 *   setting 0xaa (or a mode byte at offset 0x35), it calls one of four distinct handler
 *   functions (osd_display_driver_set_mode_lcd_alt, osd_display_driver_set_mode_lcd,
 *   osd_display_driver_set_mode_pal, or osd_display_driver_set_mode_ntsc). Finally, it calls
 *   osd_display_driver_enable_layers with a constant argument.
 * @end */
void osd_display_driver_configure_output(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb)
{
  bool flag;
  int tv_std;

  flag = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(uintptr_t)self->settings_store));
  if (flag) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(uintptr_t)self->settings_store));
  }
  flag = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)((void *)(uintptr_t)self->tv_cable_det));
  if (flag) {
    self->lcd_active = 1;
    if (self->output_mode == 3) {
      osd_display_driver_set_mode_lcd_alt(self, layer_b_fb, layer_a_fb);
    }
    else {
      osd_display_driver_set_mode_lcd(self, layer_b_fb, layer_a_fb);
    }
  }
  else {
    self->lcd_active = 0;
    tv_std = setting_get((CameraSettingsStore *)(uintptr_t)((int)self->settings_store), 0xaa);
    if (tv_std == 1) {
      osd_display_driver_set_mode_pal(self, layer_b_fb, layer_a_fb);
    }
    else {
      osd_display_driver_set_mode_ntsc(self, layer_b_fb, layer_a_fb);
    }
  }
  osd_display_driver_enable_layers(self, 0x7fff);
  return;
}

/* @k10d osd_display_driver_set_mode_lcd_alt @ 0x1048fe18
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling four helper functions and setting two byte fields at
 *   offsets 0x34 and 0x35.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls
 *   osd_display_driver_set_layer_b_fb and osd_display_driver_set_layer_a_fb with the
 *   object and additional parameters. It then dereferences pointers stored at offsets 0x10
 *   and 0x14 of the object and passes them to write_fixed_values_to_register_block and
 *   call_helper_with_0xc000_104453e6 respectively. Finally, it sets the byte at offset 0x35
 *   to 3 and the byte at offset 0x34 to 0. The specific subsystem is not identifiable from
 *   the pseudocode alone.
 * @end */
void osd_display_driver_set_mode_lcd_alt(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb)
{
  osd_display_driver_set_layer_b_fb(self, (int)layer_b_fb);
  osd_display_driver_set_layer_a_fb(self, layer_a_fb);
  lcd_timing_configure_mode_0(self->disp_ctrl_drv);
  osd_layer_latch_output_mode_c000(self->disp_layer_drv);
  self->output_mode = 3;
  self->tv_standard = 0;
  return;
}

/* @k10d osd_display_driver_set_mode_lcd @ 0x1048fe52
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling four setup functions and setting two byte fields.
 * summary:
 *   The function takes a pointer to an object and two additional parameters. It calls
 *   osd_display_driver_set_layer_b_fb and osd_display_driver_set_layer_a_fb with the
 *   object pointer, then calls write_fixed_register_values_10445f42 and
 *   call_helper_with_0x4000_104453da with values from offsets 0x10 and 0x14 of the object.
 *   Finally, it sets the byte at offset 0x35 to 2 and the byte at offset 0x34 to 0. The
 *   specific roles of the callees and the object structure are not determinable from the
 *   provided information.
 * @end */
void osd_display_driver_set_mode_lcd(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb)
{
  osd_display_driver_set_layer_b_fb(self, (int)layer_b_fb);
  osd_display_driver_set_layer_a_fb(self, layer_a_fb);
  lcd_timing_configure_mode_1(self->disp_ctrl_drv);
  osd_layer_latch_output_mode_4000(self->disp_layer_drv);
  self->output_mode = 2;
  self->tv_standard = 0;
  return;
}

/* @k10d osd_display_driver_set_mode_ntsc @ 0x1048fe8c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Initializes object fields and calls five setup routines to activate the Shake Reduction
 *   mode.
 * summary:
 *   The function takes an object pointer and calls call_single_helper_with_param_104436e2,
 *   osd_display_driver_set_layer_b_fb, osd_display_driver_set_layer_a_fb,
 *   write_fixed_register_values_10446024, and call_subroutine_with_0x8000, passing various
 *   fields from the object (at offsets 0xc, 0x10, 0x14) and the third parameter. It then
 *   sets byte flags at offsets 0x34 and 0x35 to 0 and 1 respectively. The prior analysis
 *   note suggests this is the SR (Shake Reduction) active path, which aligns with the
 *   initialization pattern.
 * @end */
void osd_display_driver_set_mode_ntsc(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb)
{
  spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
  osd_display_driver_set_layer_b_fb(self, (int)layer_b_fb);
  osd_display_driver_set_layer_a_fb(self, layer_a_fb);
  lcd_timing_configure_lcd_ntsc(self->disp_ctrl_drv);
  osd_layer_latch_output_mode_8000(self->disp_layer_drv);
  self->output_mode = 1;
  self->tv_standard = 0;
  return;
}

/* @k10d osd_display_driver_set_mode_pal @ 0x1048fed8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling five helpers on its fields and setting two byte flags
 *   to 1.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls
 *   call_single_helper_with_param_104436e2 on the value at offset 0xc,
 *   osd_display_driver_set_layer_b_fb on the object itself,
 *   osd_display_driver_set_layer_a_fb with the object and param_3,
 *   write_thirty_two_config_values on the value at offset 0x10, and
 *   call_subroutine_with_0x8000 on the value at offset 0x14. It then sets the bytes at
 *   offsets 0x34 and 0x35 to 1. The specific roles of the callees and the object are not
 *   determinable from the provided information.
 * @end */
void osd_display_driver_set_mode_pal(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb)
{
  spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)self->lcd_panel_drv);
  osd_display_driver_set_layer_b_fb(self, (int)layer_b_fb);
  osd_display_driver_set_layer_a_fb(self, layer_a_fb);
  lcd_timing_configure_pal(self->disp_ctrl_drv);
  osd_layer_latch_output_mode_8000(self->disp_layer_drv);
  self->output_mode = 1;
  self->tv_standard = 1;
  return;
}

/* @k10d osd_display_driver_draw_text_grid @ 0x1048ff24
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Calls osd_blitter_parse_stream, passing param_3 and param_4 multiplied by 0x18 and
 *   0x30 respectively.
 * summary:
 *   This function is a thin wrapper that forwards its arguments to
 *   osd_blitter_parse_stream. It scales the third argument by 0x18 (24) and the fourth
 *   argument by 0x30 (48) before passing them, while passing the remaining arguments
 *   unchanged. It appends the constant 1 as the eleventh argument and zeros for the twelfth
 *   and thirteenth arguments. The specific role of the callee is unknown, so the mechanical
 *   behavior of scaling and forwarding is the only observable operation.
 * @end */
void osd_display_driver_draw_text_grid(uint32_t blitter, void *text_ptr,
                                       short col, short row, uint32_t fb_addr,
                                       uint16_t fg_color, uint16_t bg_color,
                                       uint16_t surf_w, uint16_t surf_h,
                                       uint8_t flags)
{
  osd_blitter_parse_stream(blitter, text_ptr, col * 0x18, row * 0x30, fb_addr,
                           fg_color, bg_color, surf_w, surf_h, flags, 1, 0, 0);
  return;
}

/* @k10d osd_display_driver_set_layer_a_alpha_key @ 0x1048ff78
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value and a 32-bit value derived from a lookup table to an object via
 *   helper functions.
 * summary:
 *   The function reads a pointer from offset 0x14 of param_1. It calls an unknown function
 *   at 0x10445b00 with this pointer, then calls store_param2_to_dat_400403d4 with the
 *   pointer and a 16-bit value constructed from param_2 and the low byte of the previous
 *   call's return value. It then constructs a 32-bit value: if param_3 is 0, it is 0;
 *   otherwise, it is a 24-bit value read from the table at DAT_105984dc indexed by (param_4
 *   & 0xffff) * 3, with the top bit set. Finally, it calls an unknown function at
 *   0x1044573c with the pointer and this 32-bit value.
 * @end */
void osd_display_driver_set_layer_a_alpha_key(OsdDisplayDriver *self, uint alpha_val,
                                              int enable_key, uint color_idx)
{
  int pal_off;
  uint reg_val;

  reg_val = osd_layer_read_global_alpha(self->disp_layer_drv);
  osd_layer_write_global_alpha(self->disp_layer_drv, (reg_val & 0xff) | ((alpha_val & 0xff) << 8));
  if (enable_key == 0) {
    reg_val = 0;
  }
  else {
    pal_off = (color_idx & 0xffff) * 3;
    reg_val = CONCAT21(CONCAT11((DAT_105984dc/*ROM*/)[pal_off], DAT_105984de[pal_off]), DAT_105984dd[pal_off])
              | 0x80000000/*SDRAM*/;
  }
  osd_layer_b_write_bg_color(self->disp_layer_drv, reg_val);
  return;
}

/* @k10d osd_display_driver_set_layer_b_alpha_key @ 0x1048ffee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * @end */
void osd_display_driver_set_layer_b_alpha_key(OsdDisplayDriver *self, ushort alpha_val,
                                              int enable_key, uint color_idx)
{
  int pal_off;
  ushort cur_alpha;
  uint reg_val;

  cur_alpha = osd_layer_read_global_alpha(self->disp_layer_drv);
  osd_layer_write_global_alpha(self->disp_layer_drv, (cur_alpha & 0xff00) | alpha_val);
  if (enable_key == 0) {
    reg_val = 0;
  }
  else {
    pal_off = (color_idx & 0xffff) * 3;
    reg_val = CONCAT21(CONCAT11((DAT_105984dc/*ROM*/)[pal_off], DAT_105984de[pal_off]), DAT_105984dd[pal_off])
              | 0x80000000/*SDRAM*/;
  }
  osd_layer_a_write_bg_color(self->disp_layer_drv, reg_val);
  return;
}
