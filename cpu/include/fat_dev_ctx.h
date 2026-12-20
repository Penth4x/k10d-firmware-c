/* ---------------------------------------------------------------------------
 * fat_dev_ctx.h — FatDevCtx (vtable 0x105aae7c, 0x120 bytes, derives cls_105aae34), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DEV_CTX_H
#define FAT_DEV_CTX_H

#include "frv_intrinsics.h"
#include "structs.h"

int fat_dev_ctx_new(cls_105aae7c *param_1);
void fat_dev_ctx_delete(cls_105aae7c *param_1,uint param_2);

#endif /* FAT_DEV_CTX_H */
