#ifndef K10D_OBJECT_BASE_H
#define K10D_OBJECT_BASE_H

#include <stddef.h>
#include <stdint.h>

/*
 * ObjectBase (cls_1059e380, 0x04 bytes) — minimal polymorphic root base class
 * holding a single ROM vtable pointer at +0x00 and providing the shared empty
 * virtual no-op slot inherited by 26+ derived classes.
 */
typedef struct ObjectBase {
    uint32_t vtable; /* +0x00: ROM vtable pointer (&DAT_1059e380) */
} ObjectBase;

_Static_assert(sizeof(ObjectBase) == 0x04, "ObjectBase size");
_Static_assert(offsetof(ObjectBase, vtable) == 0x00, "ObjectBase.vtable");

ObjectBase *object_base_new(ObjectBase *self);
void        object_base_delete(ObjectBase *self, uint32_t flags);
uint32_t    object_base_noop(uint32_t self_raw);

#endif /* K10D_OBJECT_BASE_H */
