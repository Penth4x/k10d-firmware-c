/* ---------------------------------------------------------------------------
 * format_service.h — FormatService (vtable 0x105ab560, 0x30 bytes: dispatches volume format across FatNullFormatter / Fat16Formatter / SdCardFormatter), 10 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef FORMAT_SERVICE_H
#define FORMAT_SERVICE_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * format_service_new(uint32_t *param_1);
void format_service_delete(cls_105ab560 *param_1, uint param_2);
uint32_t format_service_init(void *param_1,uint32_t *param_2);
uint32_t format_service_start(void);
void format_service_stop(int param_1);
uint32_t format_service_on_event(int param_1,int param_2,uint32_t param_3);
void format_service_run_format(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t format_service_format_drive(int param_1, uint32_t param_x1);
uint32_t format_service_notify_progress(int param_1,int param_2);
uint32_t format_service_get_formatter(int param_1,int param_2);

#endif /* FORMAT_SERVICE_H */
