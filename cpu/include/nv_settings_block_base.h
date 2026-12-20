/* ---------------------------------------------------------------------------
 * nv_settings_block_base.h — NvSettingsBlockBase (vtable 0x105ab830, 0x04 bytes: abstract base of all 32 NV flash settings blocks), 6 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef NV_SETTINGS_BLOCK_BASE_H
#define NV_SETTINGS_BLOCK_BASE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct NvSettingsBlockBase {
  uint32_t vtable;  /* +0x00: &DAT_105ab830 */
} NvSettingsBlockBase;

_Static_assert(sizeof(NvSettingsBlockBase) == 0x04, "NvSettingsBlockBase size");

void nv_settings_block_base_new(NvSettingsBlockBase *self);
void nv_settings_block_base_delete(NvSettingsBlockBase *self, uint flags);
uint32_t nv_settings_block_base_verify(void);
uint32_t nv_settings_block_base_is_dirty(void);
uint32_t nv_settings_block_base_reset(uint32_t param_1);
uint32_t nv_settings_block_base_get_status(void);

#endif /* NV_SETTINGS_BLOCK_BASE_H */
