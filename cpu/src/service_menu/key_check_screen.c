/* ---------------------------------------------------------------------------
 * key_check_screen.c — KeyCheckScreen (vtable 0x105b3ae4, 11 methods, Unit 187)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"
#include "service_ctrl.h"
#include "svc_screen_base.h"
#include "key_check_screen.h"
#include "console_uart.h"

/* @k10d key_check_screen_new @ 0x1048a932
 * name: verified (structural evidence: heap_alloc(0x124) when NULL; stores vtable 0x105b3ae4; returns param_1)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ae4 (vtable 0x105b3ae4, 0x124 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x124) when NULL; stores vtable 0x105b3ae4; returns param_1
 * @end */
KeyCheckScreen *key_check_screen_new(KeyCheckScreen *self)
{
  int rem;
  int idx;
  int ch_mgr;

  if ((self != (KeyCheckScreen *)0x0) ||
      (self = (KeyCheckScreen *)heap_alloc((void *)sizeof(KeyCheckScreen)),
       self != (KeyCheckScreen *)0x0)) {
    svc_screen_base_new(&self->base);
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3ae4/*ROM*/;
    self->status_ch = (void *)0x0;
    self->flags[0] = 0;
    self->flags[1] = 0;
    self->flags[2] = 0;
    self->flags[3] = 0;
    self->flags[4] = 0;
    self->flags[5] = 0;
    self->flags[6] = 0;
    self->flags[7] = 0;
    ch_mgr = (int)cpucom_channel_mgr_get_instance();
    self->status_ch = *(void **)(ch_mgr + 0x1c);
    rem = 0x10;
    idx = 0;
    do {
      self->counters[idx][0] = 0;
      self->counters[idx][1] = 0;
      self->counters[idx][2] = 0;
      rem = rem - 1;
      idx = idx + 1;
    } while (-1 < rem);
  }
  return self;
}

/* @k10d key_check_screen_delete @ 0x1048a9c4
 * name: verified (structural evidence: stores vtable 0x105b3ae4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3ae4 (vtable 0x105b3ae4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3ae4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void key_check_screen_delete(KeyCheckScreen *self, uint flags)
{
  if (self != (KeyCheckScreen *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3ae4/*ROM*/;
    svc_screen_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d key_check_screen_get_instance @ 0x1048a9fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
KeyCheckScreen *key_check_screen_get_instance(void)
{
  if (_DAT_80048edc == 0) {
    _DAT_80048edc = 1;
    key_check_screen_new((KeyCheckScreen *)0x80048db8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010428/*SDRAM*/);
  }
  return (KeyCheckScreen *)0x80048db8/*SDRAM*/;
}

/* @k10d key_check_screen_on_event @ 0x1048aa2e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to a helper when param_2 is 2, otherwise nulls the first pointer when
 *   param_2 is 1.
 * summary:
 *   This virtual method (slot 2 of cls_105b3ae4) branches on the integer parameter param_2.
 *   If param_2 equals 2, it calls key_check_screen_handle_keys with param_1 and param_3. If
 *   param_2 equals 1, it sets param_1 to NULL. It returns the (possibly modified) param_1
 *   pointer. The specific camera subsystem is not identifiable from the pseudocode alone.
 * @end */
KeyCheckScreen *key_check_screen_on_event(KeyCheckScreen *self, int event_type, int *key_rec)
{
  if (event_type == 2) {
    key_check_screen_handle_keys(self, key_rec);
  }
  else if (event_type == 1) {
    self = (KeyCheckScreen *)0x0;
  }
  return self;
}

/* @k10d key_check_screen_on_enter @ 0x1048aa54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions on the object pointer and returns the pointer unchanged.
 * summary:
 *   The function takes a single object pointer (param_1), passes it to three callees
 *   (svc_screen_reset_repeat, svc_screen_enable_display, key_check_screen_reset_state) in sequence, and
 *   returns the same pointer. It is virtual slot 3 of class cls_105b3ae4. The specific
 *   roles of the callees are unknown, so the operation is described mechanically as a
 *   three-step initialization or setup sequence.
 * @end */
