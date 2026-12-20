/* ---------------------------------------------------------------------------
 * rom_product_info.h — RomProductInfo (ROM header 0x1000006a..0x100000ab: K10D model/DCF prefix getters), 9 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef ROM_PRODUCT_INFO_H
#define ROM_PRODUCT_INFO_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t rom_info_get_model_id();
uint32_t rom_info_get_hw_rev_a();
uint32_t rom_info_get_hw_rev_b();
uint32_t rom_info_get_model_name();
uint32_t rom_info_get_device_type();
uint16_t rom_info_get_dcf_version(uint32_t param_x0);
uint32_t rom_info_get_dcf_dir_suffix(uint32_t param_x0);
uint32_t rom_info_get_srgb_prefix(void);
uint32_t rom_info_get_adobergb_prefix(uint32_t param_x0);

#endif /* ROM_PRODUCT_INFO_H */
