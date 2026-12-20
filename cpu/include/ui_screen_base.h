/* ──────────────────────────────────────────────────────────────────────
 * ui_screen_base.h — UiScreenBase (cls_105b4254, 0x20 bytes) + UiRequestMsg
 *
 * UiRequestMsg: 12-byte event message record allocated in ui_post_input
 * via osd_event_entry_alloc_record, passed as param_3 to ui_request_dispatch.
 *   +0x00 uint32_t payload   (ui_screen_set_record writes *param_1=param_2)
 *   +0x04 void *target       (ui_screen_set_msg_target writes *(p+4)=param_2)
 *   +0x08 uint32_t flags     (ui_screen_set_flags writes *(p+8)=param_2;
 *                              ui_screen_test_flag tests (flags & mask))
 *
 * UiScreenBase: the UI screen event-dispatch base class.
 * Layout (verified from ui_screen_new @ 0x10492108 + ui_screen_bind_singletons):
 *   +0x00  const vtbl_entry *vtable        (DAT_105b4254)
 *   +0x04  cls_1059e4e0 base_1059e4e0      (DAT_105b42b4, 4 bytes)
 *   +0x08  cls_1059e458 base_1059e458      (DAT_105b42dc, 4 bytes)
 *   +0x0c  void *event_mgr                 (osd_event_mgr_get_instance)
 *   +0x10  void *active_view               (set_object_field_at_offset_0x10)
 *   +0x14  void *surface_mgr               (osd_surface_mgr_get_instance)
 *   +0x18  void *event_ctx                 (dispatch_object_state_update target)
 *   +0x1c  uint8_t visible_byte            (FUN_1049200c / set_byte_at_offset_0x1c)
 *   +0x1d  uint8_t active_byte             (request_ui_sync_and_set_flag)
 *   +0x1e  uint8_t _pad_1e[2]
 * ────────────────────────────────────────────────────────────────────── */
#ifndef UI_SCREEN_BASE_H
#define UI_SCREEN_BASE_H
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

/* ── UiRequestMsg (0x0c bytes) ──────────────────────────────────────── */
typedef struct UiRequestMsg {
  uint32_t payload;          /* +0x00 */
  void *target;              /* +0x04 */
  uint32_t flags;            /* +0x08 */
} UiRequestMsg;

_Static_assert(offsetof(UiRequestMsg, payload) == 0x00, "UiRequestMsg.payload offset");
_Static_assert(offsetof(UiRequestMsg, target) == 0x04, "UiRequestMsg.target offset");
_Static_assert(offsetof(UiRequestMsg, flags) == 0x08, "UiRequestMsg.flags offset");
_Static_assert(sizeof(UiRequestMsg) == 0x0c, "UiRequestMsg size");

/* ── UiScreenBase (cls_105b4254, 0x20 bytes) ───────────────────────── */
typedef struct UiScreenBase {
  const vtbl_entry *vtable;        /* +0x00 */
  cls_1059e4e0 base_1059e4e0;      /* +0x04 */
  cls_1059e458 base_1059e458;      /* +0x08 */
  void *event_mgr;                 /* +0x0c */
  void *active_view;               /* +0x10 */
  void *surface_mgr;               /* +0x14 */
  void *event_ctx;                 /* +0x18 */
  uint8_t visible_byte;            /* +0x1c */
  uint8_t active_byte;             /* +0x1d */
  uint8_t _pad_1e[2];              /* +0x1e */
} UiScreenBase;

_Static_assert(offsetof(UiScreenBase, vtable) == 0x00, "UiScreenBase.vtable offset");
_Static_assert(offsetof(UiScreenBase, base_1059e4e0) == 0x04, "UiScreenBase.base_1059e4e0 offset");
_Static_assert(offsetof(UiScreenBase, base_1059e458) == 0x08, "UiScreenBase.base_1059e458 offset");
_Static_assert(offsetof(UiScreenBase, event_mgr) == 0x0c, "UiScreenBase.event_mgr offset");
_Static_assert(offsetof(UiScreenBase, active_view) == 0x10, "UiScreenBase.active_view offset");
_Static_assert(offsetof(UiScreenBase, surface_mgr) == 0x14, "UiScreenBase.surface_mgr offset");
_Static_assert(offsetof(UiScreenBase, event_ctx) == 0x18, "UiScreenBase.event_ctx offset");
_Static_assert(offsetof(UiScreenBase, visible_byte) == 0x1c, "UiScreenBase.visible_byte offset");
_Static_assert(offsetof(UiScreenBase, active_byte) == 0x1d, "UiScreenBase.active_byte offset");
_Static_assert(sizeof(UiScreenBase) == 0x20, "UiScreenBase size");

