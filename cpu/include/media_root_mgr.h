/* ---------------------------------------------------------------------------
 * media_root_mgr.h — MediaRootMgr (vtable 0x105ab7d8, 0x14 bytes, singleton 0x10482f6e: top-level storage/DCF/USB/EXIF subsystem coordinator), 7 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef MEDIA_ROOT_MGR_H
#define MEDIA_ROOT_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t media_root_mgr_get_instance(void);
uint32_t media_root_mgr_init(cls_105ab7d8 *param_1);
void media_root_mgr_start(void);
void media_root_mgr_stop(void);
void media_root_mgr_diag_all(void);
cls_1059e380 * media_root_mgr_new(cls_105ab7d8 *obj);
void media_root_mgr_delete(cls_105ab7d8 *param_1,uint param_2);

#endif /* MEDIA_ROOT_MGR_H */
