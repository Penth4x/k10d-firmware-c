#ifndef K10D_SCRIPT_FILE_LOADER_H
#define K10D_SCRIPT_FILE_LOADER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t script_file_loader_get_instance(void);
bool script_file_loader_has_script(int *param_1);
bool script_file_loader_file_exists(int *param_1,void *param_2);
void script_file_loader_append_log(int *param_1,char *param_2);
uint32_t script_file_loader_get_script_size(int *param_1,uint32_t *param_2);
uint32_t script_file_loader_read_script(int *param_1,int param_2,int param_3);
uint32_t * script_file_loader_new(uint32_t *param_1,uint32_t param_2,uint32_t param_3,void *param_4);
void script_file_loader_delete(int param_1,uint param_2);

#endif /* K10D_SCRIPT_FILE_LOADER_H */