KeyCheckScreen *key_check_screen_on_enter(KeyCheckScreen *self)
{
  svc_screen_reset_repeat(&self->base);
  svc_screen_enable_display(&self->base);
  key_check_screen_reset_state(self);
  return self;
}

/* @k10d key_check_screen_on_exit @ 0x1048aa78
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions sequentially with the same object pointer argument.
 * summary:
 *   This function takes a single pointer argument and passes it to
 *   svc_screen_clear_osd followed by svc_screen_disable_display. It
 *   is virtual method slot 4 of class cls_105b3ae4. The specific roles of the two callees
 *   are unknown, so the behavior is described mechanically as a sequential call to two
 *   helpers.
 * @end */
void key_check_screen_on_exit(KeyCheckScreen *self)
{
  svc_screen_clear_osd(&self->base);
  svc_screen_disable_display(&self->base);
}

/* @k10d key_check_screen_handle_keys @ 0x1048aa96
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a virtual object for specific event flags and sets corresponding state bits in
 *   a context structure.
 * summary:
 *   The function calls key_check_screen_poll_counters, then uses virtual calls on
 *   param_2 to check for the presence of several integer identifiers (0xd, 0xe, 0x10, 0x17,
 *   1, 0xc, 0). Depending on which identifiers are found, it calls specific helper
 *   functions (set_flag_from_bool_1046fd0c, set_object_flag_from_bool, etc.) and sets
 *   corresponding byte flags in the structure pointed to by param_1 (at offsets 0x11f,
 *   0x121, 0x122, 0x123, and 0x48). It then performs a second pass to clear these flags if
 *   the corresponding virtual queries return non-zero again.
 * @end */
void key_check_screen_handle_keys(KeyCheckScreen *self, int *key_rec)

