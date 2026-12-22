/* ---------------------------------------------------------------------------
 * ura2_menu_screen.c — Ura2MenuScreen (vtable 0x105b34ec, 16 methods, Unit 184)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "key_check_screen.h"
#include "service_ctrl.h"
#include "svc_screen_base.h"
#include "release_aging_screen.h"
#include "af_pint_disp_screen.h"
#include "lens_com_check_screen.h"
#include "ura1_menu_screen.h"
#include "ura3_menu_screen.h"
#include "ura2_menu_screen.h"

/* @k10d ura2_menu_new @ 0x10488912
 * name: verified (structural evidence: heap_alloc(0x50) when NULL; stores vtable 0x105b34ec; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b34ec (vtable 0x105b34ec, 0x50 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x50) when NULL; stores vtable 0x105b34ec; returns param_1
 * @end */
Ura2MenuScreen *ura2_menu_new(Ura2MenuScreen *self)
{
  if ((self != (Ura2MenuScreen *)0x0) ||
      (self = (Ura2MenuScreen *)heap_alloc((void *)sizeof(Ura2MenuScreen)),
       self != (Ura2MenuScreen *)0x0)) {
    svc_screen_base_new(&self->base);
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b34ec/*ROM*/;
    self->ok_pressed = 0;
    self->lr_pressed = 0;
    self->field_4e = 0;
    self->dirty_flag = 0;
    self->base.menu_cursor = 2;
  }
  return self;
}

/* @k10d ura2_menu_delete @ 0x10488960
 * name: verified (structural evidence: stores vtable 0x105b34ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b34ec (vtable 0x105b34ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b34ec to *this; heap_free(this) under (param_2 & 1)
 * @end */
