/* ---------------------------------------------------------------------------
 * svc_screen_base.h — SvcScreenBase class (vtable 0x105b2e98, 0x4c bytes, 14 methods)
 *
 * Base class of all K10D service/factory/MODSET screens (FwVerScreen,
 * LensComCheckScreen, ModsetParser, BodyEepromEditor, SiAllOnScreen,
 * AfPintDispScreen, LensRomEditor, Ura4Menu) in Unit 180.
 * --------------------------------------------------------------------------- */
#ifndef SVC_SCREEN_BASE_H
#define SVC_SCREEN_BASE_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

typedef struct SvcScreenBase {
  void            *svc_ctrl;       /* +0x00: ServiceCtrl* (singleton_10470d84 + 4) */
  void            *osd_ctx;        /* +0x04: osd_blitter_get_sensor() + 4 */
  uint32_t         draw_slots[10]; /* +0x08..+0x2f: two 5-word draw state blocks */
  uint8_t          mode_flag;      /* +0x30 */
  volatile uint8_t event_ready;    /* +0x31: polled by async monitor screens */
  uint8_t          _pad_32[2];     /* +0x32..+0x33 */
  int32_t          repeat_cnt_14;  /* +0x34: key 0x14 auto-repeat counter (init 4) */
  int32_t          repeat_cnt_13;  /* +0x38: key 0x13 auto-repeat counter (init 4) */
  int32_t          repeat_cnt_12;  /* +0x3c: key 0x12 auto-repeat counter */
  int32_t          repeat_cnt_11;  /* +0x40: key 0x11 auto-repeat counter */
  uint32_t         menu_cursor;    /* +0x44 */
  uint32_t         vtable;         /* +0x48: &DAT_105b2e98 */
} SvcScreenBase;

_Static_assert(offsetof(SvcScreenBase, svc_ctrl)      == 0x00, "SvcScreenBase.svc_ctrl");
_Static_assert(offsetof(SvcScreenBase, osd_ctx)       == 0x04, "SvcScreenBase.osd_ctx");
_Static_assert(offsetof(SvcScreenBase, draw_slots)    == 0x08, "SvcScreenBase.draw_slots");
_Static_assert(offsetof(SvcScreenBase, mode_flag)     == 0x30, "SvcScreenBase.mode_flag");
_Static_assert(offsetof(SvcScreenBase, event_ready)   == 0x31, "SvcScreenBase.event_ready");
_Static_assert(offsetof(SvcScreenBase, repeat_cnt_14) == 0x34, "SvcScreenBase.repeat_cnt_14");
_Static_assert(offsetof(SvcScreenBase, repeat_cnt_13) == 0x38, "SvcScreenBase.repeat_cnt_13");
_Static_assert(offsetof(SvcScreenBase, repeat_cnt_12) == 0x3c, "SvcScreenBase.repeat_cnt_12");
_Static_assert(offsetof(SvcScreenBase, repeat_cnt_11) == 0x40, "SvcScreenBase.repeat_cnt_11");
_Static_assert(offsetof(SvcScreenBase, menu_cursor)   == 0x44, "SvcScreenBase.menu_cursor");
_Static_assert(offsetof(SvcScreenBase, vtable)        == 0x48, "SvcScreenBase.vtable");
_Static_assert(sizeof(SvcScreenBase)                  == 0x4c, "SvcScreenBase size");

SvcScreenBase *svc_screen_base_new(SvcScreenBase *self);
void           svc_screen_base_delete(SvcScreenBase *self, uint flags);
uint32_t       svc_screen_base_stub_noop(uint32_t arg1);
void           svc_screen_base_on_exit(SvcScreenBase *self);
void           svc_screen_enable_display(SvcScreenBase *self);
void           svc_screen_disable_display(SvcScreenBase *self);
void           svc_screen_clear_osd(SvcScreenBase *self);
void           svc_screen_draw_text(SvcScreenBase *self, uint32_t row, uint32_t col,
                                    byte *text, uint16_t fg_color, uint16_t bg_color,
                                    char draw_mode);
uint32_t       svc_screen_key_repeat_14(SvcScreenBase *self, int *key_rec);
uint32_t       svc_screen_key_repeat_13(SvcScreenBase *self, int *key_rec);
uint32_t       svc_screen_key_repeat_12(SvcScreenBase *self, int *key_rec);
uint32_t       svc_screen_key_repeat_11(SvcScreenBase *self, int *key_rec);
void           svc_screen_reset_repeat(SvcScreenBase *self);
void           svc_screen_xor_cipher(SvcScreenBase *self, int src, int dst, int len);

#endif /* SVC_SCREEN_BASE_H */
