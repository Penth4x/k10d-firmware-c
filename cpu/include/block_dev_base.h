/* ---------------------------------------------------------------------------
 * block_dev_base.h — BlockDevBase (vtable 0x105ab600, 0x1c bytes: abstract 512-byte block device interface), 15 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef BLOCK_DEV_BASE_H
#define BLOCK_DEV_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"

int block_dev_base_new(cls_105ab600 *param_1,uint32_t param_2);
void block_dev_base_delete(cls_105ab600 *param_1,uint param_2);
uint32_t block_dev_base_slot_2(void);
uint32_t block_dev_base_slot_3(void);
uint32_t block_dev_base_slot_4(uint32_t param_1);
uint32_t block_dev_base_slot_5(uint32_t param_1);
uint32_t block_dev_base_slot_6(void);
uint32_t block_dev_base_slot_7(void);
uint32_t block_dev_base_slot_8(void);
uint32_t block_dev_base_slot_9(void);
uint32_t block_dev_base_slot_10(void);
uint32_t block_dev_base_slot_11(uint32_t param_1);
uint32_t block_dev_base_get_capacity(void);
uint32_t block_dev_base_get_sector_size(void);
uint32_t block_dev_base_is_write_protected(void);

#endif /* BLOCK_DEV_BASE_H */
