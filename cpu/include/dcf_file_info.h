/* ---------------------------------------------------------------------------
 * dcf_file_info.h — DcfFileInfo (vtable 0x105aadf4 @+0x11c, 0x130 bytes, derives DcfFileInfoBase), 3 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_FILE_INFO_H
#define DCF_FILE_INFO_H

#include "frv_intrinsics.h"
#include "structs.h"

int dcf_file_info_new(cls_105aadf4 *param_1);
void dcf_file_info_delete(cls_105aadf4 *param_1,uint param_2);
void dcf_file_info_reset(cls_105aadf4 *param_1);

#endif /* DCF_FILE_INFO_H */
