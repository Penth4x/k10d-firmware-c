/* ---------------------------------------------------------------------------
 * dcf_subsystem.h — DcfSubsystem (vtable 0x105aadb0, 0x0c bytes, singleton 0x80048804: DCF/media subsystem manager), 7 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_SUBSYSTEM_H
#define DCF_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct DcfSubsystem {
  uint32_t vtable;       /* +0x00: vtable pointer (0x105aadb0) */
  void    *req_handler;  /* +0x04: owned cls_105aac00 DCF request handler */
  void    *media_mgr;    /* +0x08: media manager pointer from singleton 0x1047d00a */
} DcfSubsystem;

_Static_assert(offsetof(DcfSubsystem, media_mgr) == 0x08, "DcfSubsystem.media_mgr");
_Static_assert(sizeof(DcfSubsystem) == 0x0c, "DcfSubsystem size");

uint32_t dcf_subsystem_get_instance(void);
void dcf_subsystem_init(DcfSubsystem *self);
void dcf_subsystem_start(DcfSubsystem *self);
void dcf_subsystem_stop(DcfSubsystem *self);
void dcf_subsystem_reset_all(void);
DcfSubsystem *dcf_subsystem_new(DcfSubsystem *self);
void dcf_subsystem_delete(DcfSubsystem *self, uint flags);

#endif /* DCF_SUBSYSTEM_H */
