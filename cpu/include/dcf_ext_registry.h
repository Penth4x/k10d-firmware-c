/* ---------------------------------------------------------------------------
 * dcf_ext_registry.h — DcfExtRegistry (vtable 0x105aae0c, 0x1c bytes, singleton 0x80048814: 3-char DCF file extension registry), 10 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_EXT_REGISTRY_H
#define DCF_EXT_REGISTRY_H

#include "frv_intrinsics.h"
#include "structs.h"

int dcf_ext_strcasecmp(byte *param_1,byte *param_2);
uint32_t dcf_ext_registry_get_instance(void);
uint32_t dcf_ext_registry_init(void);
uint32_t dcf_ext_registry_start(void);
void dcf_ext_registry_stop(int param_1);
int * dcf_ext_registry_find_by_type(int param_1,int param_2);
uint32_t dcf_ext_registry_find_by_ext(void *param_1,void *param_2);
uint32_t dcf_ext_registry_register(void *param_1,int param_2,char *param_3);
uint32_t * dcf_ext_registry_new(uint32_t *param_1);
void dcf_ext_registry_delete(cls_105aae0c *param_1, uint param_2);

#endif /* DCF_EXT_REGISTRY_H */
