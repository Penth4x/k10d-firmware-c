#ifndef K10D_EXIF_SERVICE_CLIENT_H
#define K10D_EXIF_SERVICE_CLIENT_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>
#include "exif_file_task.h"
#include "exif_write_task.h"

typedef struct ExifServiceClient {
    uint32_t vtable;           /* +0x00 (0x105b6938, derives cls_1059e4e0) */
    ExifFileTask *file_task;   /* +0x04 */
    ExifWriteTask *write_task; /* +0x08 */
    void *edit_task;           /* +0x0c */
} ExifServiceClient;

_Static_assert(sizeof(ExifServiceClient) == 0x10, "ExifServiceClient size");
_Static_assert(offsetof(ExifServiceClient, file_task) == 0x04, "ExifServiceClient.file_task");
_Static_assert(offsetof(ExifServiceClient, write_task) == 0x08, "ExifServiceClient.write_task");
_Static_assert(offsetof(ExifServiceClient, edit_task) == 0x0c, "ExifServiceClient.edit_task");

ExifServiceClient *exif_service_client_new(ExifServiceClient *self);
void exif_service_client_delete(ExifServiceClient *self, uint param_2);
uint32_t exif_service_client_is_ready(void);
uint32_t exif_service_client_is_valid(void);
void exif_service_client_shutdown(ExifServiceClient *self);
void exif_service_client_post_write_capture(ExifServiceClient *self, uint32_t param_2, uint32_t param_3);
void exif_service_client_get_write_hdr_size(ExifServiceClient *self, uint32_t param_2);
void exif_service_client_post_file_read(ExifServiceClient *self, uint32_t param_2, uint32_t param_3);
void exif_service_client_post_edit_req(ExifServiceClient *self, uint32_t param_2, uint32_t param_3);
void exif_service_client_ensure_write_task(ExifServiceClient *self);
void exif_service_client_ensure_file_task(ExifServiceClient *self);
void exif_service_client_ensure_edit_task(ExifServiceClient *self);

#endif /* K10D_EXIF_SERVICE_CLIENT_H */
