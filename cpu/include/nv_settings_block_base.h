/* ---------------------------------------------------------------------------
 * nv_settings_block_base.h — NvSettingsBlockBase (vtable 0x105ab830, 0x04 bytes: abstract base of all 32 NV flash settings blocks), 6 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef NV_SETTINGS_BLOCK_BASE_H
#define NV_SETTINGS_BLOCK_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"

void nv_settings_block_base_new(cls_105ab830 *this);
void nv_settings_block_base_delete(cls_105ab830 *param_1, uint param_2);
uint32_t nv_settings_block_base_verify(void);
uint32_t nv_settings_block_base_is_dirty(void);
uint32_t nv_settings_block_base_reset(uint32_t param_1);
uint32_t nv_settings_block_base_get_status(void);

#endif /* NV_SETTINGS_BLOCK_BASE_H */
