/* ---------------------------------------------------------------------------
 * screen_manager_holder.h — ScreenManagerHolder singleton class (vtable 0x105a8c94, 0x08 bytes, 7 methods)
 *
 * Singleton at 0x8004874c (atexit node at 0x8000fea0) owning one ScreenManager
 * instance and managing its lifecycle (create, start, destroy, stack diag).
 * --------------------------------------------------------------------------- */
#ifndef SCREEN_MANAGER_HOLDER_H
#define SCREEN_MANAGER_HOLDER_H

#include "screen_manager.h"

/* ---------------------------------------------------------------------------
 * ScreenManagerHolder — cls_105a8c94, 0x08 bytes, singleton at 0x8004874c
 * --------------------------------------------------------------------------- */

typedef struct ScreenManagerHolder {
  uint32_t       vtable;        /* +0x00: -> 0x105a8c94                   */
  ScreenManager *mgr;           /* +0x04: owned ScreenManager instance    */
} ScreenManagerHolder;

typedef char _scrn_holder_size_check[(sizeof(ScreenManagerHolder) == 0x08) ? 1 : -1];
typedef char _scrn_holder_off_vtable_check[(offsetof(ScreenManagerHolder, vtable) == 0x00) ? 1 : -1];
typedef char _scrn_holder_off_mgr_check[(offsetof(ScreenManagerHolder, mgr) == 0x04) ? 1 : -1];

/* Holder -> ScreenManager virtual dispatch helpers (exact stock arity) */
static inline uint32_t screen_mgr_invoke_slot2(ScreenManager *mgr, uint32_t arg)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  return (uint32_t)vt[2].fn((int)mgr + (int)vt[2].adj, arg);
}

static inline uint32_t screen_mgr_invoke_slot3(ScreenManager *mgr, uint32_t arg)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  return (uint32_t)vt[3].fn((int)mgr + (int)vt[3].adj, arg);
}

static inline void screen_mgr_invoke_slot4(ScreenManager *mgr)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  vt[4].fn((int)mgr + (int)vt[4].adj);
}

static inline void screen_mgr_invoke_slot1_special(ScreenManager *mgr, uint32_t arg)
{
  const vtbl_entry *vt = (const vtbl_entry *)(*(uint32_t *)mgr);
  const short *adj_ptr = (const short *)((const uint8_t *)vt + 8);
  vt[1].fn((int)mgr + (int)(*adj_ptr), arg);
}

ScreenManagerHolder *screen_mgr_holder_get_instance(void);
void                 screen_mgr_holder_create(ScreenManagerHolder *self);
uint32_t             screen_mgr_holder_start(ScreenManagerHolder *self);
void                 screen_mgr_holder_destroy(ScreenManagerHolder *self);
void                 screen_mgr_holder_diag_stack(ScreenManagerHolder *self);

ScreenManagerHolder *screen_mgr_holder_new(ScreenManagerHolder *self);
void                 screen_mgr_holder_delete(ScreenManagerHolder *self, uint flags);

#endif /* SCREEN_MANAGER_HOLDER_H */
