#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_buf_mgr_259.h"
#include "event_handler_state_282.h"
#include "object_base.h"
#include "img_proc_subsys_mgr.h"

/* @k10d cls_105d8c08_delete @ 0x10526366
 * name: verified (structural evidence: stores vtable 0x105d8c08 to *this; heap_free(this) under (param_2 & 1))
 * unit: 282_event_handler_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8c08 (vtable 0x105d8c08): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8c08 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d8c08_delete(cls_105d8c08 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8c08 *)0x0) {
    param_1->field_0x0 = (uint)(uintptr_t)&DAT_105d8c08/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d8c08_new @ 0x1052632c
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105d8c08; returns param_1)
 * unit: 282_event_handler_state (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8c08 (vtable 0x105d8c08, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105d8c08; returns param_1
 * @end */

uint32_t * cls_105d8c08_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = (uint32_t)&DAT_105d8c08/*ROM*/;
    *(uint8_t *)(param_1 + 1) = 0;
  }
  return param_1;
}

/* @k10d delete_object_if_flag_set_1052639c @ 0x1052639c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 282_event_handler_state (unit names are model-proposed)
 * @end */

void delete_object_if_flag_set_1052639c(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d9168/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d empty_stub_105263bc @ 0x105263bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 282_event_handler_state (address-natural: after delete_object_if_flag_set_1052639c 0x1052639c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void empty_stub_105263bc(void)

{
  return;
}

/* @k10d serialize_state_to_buffer @ 0x10525f8c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 282_event_handler_state (unit names are model-proposed)
 * purpose:
 *   Serializes fields from a state object into a destination buffer using label and value
 *   write primitives.
 * summary:
 *   The function checks a flag at 0x800134c8 and, if set, retrieves a state object via
 *   get_or_create_singleton_object_104fb12e. It iterates through an array of 3-word records
 *   and four separate arrays of 16-bit values, writing each to param_2 using
 *   append_bytes_to_ring_buffer for labels and
 *   copy_stream_bytes_into_struct/parse_and_store_buffered_records for data. The specific
 *   subsystem (display, logging, etc.) is not determinable from the provided callees or
 *   code.
 * @end */

void serialize_state_to_buffer(uint32_t param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  uint16_t *puVar3;
  uint uVar4;
  int iVar5;
  
  if (cRam800134c8 != '\0') {
    cRam800134c8 = '\0';
    iVar2 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
    iVar5 = *(int *)(iVar2 + 0x78);
    uVar1 = *(ushort *)(iVar5 + 0x14);
    puVar3 = *(uint16_t **)(iVar5 + 0x18);
    append_bytes_to_ring_buffer(param_2,0x105d9110/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(param_2),(char *)(uintptr_t)(*(uint16_t *)(iVar5 + 0x14)),(int)(1),(void *)(0));
    append_newline_to_buffer(param_2,0);
    iVar2 = 0;
    if (uVar1 != 0) {
      do {
        append_bytes_to_ring_buffer(param_2,0x105d9120/*ROM*/,0);
        copy_stream_bytes_into_struct((int)(param_2),(void *)(uintptr_t)(*puVar3),(int)(1),(void *)(0));
        append_bytes_to_ring_buffer(param_2,0x105d9128/*ROM*/,0);
        copy_stream_bytes_into_struct((int)(param_2),(void *)(uintptr_t)(puVar3[1]),(int)(1),(void *)(0));
        append_bytes_to_ring_buffer(param_2,0x105d9130/*ROM*/,0);
        copy_stream_bytes_into_struct((int)(param_2),(void *)(puVar3[2] & 0xf),(int)(1),(void *)(0));
        append_bytes_to_ring_buffer(param_2,0x105d9138/*ROM*/,0);
        copy_stream_bytes_into_struct((int)(param_2),(void *)(((ushort)puVar3[2] & 0xf00) >> 8),(int)(1),(void *)(0));
        append_bytes_to_ring_buffer(param_2,0x105d9140/*ROM*/,0);
        copy_stream_bytes_into_struct((int)(param_2),(void *)((puVar3[2] & 0x8000) != 0),(int)(1),(void *)(0));
        append_newline_to_buffer(param_2,0);
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 3;
      } while (iVar2 < (int)(uint)uVar1);
    }
    puVar3 = *(uint16_t **)(iVar5 + 0x30);
    uVar4 = *(uint *)(iVar5 + 0x40) >> 1;
    append_bytes_to_ring_buffer(param_2,0x105d9148/*ROM*/,0);
    parse_and_store_buffered_records(param_2,puVar3,1,0);
    copy_stream_bytes_into_struct((int)(param_2),(void *)(uVar4),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(param_2),(char *)(uintptr_t)(puVar3[uVar4 - 1]),(int)(1),(void *)(0));
    append_newline_to_buffer(param_2,0);
    iVar2 = 0;
    if (uVar4 != 0) {
      do {
        copy_stream_bytes_into_struct((int)(param_2),(void *)(uintptr_t)(*puVar3),(int)(1),(void *)(0));
        append_newline_to_buffer(param_2,0);
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar2 < (int)uVar4);
    }
    puVar3 = *(uint16_t **)(iVar5 + 0x34);
    uVar4 = *(uint *)(iVar5 + 0x44) >> 1;
    append_bytes_to_ring_buffer(param_2,0x105d9150/*ROM*/,0);
    parse_and_store_buffered_records(param_2,puVar3,1,0);
    copy_stream_bytes_into_struct((int)(param_2),(void *)(uVar4),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(param_2),(char *)(uintptr_t)(puVar3[uVar4 - 1]),(int)(1),(void *)(0));
    append_newline_to_buffer(param_2,0);
    iVar2 = 0;
    if (uVar4 != 0) {
      do {
        copy_stream_bytes_into_struct((int)(param_2),(void *)(uintptr_t)(*puVar3),(int)(1),(void *)(0));
        append_newline_to_buffer(param_2,0);
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar2 < (int)uVar4);
    }
    puVar3 = *(uint16_t **)(iVar5 + 0x38);
    uVar4 = *(uint *)(iVar5 + 0x48) >> 1;
    append_bytes_to_ring_buffer(param_2,0x105d9158/*ROM*/,0);
    parse_and_store_buffered_records(param_2,puVar3,1,0);
    copy_stream_bytes_into_struct((int)(param_2),(void *)(uVar4),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(param_2),(char *)(uintptr_t)(puVar3[uVar4 - 1]),(int)(1),(void *)(0));
    append_newline_to_buffer(param_2,0);
    iVar2 = 0;
    if (uVar4 != 0) {
      do {
        copy_stream_bytes_into_struct((int)(param_2),(void *)(uintptr_t)(*puVar3),(int)(1),(void *)(0));
        append_newline_to_buffer(param_2,0);
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar2 < (int)uVar4);
    }
    puVar3 = *(uint16_t **)(iVar5 + 0x3c);
    uVar4 = *(uint *)(iVar5 + 0x4c) >> 1;
    append_bytes_to_ring_buffer(param_2,0x105d9160/*ROM*/,0);
    parse_and_store_buffered_records(param_2,puVar3,1,0);
    copy_stream_bytes_into_struct((int)(param_2),(void *)(uVar4),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(param_2),(char *)(uintptr_t)(puVar3[uVar4 - 1]),(int)(1),(void *)(0));
    append_newline_to_buffer(param_2,0);
    iVar2 = 0;
    if (uVar4 != 0) {
      do {
        copy_stream_bytes_into_struct((int)(param_2),(void *)(uintptr_t)(*puVar3),(int)(1),(void *)(0));
        append_newline_to_buffer(param_2,0);
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar2 < (int)uVar4);
    }
  }
  return;
}
