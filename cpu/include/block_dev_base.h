/* ---------------------------------------------------------------------------
 * block_dev_base.h — BlockDevBase (vtable 0x105ab600, 0x1c bytes: abstract 512-byte block device interface), 15 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef BLOCK_DEV_BASE_H
#define BLOCK_DEV_BASE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct BlockDevBase {
  uint32_t field_0x0;     /* +0x00: base cls_105a1798 header word */
  uint32_t vtable;        /* +0x04: primary vtable (0x105ab600) */
  uint32_t iface_vtable;  /* +0x08: secondary vtable (0x105ab678) */
  uint8_t  _tail[0x10];   /* +0x0c..+0x1b */
} BlockDevBase;

_Static_assert(offsetof(BlockDevBase, vtable) == 0x04, "BlockDevBase.vtable");
_Static_assert(offsetof(BlockDevBase, iface_vtable) == 0x08, "BlockDevBase.iface_vtable");
_Static_assert(sizeof(BlockDevBase) == 0x1c, "BlockDevBase size");

BlockDevBase *block_dev_base_new(BlockDevBase *self, uint32_t param_2);
void block_dev_base_delete(BlockDevBase *self, uint flags);
uint32_t block_dev_base_slot_2(void);
uint32_t block_dev_base_slot_3(void);
BlockDevBase *block_dev_base_slot_4(BlockDevBase *self);
BlockDevBase *block_dev_base_slot_5(BlockDevBase *self);
uint32_t block_dev_base_slot_6(void);
uint32_t block_dev_base_slot_7(void);
uint32_t block_dev_base_slot_8(void);
uint32_t block_dev_base_slot_9(void);
uint32_t block_dev_base_slot_10(void);
BlockDevBase *block_dev_base_slot_11(BlockDevBase *self);
uint32_t block_dev_base_get_capacity(void);
uint32_t block_dev_base_get_sector_size(void);
uint32_t block_dev_base_is_write_protected(void);

#endif /* BLOCK_DEV_BASE_H */
