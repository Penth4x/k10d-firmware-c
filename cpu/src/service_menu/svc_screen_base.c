/* ---------------------------------------------------------------------------
 * svc_screen_base.c — SvcScreenBase class (vtable 0x105b2e98, 14 methods, Unit 180)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_gui_font_ops.h"
#include "service_ctrl_mgr.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"
#include "svc_screen_base.h"

/* @k10d svc_screen_base_new @ 0x104866d2
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105b2e98; returns param_1)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b2e98 (vtable 0x105b2e98, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105b2e98; returns param_1
 * @end */
SvcScreenBase *svc_screen_base_new(SvcScreenBase *self)
{
  int rem;
  int slot_idx;
  int mgr;

  if ((self != (SvcScreenBase *)0x0) ||
      (self = (SvcScreenBase *)heap_alloc((void *)sizeof(SvcScreenBase)),
       self != (SvcScreenBase *)0x0)) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b2e98/*ROM*/;
    self->osd_ctx = (void *)0x0;
    self->mode_flag = 0;
    self->event_ready = 0;
    self->repeat_cnt_14 = 0;
    self->repeat_cnt_13 = 0;
    self->repeat_cnt_12 = 0;
    self->repeat_cnt_11 = 0;
    self->menu_cursor = 0;
    mgr = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    self->svc_ctrl = *(void **)(mgr + 4);
    mgr = osd_blitter_get_sensor();
    self->osd_ctx = *(void **)(mgr + 4);
    rem = 1;
    slot_idx = 0;
    do {
      self->draw_slots[slot_idx + 0] = 0;
      self->draw_slots[slot_idx + 1] = 0;
      self->draw_slots[slot_idx + 2] = 0;
      self->draw_slots[slot_idx + 3] = 0;
      self->draw_slots[slot_idx + 4] = 0;
      rem = rem - 1;
      slot_idx = slot_idx + 5;
    } while (-1 < rem);
    svc_screen_reset_repeat(self);
  }
  return self;
}

/* @k10d svc_screen_base_delete @ 0x10486770
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed cls_105b2e98_delete)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b2e98: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   This is virtual slot 1 of class cls_105b2e98. It writes the vtable address 0x105b2e98
 *   into the object's vtable pointer at offset 0x48 (standard C++ deleting destructor
 *   pattern to mark the object as destroyed). If param_2 has bit 0 set, it calls heap_free
 *   to deallocate the object. The prior notes about 'service-menu registration' are
 *   incorrect; the code matches the standard deleting destructor idiom seen in all other
 *   cls_*_delete functions.
 * @end */
void svc_screen_base_delete(SvcScreenBase *self, uint flags)
{
  if ((self != (SvcScreenBase *)0x0) &&
      (self->vtable = (uint32_t)(uintptr_t)&DAT_105b2e98/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
}

/* @k10d svc_screen_base_stub_noop @ 0x10486792
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 180_menu_manager (address-natural: after svc_screen_base_delete 0x10486770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_screen_base_stub_noop(uint32_t arg1)
{
  return arg1;
}

/* @k10d svc_screen_base_on_exit @ 0x10486794
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the provided parameter and returns.
 * summary:
 *   This function is a thin wrapper that passes its single integer argument directly to
 *   svc_screen_disable_display. It performs no other operations, local variable
 *   manipulation, or state changes. The specific role of the underlying helper is unknown
 *   as it is not named.
 * @end */
void svc_screen_base_on_exit(SvcScreenBase *self)
{
  svc_screen_disable_display(self);
}

/* @k10d svc_screen_enable_display @ 0x1048679c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
void svc_screen_enable_display(SvcScreenBase *self)
{
  osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)((uint32_t)(uintptr_t)self->osd_ctx));
}

/* @k10d svc_screen_disable_display @ 0x104867ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Passes the integer at offset 4 of the object to a single helper function.
 * summary:
 *   The function dereferences param_1 + 4 and passes that value as the sole argument to
 *   osd_display_driver_disable. It is invoked as virtual method slot 4 by several classes,
 *   suggesting it is a common interface operation. No other side effects or state
 *   modifications are visible in the pseudocode.
 * @end */
void svc_screen_disable_display(SvcScreenBase *self)
{
  osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)((int)(uintptr_t)self->osd_ctx));
}

