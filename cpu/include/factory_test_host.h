/* ---------------------------------------------------------------------------
 * factory_test_host.h — FactoryTestHost (vtable 0x105a9ac8, 0x64 bytes, 81 methods)
 *
 * Factory production-line test jig task host (Units 163-166). Polls test-jig
 * command indices over GPIO/CPUCOM handshake, renders status text onto dual
 * 0x96000-byte OSD framebuffers, and runs PCB bed-of-nails tests 10..38.
 * --------------------------------------------------------------------------- */
#ifndef FACTORY_TEST_HOST_H
#define FACTORY_TEST_HOST_H

#include "structs.h"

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
  uint32_t jig_ack_drv;        /* +0x24: dev 0x66 (jig handshake ack pin) */
  uint32_t jig_rdy_drv;        /* +0x28: dev 0x71 (jig ready/advance pin) */
  uint32_t jig_result_drv;     /* +0x2c: dev 0x29 (jig pass/fail blink pin) */
  uint32_t jig_bit_drv[5];     /* +0x30..+0x43: devs 0x47..0x4b (5-bit command bus) */
  uint8_t  cur_cmd;            /* +0x44: current latched test command (init 0xff) */
  uint8_t  pin_active;         /* +0x45: test pin active flag */
  uint8_t  pad_46[2];          /* +0x46..+0x47 */
  uint32_t rdy_state;          /* +0x48: rdy-pin debounce state (0/1/2) */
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


/* Units 165-166: jig GPIO helpers, PCB tests 10..38, CPUCOM helpers & base dtors */
void factory_test_host_init_jig_pins(FactoryTestHost *self);
void factory_test_host_cfg_pin_input(FactoryTestHost *self);
void factory_test_host_read_ack_pin(FactoryTestHost *self);
void factory_test_host_set_ack_pin(FactoryTestHost *self);
void factory_test_host_clear_ack_pin(FactoryTestHost *self);
void factory_test_host_cfg_ack_input(FactoryTestHost *self);
void factory_test_host_cfg_ack_output(FactoryTestHost *self);
uint factory_test_host_read_rdy_pin(FactoryTestHost *self);
void factory_test_host_set_rdy_pin(FactoryTestHost *self);
void factory_test_host_clear_rdy_pin(FactoryTestHost *self);
void factory_test_host_cfg_rdy_input(FactoryTestHost *self);
void factory_test_host_cfg_rdy_output(FactoryTestHost *self);
void factory_test_host_read_result_pin(FactoryTestHost *self);
void factory_test_host_set_result_pin(FactoryTestHost *self);
void factory_test_host_clear_result_pin(FactoryTestHost *self);
void factory_test_host_cfg_result_input(FactoryTestHost *self);
void factory_test_host_cfg_result_output(FactoryTestHost *self);
void factory_test_host_cfg_bus_input(FactoryTestHost *self);
void factory_test_host_cfg_bus_output(FactoryTestHost *self);
byte factory_test_host_read_bus_bits(FactoryTestHost *self);
void factory_test_host_write_bus_bits(FactoryTestHost *self,uint bits);
void factory_test_host_set_rdy_state(FactoryTestHost *self,uint32_t state);
uint32_t factory_test_host_get_rdy_state(FactoryTestHost *self);
void factory_test_host_poll_rdy_edge(FactoryTestHost *self);
void factory_test_host_wait_rdy_pulse(FactoryTestHost *self,int blink_result);
void factory_test_host_test_10_rtc1(FactoryTestHost *self);
void factory_test_host_test_11_sd_card(FactoryTestHost *self,uint32_t unused2, uint32_t unused3, void *unused4);
void factory_test_host_test_12_eeprom(FactoryTestHost *self);
void factory_test_host_test_13_sdram(FactoryTestHost *self);
void factory_test_host_test_14_flash_memory(FactoryTestHost *self);
void factory_test_host_test_15_cpu_port1(FactoryTestHost *self);
void factory_test_host_test_16_cpu_port2(FactoryTestHost *self);
void factory_test_host_test_17_dpu_in1(FactoryTestHost *self);
void factory_test_host_test_18_dpu_in2(FactoryTestHost *self);
void factory_test_host_test_19_dpu_in3(FactoryTestHost *self);
void factory_test_host_test_20_dpu_in4(FactoryTestHost *self);
void factory_test_host_test_21_dpu_in5(FactoryTestHost *self);
void factory_test_host_test_22_dpu_in6(FactoryTestHost *self);
void factory_test_host_test_23_dpu_in7(FactoryTestHost *self);
void factory_test_host_test_24_dpu_in8(FactoryTestHost *self);
void factory_test_host_test_25_dpu_in9(FactoryTestHost *self);
void factory_test_host_test_26_dpu_in10(FactoryTestHost *self);
void factory_test_host_test_27_dpu_out1(FactoryTestHost *self);
void factory_test_host_test_28_dpu_out2(FactoryTestHost *self);
void factory_test_host_test_29_dpu_analog(FactoryTestHost *self);
void factory_test_host_test_30_sric_out1(FactoryTestHost *self);
void factory_test_host_test_31_sric_out2(FactoryTestHost *self);
void factory_test_host_test_32_sric_in1(FactoryTestHost *self);
void factory_test_host_test_33_sric_in2(FactoryTestHost *self);
void factory_test_host_test_34_afe(FactoryTestHost *self);
void factory_test_host_test_35_o300_sdled(FactoryTestHost *self);
void factory_test_host_test_36_flash_init(FactoryTestHost *self);
void factory_test_host_test_37_eep_init(FactoryTestHost *self);
void factory_test_host_test_38_rtc2(FactoryTestHost *self);
uint factory_test_host_run_sdram_selftest(FactoryTestHost *self);
uint32_t factory_test_host_send_cpucom_cmd(FactoryTestHost *self,uint8_t cmd_id);
uint32_t factory_test_host_exit_cam_test_mode(FactoryTestHost *self);
void factory_test_host_set_cam_test_mode(FactoryTestHost *self,int enable);
void factory_test_iface_base_delete(cls_1059e2e0 *param_1,uint param_2);
void factory_test_task_base_delete(void *self_raw, uint flags);

#endif /* FACTORY_TEST_HOST_H */
