/*
 * ObjectBase (cls_1059e380, 0x04 bytes) — minimal polymorphic root base class.
 * Consolidated from cpu/src/105_memory_block_manager/ (3 functions).
 */
#include "object_base.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* @k10d cls_1059e380_new @ 0x1042790a
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e380; returns param_1)
 * unit: common
 * purpose:
 *   Constructor of ObjectBase (cls_1059e380, 0x4 bytes): heap-allocates when
 *   NULL, installs vtable 0x1059e380, and returns self.
 * @end */
ObjectBase *object_base_new(ObjectBase *self)
{
    if ((self != (ObjectBase *)0) ||
        (self = (ObjectBase *)heap_alloc((void *)sizeof(ObjectBase)),
         self != (ObjectBase *)0)) {
        self->vtable = (uint32_t)&DAT_1059e380/*ROM*/;
    }
    return self;
}

/* @k10d reset_vtable_and_free_if_owned_1042792a @ 0x1042792a
 * name: verified (ObjectBase deleting destructor, vtable 0x1059e380 slot 1)
 * unit: common
 * purpose:
 *   Resets the object's vtable pointer to 0x1059e380 and frees the heap block
 *   when flags & 1 is set.
 * @end */
void object_base_delete(ObjectBase *self, uint32_t flags)
{
    if (self != (ObjectBase *)0) {
        self->vtable = (uint32_t)&DAT_1059e380/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d empty_virtual_slot_1042794a @ 0x1042794a
 * name: verified (ObjectBase shared empty virtual method, 26+ vtable slots)
 * unit: common
 * purpose:
 *   Bare ret preserving r4 (self_raw) for stock callers that inspect r4.
 * @end */
uint32_t object_base_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged */
    return self_raw;
}

/* @k10d cls_1059e490_new @ 0x104281a2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e490)
 * unit: common
 * @end */
void ui_event_iface_base_new(UiEventIfaceBase *self)
{
    if ((self != (UiEventIfaceBase *)0) ||
        (self = (UiEventIfaceBase *)heap_alloc((void *)sizeof(UiEventIfaceBase)),
         self != (UiEventIfaceBase *)0)) {
        self->vtable = (uint32_t)&DAT_1059e490/*ROM*/;
    }
}

/* @k10d reset_vtable_and_free_if_owned_104281c2 @ 0x104281c2
 * name: verified (UiEventIfaceBase deleting destructor, vtable 0x1059e490)
 * unit: common
 * @end */
void ui_event_iface_base_delete(UiEventIfaceBase *self, uint32_t flags)
{
    if (self != (UiEventIfaceBase *)0) {
        self->vtable = (uint32_t)&DAT_1059e490/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d cls_1059e4b0_new @ 0x104281e2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e4b0)
 * unit: common
 * @end */
void client_handler_base_new(ClientHandlerBase *self)
{
    if ((self != (ClientHandlerBase *)0) ||
        (self = (ClientHandlerBase *)heap_alloc((void *)sizeof(ClientHandlerBase)),
         self != (ClientHandlerBase *)0)) {
        self->vtable = 0x1059e4b0U/*ROM*/;
    }
}

/* @k10d reset_vtable_and_free_if_flagged_10428202 @ 0x10428202
 * name: verified (ClientHandlerBase deleting destructor, vtable 0x1059e4b0)
 * unit: common
 * @end */
void client_handler_base_delete(ClientHandlerBase *self, uint32_t flags)
{
    if (self != (ClientHandlerBase *)0) {
        self->vtable = 0x1059e4b0U/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d cls_1059e458_new @ 0x10428122
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e458)
 * unit: common
 * @end */
void event_sink_base_new(EventSinkBase *self)
{
    if ((self != (EventSinkBase *)0) ||
        (self = (EventSinkBase *)heap_alloc((void *)sizeof(EventSinkBase)),
         self != (EventSinkBase *)0)) {
        self->vtable = (uint32_t)&DAT_1059e458/*ROM*/;
    }
}

/* @k10d reset_vtable_and_free_if_owned_10428142 @ 0x10428142
 * name: verified (EventSinkBase deleting destructor, vtable &DAT_1059e458)
 * unit: common
 * @end */
void event_sink_base_delete(EventSinkBase *self, uint32_t flags)
{
    if (self != (EventSinkBase *)0) {
        self->vtable = (uint32_t)&DAT_1059e458/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d cls_1059e478_new @ 0x10428162
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e478)
 * unit: common
 * @end */
void state_listener_base_new(StateListenerBase *self)
{
    if ((self != (StateListenerBase *)0) ||
        (self = (StateListenerBase *)heap_alloc((void *)sizeof(StateListenerBase)),
         self != (StateListenerBase *)0)) {
        self->vtable = (uint32_t)&DAT_1059e478/*ROM*/;
    }
}

/* @k10d reset_vtable_and_free_if_flagged_10428182 @ 0x10428182
 * name: verified (StateListenerBase deleting destructor, vtable &DAT_1059e478)
 * unit: common
 * @end */
void state_listener_base_delete(StateListenerBase *self, uint32_t flags)
{
    if (self != (StateListenerBase *)0) {
        self->vtable = (uint32_t)&DAT_1059e478/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d cls_1059e4e0_new @ 0x10428244
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e4e0)
 * unit: common
 * @end */
void subsystem_base_new(SubsystemBase *self)
{
    if ((self != (SubsystemBase *)0) ||
        (self = (SubsystemBase *)heap_alloc((void *)sizeof(SubsystemBase)),
         self != (SubsystemBase *)0)) {
        self->vtable = (uint32_t)&DAT_1059e4e0/*ROM*/;
    }
}

/* @k10d reset_vtable_and_free_if_flagged_10428264 @ 0x10428264
 * name: verified (SubsystemBase deleting destructor, vtable &DAT_1059e4e0)
 * unit: common
 * @end */
void subsystem_base_delete(SubsystemBase *self, uint32_t flags)
{
    if (self != (SubsystemBase *)0) {
        self->vtable = (uint32_t)&DAT_1059e4e0/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
