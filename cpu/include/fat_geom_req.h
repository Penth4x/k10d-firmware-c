/* ---------------------------------------------------------------------------
 * fat_geom_req.h — FatGeomReq (0x18-byte geometry request record), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_GEOM_REQ_H
#define FAT_GEOM_REQ_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

/* 0x18-byte FAT volume geometry request record. */
typedef struct FatGeomReq {
  uint32_t w0;   /* +0x00 */
  uint32_t w4;   /* +0x04 (default 1) */
  uint16_t h8;   /* +0x08 */
  uint16_t ha;   /* +0x0a */
  uint32_t wc;   /* +0x0c */
  uint32_t w10;  /* +0x10 */
  uint32_t w14;  /* +0x14 */
} FatGeomReq;

_Static_assert(offsetof(FatGeomReq, ha) == 0x0a, "FatGeomReq.ha");
_Static_assert(sizeof(FatGeomReq) == 0x18, "FatGeomReq size");

void fat_geom_req_new(FatGeomReq *self);
void fat_geom_req_delete(FatGeomReq *self, uint flags);

#endif /* FAT_GEOM_REQ_H */