{
  int *self_words = (int *)self;
  int hit;
  int vt_addr;
  
  key_check_screen_poll_counters(self, key_rec);
  hit = (((vtbl_entry*)(*key_rec))[4].fn)((int)((vtbl_entry*)(*key_rec))[4].adj + (int)key_rec,0xd);
  if (hit == 0) {
    hit = (((vtbl_entry*)(*key_rec))[4].fn)((int)((vtbl_entry*)(*key_rec))[4].adj + (int)key_rec,0xe);
    if (hit == 0) {
      hit = (((vtbl_entry*)(*key_rec))[4].fn)((int)((vtbl_entry*)(*key_rec))[4].adj + (int)key_rec,0x10);
      if (hit == 0) {
        hit = (((vtbl_entry*)(*key_rec))[4].fn)((int)((vtbl_entry*)(*key_rec))[4].adj + (int)key_rec,0x17)
        ;
        if (hit == 0) {
          hit = (((vtbl_entry*)(*key_rec))[4].fn)((int)((vtbl_entry*)(*key_rec))[4].adj + (int)key_rec,1);
          vt_addr = *key_rec;
          if (hit != 0) {
            hit = (((vtbl_entry*)(vt_addr))[3].fn)((int)((vtbl_entry*)(vt_addr))[3].adj + (int)key_rec,0xc);
            if ((hit != 0) || (hit = svc_is_cfdoor_open_enabled((ServiceCtrl *)(uintptr_t)(*self_words)), hit != 0)) {
              svc_menu_release_aging_loop((ServiceCtrl *)(uintptr_t)(*self_words),(uint8_t *)1,0,(uint8_t *)__frv_reg_unset(7));
            }
            vt_addr = *key_rec;
          }
          hit = (((vtbl_entry*)(vt_addr))[4].fn)((int)((vtbl_entry*)(vt_addr))[4].adj + (int)key_rec,0);
          if (hit != 0) {
            svc_diag_set_indicator_a((ServiceCtrl *)(uintptr_t)(*self_words),1);
            *(uint8_t *)(self_words + 0x48) = 1;
          }
        }
        else {
          svc_diag_set_indicator_c((ServiceCtrl *)(uintptr_t)(*self_words),0x1);
          *(uint8_t *)((int)self_words + 0x123) = 1;
        }
      }
      else {
        svc_diag_set_superimpose_all_on((ServiceCtrl *)(uintptr_t)(*self_words),1);
        *(uint8_t *)((int)self_words + 0x122) = 1;
      }
    }
    else {
      svc_diag_set_led_mode_2((ServiceCtrl *)(uintptr_t)(*self_words),1);
      *(uint8_t *)((int)self_words + 0x121) = 1;
    }
  }
  else {
    svc_diag_set_indicator_b_mmio((ServiceCtrl *)(uintptr_t)(*self_words),1);
    *(uint8_t *)((int)self_words + 0x11f) = 1;
  }
  if ((*(char *)((int)self_words + 0x122) != '\0') &&
     (hit = (((vtbl_entry*)(*key_rec))[3].fn)((int)((vtbl_entry*)(*key_rec))[3].adj + (int)key_rec,0x10),
     hit != 0)) {
    svc_diag_set_superimpose_all_on((ServiceCtrl *)(uintptr_t)(*self_words),0);
    *(uint8_t *)((int)self_words + 0x122) = 0;
  }
  if ((*(char *)((int)self_words + 0x121) != '\0') &&
     (hit = (((vtbl_entry*)(*key_rec))[3].fn)((int)((vtbl_entry*)(*key_rec))[3].adj + (int)key_rec,0xe),
     hit != 0)) {
    svc_diag_set_led_mode_2((ServiceCtrl *)(uintptr_t)(*self_words),0);
    *(uint8_t *)((int)self_words + 0x121) = 0;
  }
  if ((*(char *)(self_words + 0x48) != '\0') &&
     (hit = (((vtbl_entry*)(*key_rec))[3].fn)((int)((vtbl_entry*)(*key_rec))[3].adj + (int)key_rec,0),
     hit != 0)) {
    svc_diag_set_indicator_a((ServiceCtrl *)(uintptr_t)(*self_words),0);
    *(uint8_t *)(self_words + 0x48) = 0;
  }
  if ((*(char *)((int)self_words + 0x11f) != '\0') &&
     (hit = (((vtbl_entry*)(*key_rec))[3].fn)((int)((vtbl_entry*)(*key_rec))[3].adj + (int)key_rec,0xd),
     hit != 0)) {
    svc_diag_set_indicator_b_mmio((ServiceCtrl *)(uintptr_t)(*self_words),0);
    *(uint8_t *)((int)self_words + 0x11f) = 0;
  }
  if ((*(char *)((int)self_words + 0x123) != '\0') &&
     (hit = (((vtbl_entry*)(*key_rec))[3].fn)((int)((vtbl_entry*)(*key_rec))[3].adj + (int)key_rec,0x17),
     hit != 0)) {
    svc_diag_set_indicator_c((ServiceCtrl *)(uintptr_t)(*self_words),0);
    *(uint8_t *)((int)self_words + 0x123) = 0;
  }
  return;
}

