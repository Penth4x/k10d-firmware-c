/* ---------------------------------------------------------------------------
 * dcf_settings_proxy.h — DcfSettingsProxy (vtable 0x105ab808, 0x08 bytes, singleton 0x80048870: DCF adapter onto CameraSettingsStore), 17 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef DCF_SETTINGS_PROXY_H
#define DCF_SETTINGS_PROXY_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "camera_settings_store.h"

typedef struct DcfSettingsProxy {
  uint32_t vtable;  /* +0x00: 0x105ab808 (derives cls_1059e4e0) */
  CameraSettingsStore *store;   /* +0x04: CameraSettingsStore * */
} DcfSettingsProxy;

_Static_assert(offsetof(DcfSettingsProxy, store) == 0x04, "DcfSettingsProxy.store");
_Static_assert(sizeof(DcfSettingsProxy) == 0x08, "DcfSettingsProxy size");

uint32_t dcf_settings_proxy_get_instance(void);
uint32_t dcf_settings_proxy_init(DcfSettingsProxy *self, uint32_t *store_ptr);
uint32_t dcf_settings_proxy_start(void);
uint32_t dcf_settings_proxy_stop(uint32_t param_1);
void dcf_settings_proxy_set_file_num(DcfSettingsProxy *self, uint32_t file_num);
uint32_t dcf_settings_proxy_get_file_num(DcfSettingsProxy *self);
bool dcf_settings_proxy_is_folder_date_mode(DcfSettingsProxy *self);
bool dcf_settings_proxy_is_file_num_mem_on(DcfSettingsProxy *self);
bool dcf_settings_proxy_is_color_srgb(DcfSettingsProxy *self);
uint32_t dcf_settings_proxy_get_slot_field_a(DcfSettingsProxy *self, uint32_t slot);
uint32_t dcf_settings_proxy_get_slot_field_b(DcfSettingsProxy *self, uint32_t slot);
uint32_t dcf_settings_proxy_get_slot_field_c(DcfSettingsProxy *self, uint32_t slot);
void dcf_settings_proxy_set_slot_value(DcfSettingsProxy *self, uint32_t slot, uint16_t value);
uint32_t dcf_settings_proxy_get_slot_state(DcfSettingsProxy *self, uint32_t slot);
bool dcf_settings_proxy_map_slot(DcfSettingsProxy *self, int slot);
DcfSettingsProxy *dcf_settings_proxy_new(DcfSettingsProxy *self);
void dcf_settings_proxy_delete(DcfSettingsProxy *self, uint flags);

#endif /* DCF_SETTINGS_PROXY_H */