/* ── UiRequestMsg accessors (6 functions at 0x10491ec8..0x10491ef2) ── */
void ui_screen_set_record(UiRequestMsg *msg, uint32_t payload);
uint32_t ui_screen_get_msg_ptr(UiRequestMsg *msg);
void ui_screen_set_msg_target(UiRequestMsg *msg, void *target);
uint32_t ui_screen_get_msg_code(UiRequestMsg *msg);
void ui_screen_set_flags(UiRequestMsg *msg, uint32_t flags);
bool ui_screen_test_flag(UiRequestMsg *msg, uint mask);

/* ── UiScreenBase methods (typed UiScreenBase *self) ───────────────── */
void ui_screen_set_event_ctx(UiScreenBase *self, void *value);
uint32_t menu_item_register(int screen_ctx, uint32_t item_desc);
uint32_t ui_screen_request_sync_code8(UiScreenBase *self);
uint32_t ui_screen_request_sync_pair_a(UiScreenBase *self, int arg);
uint32_t ui_screen_request_sync_pair_b(UiScreenBase *self, int arg);
uint32_t ui_screen_set_active_byte(UiScreenBase *self, uint8_t value);
uint32_t ui_screen_request_sync_code4(UiScreenBase *self);
void ui_screen_dispatch_state_update(UiScreenBase *self, uint32_t arg);
uint32_t ui_screen_query_sem_state(UiScreenBase *self);
uint32_t ui_screen_init_sram_block(void);
uint8_t ui_screen_get_active_byte(UiScreenBase *self);
uint8_t ui_screen_get_visible_byte(UiScreenBase *self);
uint32_t ui_screen_create_menu_item(int screen_ctx, uint32_t item_id, uint32_t item_arg1, uint32_t item_arg2);
void ui_screen_upsert_table_entry(void *screen_ctx, int entry_id, uint entry_val);
void ui_screen_remove_table_entry(void *screen_ctx, int entry_id);
void ui_screen_process_pair_array(void);
void ui_screen_upsert_key_value(void *screen_ctx, uint32_t key, uint32_t val);
void ui_screen_clear_pair_array(uint32_t unused_arg);
UiScreenBase * ui_screen_new(UiScreenBase *obj);
void ui_screen_delete(UiScreenBase *self, uint flags);
uint32_t ui_screen_request_sync_set_active(UiScreenBase *self);
uint32_t ui_screen_reset_active_sync(UiScreenBase *self);
uint32_t ui_screen_dispatch_event(UiScreenBase *self, void *arg);
uint32_t ui_screen_stub_true(uint32_t unused0, uint32_t unused1);
uint32_t ui_screen_init_sram_regions(void);
uint32_t ui_screen_bind_singletons(UiScreenBase *self);
void ui_screen_invalidate_event_ctx(UiScreenBase *self);
uint32_t ui_post_input(UiScreenBase *self, uint32_t arg);
uint32_t ui_request_dispatch(UiScreenBase *self, uint32_t arg, UiRequestMsg *msg);
uint32_t ui_screen_stub_true_noarg(void);

/* ── Unit 195: 13 additional UiScreenBase methods (0x104924d4..0x10492962) ── */
void ui_screen_destroy_event_ctx(UiScreenBase *self);
void ui_request_sync(UiScreenBase *self, int code);
uint32_t ui_dispatch_request_handler(UiScreenBase *self);
uint32_t ui_deactivate_request(UiScreenBase *self);
uint32_t ui_invalidate_active_view(UiScreenBase *self);
uint32_t ui_process_pointer_event(UiScreenBase *self);
uint32_t ui_deactivate_screen(UiScreenBase *self);
uint32_t ui_set_event_ctx_byte(UiScreenBase *self, uint8_t value);
uint32_t ui_set_display(UiScreenBase *self, int on);
uint32_t ui_poll_input_dispatch(UiScreenBase *self, int *input_ctx);
uint32_t ui_screen_stub_ret(uint32_t param_1);
void ui_wait_copy_status(UiScreenBase *self);
void ui_init_event_flag_objects(void);

#endif /* UI_SCREEN_BASE_H */
