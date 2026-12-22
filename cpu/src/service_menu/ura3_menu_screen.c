/* ---------------------------------------------------------------------------
 * ura3_menu_screen.c — Ura3MenuScreen (vtable 0x105b3658, 10 methods, Unit 184)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "camera_model_info.h"
#include "service_ctrl.h"
#include "svc_screen_base.h"
#include "body_eeprom_editor.h"
#include "ura2_menu_screen.h"
#include "ura3_menu_screen.h"

/* @k10d ura3_menu_new @ 0x10488f96
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105b3658; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3658 (vtable 0x105b3658, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105b3658; returns param_1
 * @end */
Ura3MenuScreen *ura3_menu_new(Ura3MenuScreen *self)
{
  if ((self != (Ura3MenuScreen *)0x0) ||
      (self = (Ura3MenuScreen *)heap_alloc((void *)sizeof(Ura3MenuScreen)),
       self != (Ura3MenuScreen *)0x0)) {
    svc_screen_base_new(&self->base);
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3658/*ROM*/;
    self->state_4c = 0;
    self->ok_pressed = 0;
    self->base.menu_cursor = 2;
  }
  return self;
}

/* @k10d ura3_menu_delete @ 0x10488fdc
 * name: verified (structural evidence: stores vtable 0x105b3658 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3658 (vtable 0x105b3658): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3658 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void ura3_menu_delete(Ura3MenuScreen *self, uint flags)
{
  if (self != (Ura3MenuScreen *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3658/*ROM*/;
    svc_screen_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d ura3_menu_get_instance @ 0x10489014
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_or_init_singleton_object)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a global object at 0x80048bc0, initializing it on first call.
 * summary:
 *   Checks the flag at 0x80048c14; if zero, sets it to 1, calls ura3_menu_new to
 *   construct the object at 0x80048bc0, and calls prepend_to_singly_linked_list with
 *   0x80010374. Returns the object pointer 0x80048bc0. Acts as a lazy-initialization
 *   accessor for a singleton.
 * @end */
Ura3MenuScreen *ura3_menu_get_instance(void)
{
  if (_DAT_80048c14 == 0) {
    _DAT_80048c14 = 1;
    ura3_menu_new((Ura3MenuScreen *)0x80048bc0/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010374/*SDRAM*/);
  }
  return (Ura3MenuScreen *)0x80048bc0/*SDRAM*/;
}

/* @k10d ura3_menu_on_event @ 0x10489046
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Modifies a state counter in the object based on the results of helper calls and
 *   dispatches to virtual methods or other functions.
 * summary:
 *   The function checks param_2 and returns early if it is not 2. It reads a value from
 *   offset 0x11 of param_1 and calls svc_screen_key_repeat_14 and
 *   svc_screen_key_repeat_13. Depending on their return values and the state counter,
 *   it either calls virtual methods on param_3, increments/decrements the state counter, or
 *   calls other helper functions like get_or_init_ram_object_10489d88,
 *   ura3_menu_set_ok_flag, get_or_create_singleton_1051f11c, or
 *   ura2_menu_get_instance. Finally, it calls ura3_menu_render with param_1.
 * @end */
