/* ---------------------------------------------------------------------------
 * dcf_media_mgr.h — DcfMediaMgr (vtable 0x105aa9dc, 0x08 bytes, singleton 0x800487ec: owns SD/DCF media handler cls_105aa8bc), 7 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_MEDIA_MGR_H
#define DCF_MEDIA_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t dcf_media_mgr_get_instance(void);
uint32_t dcf_media_mgr_init(void *param_1);
void dcf_media_mgr_start(cls_105aa9dc *param_1);
void dcf_media_mgr_stop(cls_105aa9dc *param_1);
void dcf_media_mgr_diag_stack(cls_105aa9dc *param_1);
cls_1059e380 * dcf_media_mgr_new(cls_105aa9dc *param_1);
void dcf_media_mgr_delete(cls_105aa9dc *param_1,uint param_2);

#endif /* DCF_MEDIA_MGR_H */