void ura2_menu_delete(Ura2MenuScreen *self, uint flags)
{
  if (self != (Ura2MenuScreen *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b34ec/*ROM*/;
    svc_screen_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d ura2_menu_get_instance @ 0x10488998
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
Ura2MenuScreen *ura2_menu_get_instance(void)
{
  if (_DAT_80048bbc == 0) {
    _DAT_80048bbc = 1;
    ura2_menu_new((Ura2MenuScreen *)0x80048b6c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010360/*SDRAM*/);
  }
  return (Ura2MenuScreen *)0x80048b6c/*SDRAM*/;
}

/* @k10d ura2_menu_on_event @ 0x104889ca
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed handle_menu_key_event)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Handles key input for page navigation by checking a sequence of conditions and updating
 *   the page index at offset 0x44.
 * summary:
 *   The function acts as a key handler for a UI page or menu. It first checks param_2,
 *   returning early if it is not 2. It then attempts a series of checks via callees
 *   svc_screen_key_repeat_14 through svc_screen_key_repeat_11. If these fail, it
 *   invokes a virtual method (slot 3) on the object pointed to by param_3 with arguments
 *   0x15 and 0x17, likely representing specific key codes. Based on the result and the
 *   current value at param_1+0x44, it either increments, decrements, or resets this value,
 *   or calls helper functions like ura2_menu_set_ok_flag and ura2_menu_is_toggle_row to manage
 *   state transitions.
 * @end */
Ura2MenuScreen *ura2_menu_on_event(Ura2MenuScreen *self, int event_type, int *key_rec, uint32_t extra)
{
  int hit;
  int row;

  if (event_type != 2) {
    if (event_type != 1) {
      return self;
    }
    return (Ura2MenuScreen *)0x0;
  }
  row = (int)self->base.menu_cursor;
  hit = svc_screen_key_repeat_14(&self->base, key_rec);
  if (hit == 0) {
    hit = svc_screen_key_repeat_13(&self->base, key_rec);
    if (hit == 0) {
      hit = svc_screen_key_repeat_12(&self->base, key_rec);
      if ((hit == 0) && (hit = svc_screen_key_repeat_11(&self->base, key_rec), hit == 0)) {
        hit = (((vtbl_entry *)(*key_rec))[4].fn)
                    ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x15);
        if (hit == 0) {
          hit = (((vtbl_entry *)(*key_rec))[4].fn)
                      ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x17);
          if (hit == 0) {
            return self;
          }
          return (Ura2MenuScreen *)0x0;
        }
        if (row == 2) {
          return (Ura2MenuScreen *)(uintptr_t)key_check_screen_get_instance();
        }
        ura2_menu_set_ok_flag(self);
      }
      else {
        if (!ura2_menu_is_toggle_row(self, row)) {
          return self;
        }
        ura2_menu_set_lr_flag(self);
      }
    }
    else {
      if (6 < row) {
        Ura3MenuScreen *next = ura3_menu_get_instance();
        next->base.menu_cursor = 2;
        return (Ura2MenuScreen *)(void *)next;
      }
      self->base.menu_cursor = (uint32_t)(row + 1);
    }
  }
  else {
    if (row < 3) {
      Ura1MenuScreen *prev = ura1_menu_get_instance();
      prev->base.menu_cursor = 7;
      return (Ura2MenuScreen *)(void *)prev;
    }
    self->base.menu_cursor = (uint32_t)(row - 1);
  }
  return ura2_menu_render(self, (uint32_t)event_type, (uint32_t)(uintptr_t)key_rec, (void *)(uintptr_t)extra);
}

/* @k10d ura2_menu_on_enter @ 0x10488ac6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls six helper functions sequentially on the object pointer and returns it.
 * summary:
 *   The function takes a single object pointer (param_1) and passes it to five distinct
 *   callee functions in a fixed order: ura2_menu_set_dirty (with a second argument of
 *   0), svc_screen_reset_repeat, svc_screen_enable_display, ura2_menu_clear_ok_flag,
 *   ura2_menu_clear_lr_flag, and ura2_menu_render. It then returns the
 *   original pointer. This pattern is typical of an initialization or setup routine for a
 *   class instance, where each helper configures a specific subsystem or field of the
 *   object. The function is identified as virtual method slot 3 of class cls_105b34ec.
 * @end */
Ura2MenuScreen *ura2_menu_on_enter(Ura2MenuScreen *self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
  ura2_menu_set_dirty(self, 0);
  svc_screen_reset_repeat(&self->base);
  svc_screen_enable_display(&self->base);
  ura2_menu_clear_ok_flag(self);
  ura2_menu_clear_lr_flag(self);
  ura2_menu_render(self, arg2, arg3, (void *)(uintptr_t)arg4);
  return self;
}

/* @k10d ura2_menu_on_exit @ 0x10488af8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes four helper functions sequentially with the object pointer as the sole
 *   argument.
 * summary:
 *   This function takes a single pointer parameter and passes it to four distinct callees:
 *   ura2_menu_clear_ok_flag, ura2_menu_clear_lr_flag,
 *   svc_screen_clear_osd, and svc_screen_disable_display. It acts
 *   as a composite operation or state transition handler for the object, likely performing
 *   a sequence of related updates or initializations. As virtual slot 4 of cls_105b34ec, it
 *   represents a specific behavior of this class, but the specific subsystem role is not
 *   determinable from the pseudocode alone.
 * @end */
void ura2_menu_on_exit(Ura2MenuScreen *self)
{
  ura2_menu_clear_ok_flag(self);
  ura2_menu_clear_lr_flag(self);
  svc_screen_clear_osd(&self->base);
  svc_screen_disable_display(&self->base);
}

/* @k10d ura2_menu_render @ 0x10488b1e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_mode_code_action)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches an action based on a mode code read from param_1[0x11] and updates state via
 *   helper calls.
 * summary:
 *   The function reads a mode code from param_1[0x11] and branches on values 3 through 7.
 *   For each branch, it calls svc_screen_clear_osd and then specific helpers
 *   like release_aging_screen_get_instance, lens_com_check_screen_get_instance, or af_pint_disp_screen_get_instance.
 *   It also calls svc_screen_draw_text repeatedly with various parameters, likely
 *   to update display or state registers. The function concludes by calling
 *   ura2_menu_clear_ok_flag and ura2_menu_clear_lr_flag and returning
 *   a pointer stored in puStack_68.
 * @end */
Ura2MenuScreen *ura2_menu_render(Ura2MenuScreen *self, uint32_t arg2, uint32_t arg3, void *arg4)

{
  uint32_t *self_words = (uint32_t *)self;
  uint16_t fg_col;
  uint row_idx;
  int tmp_ptr;
  char ok_flag;
  char lr_flag;
  void *drv_str;
  bool enabled;
  void *label_ptr;
  uint row_sel;
  uint8_t *draw_u32;
  uint16_t *puVar10_h;
  /* stock frame offsets 0x90..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t draw_buf[3];
    uint8_t pad_0_[24];
    int cursor_row;
    uint32_t* ret_screen;
    uint8_t pad_1_[8];
    uint8_t path_buf[83];
    uint8_t drive_obj;
  } frame_;
  draw_u32 = (uint8_t *)frame_.draw_buf;
  puVar10_h = (uint16_t *)frame_.draw_buf;
  row_idx = self_words[0x11];
  ok_flag = ura2_menu_get_lr_flag(self);
  lr_flag = ura2_menu_get_ok_flag(self);
  camera_model_info_new((int)&frame_.drive_obj);
  frame_.ret_screen = self_words;
  if (lr_flag == '\0') {
    if ((ok_flag != '\0') && (row_idx == 3)) {
      *(bool *)((int)self_words + 0x4e) = *(char *)((int)self_words + 0x4e) == '\0';
    }
  }
  else {
    if (row_idx == 3) {
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
      tmp_ptr = (int)(uintptr_t)release_aging_screen_get_instance();
      *(uint *)(tmp_ptr + 0x6c) = (uint)(*(char *)((int)self_words + 0x4e) != '\0');
      frame_.ret_screen = (uint32_t *)release_aging_screen_get_instance();
    }
    else if (row_idx == 4) {
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
       frame_.ret_screen = (uint32_t *)lens_com_check_screen_get_instance();
    }
    else {
      if (row_idx != 5) {
        if (row_idx == 6) {
          svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
          drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
          format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b3514/*ROM*/,drv_str,arg4);
          tmp_ptr = svc_dsp_adj_dat_save_to_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
          if (tmp_ptr == 0) {
            label_ptr = &DAT_105b3530/*ROM*/;
          }
          else {
            label_ptr = &DAT_105b3524/*ROM*/;
          }
        }
        else {
          if (row_idx != 7) goto LAB_10488ce2;
          svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
          drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
          format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b353c/*ROM*/,drv_str,arg4);
          enabled = svc_dsp_adj_dat_load_from_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
          if (enabled) {
            label_ptr = &DAT_105b354c/*ROM*/;
          }
          else {
            label_ptr = &DAT_105b3558/*ROM*/;
          }
        }
        puVar10_h[1] = 0xb;
        puVar10_h[3] = 0xff;
        draw_u32[0xb] = 0;
        svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,label_ptr,puVar10_h[1],
                     puVar10_h[3],draw_u32[0xb]);
        check_kernel_call_success_10459fea(0x3e8);
        goto LAB_10488ce2;
      }
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
      tmp_ptr = (int)(uintptr_t)af_pint_disp_screen_get_instance();
      *(uint32_t *)(tmp_ptr + 0x6c) = 0;
      frame_.ret_screen = (uint32_t *)af_pint_disp_screen_get_instance();
    }
    ura2_menu_set_dirty(self,1);
  }