Ura3MenuScreen *ura3_menu_on_event(Ura3MenuScreen *self, int event_type, int *key_rec, uint32_t extra)
{
  int hit;
  int row;

  if (event_type != 2) {
    if (event_type != 1) {
      return self;
    }
    return (Ura3MenuScreen *)0x0;
  }
  row = (int)self->base.menu_cursor;
  hit = svc_screen_key_repeat_14(&self->base, key_rec);
  if (hit == 0) {
    hit = svc_screen_key_repeat_13(&self->base, key_rec);
    if (hit == 0) {
      hit = (((vtbl_entry *)(*key_rec))[4].fn)
                  ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x15);
      if (hit == 0) {
        hit = (((vtbl_entry *)(*key_rec))[4].fn)
                    ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x17);
        if (hit == 0) {
          return self;
        }
        return (Ura3MenuScreen *)0x0;
      }
      if (row == 4) {
        return (Ura3MenuScreen *)(uintptr_t)body_eeprom_editor_get_instance();
      }
      ura3_menu_set_ok_flag(self);
    }
    else {
      if (5 < row) {
        int next = get_or_create_singleton_1051f11c();
        *(uint32_t *)(next + 0x44) = 2;
        return (Ura3MenuScreen *)(uintptr_t)next;
      }
      self->base.menu_cursor = (uint32_t)(row + 1);
    }
  }
  else {
    if (row < 3) {
      Ura2MenuScreen *prev = ura2_menu_get_instance();
      prev->base.menu_cursor = 7;
      return (Ura3MenuScreen *)(void *)prev;
    }
    self->base.menu_cursor = (uint32_t)(row - 1);
  }
  return ura3_menu_render(self, (uint32_t)event_type, (uint32_t)(uintptr_t)key_rec, (void *)(uintptr_t)extra);
}

/* @k10d ura3_menu_on_enter @ 0x10489112
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on the object pointer and returns the pointer.
 * summary:
 *   The function takes an object pointer (param_1) and sequentially calls four other
 *   functions (svc_screen_reset_repeat, svc_screen_enable_display,
 *   ura3_menu_clear_ok_flag, ura3_menu_render) passing the same pointer to
 *   each. It then returns the original pointer. This pattern is typical of an
 *   initialization or setup routine for an object, where each helper configures a different
 *   aspect of the object's state. The function is virtual slot 3 of class cls_105b3658.
 * @end */
Ura3MenuScreen *ura3_menu_on_enter(Ura3MenuScreen *self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
  svc_screen_reset_repeat(&self->base);
  svc_screen_enable_display(&self->base);
  ura3_menu_clear_ok_flag(self);
  ura3_menu_render(self, arg2, arg3, (void *)(uintptr_t)arg4);
  return self;
}

/* @k10d ura3_menu_on_exit @ 0x1048913a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with the same object pointer as argument.
 * summary:
 *   This function is a virtual method (slot 4) of cls_105b3658. It simply forwards its
 *   single parameter to svc_screen_clear_osd and then
 *   svc_screen_disable_display. No other operations, memory accesses, or state
 *   changes are visible in the pseudocode. The specific roles of the two callees are
 *   unknown, so the overall behavior is described mechanically as a sequence of two calls.
 * @end */
void ura3_menu_on_exit(Ura3MenuScreen *self)
{
  svc_screen_clear_osd(&self->base);
  svc_screen_disable_display(&self->base);
}

/* @k10d ura3_menu_render @ 0x10489158
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_mode_handler_and_set_params)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to a mode-specific handler based on an object field, then issues a series of
 *   parameter-setting calls with varying indices and values.
 * summary:
 *   The function reads a mode identifier from the object (param_1[0x11]) and, if a
 *   condition is met, dispatches to one of four handlers (write_card_data_in_chunks,
 *   verify_card_data_integrity, read_card_data_in_chunks, write_data_to_cf_card) based on
 *   the mode value (2, 3, 5, or 6). It then issues a series of calls to
 *   svc_screen_draw_text with specific indices (1-8) and parameter values, using
 *   data from tables at 0x105b2df0 and 0x105b36d8. Finally, it calls
 *   ura3_menu_clear_ok_flag and heap_free_if_flagged to finalize the state.
 * @end */
Ura3MenuScreen *ura3_menu_render(Ura3MenuScreen *self, uint32_t arg2, uint32_t arg3, void *arg4)