/* @k10d key_check_screen_reset_state @ 0x1048acd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void key_check_screen_reset_state(KeyCheckScreen *self)
{
  key_check_screen_clear_counters(self);
}

/* @k10d key_check_screen_poll_counters @ 0x1048ace6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void key_check_screen_poll_counters(KeyCheckScreen *self, int *key_rec)

{
  int self_addr = (int)(uintptr_t)self;
  byte byte_val;
  int state_val;
  int *cnt_ptr;
  uint word_val;
  cls_105a6cfc lens_pkt [19];
  
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0);
  if (state_val != 0) {
    cnt_ptr = (int *)(self_addr + 0x50);
    if (5 < *cnt_ptr) {
      *cnt_ptr = 0;
      state_val = *key_rec;
      goto LAB_1048ad20;
    }
    *cnt_ptr = *cnt_ptr + 1;
  }
  state_val = *key_rec;
LAB_1048ad20:
  state_val = (((vtbl_entry*)(state_val))[6].fn)((int)((vtbl_entry*)(state_val))[6].adj + (int)key_rec,1);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x54) < 6) {
      *(int *)(self_addr + 0x54) = *(int *)(self_addr + 0x54) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x54) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,2);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x58) < 6) {
      *(int *)(self_addr + 0x58) = *(int *)(self_addr + 0x58) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x58) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,3);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x5c) < 6) {
      *(int *)(self_addr + 0x5c) = *(int *)(self_addr + 0x5c) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x5c) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,5);
  if (state_val != 0) {
    if (*(int *)(self_addr + 100) < 6) {
      *(int *)(self_addr + 100) = *(int *)(self_addr + 100) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 100) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,7);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x6c) < 6) {
      *(int *)(self_addr + 0x6c) = *(int *)(self_addr + 0x6c) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x6c) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,8);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x70) < 6) {
      *(int *)(self_addr + 0x70) = *(int *)(self_addr + 0x70) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x70) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,9);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x74) < 6) {
      *(int *)(self_addr + 0x74) = *(int *)(self_addr + 0x74) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x74) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,10);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x78) < 6) {
      *(int *)(self_addr + 0x78) = *(int *)(self_addr + 0x78) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x78) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xb);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x7c) < 6) {
      *(int *)(self_addr + 0x7c) = *(int *)(self_addr + 0x7c) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x7c) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xc);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x80) < 6) {
      *(int *)(self_addr + 0x80) = *(int *)(self_addr + 0x80) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x80) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xd);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x84) < 6) {
      *(int *)(self_addr + 0x84) = *(int *)(self_addr + 0x84) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x84) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xe);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x88) < 6) {
      *(int *)(self_addr + 0x88) = *(int *)(self_addr + 0x88) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x88) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xf);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x8c) < 6) {
      *(int *)(self_addr + 0x8c) = *(int *)(self_addr + 0x8c) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x8c) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x17);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xac) < 6) {
      *(int *)(self_addr + 0xac) = *(int *)(self_addr + 0xac) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xac) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x11);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x94) < 6) {
      *(int *)(self_addr + 0x94) = *(int *)(self_addr + 0x94) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x94) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x12);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x98) < 6) {
      *(int *)(self_addr + 0x98) = *(int *)(self_addr + 0x98) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x98) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x13);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x9c) < 6) {
      *(int *)(self_addr + 0x9c) = *(int *)(self_addr + 0x9c) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x9c) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x14);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xa0) < 6) {
      *(int *)(self_addr + 0xa0) = *(int *)(self_addr + 0xa0) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xa0) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x15);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xa4) < 6) {
      *(int *)(self_addr + 0xa4) = *(int *)(self_addr + 0xa4) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xa4) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x16);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xa8) < 6) {
      *(int *)(self_addr + 0xa8) = *(int *)(self_addr + 0xa8) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xa8) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x10);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x90) < 6) {
      *(int *)(self_addr + 0x90) = *(int *)(self_addr + 0x90) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x90) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x18);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xb0) < 6) {
      *(int *)(self_addr + 0xb0) = *(int *)(self_addr + 0xb0) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xb0) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x19);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xb4) < 6) {
      *(int *)(self_addr + 0xb4) = *(int *)(self_addr + 0xb4) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xb4) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1a);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xb8) < 6) {
      *(int *)(self_addr + 0xb8) = *(int *)(self_addr + 0xb8) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xb8) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1b);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xbc) < 6) {
      *(int *)(self_addr + 0xbc) = *(int *)(self_addr + 0xbc) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xbc) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1c);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xc0) < 6) {
      *(int *)(self_addr + 0xc0) = *(int *)(self_addr + 0xc0) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xc0) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1d);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xc4) < 6) {
      *(int *)(self_addr + 0xc4) = *(int *)(self_addr + 0xc4) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xc4) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1e);
  if (state_val != 0) {
    if (*(int *)(self_addr + 200) < 6) {
      *(int *)(self_addr + 200) = *(int *)(self_addr + 200) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 200) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1f);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xcc) < 6) {
      *(int *)(self_addr + 0xcc) = *(int *)(self_addr + 0xcc) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xcc) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x20);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xd0) < 6) {
      *(int *)(self_addr + 0xd0) = *(int *)(self_addr + 0xd0) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xd0) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x21);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xd4) < 6) {
      *(int *)(self_addr + 0xd4) = *(int *)(self_addr + 0xd4) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xd4) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x22);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xd8) < 6) {
      *(int *)(self_addr + 0xd8) = *(int *)(self_addr + 0xd8) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xd8) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x23);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xdc) < 6) {
      *(int *)(self_addr + 0xdc) = *(int *)(self_addr + 0xdc) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xdc) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x24);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xe0) < 6) {
      *(int *)(self_addr + 0xe0) = *(int *)(self_addr + 0xe0) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xe0) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x25);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xe4) < 6) {
      *(int *)(self_addr + 0xe4) = *(int *)(self_addr + 0xe4) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xe4) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x29);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xf4) < 6) {
      *(int *)(self_addr + 0xf4) = *(int *)(self_addr + 0xf4) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xf4) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x2a);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xf8) < 6) {
      *(int *)(self_addr + 0xf8) = *(int *)(self_addr + 0xf8) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xf8) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x2b);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0xfc) < 6) {
      *(int *)(self_addr + 0xfc) = *(int *)(self_addr + 0xfc) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0xfc) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x2c);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x100) < 6) {
      *(int *)(self_addr + 0x100) = *(int *)(self_addr + 0x100) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x100) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x2d);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x104) < 6) {
      *(int *)(self_addr + 0x104) = *(int *)(self_addr + 0x104) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x104) = 0;
    }
  }
  state_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x2e);
  if (state_val != 0) {
    if (*(int *)(self_addr + 0x108) < 6) {
      *(int *)(self_addr + 0x108) = *(int *)(self_addr + 0x108) + 1;
    }
    else {
      *(uint32_t *)(self_addr + 0x108) = 0;
    }
  }
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(lens_pkt));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(self_addr + 0x4c)),lens_pkt);
  byte_val = *(byte *)(self_addr + 0x11c);
  word_val = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(lens_pkt), 9);
  if (byte_val == word_val) {
    *(uint8_t *)(self_addr + 0x11e) = 0;
  }
  else {
    *(uint8_t *)(self_addr + 0x11e) = 1;
    state_val = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(lens_pkt), 9);
    *(char *)(self_addr + 0x11c) = (char)state_val;
  }
  console_trace_enter_noop(0);
  key_check_screen_render(self,key_rec,*(char *)(self_addr + 0x11d) == '\0',(char *)__frv_reg_unset(7));
  console_trace_exit_noop(0);
  *(uint8_t *)(self_addr + 0x11d) = 1;
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(lens_pkt), 2);
  return;
}

/* @k10d key_check_screen_render @ 0x1048b532
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a virtual flag per item slot and registers each visible item with a helper
 *   using a stack descriptor.
 * summary:
 *   The function builds a local 7-entry lookup table, then iterates over ~30 fixed item
 *   slots. For each slot it calls a virtual method on the object in param_2 to test a flag;
 *   if the flag is set or param_3 is non-zero, it fills a stack descriptor (type 7, a value
 *   from param_1, a static string pointer) and calls svc_screen_draw_text.
 *   Several slots first format a dynamic value via
 *   format_string_to_buffer_10545140/copy_string_to_buffer. A final block instantiates
 *   cls_105a6cfc, reads a bitmask via its virtual slot 2, and registers each bit as a
 *   separate item. No display-specific evidence is present in the code or verified callees.
 * @end */