/* @k10d svc_screen_clear_osd @ 0x104867c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from an object field and writes it back with a flag set.
 * summary:
 *   The function takes an object pointer, reads the 4-byte field at offset 4, passes it to
 *   osd_display_driver_get_layer_b_fb to compute a new value, and then calls osd_display_driver_clear_fb to
 *   write that value back to the same field with a third argument of 1. It acts as a simple
 *   getter-setter wrapper for a specific object member.
 * @end */
void svc_screen_clear_osd(SvcScreenBase *self)
{
  uint32_t fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)((uint32_t)(uintptr_t)self->osd_ctx));
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)((uint32_t)(uintptr_t)self->osd_ctx), fb_addr, 1);
}

/* @k10d svc_screen_draw_text @ 0x104867e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
void svc_screen_draw_text(SvcScreenBase *self, uint32_t row, uint32_t col,
                          byte *text, uint16_t fg_color, uint16_t bg_color,
                          char draw_mode)
{
  uint32_t fb_addr;
  uint32_t target;
  uint32_t *draw_cfg;
  uint8_t cfg_buf[24];

  draw_cfg = (uint32_t *)cfg_buf;
  fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)((uint32_t)(uintptr_t)self->osd_ctx));
  if (draw_mode == '\0') {
    target = svc_font_blitter_get_instance();
    *draw_cfg = fb_addr;
    *(uint16_t *)((int)draw_cfg + 6) = 0x280;
    *(uint16_t *)((int)draw_cfg + 10) = 0x1e0;
    *(uint16_t *)((int)draw_cfg + 0xe) = fg_color;
    *(uint16_t *)((int)draw_cfg + 0x12) = bg_color;
    svc_font_draw_string(target, text, (uint16_t)col, (uint16_t)row, *draw_cfg,
                   *(uint16_t *)((int)draw_cfg + 6), *(uint16_t *)((int)draw_cfg + 10),
                   *(uint16_t *)((int)draw_cfg + 0xe), *(uint16_t *)((int)draw_cfg + 0x12));
  }
  else {
    target = (uint32_t)(uintptr_t)self->osd_ctx;
    *draw_cfg = fb_addr;
    *(uint16_t *)((int)draw_cfg + 6) = 0x280;
    *(uint16_t *)((int)draw_cfg + 10) = 0x1e0;
    *(uint16_t *)((int)draw_cfg + 0xe) = fg_color;
    *(uint16_t *)((int)draw_cfg + 0x12) = bg_color;
    *(char *)((int)draw_cfg + 0x17) = draw_mode;
    osd_display_driver_draw_text_grid(target, text, (uint16_t)col, (uint16_t)row, *draw_cfg,
                                    *(uint16_t *)((int)draw_cfg + 6), *(uint16_t *)((int)draw_cfg + 10),
                                    *(uint16_t *)((int)draw_cfg + 0xe),
                                    *(uint16_t *)((int)draw_cfg + 0x12),
                                    *(uint8_t *)((int)draw_cfg + 0x17));
  }
}

/* @k10d svc_screen_key_repeat_14 @ 0x10486880
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
uint32_t svc_screen_key_repeat_14(SvcScreenBase *self, int *key_rec)
{
  int cnt;
  uint32_t fired;

  cnt = (((vtbl_entry *)(*key_rec))[4].fn)((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x14);
  fired = 0;
  if (cnt == 0) {
    cnt = (((vtbl_entry *)(*key_rec))[2].fn)((int)((vtbl_entry *)(*key_rec))[2].adj + (int)key_rec, 0x14);
    if (cnt == 0) {
      cnt = 0;
    }
    else {
      cnt = self->repeat_cnt_14;
      if (cnt < 5) {
        cnt = cnt + 1;
      }
      else {
        cnt = 4;
        fired = 1;
      }
    }
  }
  else {
    cnt = 0;
    fired = 1;
  }
  self->repeat_cnt_14 = cnt;
  return fired;
}

/* @k10d svc_screen_key_repeat_13 @ 0x104868e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
uint32_t svc_screen_key_repeat_13(SvcScreenBase *self, int *key_rec)
{
  int cnt;
  uint32_t fired;

  cnt = (((vtbl_entry *)(*key_rec))[4].fn)((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x13);
  fired = 0;
  if (cnt == 0) {
    cnt = (((vtbl_entry *)(*key_rec))[2].fn)((int)((vtbl_entry *)(*key_rec))[2].adj + (int)key_rec, 0x13);
    if (cnt == 0) {
      cnt = 0;
    }
    else {
      cnt = self->repeat_cnt_13;
      if (cnt < 5) {
        cnt = cnt + 1;
      }
      else {
        cnt = 4;
        fired = 1;
      }
    }
  }
  else {
    cnt = 0;
    fired = 1;
  }
  self->repeat_cnt_13 = cnt;
  return fired;
}

/* @k10d svc_screen_key_repeat_12 @ 0x10486950
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
uint32_t svc_screen_key_repeat_12(SvcScreenBase *self, int *key_rec)
{
  int cnt;
  uint32_t fired;

  cnt = (((vtbl_entry *)(*key_rec))[4].fn)((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x12);
  fired = 0;
  if (cnt == 0) {
    cnt = (((vtbl_entry *)(*key_rec))[2].fn)((int)((vtbl_entry *)(*key_rec))[2].adj + (int)key_rec, 0x12);
    if (cnt == 0) {
      cnt = 0;
    }
    else {
      cnt = self->repeat_cnt_12;
      if (cnt < 5) {
        cnt = cnt + 1;
      }
      else {
        cnt = 4;
        fired = 1;
      }
    }
  }
  else {
    cnt = 0;
    fired = 1;
  }
  self->repeat_cnt_12 = cnt;
  return fired;
}

/* @k10d svc_screen_key_repeat_11 @ 0x104869b8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slots 3 and 2 on param_2 with arg 0x11 and updates a counter at
 *   param_1+0x40 based on the results.
 * summary:
 *   The function performs a virtual call to slot 3 (offset 0x24) of the object in param_2.
 *   If that returns 0, it calls slot 2 (offset 0x14). Depending on the return values and
 *   the current value of the integer at param_1+0x40, it increments or resets that counter
 *   and returns a flag (0 or 1). The specific camera subsystem role is not determinable
 *   from the pseudocode alone.
 * @end */
