#ifndef K10D_IRQ_DISPATCHER_H
#define K10D_IRQ_DISPATCHER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void irq_handler_base_new(cls_1059e3e0 *this_ptr);
void irq_handler_base_delete(uint32_t *param_1,uint param_2);
cls_1059e3e0 * irq_source_slot_new(cls_1059e408 *obj);
void irq_source_slot_delete(cls_1059e408 *param_1,uint param_2);
uint32_t irq_source_slot_dispatch(cls_1059e408 *param_1,uint32_t param_2);
uint32_t irq_source_slot_set_listener(cls_105d6d68 *param_1,void *param_2);
bool irq_source_slot_clear_listener(int param_1,int param_2);
cls_1059e3e0 * irq_dispatcher_new(cls_1059e430 *param_1);
void irq_dispatcher_delete(cls_1059e430 *param_1,uint param_2);
void irq_dispatcher_broadcast(cls_1059e430 *param_1,uint32_t param_2,uint32_t param_3);
uint32_t irq_dispatcher_add_listener(cls_1059e430 *param_1,void *param_2,void *param_3);
uint32_t irq_dispatcher_remove_listener(int param_1,int param_2);
uint32_t irq_dispatch_prologue(void);
int irq_dispatch_single(int irq_index);
bool irq_table_register_slot(uint32_t param_1,int param_2,uint32_t param_3);
void intc_init(void);

#endif /* K10D_IRQ_DISPATCHER_H */
