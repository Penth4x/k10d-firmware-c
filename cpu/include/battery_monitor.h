#ifndef K10D_BATTERY_MONITOR_H
#define K10D_BATTERY_MONITOR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "cpucom_batt_channel.h"
#include <stddef.h>
#include <stdint.h>

typedef struct BatteryMonitor {
    uint32_t vtable;            /* +0x00 (0x105b6e5c, derives cls_1059e4e0) */
    uint32_t vtable_listener;   /* +0x04 (0x105b6e9c, derives cls_1059e458) */
    uint32_t vtable_reply;      /* +0x08 (0x105b6ebc, derives cls_1059e478) */
    uint8_t *batt_buf;          /* +0x0c (6B heap buffer holding CpucomBattInfo payload) */
    CpucomBattChannel *batt_ch; /* +0x10 */
    void *listener;             /* +0x14 */
    uint8_t muted;              /* +0x18 */
    uint8_t pad_19[3];          /* +0x19..+0x1b */
    cls_105a2af8 ack_flg;       /* +0x1c..+0x23 (8B event flag for sync poll) */
} BatteryMonitor;

_Static_assert(sizeof(BatteryMonitor) == 0x24, "BatteryMonitor size");
_Static_assert(offsetof(BatteryMonitor, batt_buf) == 0x0c, "BatteryMonitor.batt_buf");
_Static_assert(offsetof(BatteryMonitor, batt_ch) == 0x10, "BatteryMonitor.batt_ch");
_Static_assert(offsetof(BatteryMonitor, listener) == 0x14, "BatteryMonitor.listener");
_Static_assert(offsetof(BatteryMonitor, muted) == 0x18, "BatteryMonitor.muted");
_Static_assert(offsetof(BatteryMonitor, ack_flg) == 0x1c, "BatteryMonitor.ack_flg");

BatteryMonitor *battery_monitor_new(BatteryMonitor *self);
void battery_monitor_delete(BatteryMonitor *self, uint param_2);
uint32_t battery_monitor_init(BatteryMonitor *self);
uint32_t battery_monitor_is_ready(void);
uint32_t battery_monitor_shutdown(uint32_t param_1);
uint32_t battery_monitor_on_event_noop(void);
uint32_t battery_monitor_on_batt_event(BatteryMonitor *self, int param_2);
uint32_t battery_monitor_on_batt_reply(BatteryMonitor *self, int param_2);
uint32_t battery_monitor_set_listener(BatteryMonitor *self, uint32_t param_2);
void battery_monitor_set_muted(BatteryMonitor *self, uint8_t param_2);
uint8_t battery_monitor_is_muted(BatteryMonitor *self);
uint32_t battery_monitor_get_active_level(BatteryMonitor *self);
uint32_t battery_monitor_get_body_level(BatteryMonitor *self);
uint32_t battery_monitor_get_grip_level(BatteryMonitor *self);
uint32_t battery_monitor_get_power_source(BatteryMonitor *self);
int battery_monitor_poll_sync(BatteryMonitor *self);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint32_t * cls_105b6e5c_new(uint32_t *param_1);
void cls_105b6e5c_delete(cls_105b6e5c *param_1,uint param_2);
uint32_t init_object_with_heap_buffer_104aa552(cls_105b6e5c *param_1);
uint32_t return_one_stub_104aa5be(void);
uint32_t handle_event_0x90001(cls_105b6e5c *param_1,int param_2);
uint32_t handle_event_0x1020002(cls_105b6e5c *param_1,int param_2);
uint32_t set_field_at_offset_0x14_104aa6e2(void *param_1,uint32_t param_2);
void store_byte_at_offset_0x18(int param_1,uint8_t param_2);
uint8_t read_byte_at_offset_0x18_104aa6f0(int param_1);
uint32_t dispatch_class_state_two_or_three(int param_1);
uint32_t query_class_property_value(int param_1);
uint32_t query_class_state_value_104aa7c2(int param_1);
uint32_t query_class_state_value_104aa82c(int param_1);
int send_command_and_wait_ack(int param_1);

#endif /* K10D_BATTERY_MONITOR_H */
