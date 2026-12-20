/* ---------------------------------------------------------------------------
 * factory_test_host.h — FactoryTestHost (vtable 0x105a9ac8, 0x64 bytes, 21 methods)
 *
 * Factory production-line test jig task host (Units 163+164). Polls test-jig
 * command indices over GPIO/CPUCOM handshake, renders status text onto dual
 * 0x96000-byte OSD framebuffers, and dispatches commands 0x00..0x1f to Unit 165.
 * --------------------------------------------------------------------------- */
#ifndef FACTORY_TEST_HOST_H
#define FACTORY_TEST_HOST_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct FactoryTestHost {
  uint32_t vtable;             /* +0x00: 0x105a9ac8 */
  uint32_t iface_vtable;       /* +0x04: 0x105a9b00 */
  uint32_t task_ctx[4];        /* +0x08..+0x17: embedded task base (cls_105a2c1c) */
  uint32_t task_vtable;        /* +0x18: 0x105a9b18 */
  void    *cpucom_poll;        /* +0x1c: CpucomPollTimeout * from CpucomMgr+8 */
  void    *jig_pin_drv;        /* +0x20: dev 0x72 (factory test pin detect) */
  uint32_t dev_66;             /* +0x24: dev 0x66 */
  uint32_t dev_71;             /* +0x28: dev 0x71 */
  uint32_t dev_29;             /* +0x2c: dev 0x29 */
  uint32_t jig_bit_drv[5];     /* +0x30..+0x43: devs 0x47..0x4b (5-bit command bus) */
  uint8_t  cur_cmd;            /* +0x44: current latched test command (init 0xff) */
  uint8_t  pin_active;         /* +0x45: test pin active flag */
  uint8_t  pad_46[2];          /* +0x46..+0x47 */
  uint32_t unused_48;          /* +0x48 */
  uint32_t evflag[2];          /* +0x4c..+0x53: embedded cls_105a2af8 */
  uint32_t osd_drv;            /* +0x54: OsdDisplayDriver * (osd_blitter+4) */
  void    *osd_fb_a;           /* +0x58: 0x96000-byte OSD framebuffer A */
  void    *osd_fb_b;           /* +0x5c: 0x96000-byte OSD framebuffer B */
  uint32_t led_drv;            /* +0x60: dev 0x8e (status LED controller) */
} FactoryTestHost;

_Static_assert(offsetof(FactoryTestHost, vtable)       == 0x00, "FactoryTestHost.vtable");
_Static_assert(offsetof(FactoryTestHost, iface_vtable) == 0x04, "FactoryTestHost.iface_vtable");
_Static_assert(offsetof(FactoryTestHost, task_ctx)     == 0x08, "FactoryTestHost.task_ctx");
_Static_assert(offsetof(FactoryTestHost, task_vtable)  == 0x18, "FactoryTestHost.task_vtable");
_Static_assert(offsetof(FactoryTestHost, cpucom_poll)  == 0x1c, "FactoryTestHost.cpucom_poll");
_Static_assert(offsetof(FactoryTestHost, jig_pin_drv)  == 0x20, "FactoryTestHost.jig_pin_drv");
_Static_assert(offsetof(FactoryTestHost, jig_bit_drv)  == 0x30, "FactoryTestHost.jig_bit_drv");
_Static_assert(offsetof(FactoryTestHost, cur_cmd)      == 0x44, "FactoryTestHost.cur_cmd");
_Static_assert(offsetof(FactoryTestHost, pin_active)   == 0x45, "FactoryTestHost.pin_active");
_Static_assert(offsetof(FactoryTestHost, evflag)       == 0x4c, "FactoryTestHost.evflag");
_Static_assert(offsetof(FactoryTestHost, osd_drv)      == 0x54, "FactoryTestHost.osd_drv");
_Static_assert(offsetof(FactoryTestHost, osd_fb_a)     == 0x58, "FactoryTestHost.osd_fb_a");
_Static_assert(offsetof(FactoryTestHost, osd_fb_b)     == 0x5c, "FactoryTestHost.osd_fb_b");
_Static_assert(offsetof(FactoryTestHost, led_drv)      == 0x60, "FactoryTestHost.led_drv");
_Static_assert(sizeof(FactoryTestHost)                 == 0x64, "FactoryTestHost size");

FactoryTestHost *factory_test_host_new(FactoryTestHost *self);
void             factory_test_host_delete(FactoryTestHost *self, uint flags);
uint32_t         factory_test_host_init(FactoryTestHost *self);
uint32_t         factory_test_host_start(FactoryTestHost *self);
void             factory_test_host_stop(FactoryTestHost *self);
uint32_t         factory_test_host_on_event(FactoryTestHost *self, int event_id);
void             factory_test_host_task_loop(FactoryTestHost *self);
void             factory_test_host_enter_if_active(FactoryTestHost *self);
void             factory_test_host_trigger_and_wait(FactoryTestHost *self);
uint8_t          factory_test_host_check_pin(FactoryTestHost *self);
void             factory_test_host_led_on(FactoryTestHost *self, uint16_t led_id);
void             factory_test_host_led_off(FactoryTestHost *self, uint16_t led_id);
void             factory_test_host_alloc_osd(FactoryTestHost *self);
void             factory_test_host_free_osd(FactoryTestHost *self);
void             factory_test_host_clear_osd(FactoryTestHost *self);
void             factory_test_host_set_osd_mode(FactoryTestHost *self, int enable_readout);
void             factory_test_host_draw_text(FactoryTestHost *self, uint32_t row, uint32_t col,
                                             byte *text, uint16_t fg_color, uint16_t bg_color,
                                             char use_grid);
uint             factory_test_host_poll_cmd(FactoryTestHost *self);
uint32_t         factory_test_host_needs_rdy_wait(FactoryTestHost *self, void *cmd_id);
uint32_t         factory_test_host_is_valid_cmd(FactoryTestHost *self, uint32_t cmd_id);
void             factory_test_host_dispatch_cmd(FactoryTestHost *self, void *cmd_id);

#endif /* FACTORY_TEST_HOST_H */
