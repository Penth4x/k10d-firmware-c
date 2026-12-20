/* ---------------------------------------------------------------------------
 * fat_geom_req.h — FatGeomReq (0x18-byte geometry request record), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_GEOM_REQ_H
#define FAT_GEOM_REQ_H

#include "frv_intrinsics.h"
#include "structs.h"

void fat_geom_req_new(uint32_t *param_1);
void fat_geom_req_delete(void *param_1,uint param_2);

#endif /* FAT_GEOM_REQ_H */
