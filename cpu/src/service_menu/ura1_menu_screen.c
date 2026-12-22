/* ---------------------------------------------------------------------------
 * ura1_menu_screen.c — Ura1MenuScreen (vtable 0x105b3370, 17 methods, Unit 184)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "service_ctrl.h"
#include "svc_screen_base.h"
#include "ura2_menu_screen.h"
#include "ura1_menu_screen.h"

/* @k10d ura1_menu_new @ 0x1048823a
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105b3370; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3370 (vtable 0x105b3370, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105b3370; returns param_1
 * @end */
Ura1MenuScreen *ura1_menu_new(Ura1MenuScreen *self)
{
  if ((self != (Ura1MenuScreen *)0x0) ||
      (self = (Ura1MenuScreen *)heap_alloc((void *)sizeof(Ura1MenuScreen)),
       self != (Ura1MenuScreen *)0x0)) {
    svc_screen_base_new(&self->base);
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3370/*ROM*/;
    self->ok_pressed = 0;
    self->lr_pressed = 0;
    self->debug_mode = 0;
    self->cfdoor_open = 0;
    self->cf_vndr = 0;
    self->script_en = 0;
    self->dirty_flag = 0;
    self->locked_flag = 0;
    self->base.menu_cursor = 2;
  }
  return self;
}

/* @k10d ura1_menu_delete @ 0x10488298
 * name: verified (structural evidence: stores vtable 0x105b3370 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3370 (vtable 0x105b3370): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3370 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void ura1_menu_delete(Ura1MenuScreen *self, uint flags)
{
  if (self != (Ura1MenuScreen *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3370/*ROM*/;
    svc_screen_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d ura1_menu_get_instance @ 0x104882d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
Ura1MenuScreen *ura1_menu_get_instance(void)
{
  if (_DAT_80048b68 == 0) {
    _DAT_80048b68 = 1;
    ura1_menu_new((Ura1MenuScreen *)0x80048b14/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001034c/*SDRAM*/);
  }
  return (Ura1MenuScreen *)0x80048b14/*SDRAM*/;
}

/* @k10d ura1_menu_on_event @ 0x10488302
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
Ura1MenuScreen *ura1_menu_on_event(Ura1MenuScreen *self, int event_type, int *key_rec)
{
  int hit;
  int row;

  if (event_type == 2) {
    if (self->locked_flag == '\0') {
      row = (int)self->base.menu_cursor;
      hit = svc_screen_key_repeat_14(&self->base, key_rec);
      if (hit == 0) {
        hit = svc_screen_key_repeat_13(&self->base, key_rec);
        if (hit == 0) {
          hit = svc_screen_key_repeat_12(&self->base, key_rec);
          if ((hit == 0) && (hit = svc_screen_key_repeat_11(&self->base, key_rec), hit == 0)) {
            hit = (((vtbl_entry *)(*key_rec))[4].fn)
                        ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x15);
            if (hit != 0) {
              ura1_menu_set_ok_flag(self);
              return ura1_menu_render(self);
            }
            hit = (((vtbl_entry *)(*key_rec))[4].fn)
                        ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x17);
            if (hit == 0) {
              return self;
            }
            return (Ura1MenuScreen *)0x0;
          }
          if (ura1_menu_is_toggle_row(self, row) == 0) {
            return self;
          }
          ura1_menu_set_lr_flag(self);
        }
        else {
          if (6 < row) {
            Ura2MenuScreen *next = ura2_menu_get_instance();
            next->base.menu_cursor = 2;
            return (Ura1MenuScreen *)(void *)next;
          }
          self->base.menu_cursor = (uint32_t)(row + 1);
        }
      }
      else {
        if (row < 3) {
          int prev = get_or_create_singleton_1051f11c();
          *(uint32_t *)(prev + 0x44) = 7;
          return (Ura1MenuScreen *)(uintptr_t)prev;
        }
        self->base.menu_cursor = (uint32_t)(row - 1);
      }
      ura1_menu_render(self);
    }
  }
  else if (event_type == 1) {
    self = (Ura1MenuScreen *)0x0;
  }
  return self;
}

/* @k10d ura1_menu_on_enter @ 0x104883fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling seven helper functions and clearing a byte at offset
 *   0x53.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls a sequence of seven
 *   functions: svc_screen_reset_repeat, ura1_menu_set_dirty (with second arg 0),
 *   ura1_menu_load_flags, svc_screen_enable_display, ura1_menu_clear_ok_flag,
 *   ura1_menu_clear_lr_flag, and ura1_menu_render. It also
 *   writes 0 to the byte at offset 0x53 of the object. The function returns the input
 *   pointer. The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a multi-step initialization or setup routine.
 * @end */