uint32_t svc_screen_key_repeat_11(SvcScreenBase *self, int *key_rec)
{
  int cnt;
  uint32_t fired;

  cnt = (((vtbl_entry *)(*key_rec))[4].fn)((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x11);
  fired = 0;
  if (cnt == 0) {
    cnt = (((vtbl_entry *)(*key_rec))[2].fn)((int)((vtbl_entry *)(*key_rec))[2].adj + (int)key_rec, 0x11);
    if (cnt == 0) {
      cnt = 0;
    }
    else {
      cnt = self->repeat_cnt_11;
      if (cnt < 5) {
        cnt = cnt + 1;
      }
      else {
        cnt = 4;
        fired = 1;
      }
    }
  }
  else {
    cnt = 0;
    fired = 1;
  }
  self->repeat_cnt_11 = cnt;
  return fired;
}

/* @k10d svc_screen_reset_repeat @ 0x10486a20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
void svc_screen_reset_repeat(SvcScreenBase *self)
{
  self->repeat_cnt_14 = 4;
  self->repeat_cnt_13 = 4;
}

/* @k10d svc_screen_xor_cipher @ 0x10486a2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 180_menu_manager (address-natural: after svc_screen_reset_repeat 0x10486a20)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void svc_screen_xor_cipher(SvcScreenBase *self, int src, int dst, int len)
{
  int idx;
  int idx1;
  int idx2;

  (void)self;
  idx = 0;
  if (0 < len) {
    len = len - 3;
    if (2 < len) {
      do {
        *(byte *)(idx + dst) = *(byte *)(idx + src) ^ 0xff;
        idx1 = idx + 1;
        *(byte *)(idx + dst) = *(byte *)(idx + dst) ^ 0xd6;
        idx2 = idx + 2;
        *(byte *)(idx1 + dst) = *(byte *)(idx1 + src) ^ 0xff;
        *(byte *)(idx1 + dst) = *(byte *)(idx1 + dst) ^ 0xd6;
        idx = idx + 3;
        *(byte *)(idx2 + dst) = *(byte *)(idx2 + src) ^ 0xff;
        len = len - 3;
        *(byte *)(idx2 + dst) = *(byte *)(idx2 + dst) ^ 0xd6;
      } while (-1 < len);
    }
    for (len = len + 2; -1 < len; len = len - 1) {
      *(byte *)(idx + dst) = *(byte *)(idx + src) ^ 0xff;
      *(byte *)(idx + dst) = *(byte *)(idx + dst) ^ 0xd6;
      idx = idx + 1;
    }
  }
}
