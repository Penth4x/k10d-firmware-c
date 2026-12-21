#ifndef K10D_CAMERA_MODEL_INFO_H
#define K10D_CAMERA_MODEL_INFO_H

#include <stdbool.h>
#include <stdint.h>

/*
 * CameraModelInfo (flat 1-byte stateless ROM-header accessor class, 13 methods).
 * Consolidated from cpu/src/127_rtos_kernel_services/ (0x1045926e..0x10459378).
 * Reads ROM header fields at 0x10000010..0x100000b0.
 */

int      camera_model_info_new(int existing_ptr);
void     camera_model_info_delete(void *block_ptr, uint32_t flags);
uint32_t camera_model_info_get_model_id(uint32_t unused_arg);       /* DAT_10000010 */
uint32_t camera_model_info_get_hw_rev(uint32_t param_x0);           /* DAT_10000014 */
uint16_t camera_model_info_get_fw_major(void);                      /* DAT_1000001c */
uint16_t camera_model_info_get_fw_minor(uint32_t param_x0);         /* DAT_1000001e */
uint32_t camera_model_info_get_rom_field_20(uint32_t param_x0);     /* DAT_10000020 */
char    *camera_model_info_get_model_name(uint32_t param_x0);       /* s_PENTAX_K10D_10000045 */
uint8_t  camera_model_info_get_subver_hi(uint32_t param_x0);        /* uRam10000068 */
uint8_t  camera_model_info_get_subver_lo(uint32_t param_x0);        /* uRam10000069 */
char    *camera_model_info_get_maker_corp(uint32_t unused_arg);     /* s_oPENTAX_Corporation_1000006f+1 */
char    *camera_model_info_get_maker_short(uint32_t str_key);       /* s_PENTAX_10000083 */
char    *camera_model_info_get_exif_model(uint32_t param_x0);       /* s_PENTAX_K10D_100000b0 */

#endif /* K10D_CAMERA_MODEL_INFO_H */