Ura1MenuScreen *ura1_menu_on_enter(Ura1MenuScreen *self)
{
  svc_screen_reset_repeat(&self->base);
  ura1_menu_set_dirty(self, 0);
  ura1_menu_load_flags(self);
  self->locked_flag = 0;
  svc_screen_enable_display(&self->base);
  ura1_menu_clear_ok_flag(self);
  ura1_menu_clear_lr_flag(self);
  ura1_menu_render(self);
  return self;
}

/* @k10d ura1_menu_on_exit @ 0x10488438
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura1_menu_on_exit(Ura1MenuScreen *self)
{
  ura1_menu_clear_ok_flag(self);
  ura1_menu_clear_lr_flag(self);
  self->locked_flag = 0;
  svc_screen_clear_osd(&self->base);
  svc_screen_disable_display(&self->base);
}

/* @k10d ura1_menu_load_flags @ 0x10488464
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions and stores their truncated results into specific byte
 *   offsets of the object.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls four distinct helper
 *   functions (query_object_flag_at_offset_0x1c_1046d6f8,
 *   query_object_flag_at_offset_0x1c_1046d73a, query_object_flag_at_offset_0x1c_1046d77c,
 *   check_object_flag_at_offset_0x1c), passing the first word of the object as an argument.
 *   It then stores the low byte of each return value into offsets 0x4e, 0x4f, 0x14, and
 *   0x51 of the object structure. This appears to be a status update or synchronization
 *   routine for a specific object instance.
 * @end */
void ura1_menu_load_flags(Ura1MenuScreen *self)
{
  self->debug_mode = (uint8_t)svc_is_debug_mode_enabled((ServiceCtrl *)self->base.svc_ctrl);
  self->cfdoor_open = (uint8_t)svc_is_cfdoor_open_enabled((ServiceCtrl *)self->base.svc_ctrl);
  self->cf_vndr = (uint8_t)svc_is_write_cf_vndr_enabled((ServiceCtrl *)self->base.svc_ctrl);
  self->script_en = (uint8_t)svc_is_script_en_mode_enabled((ServiceCtrl *)self->base.svc_ctrl);
}

