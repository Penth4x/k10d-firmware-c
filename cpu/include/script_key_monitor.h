#ifndef K10D_SCRIPT_KEY_MONITOR_H
#define K10D_SCRIPT_KEY_MONITOR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t script_key_monitor_get_instance(void);
void script_key_monitor_update(int param_1,int param_2);
uint32_t script_key_monitor_get_key_code(int param_1);
uint8_t script_key_monitor_is_matched(int param_1);
void script_key_monitor_clear_match(int param_1);
void script_key_monitor_arm(int param_1);
void script_key_monitor_disarm(int param_1);
uint8_t script_key_monitor_is_active(int param_1);
cls_105a8a1c * script_key_monitor_new(cls_105a8a1c *param_1);
void script_key_monitor_delete(uint32_t *param_1,uint param_2);

#endif /* K10D_SCRIPT_KEY_MONITOR_H */
