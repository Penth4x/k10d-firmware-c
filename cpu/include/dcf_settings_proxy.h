/* ---------------------------------------------------------------------------
 * dcf_settings_proxy.h — DcfSettingsProxy (vtable 0x105ab808, 0x08 bytes, singleton 0x80048870: DCF adapter onto CameraSettingsStore), 17 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef DCF_SETTINGS_PROXY_H
#define DCF_SETTINGS_PROXY_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t dcf_settings_proxy_get_instance(void);
uint32_t dcf_settings_proxy_init(void *param_1,uint32_t *param_2);
uint32_t dcf_settings_proxy_start(void);
uint32_t dcf_settings_proxy_stop(uint32_t param_1);
void dcf_settings_proxy_set_file_num(int param_1, uint32_t param_x1);
uint32_t dcf_settings_proxy_get_file_num(int param_1);
bool dcf_settings_proxy_is_folder_date_mode(int param_1);
bool dcf_settings_proxy_is_file_num_mem_on(int param_1);
bool dcf_settings_proxy_is_color_srgb(int param_1);
uint32_t dcf_settings_proxy_get_slot_field_a(int param_1,uint32_t param_2);
uint32_t dcf_settings_proxy_get_slot_field_b(int param_1,uint32_t param_2);
uint32_t dcf_settings_proxy_get_slot_field_c(int param_1,uint32_t param_2);
void dcf_settings_proxy_set_slot_value(int param_1,uint32_t param_2,uint16_t param_3);
uint32_t dcf_settings_proxy_get_slot_state(int param_1,uint32_t param_2);
bool dcf_settings_proxy_map_slot(uint32_t param_1,int param_2);
uint32_t * dcf_settings_proxy_new(uint32_t *param_1);
void dcf_settings_proxy_delete(cls_105ab808 *param_1, uint param_2);

#endif /* DCF_SETTINGS_PROXY_H */