/* @k10d ura1_menu_render @ 0x104884a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
Ura1MenuScreen *ura1_menu_render(Ura1MenuScreen *self)

{
  uint32_t *self_words = (uint32_t *)self;
  uint16_t fg_col;
  uint row_idx;
  int tmp_res;
  char ok_flag;
  char lr_flag;
  void *label_ptr;
  uint row_sel;
  uint8_t *draw_u32;
  uint16_t *puVar8_h;
  /* stock frame offsets 0x3c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t draw_buf[3];
    uint8_t pad_0_[24];
    int cursor_row;
    uint32_t* ret_screen;
    uint8_t tail_[8];
  } frame_;
  draw_u32 = (uint8_t *)frame_.draw_buf;
  puVar8_h = (uint16_t *)frame_.draw_buf;
  row_idx = self_words[0x11];
  ok_flag = ura1_menu_get_lr_flag(self);
  lr_flag = ura1_menu_get_ok_flag(self);
  frame_.ret_screen = self_words;
  if (lr_flag == '\0') {
    if (ok_flag != '\0') {
      if (row_idx == 2) {
        *(bool *)((int)self_words + 0x4e) = *(char *)((int)self_words + 0x4e) == '\0';
      }
      else if (row_idx == 3) {
        *(bool *)((int)self_words + 0x4f) = *(char *)((int)self_words + 0x4f) == '\0';
      }
      else if (row_idx == 4) {
        *(bool *)(self_words + 0x14) = *(char *)(self_words + 0x14) == '\0';
      }
      else if (row_idx == 5) {
        *(bool *)((int)self_words + 0x51) = *(char *)((int)self_words + 0x51) == '\0';
      }
    }
  }
  else {
    switch(row_idx) {
    case 2:
    case 3:
    case 4:
    case 5:
      svc_set_debug_mode_flag((ServiceCtrl *)(uintptr_t)(*self_words),*(uint8_t *)((int)self_words + 0x4e));
      svc_set_cfdoor_open_flag((ServiceCtrl *)(uintptr_t)(*self_words),*(uint8_t *)((int)self_words + 0x4f));
      svc_set_write_cf_vndr_flag((ServiceCtrl *)(uintptr_t)(*self_words),*(uint8_t *)(self_words + 0x14));
      svc_set_script_en_mode_flag((ServiceCtrl *)(uintptr_t)(*self_words),*(uint8_t *)((int)self_words + 0x51));
      svc_settings_sync_all_entry((ServiceCtrl *)(uintptr_t)(*self_words));
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
      ura1_menu_set_dirty(self,1);
      frame_.ret_screen = (uint32_t *)0x0;
      break;
    case 6:
      *(uint8_t *)((int)self_words + 0x53) = 1;
      svc_usr_dat_clear_reset_all((ServiceCtrl *)(uintptr_t)(*self_words));
      ura1_menu_load_flags(self);
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
      svc_menu_display_dispatch((ServiceCtrl *)(uintptr_t)(*self_words),2,1,__frv_reg_unset(7));
      ura1_menu_set_dirty(self,1);
      break;
    case 7:
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
      svc_cpucom_send_cmd_0x0b_sync((ServiceCtrl *)(uintptr_t)(*self_words));
      ura1_menu_set_dirty(self,1);
      frame_.ret_screen = (uint32_t *)0x0;
      break;
    default:
    }
  }
  ok_flag = ura1_menu_get_dirty(self);
  if (ok_flag == '\0') {
    row_sel = 2;
    frame_.cursor_row = 1;
    do {
      puVar8_h[1] = 7;
      puVar8_h[3] = 0xff;
      draw_u32[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_sel & 0xffff,0,&DAT_105b3398/*ROM*/,puVar8_h[1],
                   puVar8_h[3],draw_u32[0xb]);
      puVar8_h[1] = 7;
      puVar8_h[3] = 0xff;
      draw_u32[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_sel + 1 & 0xffff,0,&DAT_105b3398/*ROM*/,puVar8_h[1],
                   puVar8_h[3],draw_u32[0xb]);
      puVar8_h[1] = 7;
      puVar8_h[3] = 0xff;
      draw_u32[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_sel + 2 & 0xffff,0,&DAT_105b3398/*ROM*/,puVar8_h[1],
                   puVar8_h[3],draw_u32[0xb]);
      row_sel = row_sel + 3;
      frame_.cursor_row = frame_.cursor_row + -1;
    } while (-1 < frame_.cursor_row);
    puVar8_h[1] = 7;
    puVar8_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),row_idx & 0xffff,0,&DAT_105b339c/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    puVar8_h[1] = 7;
    puVar8_h[3] = 0xff;
    draw_u32[0xb] = 0xd;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),1,7,&DAT_105b33a0/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    if (*(char *)((int)self_words + 0x4e) == '\0') {
      label_ptr = &DAT_105b33c8/*ROM*/;
    }
    else {
      label_ptr = &DAT_105b33b0/*ROM*/;
    }
    tmp_res = row_idx * 2;
    fg_col = *(uint16_t *)(DAT_105b2df0/*ROM*/ + tmp_res);
    puVar8_h[1] = 7;
    puVar8_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),2,2,label_ptr,puVar8_h[1],puVar8_h[3],
                 draw_u32[0xb]);
    if (*(char *)((int)self_words + 0x4f) == '\0') {
      label_ptr = &DAT_105b33f8/*ROM*/;
    }
    else {
      label_ptr = &DAT_105b33e0/*ROM*/;
    }
    fg_col = *(uint16_t *)(DAT_105b2e04/*ROM*/ + tmp_res);
    puVar8_h[1] = 7;
    puVar8_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),3,2,label_ptr,puVar8_h[1],puVar8_h[3],
                 draw_u32[0xb]);
    if (*(char *)(self_words + 0x14) == '\0') {
      label_ptr = &DAT_105b3428/*ROM*/;
    }
    else {
      label_ptr = &DAT_105b3410/*ROM*/;
    }
    fg_col = *(uint16_t *)(DAT_105b2e18/*ROM*/ + tmp_res);
    puVar8_h[1] = 7;
    puVar8_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,2,label_ptr,puVar8_h[1],puVar8_h[3],
                 draw_u32[0xb]);
    if (*(char *)((int)self_words + 0x51) == '\0') {
      label_ptr = &DAT_105b3458/*ROM*/;
    }
    else {
      label_ptr = &DAT_105b3440/*ROM*/;
    }
    fg_col = *(uint16_t *)(DAT_105b2e2c/*ROM*/ + tmp_res);
    puVar8_h[1] = 7;
    puVar8_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),5,2,label_ptr,puVar8_h[1],puVar8_h[3],
                 draw_u32[0xb]);
    fg_col = *(uint16_t *)(DAT_105b2e40/*ROM*/ + tmp_res);
    puVar8_h[1] = 7;
    puVar8_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),6,2,&DAT_105b3470/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    fg_col = *(uint16_t *)(DAT_105b2e54/*ROM*/ + tmp_res);
    puVar8_h[1] = 7;
    puVar8_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),7,2,&DAT_105b3488/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    puVar8_h[1] = 7;
    puVar8_h[3] = 1;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,2,&DAT_105b34a0/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    puVar8_h[1] = 7;
    puVar8_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,8,&DAT_105b34a8/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    puVar8_h[1] = 7;
    puVar8_h[3] = 1;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,0x12,&DAT_105b34b0/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
    puVar8_h[1] = 7;
    puVar8_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),8,0x16,&DAT_105b34b8/*ROM*/,puVar8_h[1],
                 puVar8_h[3],draw_u32[0xb]);
  }
  ura1_menu_clear_ok_flag(self);
  ura1_menu_clear_lr_flag(self);
  return (Ura1MenuScreen *)(void *)frame_.ret_screen;
}

