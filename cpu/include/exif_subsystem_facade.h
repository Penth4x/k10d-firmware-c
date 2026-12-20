#ifndef K10D_EXIF_SUBSYSTEM_FACADE_H
#define K10D_EXIF_SUBSYSTEM_FACADE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>
#include "exif_service_client.h"

typedef struct ExifSubsystemFacade {
    uint32_t vtable;           /* +0x00 (0x105b6980, derives cls_1059e380) */
    ExifServiceClient *client; /* +0x04 */
} ExifSubsystemFacade;

_Static_assert(sizeof(ExifSubsystemFacade) == 0x08, "ExifSubsystemFacade size");
_Static_assert(offsetof(ExifSubsystemFacade, client) == 0x04, "ExifSubsystemFacade.client");

ExifSubsystemFacade *exif_subsystem_facade_get_instance(void);
void exif_subsystem_facade_init(ExifSubsystemFacade *self);
void exif_subsystem_facade_start(ExifSubsystemFacade *self);
void exif_subsystem_facade_stop(ExifSubsystemFacade *self);
uint32_t exif_subsystem_facade_noop(uint32_t param_1);
uint32_t exif_subsystem_facade_init_factories(void);
ExifSubsystemFacade *exif_subsystem_facade_new(ExifSubsystemFacade *self);
void exif_subsystem_facade_delete(ExifSubsystemFacade *self, uint param_2);

#endif /* K10D_EXIF_SUBSYSTEM_FACADE_H */
