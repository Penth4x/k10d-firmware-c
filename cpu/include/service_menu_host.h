/* ---------------------------------------------------------------------------
 * service_menu_host.h — ServiceMenuHost task (vtable 0x105b2b70, 0xac bytes, 26 methods)
 *
 * Service/factory menu host task owning dual 0x96000-byte OSD framebuffers,
 * embedded KeyRecord (+0x5c), RTOS eventflag (+0x48), timer (+0x40), and active
 * SvcScreenBase dispatch pointer (+0x54) across Units 178-180.
 * --------------------------------------------------------------------------- */
#ifndef SERVICE_MENU_HOST_H
#define SERVICE_MENU_HOST_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "key_record.h"
#include "rtos_alarm.h"

typedef struct ServiceMenuHost {
  uint32_t     vtable;         /* +0x00: &DAT_105b2b70 */
  uint32_t     sub_vt_04;      /* +0x04: &DAT_105b2c30 */
  int32_t      boot_mode;      /* +0x08: 0=FwVer, 1=Modset, 2=U187, 3=U184 */
  uint8_t      base_pad_0c[0x0c]; /* +0x0c..+0x17 */
  uint32_t     sub_vt_18;      /* +0x18: &DAT_105b2c50 */
  cls_105a2c1c task;           /* +0x1c..+0x2f: RTOS task (sub_vt @ +0x2c = 0x105b2c80) */
  uint32_t     sub_vt_30;      /* +0x30: &DAT_105b2c98 */
  uint32_t     sub_vt_34;      /* +0x34: &DAT_105b2cb8 */
  uint8_t      base_pad_38[8]; /* +0x38..+0x3f */
  RtosAlarm    timer;          /* +0x40..+0x47: timer (sub_vt @ +0x44 = 0x105b2cf8) */
  cls_105a2af8 evflag;         /* +0x48..+0x4f: RTOS eventflag (bit0=exit, bit2=key) */
  uint8_t      timer_fired;    /* +0x50 */
  uint8_t      _pad_51[3];     /* +0x51..+0x53 */
  void        *active_screen;  /* +0x54: active SvcScreenBase* */
  uint8_t      state_58;       /* +0x58 */
  uint8_t      _pad_59[3];     /* +0x59..+0x5b */
  KeyRecord    key_record;     /* +0x5c..+0x9b: embedded 0x40-byte KeyRecord */
  uint8_t      screen_ready;   /* +0x9c */
  uint8_t      _pad_9d[3];     /* +0x9d..+0x9f */
  void        *osd_ctx;        /* +0xa0: osd_blitter_get_sensor() + 4 */
  void        *fb_front;       /* +0xa4: 0x96000-byte OSD buffer 0 */
  void        *fb_back;        /* +0xa8: 0x96000-byte OSD buffer 1 */
} ServiceMenuHost;

_Static_assert(offsetof(ServiceMenuHost, vtable)        == 0x00, "ServiceMenuHost.vtable");
_Static_assert(offsetof(ServiceMenuHost, boot_mode)     == 0x08, "ServiceMenuHost.boot_mode");
_Static_assert(offsetof(ServiceMenuHost, task)          == 0x1c, "ServiceMenuHost.task");
_Static_assert(offsetof(ServiceMenuHost, timer)         == 0x40, "ServiceMenuHost.timer");
_Static_assert(offsetof(ServiceMenuHost, evflag)        == 0x48, "ServiceMenuHost.evflag");
_Static_assert(offsetof(ServiceMenuHost, timer_fired)   == 0x50, "ServiceMenuHost.timer_fired");
_Static_assert(offsetof(ServiceMenuHost, active_screen) == 0x54, "ServiceMenuHost.active_screen");
_Static_assert(offsetof(ServiceMenuHost, key_record)    == 0x5c, "ServiceMenuHost.key_record");
_Static_assert(offsetof(ServiceMenuHost, screen_ready)  == 0x9c, "ServiceMenuHost.screen_ready");
_Static_assert(offsetof(ServiceMenuHost, osd_ctx)       == 0xa0, "ServiceMenuHost.osd_ctx");
_Static_assert(offsetof(ServiceMenuHost, fb_front)      == 0xa4, "ServiceMenuHost.fb_front");
_Static_assert(offsetof(ServiceMenuHost, fb_back)       == 0xa8, "ServiceMenuHost.fb_back");
_Static_assert(sizeof(ServiceMenuHost)                  == 0xac, "ServiceMenuHost size");

ServiceMenuHost *svc_menu_host_new(ServiceMenuHost *self);
void             svc_menu_host_delete(ServiceMenuHost *self, uint flags);
uint32_t         svc_menu_host_init(ServiceMenuHost *self);
uint32_t         svc_menu_host_stub_true_a(void);
uint32_t         svc_menu_host_stub_noop_a(uint32_t arg1);
uint32_t         svc_menu_host_stub_true_b(void);
uint32_t         svc_menu_host_stub_true_c(void);
uint8_t          svc_menu_host_is_ready(ServiceMenuHost *self);
uint32_t         svc_menu_host_post_keys(ServiceMenuHost *self, const KeyRecord *src);
uint32_t         svc_menu_host_stub_false(void);
int              svc_menu_host_check_modset(ServiceMenuHost *self, uint32_t *out_exists);
uint32_t         svc_menu_host_check_konami(ServiceMenuHost *self, int *key_event);
void             svc_menu_host_set_timer_flag(ServiceMenuHost *self);
void             svc_menu_host_request_exit(ServiceMenuHost *self);
uint32_t         svc_menu_host_stub_noop_b(uint32_t arg1);
uint32_t         svc_menu_host_stub_noop_c(uint32_t arg1);
uint32_t         svc_menu_host_stub_noop_d(uint32_t arg1);
void             svc_menu_host_task_loop(ServiceMenuHost *self);
uint32_t         svc_menu_host_stub_noop_e(uint32_t arg1);
void             svc_menu_host_enter_mode(ServiceMenuHost *self, int mode);
void             svc_menu_host_free_fbs(ServiceMenuHost *self, uint32_t unused_arg);
bool             svc_menu_host_start_timer(ServiceMenuHost *self, int timeout_ms);
void             svc_menu_host_stop_timer(ServiceMenuHost *self);
uint32_t         svc_menu_host_dispatch_event(ServiceMenuHost *self, uint32_t event_type, uint32_t event_data);
void             svc_menu_host_setup_osd(ServiceMenuHost *self);
void             svc_menu_host_clear_osd(ServiceMenuHost *self);

uint32_t svc_menu_host_stub_false_b(void);
uint32_t svc_menu_host_stub_noop_f(uint32_t param_1);
uint32_t svc_menu_host_stub_noop_g(uint32_t param_1);
uint32_t svc_menu_host_stub_noop_h(uint32_t param_1);
uint32_t svc_menu_host_stub_noop_i(uint32_t param_1);
uint32_t svc_menu_host_stub_noop_j(uint32_t param_1);

#endif /* SERVICE_MENU_HOST_H */
