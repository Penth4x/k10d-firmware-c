#ifndef K10D_EXIF_SUBSYSTEM_FACADE_H
#define K10D_EXIF_SUBSYSTEM_FACADE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t exif_subsystem_facade_get_instance(void);
void exif_subsystem_facade_init(cls_105b6980 *param_1);
void exif_subsystem_facade_start(cls_105b6980 *param_1);
void exif_subsystem_facade_stop(cls_105b6980 *param_1);
uint32_t exif_subsystem_facade_noop(uint32_t param_1);
uint32_t exif_subsystem_facade_init_factories(void);
cls_1059e380 * exif_subsystem_facade_new(cls_105b6980 *param_1);
void exif_subsystem_facade_delete(cls_105b6980 *param_1,uint param_2);

#endif /* K10D_EXIF_SUBSYSTEM_FACADE_H */