/* @k10d ura1_menu_set_ok_flag @ 0x104888c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura1_menu_set_ok_flag(Ura1MenuScreen *self)
{
  self->ok_pressed = 1;
}

/* @k10d ura1_menu_get_ok_flag @ 0x104888cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint8_t ura1_menu_get_ok_flag(Ura1MenuScreen *self)
{
  return self->ok_pressed;
}

/* @k10d ura1_menu_clear_ok_flag @ 0x104888d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura1_menu_clear_ok_flag(Ura1MenuScreen *self)
{
  self->ok_pressed = 0;
}

/* @k10d ura1_menu_is_toggle_row @ 0x104888da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint32_t ura1_menu_is_toggle_row(Ura1MenuScreen *self, int row)
{
  uint32_t match = 0;

  (void)self;
  if ((((row == 2) || (row == 3)) || (row == 4)) || (row == 5)) {
    match = 1;
  }
  return match;
}

/* @k10d ura1_menu_set_lr_flag @ 0x104888f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura1_menu_set_lr_flag(Ura1MenuScreen *self)
{
  self->lr_pressed = 1;
}

/* @k10d ura1_menu_get_lr_flag @ 0x104888f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint8_t ura1_menu_get_lr_flag(Ura1MenuScreen *self)
{
  return self->lr_pressed;
}

/* @k10d ura1_menu_clear_lr_flag @ 0x104888fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura1_menu_clear_lr_flag(Ura1MenuScreen *self)
{
  self->lr_pressed = 0;
}

/* @k10d ura1_menu_set_dirty @ 0x10488906
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void ura1_menu_set_dirty(Ura1MenuScreen *self, uint8_t value)
{
  self->dirty_flag = value;
}

/* @k10d ura1_menu_get_dirty @ 0x1048890c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint8_t ura1_menu_get_dirty(Ura1MenuScreen *self)
{
  return self->dirty_flag;
}
