/* screen_manager.h — ScreenManager (cls_105a8b34) and ScreenManagerHolder (cls_105a8c94)
 *
 * ScreenManager is the core top-LCD status renderer & input dispatcher,
 * executed in EVERY live scenario. 0x1bc bytes, vtable 0x105a8b34.
 *
 * ScreenManagerHolder is a 0x08-byte singleton (0x8004874c) that owns
 * one ScreenManager instance. atexit handler at 0x8000fea0.
 */

#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "frv_intrinsics.h"
#include <stddef.h>

/* ---------------------------------------------------------------------------
 * ScreenManager — cls_105a8b34, 0x1bc bytes, vtable 0x105a8b34
 * --------------------------------------------------------------------------- */

typedef struct ScreenManager {
  uint32_t vtable;              /* +0x00: → 0x105a8b34                    */
  uint32_t observer_vtable;     /* +0x04: → 0x105a8b74                    */
  uint8_t  task_obj[0x10];      /* +0x08..+0x17: cls_105a2c1c task object */
  uint32_t task_vtable;         /* +0x18: → 0x105a8b94                    */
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
 * ScreenManagerHolder — cls_105a8c94, 0x08 bytes, singleton at 0x8004874c
 * --------------------------------------------------------------------------- */

typedef struct ScreenManagerHolder {
  uint32_t vtable;              /* +0x00: → 0x105a8c94                    */
  ScreenManager *mgr;           /* +0x04: owned ScreenManager instance    */
} ScreenManagerHolder;

/* Compile-time size and offset checks for ScreenManagerHolder */
typedef char _scrn_holder_size_check[(sizeof(ScreenManagerHolder) == 0x08) ? 1 : -1];
typedef char _scrn_holder_off_vtable_check[(offsetof(ScreenManagerHolder, vtable) == 0x00) ? 1 : -1];
typedef char _scrn_holder_off_mgr_check[(offsetof(ScreenManagerHolder, mgr) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * Input sink vtable helpers (exact stock arity)
 *
 * slot 0 (input_sinks[0]): vt[2](this, key_rec) — 1 extra arg
 * slots 1..3:              vt[2](this)          — 0 extra args
 * --------------------------------------------------------------------------- */

/* Input sink is_active check WITH key record (slot 0 arity). */
static inline int input_sink_is_active_with_rec(int *sink, uint8_t *key_rec)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*sink);
  return vt[2].fn((int)sink + (int)vt[2].adj, (int)key_rec);
}

/* Input sink is_active check WITHOUT key record (slots 1..3 arity). */
static inline int input_sink_is_active(int *sink)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*sink);
  return vt[2].fn((int)sink + (int)vt[2].adj);
}

/* Input sink on_event: invoke vt[3](this, event). */
static inline void input_sink_on_event(int *sink, uint32_t event)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*sink);
  vt[3].fn((int)sink + (int)vt[3].adj, event);
}

/* Holder: invoke vt[2](mgr, arg) on the owned ScreenManager. */
static inline uint32_t screen_mgr_invoke_slot2(ScreenManager *mgr, uint32_t arg)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  return (uint32_t)vt[2].fn((int)mgr + (int)vt[2].adj, arg);
}

/* Holder: invoke vt[3](mgr, arg) on the owned ScreenManager. */
static inline uint32_t screen_mgr_invoke_slot3(ScreenManager *mgr, uint32_t arg)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  return (uint32_t)vt[3].fn((int)mgr + (int)vt[3].adj, arg);
}

/* Holder: invoke vt[4](mgr) on the owned ScreenManager (no extra args). */
static inline void screen_mgr_invoke_slot4(ScreenManager *mgr)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  vt[4].fn((int)mgr + (int)vt[4].adj);
}

/* Holder: invoke vt[1](mgr, arg) using the non-standard adj read *(short*)(vt+8). */
static inline void screen_mgr_invoke_slot1_special(ScreenManager *mgr, uint32_t arg)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  const short *adj_ptr = (const short *)((const uint8_t *)vt + 8);
  vt[1].fn((int)mgr + (int)(*adj_ptr), arg);
}

/* Sub-object vtable helpers used by screen_mgr_render (single vtable deref!) */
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

#endif /* SCREEN_MANAGER_H */
