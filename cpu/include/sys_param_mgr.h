/* Target #202 Phase B: SysParamMgr (cpu/src/common/sys_param_mgr.c) declarations.
 * 45 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SYS_PARAM_MGR_H
#define K10D_SYS_PARAM_MGR_H

#include "frv_intrinsics.h"

#include "structs.h"

void FUN_105361fc(int param_1,uint8_t param_2,uint32_t param_3,uint32_t param_4);
void FUN_10536214(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
void alloc_sysparam_store_if_null(int param_1);
void free_sysparam_store_if_owned(int param_1,uint param_2);
cls_106210ec * cls_106210ec_new(cls_106210ec *param_1,int param_2,int param_3,uint32_t param_4,uint32_t param_5
                ,int param_6,int param_7);
void cls_106210ec_delete(cls_106210ec *param_1,uint param_2);
uint32_t reset_sysparam_store_state(cls_106210ec *param_1);
void set_sysparam_store_mode(cls_106210ec *param_1,int param_2);
uint32_t check_sysparam_store_condition(cls_106210ec *param_1, uint32_t, uint32_t);
uint32_t apply_sysparam_override(cls_106210ec *param_1,int param_2,int *param_3);
uint32_t copy_sysparam_defaults(uint32_t param_1);
uint32_t get_sysparam_store_instance(void);
void initialize_sysparam_flag_if_empty(char *param_1);
uint8_t read_sysparam_byte(uint8_t *param_1);
uint8_t get_sysparam_store_byte(uint8_t *param_1,uint32_t param_2);
void set_sysparam_store_entry(int param_1,int param_2,uint32_t param_3);
uint32_t read_sysparam_store_entry(int param_1,int param_2);
void parse_sysparam_store_sections(int param_1);
void cls_1062112c_new(cls_1062112c *obj);
void reset_vtable_and_free_object(int param_1,uint param_2);
cls_105bde1c * cls_10621600_new(cls_10621600 *param_1);
void cls_10621600_delete(cls_10621600 *param_1,uint param_2);
int cls_1062190c_new(cls_1062190c *param_1);
void cls_1062190c_delete(cls_1062190c *param_1,uint param_2);
uint32_t load_system_parameter_entry_10535c68(cls_1062190c *param_1);
int store_parameter_value(int param_1,uint param_2);
int cls_10621c08_new(cls_10621c08 *param_1);
void cls_10621c08_delete(cls_10621c08 *param_1,uint param_2);
uint32_t load_system_parameter_entry_10535d4e(cls_10621c08 *param_1);
void cls_10621c28_new_10535dd4(cls_10621c28 *param_1);
void cls_10621c28_delete(cls_10621c28 *param_1,uint param_2);
uint32_t * cls_10621c28_new_10535e14(uint32_t *param_1);
void destroy_sysparam_entry(int *param_1,uint param_2);
void initialize_sysparam_store_fields(uint32_t *param_1);
void copy_sysparam_record(void *param_1,uint32_t *param_2);
void parse_usb_sysparam_record(void *param_1,int *param_2,int param_3);
void store_sysparam_entry(void *param_1,int param_2,int param_3,uint param_4);
void write_sysparam_record(void *param_1,uint32_t param_2);
void allocate_sysparam_sections(void);
uint32_t * init_system_parameter_block(uint32_t *param_1);
void destroy_system_parameter_entry(int param_1,uint param_2);
void release_system_parameter_entries(int param_1);
void FUN_1053620a(int param_1,uint32_t param_2,uint8_t param_3);
uint32_t FUN_10534f08(int param_1);
void FUN_10535be4(int param_1,uint32_t param_2);

#endif /* K10D_SYS_PARAM_MGR_H */
