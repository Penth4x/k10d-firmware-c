/* ---------------------------------------------------------------------------
 * settings_dispatcher.h — SettingsDispatcher class (vtable 0x105a8d00, 0xc8 bytes, 16 methods)
 *
 * 36-slot settings persistence/broadcast worker task (Units 150+151+152).
 * --------------------------------------------------------------------------- */
#ifndef SETTINGS_DISPATCHER_H
#define SETTINGS_DISPATCHER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "settings_snapshot.h"

typedef struct SettingsDispatcher {
  uint32_t     vtable;         /* +0x00: 0x105a8d00 (cls_1059e4e0) */
  uint32_t     task_ctx[4];    /* +0x04..+0x13: cls_105a2b50 prefix */
  uint32_t     task_vtable;    /* +0x14: 0x105a8d48 */
  uint32_t     task_tail[2];   /* +0x18..+0x1f: cls_105a2b50 tail */
  uint32_t     ack_vtable;     /* +0x20: 0x105a8d68 (cls_1059e478) */
  uint32_t     client_vtable;  /* +0x24: 0x105a8d80 (cls_1059e4b0) */
  void        *slots[36];      /* +0x28..+0xb7: 36 registered slot handlers */
  cls_105a2bf8 sem_obj;        /* +0xb8..+0xbf: request serialization semaphore */
  cls_105a2af8 flg_obj;        /* +0xc0..+0xc7: completion eventflag */
} SettingsDispatcher;

_Static_assert(offsetof(SettingsDispatcher, vtable)        == 0x00, "SettingsDispatcher.vtable");
_Static_assert(offsetof(SettingsDispatcher, task_vtable)   == 0x14, "SettingsDispatcher.task_vtable");
_Static_assert(offsetof(SettingsDispatcher, ack_vtable)    == 0x20, "SettingsDispatcher.ack_vtable");
_Static_assert(offsetof(SettingsDispatcher, client_vtable) == 0x24, "SettingsDispatcher.client_vtable");
_Static_assert(offsetof(SettingsDispatcher, slots)         == 0x28, "SettingsDispatcher.slots");
_Static_assert(offsetof(SettingsDispatcher, sem_obj)       == 0xb8, "SettingsDispatcher.sem_obj");
_Static_assert(offsetof(SettingsDispatcher, flg_obj)       == 0xc0, "SettingsDispatcher.flg_obj");
_Static_assert(sizeof(SettingsDispatcher)                  == 0xc8, "SettingsDispatcher size");

SettingsDispatcher *settings_dispatcher_new(SettingsDispatcher *self);
void     settings_dispatcher_delete(SettingsDispatcher *self, uint flags);
uint32_t settings_dispatcher_init(SettingsDispatcher *self);
uint32_t settings_dispatcher_stub_true(void);
uint32_t settings_dispatcher_stub_noop(uint32_t arg);
uint32_t settings_dispatcher_post(SettingsDispatcher *self, uint32_t caller_cb, uint32_t snap_ptr);
uint32_t settings_dispatcher_on_ack(SettingsDispatcher *self, int event_id, uint32_t err_code);
bool     settings_dispatcher_register_slot(SettingsDispatcher *self, int slot_idx, void *handler);
uint32_t settings_dispatcher_wait_idle(SettingsDispatcher *self);
uint32_t settings_dispatcher_reset_all(SettingsDispatcher *self);
void     settings_dispatcher_handle_req(SettingsDispatcher *self, int *req);
uint32_t settings_dispatcher_stub_one(void);
uint32_t settings_dispatcher_dispatch_snap(SettingsDispatcher *self, uint32_t ack_target, SettingsSnapshot *snap);
uint32_t settings_dispatcher_invoke_slot(SettingsDispatcher *self, int slot_idx, uint32_t ack_target, void *snap);
uint32_t settings_dispatcher_flag_to_err(SettingsDispatcher *self, uint32_t flg_bits);
uint32_t settings_dispatcher_err_to_flag(SettingsDispatcher *self, int err_code);

#endif /* SETTINGS_DISPATCHER_H */