void key_check_screen_render(KeyCheckScreen *self, int *key_rec, int mode, char *buf)

{
  int self_addr = (int)(uintptr_t)self;
  uint16_t fg_col;
  int status_val;
  void *val_ptr;
  uint bit_val;
  char *str_a;
  void *fmt_a;
  uint8_t *fmt_b;
  char *str_b;
  char *str_c;
  code *fn_ptr;
  void *txt_ptr;
  int row_idx;
  uint8_t *draw_u32;
  uint16_t *puVar13_h;
  uint32_t osd_buf[3];
  uint16_t line_buf_b [7];
  uint8_t line_buf_a [80];
  cls_105a6cfc lens_pkt [19];
  
  draw_u32 = (uint8_t *)osd_buf;
  
  puVar13_h = (uint16_t *)osd_buf;
  line_buf_b[0] = 0xff;
  line_buf_b[1] = 1;
  line_buf_b[2] = 2;
  line_buf_b[3] = 3;
  line_buf_b[4] = 4;
  line_buf_b[5] = 5;
  line_buf_b[6] = 6;
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b1c/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x50)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),1,1,(void*)(0x105b3b1c/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,1);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b20/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x54)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),1,5,(void*)(0x105b3b20/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xb);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b24/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x7c)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),1,9,(void*)(0x105b3b24/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,3);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b28/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x5c)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),1,0xd,(void*)(0x105b3b28/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,10);
  if (status_val != 0 || mode != 0) {
    fg_col = line_buf_b[*(int *)(self_addr + 0x78)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    buf = (char *)0x105b3b30/*ROM*/;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),1,0x15,(void*)(0x105b3b30/*ROM*/),puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x18);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b38/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xb0)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),2,1,(void*)(0x105b3b38/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xc);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b40/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x80)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),2,7,(void*)(0x105b3b40/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,5);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b48/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 100)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),2,0xc,(void*)(0x105b3b48/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1e);
  if (status_val != 0 || mode != 0) {
    fg_col = line_buf_b[*(int *)(self_addr + 200)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    buf = (char *)0x105b3b50/*ROM*/;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),2,0x14,(void*)(0x105b3b50/*ROM*/),puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1c);
  fmt_b = (uint8_t *)0x0;
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b54/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xc0)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x17;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),2,0x17,(void*)(0x105b3b54/*ROM*/),puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x17);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b58/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xac)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x1;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),3,1,(void*)(0x105b3b58/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x21);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b60/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xd4)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x6;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),3,6,(void*)(0x105b3b60/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xd);
  if (status_val != 0 || mode != 0) {
    buf = (char *)0x105b3b68/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x84)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0xc;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),3,0xc,(void*)(0x105b3b68/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,7);
  str_b = buf;
  if (status_val != 0 || mode != 0) {
    str_b = line_buf_a;
    val_ptr = (void *)(((vtbl_entry*)(*key_rec))[7].fn)
                               ((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,7);
    format_string_to_buffer_10545140(str_b,(char *)0x105b3b70/*ROM*/,val_ptr,buf);
    status_val = (((vtbl_entry*)(*key_rec))[7].fn)((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,8);
    if (status_val == 0) {
      val_ptr = (void *)0x105b3b7c/*ROM*/;
    }
    else if (status_val == 1) {
      val_ptr = (void *)0x105b3b80/*ROM*/;
    }
    else if (status_val == 2) {
      val_ptr = (void *)0x105b3b84/*ROM*/;
    }
    else if (status_val == 3) {
      val_ptr = (void *)0x105b3b88/*ROM*/;
    }
    else {
      val_ptr = (void *)0x105b3b8c/*ROM*/;
    }
    copy_string_to_buffer(str_b,val_ptr);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x11;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),3,0x11,str_b,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x11);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3b90/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x94)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x1;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),4,1,(void*)(0x105b3b90/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x12);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3b94/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x98)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x5;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),4,5,(void*)(0x105b3b94/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x13);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3b98/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x9c)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x9;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),4,9,(void*)(0x105b3b98/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x14);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3b9c/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xa0)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0xd;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),4,0xd,(void*)(0x105b3b9c/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x15);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3ba0/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xa4)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x11;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),4,0x11,(void*)(0x105b3ba0/*ROM*/),puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0xe);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3ba8/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x88)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x16;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),4,0x16,(void*)(0x105b3ba8/*ROM*/),puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x10);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3bb0/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x90)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x1;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),5,1,(void*)(0x105b3bb0/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,9);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3bb8/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0x74)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x9;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),5,9,(void*)(0x105b3bb8/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1f);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3bbc/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xcc)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0xd;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),5,0xd,(void*)(0x105b3bbc/*ROM*/),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1a);
  str_c = str_b;
  if (status_val != 0 || mode != 0) {
    str_c = line_buf_a;
    val_ptr = (void *)(((vtbl_entry*)(*key_rec))[7].fn)
                               ((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,0x1a);
    format_string_to_buffer_10545140(str_c,(char *)0x105b3bc4/*ROM*/,val_ptr,str_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = (uint8_t *)0x12;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),5,0x12,str_c,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x25);
  row_idx = *key_rec;
  str_b = str_c;
  if (status_val != 0 || mode != 0) {
    str_b = line_buf_a;
    status_val = (((vtbl_entry*)(row_idx))[2].fn)((int)((vtbl_entry*)(row_idx))[2].adj + (int)key_rec,0x25);
    if (status_val == 0) {
      str_a = (char *)0x105b3bd8/*ROM*/;
    }
    else {
      str_a = (char *)0x105b3bd0/*ROM*/;
    }
    format_string_to_buffer_10545140(str_b,str_a,fmt_b,str_c);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),6,1,str_b,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
    row_idx = *key_rec;
  }
  status_val = (((vtbl_entry*)(row_idx))[6].fn)((int)((vtbl_entry*)(row_idx))[6].adj + (int)key_rec,0x29);
  str_c = str_b;
  if (status_val != 0 || mode != 0) {
    str_c = line_buf_a;
    val_ptr = (void *)(((vtbl_entry*)(*key_rec))[7].fn)
                               ((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,0x29);
    format_string_to_buffer_10545140(str_c,(char *)0x105b3be0/*ROM*/,val_ptr,str_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),6,8,str_c,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x2a);
  str_b = str_c;
  if (status_val != 0 || mode != 0) {
    str_b = line_buf_a;
    val_ptr = (void *)(((vtbl_entry*)(*key_rec))[7].fn)
                               ((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,0x2a);
    format_string_to_buffer_10545140(str_b,(char *)0x105b3be8/*ROM*/,val_ptr,str_c);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),6,0xf,str_b,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x1b);
  if (status_val != 0 || mode != 0) {
    str_b = (char *)0x105b3bf0/*ROM*/;
    fg_col = line_buf_b[*(int *)(self_addr + 0xbc)];
    puVar13_h[1] = 7;
    puVar13_h[3] = fg_col;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),6,0x17,(void*)(0x105b3bf0/*ROM*/),puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
  }
  status_val = (((vtbl_entry*)(*key_rec))[6].fn)((int)((vtbl_entry*)(*key_rec))[6].adj + (int)key_rec,0x19);
  row_idx = *key_rec;
  str_c = str_b;
  if (status_val != 0 || mode != 0) {
    bit_val = (((vtbl_entry*)(row_idx))[7].fn)((int)((vtbl_entry*)(row_idx))[7].adj + (int)key_rec,0x19);
    str_c = line_buf_a;
    format_string_to_buffer_10545140(str_c,(char *)0x105b3bf4/*ROM*/,(void *)(bit_val & 0xff),str_b);
    switch ((uintptr_t)(void *)(bit_val & 0xff)) {
    case 0x6:
      fmt_a = (void *)0x105b3c14/*ROM*/;
      break;
    default:
      fmt_a = (void *)0x105b3c28/*ROM*/;
      break;
    case 0x8:
      fmt_a = (void *)0x105b3c08/*ROM*/;
      break;
    case 0xa:
      fmt_a = (void *)0x105b3c04/*ROM*/;
      break;
    case 0xc:
      fmt_a = (void *)0x105b3c0c/*ROM*/;
      break;
    case 0xe:
      fmt_a = (void *)0x105b3c10/*ROM*/;
      break;
    case 0x12:
      fmt_a = &DAT_105b3c00/*ROM*/;
      break;
    case 0x16:
      fmt_a = (void *)0x105b3c18/*ROM*/;
      break;
    case 0x18:
      fmt_a = (void *)0x105b3c24/*ROM*/;
      break;
    case 0x1c:
      fmt_a = (void *)0x105b3c20/*ROM*/;
      break;
    case 0x1e:
      fmt_a = (void *)0x105b3c1c/*ROM*/;
    }
    copy_string_to_buffer(str_c,fmt_a);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),7,1,str_c,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
    row_idx = *key_rec;
  }
  status_val = (((vtbl_entry*)(row_idx))[6].fn)((int)((vtbl_entry*)(row_idx))[6].adj + (int)key_rec,0x20);
  if (status_val != 0 || mode != 0) {
    val_ptr = (void *)(((vtbl_entry*)(*key_rec))[7].fn)
                               ((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,0x20);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c2c/*ROM*/),val_ptr,str_c);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),8,1,line_buf_a,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  fn_ptr = *(code **)(*key_rec + 0x34);
  status_val = (*fn_ptr)((int)*(short *)(*key_rec + 0x30) + (int)key_rec,0x16);
  txt_ptr = (void *)fn_ptr;
  if (status_val != 0 || mode != 0) {
    txt_ptr = line_buf_a;
    val_ptr = (void *)(((vtbl_entry*)(*key_rec))[7].fn)
                               ((int)((vtbl_entry*)(*key_rec))[7].adj + (int)key_rec,0x16);
    format_string_to_buffer_10545140((void*)(txt_ptr),(void*)(&DAT_105b3c38/*ROM*/),val_ptr,fn_ptr);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),8,9,(void*)(txt_ptr),puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
  }
  if (*(char *)(self_addr + 0x11e) != '\0' || mode != 0) {
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(lens_pkt));
    cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(self_addr + 0x4c)),lens_pkt);
    bit_val = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(lens_pkt), 9);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c44/*ROM*/),(void *)(bit_val & 0xff),txt_ptr);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,1,line_buf_a,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c54/*ROM*/),(void *)(uint)((bit_val & 1) != 0),(void *)(bit_val & 8));
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0xf,line_buf_a,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c58/*ROM*/),(void *)(uint)((bit_val & 2) != 0),fmt_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0x10,line_buf_a,puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c5c/*ROM*/),(void *)(uint)((bit_val & 4) != 0),fmt_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0xe,line_buf_a,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c60/*ROM*/),(void *)(uint)((void *)(bit_val & 8) != 0),fmt_b)
    ;
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0x13,line_buf_a,puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c64/*ROM*/),(void *)(uint)((bit_val & 0x10) != 0),fmt_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0xd,line_buf_a,puVar13_h[1],puVar13_h[3],
                 draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c68/*ROM*/),(void *)(uint)((bit_val & 0x20) != 0),fmt_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0x11,line_buf_a,puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c6c/*ROM*/),(void *)(uint)((bit_val & 0x40) != 0),fmt_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    fmt_b = line_buf_a;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0x12,line_buf_a,puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
    format_string_to_buffer_10545140(line_buf_a,(void*)(&DAT_105b3c70/*ROM*/),(void *)(uint)((bit_val & 0x80) != 0),fmt_b);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0x14,line_buf_a,puVar13_h[1],puVar13_h[3]
                 ,draw_u32[0xb]);
    puVar13_h[1] = 7;
    puVar13_h[3] = 0xff;
    draw_u32[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)(self_addr),9,0x15,(void*)(&DAT_105b3c74/*ROM*/),puVar13_h[1],
                 puVar13_h[3],draw_u32[0xb]);
    cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(lens_pkt), 2);
  }
  return;
}

/* @k10d key_check_screen_clear_counters @ 0x1048c3f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 187_settings_manager (address-natural: after key_check_screen_render 0x1048b532)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void key_check_screen_clear_counters(KeyCheckScreen *self)
{
  int idx = 0;
  int rem = 0x10;

  self->flags[1] = 0;
  self->flags[2] = 0;
  self->flags[0] = 0;
  self->flags[3] = 0;
  self->flags[4] = 0;
  self->flags[5] = 0;
  self->flags[6] = 0;
  self->flags[7] = 0;
  do {
    self->counters[idx][0] = 0;
    self->counters[idx][1] = 0;
    self->counters[idx][2] = 0;
    rem = rem - 1;
    idx = idx + 1;
  } while (-1 < rem);
}
