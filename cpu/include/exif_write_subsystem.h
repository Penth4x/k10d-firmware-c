/* ---------------------------------------------------------------------------
 * exif_write_subsystem.h — ExifWriteSubsystem (cls_105b6424, 0x3c bytes: EXIF/TIFF/PEF/DNG writer subsystem singleton @0x80049020), 15 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_WRITE_SUBSYSTEM_H
#define EXIF_WRITE_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t exif_write_subsystem_get_instance(void);
void exif_write_subsystem_init(cls_105b6424 *param_1);
void exif_write_subsystem_start(cls_105b6424 *param_1);
void exif_write_subsystem_stop(cls_105b6424 *param_1);
void exif_write_subsystem_diag_stack(cls_105b6424 *param_1);
int exif_write_subsystem_ensure_ready(int *param_1);
void exif_write_subsystem_init_jpegs(int param_1);
uint32_t exif_write_subsystem_init_srgb(int param_1);
uint32_t exif_write_subsystem_init_adobergb(int param_1);
uint32_t exif_write_subsystem_init_pef(int param_1);
uint32_t exif_write_subsystem_init_dng(int param_1);
void exif_write_subsystem_init_raw_packer(int param_1);
bool exif_write_subsystem_init_task(int param_1);
cls_1059e380 * exif_write_subsystem_new(cls_105b6424 *param_1);
void exif_write_subsystem_delete(cls_105b6424 *param_1,uint param_2);

#endif /* EXIF_WRITE_SUBSYSTEM_H */
