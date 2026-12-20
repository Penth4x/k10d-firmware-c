/* ---------------------------------------------------------------------------
 * fat_dev_iface.h — FatDevIface (vtable 0x105aae4c, 0x04 bytes), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DEV_IFACE_H
#define FAT_DEV_IFACE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct FatDevIface {
  uint32_t vtable;  /* +0x00: vtable pointer (0x105aae4c) */
} FatDevIface;

_Static_assert(sizeof(FatDevIface) == 4, "FatDevIface size");

void fat_dev_iface_new(FatDevIface *self);
void fat_dev_iface_delete(FatDevIface *self, uint flags);

#endif /* FAT_DEV_IFACE_H */
