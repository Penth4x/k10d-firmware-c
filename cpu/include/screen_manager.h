/* ---------------------------------------------------------------------------
 * screen_manager.h — ScreenManager class (vtable 0x105a8b34, 0x1bc bytes, 19 methods)
 *
 * Core top-LCD status renderer & input dispatcher (Unit 149), executed in
 * every live camera scenario.
 * --------------------------------------------------------------------------- */
#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "frv_intrinsics.h"
#include <stddef.h>

/* ---------------------------------------------------------------------------
 * ScreenManager — cls_105a8b34, 0x1bc bytes, vtable 0x105a8b34
 * --------------------------------------------------------------------------- */

typedef struct ScreenManager {
  uint32_t vtable;              /* +0x00: -> 0x105a8b34                   */
  uint32_t observer_vtable;     /* +0x04: -> 0x105a8b74                   */
  uint8_t  task_obj[0x10];      /* +0x08..+0x17: cls_105a2c1c task object */
  uint32_t task_vtable;         /* +0x18: -> 0x105a8b94                   */
  uint8_t  seg_prev[15];        /* +0x1c..+0x2a: previous segment state   */
  uint8_t  seg_cur[15];         /* +0x2b..+0x39: current segment state    */
  uint8_t  seg_blink_a[15];     /* +0x3a..+0x48: blink phase A            */
  uint8_t  seg_blink_b[15];     /* +0x49..+0x57: blink phase B            */
  int     *input_sinks[4];      /* +0x58..+0x67: input listener slots     */
  void    *refs[3];             /* +0x68..+0x73: owned object refs        */
  uint8_t  active_flag;         /* +0x74: nonzero when manager is active  */
  uint8_t  _pad_75[3];          /* +0x75..+0x77                           */
  uint8_t  key_record[0x40];    /* +0x78..+0xb7: cls_105a8a1c key record  */
  void    *cpucom_ctx;          /* +0xb8: CPUCOM context                  */
  uint8_t  sub_bc[2 * 0x10];    /* +0xbc..+0xdb: cls_105a705c[2]          */
  uint8_t  sub_dc[2 * 0x1c];    /* +0xdc..+0x113: cls_105a6d8c[2]         */
  uint8_t  sub_114[2 * 0x4c];   /* +0x114..+0x1ab: cls_105a6cfc[2]        */
  uint32_t lock_sem[2];         /* +0x1ac..+0x1b3: cls_105a2be0 semaphore */
  uint32_t wake_flg[2];         /* +0x1b4..+0x1bb: cls_105a2af8 wake flag */
} ScreenManager;