{
  int *self_words = (int *)self;
  uint16_t fg_col;
  uint cursor_row;
  char ok_flag;
  void *drv_str;
  int io_res;
  uint8_t *draw_u32;
  uint16_t *puVar6_h;
  /* stock frame offsets 0x8c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t draw_buf[3];
    uint8_t pad_0_[36];
    uint8_t path_buf[83];
    uint8_t drive_obj;
  } frame_;
  draw_u32 = (uint8_t *)frame_.draw_buf;
  puVar6_h = (uint16_t *)frame_.draw_buf;
  cursor_row = self_words[0x11];
  ok_flag = ura3_menu_get_ok_flag(self);
  camera_model_info_new((int)&frame_.drive_obj);
  if (ok_flag != '\0') {
    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
    if (cursor_row == 2) {
      eeprom_svc_save_body_csv((ServiceCtrl *)(uintptr_t)(*self_words),&DAT_105b3680/*ROM*/);
      drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
      format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b3690/*ROM*/,drv_str,arg4);
      io_res = eeprom_svc_load_verify_body_csv((ServiceCtrl *)(uintptr_t)(*self_words),(int)frame_.path_buf,1);
    }
    else if (cursor_row == 3) {
      drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
      format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b36a0/*ROM*/,drv_str,arg4);
      io_res = eeprom_svc_save_body_csv((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
    }
    else if (cursor_row == 5) {
      drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
      format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b36b0/*ROM*/,drv_str,arg4);
      io_res = rom_dump_companion_to_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
    }
    else {
      if (cursor_row != 6) goto LAB_104892a0;
      drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
      format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b36c4/*ROM*/,drv_str,arg4);
      io_res = rom_dump_main_flash_to_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
    }
    if (io_res == 0) {
      check_kernel_call_success_10459fea(0x1f4);
    }
  }
LAB_104892a0:
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),2,0,&DAT_105b36d8/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),3,0,&DAT_105b36d8/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,0,&DAT_105b36d8/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),5,0,&DAT_105b36d8/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),6,0,&DAT_105b36d8/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),cursor_row & 0xffff,0,&DAT_105b36dc/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0xd;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),1,7,&DAT_105b36e0/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  io_res = cursor_row * 2;
  fg_col = *(uint16_t *)(DAT_105b2df0/*ROM*/ + io_res);
  puVar6_h[1] = 7;
  puVar6_h[3] = fg_col;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),2,2,&DAT_105b36f0/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  fg_col = *(uint16_t *)(DAT_105b2e04/*ROM*/ + io_res);
  puVar6_h[1] = 7;
  puVar6_h[3] = fg_col;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),3,2,&DAT_105b3708/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  fg_col = *(uint16_t *)(DAT_105b2e18/*ROM*/ + io_res);
  puVar6_h[1] = 7;
  puVar6_h[3] = fg_col;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,2,&DAT_105b3720/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  fg_col = *(uint16_t *)(DAT_105b2e2c/*ROM*/ + io_res);
  puVar6_h[1] = 7;
  puVar6_h[3] = fg_col;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),5,2,&DAT_105b3738/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  fg_col = *(uint16_t *)(DAT_105b2e40/*ROM*/ + io_res);
  puVar6_h[1] = 7;
  puVar6_h[3] = fg_col;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),6,2,&DAT_105b3750/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 1;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,2,&DAT_105b3768/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,8,&DAT_105b3770/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 1;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,0x12,&DAT_105b3778/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  puVar6_h[1] = 7;
  puVar6_h[3] = 0xff;
  draw_u32[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,0x16,&DAT_105b3780/*ROM*/,puVar6_h[1],
               puVar6_h[3],draw_u32[0xb]);
  ura3_menu_clear_ok_flag(self);
  camera_model_info_delete(&frame_.drive_obj,2);
  return self;
}

/* @k10d ura3_menu_set_ok_flag @ 0x104894e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura3_menu_set_ok_flag(Ura3MenuScreen *self)
{
  self->ok_pressed = 1;
}

/* @k10d ura3_menu_get_ok_flag @ 0x104894f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint8_t ura3_menu_get_ok_flag(Ura3MenuScreen *self)
{
  return self->ok_pressed;
}

/* @k10d ura3_menu_clear_ok_flag @ 0x104894f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura3_menu_clear_ok_flag(Ura3MenuScreen *self)
{
  self->ok_pressed = 0;
}
