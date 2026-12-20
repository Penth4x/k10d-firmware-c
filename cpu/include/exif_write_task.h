/* ---------------------------------------------------------------------------
 * exif_write_task.h — ExifWriteTask (cls_105b63b0, 0x58 bytes: async EXIF/TIFF packing worker task & DcfReplyBuf dispatcher), 14 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_WRITE_TASK_H
#define EXIF_WRITE_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * exif_write_task_new(uint32_t *param_1);
void exif_write_task_delete(cls_105b63b0 *param_1,uint param_2);
uint32_t exif_write_task_init(cls_105b63b0 *param_1);
void exif_write_task_start(cls_105b63b0 *param_1);
void exif_write_task_stop(cls_105b63b0 *param_1);
uint32_t exif_write_task_noop(void);
uint32_t exif_write_task_register_packer(int param_1,int param_2,uint32_t param_3);
void exif_write_task_post_capture(int param_1,uint32_t param_2,uint32_t param_3);
void exif_write_task_post_reencode(int param_1,uint32_t param_2,void *param_3);
void exif_write_task_get_hdr_size(uint32_t param_x0, uint32_t param_x1);
void exif_write_task_on_msg(cls_105b63b0 *param_1,int param_2);
void exif_write_task_handle_capture(int param_1);
void exif_write_task_handle_reencode(int param_1);
uint32_t exif_write_task_get_packer(int param_1,int param_2);

#endif /* EXIF_WRITE_TASK_H */
