/* ---------------------------------------------------------------------------
 * dcf_host_handler_mgr.h — DcfHostHandlerMgr (vtable 0x105aabd0, 0x08 bytes, singleton 0x800487f8: owns DcfHostHandler), 7 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_HOST_HANDLER_MGR_H
#define DCF_HOST_HANDLER_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t dcf_host_handler_mgr_get_instance(void);
void dcf_host_handler_mgr_init(cls_105aabd0 *param_1);
void dcf_host_handler_mgr_start(cls_105aabd0 *param_1);
void dcf_host_handler_mgr_stop(cls_105aabd0 *param_1);
void dcf_host_handler_mgr_diag_stack(cls_105aabd0 *param_1);
cls_1059e380 * dcf_host_handler_mgr_new(cls_105aabd0 *param_1);
void dcf_host_handler_mgr_delete(cls_105aabd0 *param_1,uint param_2);

#endif /* DCF_HOST_HANDLER_MGR_H */