LAB_10488ce2:
  ok_flag = ura2_menu_get_dirty(self);
  if (ok_flag == '\0') {
    row_sel = 2;
    frame_.cursor_row = 1;
    do {
      puVar10_h[1] = 7;
      puVar10_h[3] = 0xff;
      draw_u32[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_sel & 0xffff,0,&DAT_105b3564/*ROM*/,puVar10_h[1],
                   puVar10_h[3],draw_u32[0xb]);
      puVar10_h[1] = 7;
      puVar10_h[3] = 0xff;
      draw_u32[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_sel + 1 & 0xffff,0,&DAT_105b3564/*ROM*/,puVar10_h[1],
                   puVar10_h[3],draw_u32[0xb]);
      puVar10_h[1] = 7;
      puVar10_h[3] = 0xff;
      draw_u32[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_sel + 2 & 0xffff,0,&DAT_105b3564/*ROM*/,puVar10_h[1],
                   puVar10_h[3],draw_u32[0xb]);
      row_sel = row_sel + 3;
      frame_.cursor_row = frame_.cursor_row + -1;
    } while (-1 < frame_.cursor_row);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_idx & 0xffff,0,&DAT_105b3568/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    draw_u32[0xb] = 0xd;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),1,7,&DAT_105b356c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    tmp_ptr = row_idx * 2;
    fg_col = *(uint16_t *)(DAT_105b2df0/*ROM*/ + tmp_ptr);
    puVar10_h[1] = 7;
    puVar10_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),2,2,&DAT_105b357c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    if (*(char *)((int)self_words + 0x4e) == '\0') {
      label_ptr = &DAT_105b35ac/*ROM*/;
    }
    else {
      label_ptr = &DAT_105b3594/*ROM*/;
    }
    fg_col = *(uint16_t *)(DAT_105b2e04/*ROM*/ + tmp_ptr);
    puVar10_h[1] = 7;
    puVar10_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),3,2,label_ptr,puVar10_h[1],puVar10_h[3],
                 draw_u32[0xb]);
    fg_col = *(uint16_t *)(DAT_105b2e18/*ROM*/ + tmp_ptr);
    puVar10_h[1] = 7;
    puVar10_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,2,&DAT_105b35c4/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    fg_col = *(uint16_t *)(DAT_105b2e2c/*ROM*/ + tmp_ptr);
    puVar10_h[1] = 7;
    puVar10_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),5,2,&DAT_105b35dc/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    fg_col = *(uint16_t *)(DAT_105b2e40/*ROM*/ + tmp_ptr);
    puVar10_h[1] = 7;
    puVar10_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),6,2,&DAT_105b35f4/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    fg_col = *(uint16_t *)(DAT_105b2e54/*ROM*/ + tmp_ptr);
    puVar10_h[1] = 7;
    puVar10_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),7,2,&DAT_105b360c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 1;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,2,&DAT_105b3624/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,8,&DAT_105b362c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 1;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,0x12,&DAT_105b3634/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,0x16,&DAT_105b363c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],draw_u32[0xb]);
  }
  ura2_menu_clear_ok_flag(self);
  ura2_menu_clear_lr_flag(self);
  camera_model_info_delete(&frame_.drive_obj,2);
  return (Ura2MenuScreen *)(void *)frame_.ret_screen;
}