/* Compile-time size and offset checks for ScreenManager */
typedef char _scrn_mgr_size_check[(sizeof(ScreenManager) == 0x1bc) ? 1 : -1];
typedef char _scrn_mgr_off_vtable_check[(offsetof(ScreenManager, vtable) == 0x00) ? 1 : -1];
typedef char _scrn_mgr_off_obsrv_check[(offsetof(ScreenManager, observer_vtable) == 0x04) ? 1 : -1];
typedef char _scrn_mgr_off_taskobj_check[(offsetof(ScreenManager, task_obj) == 0x08) ? 1 : -1];
typedef char _scrn_mgr_off_taskvtbl_check[(offsetof(ScreenManager, task_vtable) == 0x18) ? 1 : -1];
typedef char _scrn_mgr_off_segprev_check[(offsetof(ScreenManager, seg_prev) == 0x1c) ? 1 : -1];
typedef char _scrn_mgr_off_segcur_check[(offsetof(ScreenManager, seg_cur) == 0x2b) ? 1 : -1];
typedef char _scrn_mgr_off_segblinka_check[(offsetof(ScreenManager, seg_blink_a) == 0x3a) ? 1 : -1];
typedef char _scrn_mgr_off_segblinkb_check[(offsetof(ScreenManager, seg_blink_b) == 0x49) ? 1 : -1];
typedef char _scrn_mgr_off_sinks_check[(offsetof(ScreenManager, input_sinks) == 0x58) ? 1 : -1];
typedef char _scrn_mgr_off_refs_check[(offsetof(ScreenManager, refs) == 0x68) ? 1 : -1];
typedef char _scrn_mgr_off_active_check[(offsetof(ScreenManager, active_flag) == 0x74) ? 1 : -1];
typedef char _scrn_mgr_off_keyrec_check[(offsetof(ScreenManager, key_record) == 0x78) ? 1 : -1];
typedef char _scrn_mgr_off_cpucom_check[(offsetof(ScreenManager, cpucom_ctx) == 0xb8) ? 1 : -1];
typedef char _scrn_mgr_off_subbc_check[(offsetof(ScreenManager, sub_bc) == 0xbc) ? 1 : -1];
typedef char _scrn_mgr_off_subdc_check[(offsetof(ScreenManager, sub_dc) == 0xdc) ? 1 : -1];
typedef char _scrn_mgr_off_sub114_check[(offsetof(ScreenManager, sub_114) == 0x114) ? 1 : -1];
typedef char _scrn_mgr_off_locksem_check[(offsetof(ScreenManager, lock_sem) == 0x1ac) ? 1 : -1];
typedef char _scrn_mgr_off_wakeflg_check[(offsetof(ScreenManager, wake_flg) == 0x1b4) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * Input sink & sub-object vtable helpers (exact stock arity)
 *
 * slot 0 (input_sinks[0]): vt[2](this, key_rec) — 1 extra arg
 * slots 1..3:              vt[2](this)          — 0 extra args
 * --------------------------------------------------------------------------- */

static inline int input_sink_is_active_with_rec(int *sink, uint8_t *key_rec)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*sink);
  return vt[2].fn((int)sink + (int)vt[2].adj, (int)key_rec);
}

static inline int input_sink_is_active(int *sink)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*sink);
  return vt[2].fn((int)sink + (int)vt[2].adj);
}

static inline void input_sink_on_event(int *sink, uint32_t event)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*sink);
  vt[3].fn((int)sink + (int)vt[3].adj, event);
}

static inline void screen_subobj_read_block(void *subobj, void *dst_buf)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)subobj;
  vt[4].fn((uint8_t *)subobj + vt[4].adj, dst_buf);
}

static inline uint8_t screen_subobj_read_byte(void *subobj, int idx)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)subobj;
  return (uint8_t)vt[2].fn((uint8_t *)subobj + vt[2].adj, idx);
}

/* ---------------------------------------------------------------------------
 * ScreenManager methods (19 methods, cpu/src/149_screen_manager/screen_manager.c)
 * --------------------------------------------------------------------------- */

ScreenManager *screen_mgr_new(ScreenManager *self);
void           screen_mgr_delete(ScreenManager *self, uint flags);
uint32_t       screen_mgr_init_task(ScreenManager *self);
uint32_t       screen_mgr_reset_refs(ScreenManager *self);
uint32_t       screen_mgr_identity_stub(uint32_t val);
uint32_t       screen_mgr_stub_true(void);
bool           screen_mgr_on_status_a(ScreenManager *self, int event_id);
uint32_t       screen_mgr_add_input_sink(ScreenManager *self, uint32_t sink_ptr);
void           copy_four_byte_blocks_reversed(ScreenManager *self, void *dst_buf);
uint32_t       map_segment_index_to_code(ScreenManager *self, uint32_t seg_mask);
void           screen_mgr_task(ScreenManager *self);
void           screen_mgr_render(ScreenManager *self);
byte           resolve_status_segment_mask(ScreenManager *self, byte seg_mask);
uint32_t       check_even_value_in_set(ScreenManager *self, uint32_t val);
void           screen_mgr_store_key_record_locked(ScreenManager *self,
                                                  uint32_t seg_prev, uint32_t seg_cur,
                                                  uint32_t seg_blink_a, uint32_t seg_blink_b);
void           screen_mgr_forward_input(ScreenManager *self, uint32_t key_rec);
uint           gpio_input_item_2b(ScreenManager *self);
uint           gpio_input_item_2c(ScreenManager *self);
uint           gpio_input_item_2d(ScreenManager *self);

#endif /* SCREEN_MANAGER_H */
