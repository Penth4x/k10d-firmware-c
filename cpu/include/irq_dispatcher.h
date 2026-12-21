/* ---------------------------------------------------------------------------
 * irq_dispatcher.h — K10D IRQ Handler / Dispatcher Hierarchy (16 functions)
 *
 * - IrqHandlerBase (cls_1059e3e0, 0x04 B, 2 methods)
 * - IrqSourceSlot  (cls_1059e408, 0x08 B, 5 methods — single listener)
 * - IrqDispatcher  (cls_1059e430, 0x104 B, 5 methods — 32-slot broadcast fanout)
 * - Core IRQ dispatch table & INTC priority init (4 functions)
 * --------------------------------------------------------------------------- */
#ifndef K10D_IRQ_DISPATCHER_H
#define K10D_IRQ_DISPATCHER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct IrqHandlerBase {
  uint32_t vtable; /* +0x00: vtable pointer (DAT_1059e3e0) */
} IrqHandlerBase;
_Static_assert(sizeof(IrqHandlerBase) == 0x4, "IrqHandlerBase size");

typedef struct IrqSourceSlot {
  uint32_t vtable;   /* +0x00: vtable pointer (DAT_1059e408) */
  void    *listener; /* +0x04: single listener object pointer */
} IrqSourceSlot;
_Static_assert(sizeof(IrqSourceSlot) == 0x8, "IrqSourceSlot size");
_Static_assert(offsetof(IrqSourceSlot, listener) == 0x4, "IrqSourceSlot.listener");

typedef struct IrqDispatcher {
  uint32_t vtable;         /* +0x00: vtable pointer (DAT_1059e430) */
  void    *listeners[32];  /* +0x04..+0x83: 32 listener object pointers */
  void    *contexts[32];   /* +0x84..+0x103: 32 listener context/tag words */
} IrqDispatcher;
_Static_assert(sizeof(IrqDispatcher) == 0x104, "IrqDispatcher size");
_Static_assert(offsetof(IrqDispatcher, listeners) == 0x04, "IrqDispatcher.listeners");
_Static_assert(offsetof(IrqDispatcher, contexts)  == 0x84, "IrqDispatcher.contexts");

void           irq_handler_base_new(IrqHandlerBase *self);
void           irq_handler_base_delete(IrqHandlerBase *self, uint flags);

IrqSourceSlot *irq_source_slot_new(IrqSourceSlot *self);
void           irq_source_slot_delete(IrqSourceSlot *self, uint flags);
uint32_t       irq_source_slot_dispatch(IrqSourceSlot *self, uint32_t arg);
uint32_t       irq_source_slot_set_listener(IrqSourceSlot *self, void *listener);
bool           irq_source_slot_clear_listener(IrqSourceSlot *self, void *listener);

IrqDispatcher *irq_dispatcher_new(IrqDispatcher *self);
void           irq_dispatcher_delete(IrqDispatcher *self, uint flags);
void           irq_dispatcher_broadcast(IrqDispatcher *self, uint32_t arg1, uint32_t arg2);
uint32_t       irq_dispatcher_add_listener(IrqDispatcher *self, void *listener, void *ctx);
uint32_t       irq_dispatcher_remove_listener(IrqDispatcher *self, void *listener);

uint32_t       irq_dispatch_prologue(void);
int            irq_dispatch_single(int irq_index);
bool           irq_table_register_slot(uint32_t unused, int irq_index, void *handler);
void           intc_init(void);
void           irq_table_new(void *self);
void           irq_table_delete(void *self, uint32_t flags);

#endif /* K10D_IRQ_DISPATCHER_H */