/* @k10d ura2_menu_set_ok_flag @ 0x10488f54
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_object_flag_at_0x4c)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets the byte at offset 0x4c of the object pointed to by param_1 to 1.
 * summary:
 *   The function writes the value 1 to the memory location at param_1 + 0x4c. It is called
 *   as virtual method slot 2 of class cls_105b34ec. No other side effects or callees are
 *   present.
 * @end */
void ura2_menu_set_ok_flag(Ura2MenuScreen *self)
{
  self->ok_pressed = 1;
}

/* @k10d ura2_menu_get_ok_flag @ 0x10488f5c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_byte_at_offset_0x4c)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the byte located at offset 0x4c from the pointer passed in param_1.
 * summary:
 *   The function performs a single byte load from memory at address param_1 + 0x4c and
 *   returns it. It has no callees and no side effects. The specific meaning of the data at
 *   this offset is not determinable from the pseudocode alone.
 * @end */
uint8_t ura2_menu_get_ok_flag(Ura2MenuScreen *self)
{
  return self->ok_pressed;
}

/* @k10d ura2_menu_clear_ok_flag @ 0x10488f62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura2_menu_clear_ok_flag(Ura2MenuScreen *self)
{
  self->ok_pressed = 0;
}

/* @k10d ura2_menu_is_toggle_row @ 0x10488f6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
bool ura2_menu_is_toggle_row(Ura2MenuScreen *self, int row)
{
  (void)self;
  return row == 3;
}

/* @k10d ura2_menu_set_lr_flag @ 0x10488f74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura2_menu_set_lr_flag(Ura2MenuScreen *self)
{
  self->lr_pressed = 1;
}

/* @k10d ura2_menu_get_lr_flag @ 0x10488f7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint8_t ura2_menu_get_lr_flag(Ura2MenuScreen *self)
{
  return self->lr_pressed;
}

/* @k10d ura2_menu_clear_lr_flag @ 0x10488f82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura2_menu_clear_lr_flag(Ura2MenuScreen *self)
{
  self->lr_pressed = 0;
}

/* @k10d ura2_menu_set_dirty @ 0x10488f8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura2_menu_set_dirty(Ura2MenuScreen *self, uint8_t value)
{
  self->dirty_flag = value;
}

/* @k10d ura2_menu_get_dirty @ 0x10488f90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint8_t ura2_menu_get_dirty(Ura2MenuScreen *self)
{
  return self->dirty_flag;
}
