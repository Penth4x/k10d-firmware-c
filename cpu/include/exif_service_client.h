#ifndef K10D_EXIF_SERVICE_CLIENT_H
#define K10D_EXIF_SERVICE_CLIENT_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * exif_service_client_new(uint32_t *param_1);
void exif_service_client_delete(cls_105b6938 *param_1,uint param_2);
uint32_t exif_service_client_is_ready(void);
uint32_t exif_service_client_is_valid(void);
void exif_service_client_shutdown(cls_105b6938 *param_1);
void exif_service_client_post_write_capture(cls_105b6938 *param_1,uint32_t param_2,uint32_t param_3);
void exif_service_client_get_write_hdr_size(cls_105b6938 *param_1,uint32_t param_2);
void exif_service_client_post_file_read(cls_105b6938 *param_1,uint32_t param_2,uint32_t param_3);
void exif_service_client_post_edit_req(cls_105b6938 *param_1,uint32_t param_2,uint32_t param_3);
void exif_service_client_ensure_write_task(int param_1);
void exif_service_client_ensure_file_task(int param_1);
void exif_service_client_ensure_edit_task(int param_1);

#endif /* K10D_EXIF_SERVICE_CLIENT_H */
