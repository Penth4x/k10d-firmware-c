/* ---------------------------------------------------------------------------
 * dcf_ext_registry.h — DcfExtRegistry (vtable 0x105aae0c, 0x1c bytes, singleton 0x80048814: 3-char DCF file extension registry), 10 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_EXT_REGISTRY_H
#define DCF_EXT_REGISTRY_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "ptr_vec.h"

typedef struct DcfExtEntry {
  int  type_id;  /* +0x00: media type id (0=JPG, 2=PEF, 3=DNG, 4=THM, 5=SCN) */
  char ext[4];   /* +0x04: NUL-terminated 3-char extension */
} DcfExtEntry;

typedef struct DcfExtRegistry {
  uint32_t vtable;   /* +0x00: vtable pointer (0x105aae0c) */
  PtrVec   entries;  /* +0x04..+0x1b: vector of heap-allocated DcfExtEntry * */
} DcfExtRegistry;

_Static_assert(offsetof(DcfExtRegistry, entries) == 0x04, "DcfExtRegistry.entries");
_Static_assert(sizeof(DcfExtRegistry) == 0x1c, "DcfExtRegistry size");

int dcf_ext_strcasecmp(byte *param_1, byte *param_2);
uint32_t dcf_ext_registry_get_instance(void);
uint32_t dcf_ext_registry_init(void);
uint32_t dcf_ext_registry_start(void);
void dcf_ext_registry_stop(DcfExtRegistry *self);
int *dcf_ext_registry_find_by_type(DcfExtRegistry *self, int type_id);
uint32_t dcf_ext_registry_find_by_ext(DcfExtRegistry *self, void *ext);
uint32_t dcf_ext_registry_register(DcfExtRegistry *self, int type_id, char *ext);
DcfExtRegistry *dcf_ext_registry_new(DcfExtRegistry *self);
void dcf_ext_registry_delete(DcfExtRegistry *self, uint flags);

#endif /* DCF_EXT_REGISTRY_H */
