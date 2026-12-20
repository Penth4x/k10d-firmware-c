/* ---------------------------------------------------------------------------
 * dcf_subsystem.h — DcfSubsystem (vtable 0x105aadb0, 0x0c bytes, singleton 0x80048804: DCF/media subsystem manager), 7 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_SUBSYSTEM_H
#define DCF_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t dcf_subsystem_get_instance(void);
void dcf_subsystem_init(cls_105aadb0 *param_1);
void dcf_subsystem_start(cls_105aadb0 *param_1);
void dcf_subsystem_stop(cls_105aadb0 *param_1);
void dcf_subsystem_reset_all(void);
cls_1059e380 * dcf_subsystem_new(cls_105aadb0 *param_1);
void dcf_subsystem_delete(cls_105aadb0 *param_1,uint param_2);

#endif /* DCF_SUBSYSTEM_H */
