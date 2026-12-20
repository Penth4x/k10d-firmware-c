/* ---------------------------------------------------------------------------
 * fat_dev_ctx.h — FatDevCtx (vtable 0x105aae7c, 0x120 bytes, derives cls_105aae34), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DEV_CTX_H
#define FAT_DEV_CTX_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct FatDevCtx {
  uint8_t  base[0x11c];  /* +0x000: cls_105aae34 base subobject */
  uint32_t vtable;       /* +0x11c: vtable pointer (0x105aae7c) */
} FatDevCtx;

_Static_assert(offsetof(FatDevCtx, vtable) == 0x11c, "FatDevCtx.vtable");
_Static_assert(sizeof(FatDevCtx) == 0x120, "FatDevCtx size");

FatDevCtx *fat_dev_ctx_new(FatDevCtx *self);
void fat_dev_ctx_delete(FatDevCtx *self, uint flags);

#endif /* FAT_DEV_CTX_H */
