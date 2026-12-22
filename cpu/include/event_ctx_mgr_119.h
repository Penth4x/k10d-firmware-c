/* Target #211 Phase B: event_ctx_mgr_119 (cpu/src/common/event_ctx_mgr_119.c) declarations.
 * 15 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_EVENT_CTX_MGR_119_H
#define K10D_EVENT_CTX_MGR_119_H

#include "frv_intrinsics.h"

#include "structs.h"

void cls_1059f170_new(cls_1059f170 *param_1);
void cls_1059f170_destructor(void *param_1,uint param_2);
void copy_four_words_and_byte(uint32_t *param_1,uint32_t *param_2);
void alloc_and_zero_small_struct_10433120(uint32_t *param_1);
void free_heap_if_flag_set_10433146(int param_1,uint param_2);
void free_object_if_flag_set_1043315e(int param_1,uint param_2);
uint32_t * cls_1059f3b4_new(uint32_t *param_1);
void cls_1059f3b4_delete(cls_1059f3b4 *param_1, uint param_2);
uint32_t init_object_from_global_states(void *param_1);
uint32_t set_two_flags_on_object_field(void *param_1);
uint32_t startup_completion_to_flag(int param_1,int param_2);
void copy_sr_debug_flags_to_struct(void *dest_struct);
uint32_t FUN_10433c70(void);
uint32_t empty_stub_10433bae(uint32_t param_1);
uint32_t return_1_stub_10433c74(void);

#endif /* K10D_EVENT_CTX_MGR_119_H */
