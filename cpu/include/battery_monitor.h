#ifndef K10D_BATTERY_MONITOR_H
#define K10D_BATTERY_MONITOR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * battery_monitor_new(uint32_t *param_1);
void battery_monitor_delete(cls_105b6e5c *param_1,uint param_2);
uint32_t battery_monitor_init(cls_105b6e5c *param_1);
uint32_t battery_monitor_is_ready(void);
uint32_t battery_monitor_shutdown(uint32_t param_1);
uint32_t battery_monitor_on_event_noop(void);
uint32_t battery_monitor_on_batt_event(cls_105b6e5c *param_1,int param_2);
uint32_t battery_monitor_on_batt_reply(cls_105b6e5c *param_1,int param_2);
uint32_t battery_monitor_set_listener(void *param_1,uint32_t param_2);
void battery_monitor_set_muted(int param_1,uint8_t param_2);
uint8_t battery_monitor_is_muted(int param_1);
uint32_t battery_monitor_get_active_level(int param_1);
uint32_t battery_monitor_get_body_level(int param_1);
uint32_t battery_monitor_get_grip_level(int param_1);
uint32_t battery_monitor_get_power_source(int param_1);
int battery_monitor_poll_sync(int param_1);

#endif /* K10D_BATTERY_MONITOR_H */
