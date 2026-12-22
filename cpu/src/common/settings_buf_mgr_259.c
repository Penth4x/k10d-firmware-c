#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_buf_mgr_259.h"
#include "ae_settings_mgr_277.h"
#include "rtos_heap_pool.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "ae_buffer_config_ops.h"
#include "ae_ev_offset_control_ops.h"
#include "rtos_task.h"

/* @k10d allocate_four_buffer_blocks @ 0x104f482a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * @end */

void allocate_four_buffer_blocks(int *param_1)

{
  void *pvVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x10) == '\0') {
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,(void *)*param_1,0);
    param_1[4] = iVar2;
    param_1[0xc] = iVar2;
    param_1[8] = param_1[4] + *param_1 + -1;
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,(void *)param_1[1],0);
    param_1[5] = iVar2;
    param_1[0xd] = iVar2;
    param_1[9] = param_1[5] + param_1[1] + -1;
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,(void *)param_1[2],0);
    param_1[6] = iVar2;
    param_1[0xe] = iVar2;
    param_1[10] = param_1[6] + param_1[2] + -1;
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,(void *)param_1[3],0);
    param_1[7] = iVar2;
    param_1[0xf] = iVar2;
    param_1[0xb] = param_1[7] + param_1[3] + -1;
    *(uint8_t *)(param_1 + 0x10) = 1;
  }
  return;
}

/* @k10d append_bytes_to_ring_buffer @ 0x104f4a7c
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Copies up to 4 bytes from a source buffer into a ring buffer at param_1, guarded by a
 *   capacity check.
 * summary:
 *   Checks that param_1+0x40 is non-zero and param_3 < 4. Calls
 *   compute_indexed_difference(param_1,param_3) to get a capacity/limit and
 *   count_string_bytes(param_2) to get the source length. If the source length is less than
 *   the limit, it copies that many bytes from param_2 into the array at param_1+0x30 +
 *   param_3*4, incrementing a counter at each slot. The callees are unnamed, so the exact
 *   buffer semantics (ring vs linear) are inferred from the index arithmetic.
 * @end */

void append_bytes_to_ring_buffer(int param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if ((*(char *)(param_1 + 0x40) != '\0') && (param_3 < 4)) {
    uVar1 = compute_indexed_difference(param_1,param_3);
    uVar2 = count_string_bytes((char *)param_2);
    if (uVar2 < uVar1) {
      iVar3 = count_string_bytes((char *)param_2);
      uVar1 = 0;
      if (iVar3 != 0) {
        iVar3 = param_3 * 4;
        do {
          iVar4 = param_1 + 0x30;
          **(uint8_t **)(iVar4 + iVar3) = *(uint8_t *)(param_2 + uVar1);
          *(int *)(iVar3 + iVar4) = *(int *)(iVar3 + iVar4) + 1;
          uVar1 = uVar1 + 1;
          uVar2 = count_string_bytes((char *)param_2);
        } while (uVar1 < uVar2);
      }
    }
  }
  return;
}

/* @k10d append_newline_to_buffer @ 0x104f4a34
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Appends a newline character to a text buffer if the buffer is active and the index is
 *   valid.
 * summary:
 *   Checks if the object at param_1 has a non-null flag at offset 0x40 and if param_2 is
 *   less than 4. Calls compute_indexed_difference to validate the index, then writes the
 *   ASCII newline character (0x0a) to the buffer at offset 0x30 plus the calculated index,
 *   incrementing the length counter. The caller execute_capture_sequence suggests this is
 *   used for logging or status display during the capture process.
 * @end */

void append_newline_to_buffer(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  if (((*(char *)(param_1 + 0x40) != '\0') && (param_2 < 4)) &&
     (uVar3 = compute_indexed_difference(param_1,param_2), 2 < uVar3)) {
    iVar4 = param_2 * 4;
    iVar2 = param_1 + 0x30;
    **(uint8_t **)(iVar4 + iVar2) = 0xd;
    iVar1 = *(int *)(iVar4 + iVar2);
    *(int *)(iVar4 + iVar2) = iVar1 + 1;
    *(uint8_t *)(iVar1 + 1) = 10;
    *(int *)(iVar4 + iVar2) = *(int *)(iVar4 + iVar2) + 1;
  }
  return;
}

/* @k10d call_helper_with_constant_22 @ 0x104f4d60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from an unknown helper and passes it with constants 0x16 and 0 to
 *   another helper.
 * summary:
 *   The function calls get_or_init_singleton_object_1051d40e to obtain a pointer, then
 *   passes that pointer along with the integer 0x16 (22) and 0 to
 *   update_camera_state_flags. It returns the constant 1. The specific roles of the callees
 *   and the meaning of the constant 0x16 are not determinable from the provided
 *   information.
 * @end */

uint32_t call_helper_with_constant_22(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x16,0);
  return 1;
}

/* @k10d prime_buf_pool_client_delete @ 0x104f4cbc
 * name: verified (PrimeBufPoolClient deleting destructor, vtables 0x105d3f20/3f58/3f70)
 * unit: settings_buf_mgr_259
 * @end */
void prime_buf_pool_client_delete(PrimeBufPoolClient *self, uint32_t flags)
{
    if (self != (PrimeBufPoolClient *)0) {
        self->subsys_base.vtable = 0x105d3f20U/*ROM*/;
        self->listener_base.vtable = 0x105d3f58U/*ROM*/;
        self->msg_task.task.vtable = 0x105d3f70U/*ROM*/;
        rtos_event_flag_delete(&self->event_flag, 2U);
        rtos_msg_task_delete(&self->msg_task, 0U);
        state_listener_base_delete(&self->listener_base, 0U);
        subsystem_base_delete(&self->subsys_base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_buf_pool_client_new @ 0x104f4c3a
 * name: verified (PrimeBufPoolClient constructor, 0x40 bytes, vtables 0x105d3f20/3f58/3f70)
 * unit: settings_buf_mgr_259
 * @end */
PrimeBufPoolClient *prime_buf_pool_client_new(PrimeBufPoolClient *self)
{
    if ((self != (PrimeBufPoolClient *)0) ||
        (self = (PrimeBufPoolClient *)heap_alloc((void *)sizeof(PrimeBufPoolClient)),
         self != (PrimeBufPoolClient *)0)) {
        subsystem_base_new(&self->subsys_base);
        state_listener_base_new(&self->listener_base);
        rtos_msg_task_new(&self->msg_task);
        self->subsys_base.vtable = 0x105d3f20U/*ROM*/;
        self->listener_base.vtable = 0x105d3f58U/*ROM*/;
        self->msg_task.task.vtable = 0x105d3f70U/*ROM*/;
        self->field_24 = 0U;
        self->field_28 = 0U;
        self->field_2c = 0U;
        self->field_30 = 0U;
        self->field_34 = 0U;
        rtos_event_flag_new(&self->event_flag);
    }
    return self;
}

/* @k10d compute_indexed_difference @ 0x104f4af8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Returns the difference between two 32-bit values at offsets 0x20 and 0x30 of a 4-entry
 *   array indexed by param_2.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If the index is
 *   less than 4, it subtracts the value at base + index*4 + 0x30 from the value at base +
 *   index*4 + 0x20. Otherwise, it returns 0. No callees are used, and the specific role of
 *   the data structure is not determinable from the pseudocode alone.
 * @end */

int compute_indexed_difference(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 < 4) {
    iVar1 = *(int *)(param_2 * 4 + param_1 + 0x20) - *(int *)(param_2 * 4 + param_1 + 0x30);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d compute_indexed_offset_delta @ 0x104f4b14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * @end */

int compute_indexed_offset_delta(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 < 4) {
    iVar1 = *(int *)(param_2 * 4 + param_1 + 0x30) - *(int *)(param_2 * 4 + param_1 + 0x10);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d copy_four_words_from_offset_0x10 @ 0x104f48e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Copies four consecutive 32-bit words from offset 0x10 to offset 0x30 of the given
 *   structure.
 * summary:
 *   The function performs four direct 32-bit memory copies from param_1+0x10 through
 *   param_1+0x1c into param_1+0x30 through param_1+0x3c. No other operations, flags, or
 *   callees are involved. The caller at 0x1050e732 is not named, so the specific subsystem
 *   role is not determinable from this function alone.
 * @end */

void copy_four_words_from_offset_0x10(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0x30) = *(uint32_t *)((int)param_1 + 0x10);
  *(uint32_t *)((int)param_1 + 0x34) = *(uint32_t *)((int)param_1 + 0x14);
  *(uint32_t *)((int)param_1 + 0x38) = *(uint32_t *)((int)param_1 + 0x18);
  *(uint32_t *)((int)param_1 + 0x3c) = *(uint32_t *)((int)param_1 + 0x1c);
  return;
}

/* @k10d copy_stream_bytes_into_struct @ 0x104f4904
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Copies a variable number of bytes from a stream object into a buffer at offset 0x30 of
 *   param_1.
 * summary:
 *   Checks that param_1+0x40 is non-zero and param_4 is less than 4, then calls
 *   compute_indexed_difference to get a count. If the count is greater than 9, it
 *   initializes a stream object via format_string_to_buffer_10545140 using a base address
 *   in ROM (0x105c3af4 or 0x105c3aec) and param_2. It then loops, calling
 *   count_string_bytes to read bytes from the stream and storing them into the buffer at
 *   param_1+0x30, incrementing a counter at that location for each byte read.
 * @end */

void copy_stream_bytes_into_struct(int param_1,void *param_2,int param_3,void *param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  void *pvVar6;
  uint8_t *puVar7;
  char acStack_58 [80];
  
  puVar7 = ((uint8_t *)acStack_58 + 0x50);
  if (((*(char *)(param_1 + 0x40) != '\0') && ((int)param_4 < 4)) &&
     (pvVar6 = param_4, uVar2 = compute_indexed_difference(param_1,(int)param_4), 9 < uVar2)) {
    if (param_3 == 0) {
      pcVar5 = (char *)0x105c3af4/*ROM*/;
    }
    else {
      pcVar5 = (char *)0x105c3aec/*ROM*/;
    }
    format_string_to_buffer_10545140(acStack_58,pcVar5,param_2,pvVar6);
    iVar3 = count_string_bytes(acStack_58);
    uVar2 = 0;
    if (iVar3 != 0) {
      iVar3 = (int)param_4 * 4;
      do {
        iVar1 = param_1 + 0x30;
        **(uint8_t **)(iVar1 + iVar3) = puVar7[-0x50];
        puVar7 = puVar7 + 1;
        *(int *)(iVar3 + iVar1) = *(int *)(iVar3 + iVar1) + 1;
        uVar2 = uVar2 + 1;
        uVar4 = count_string_bytes(acStack_58);
      } while (uVar2 < uVar4);
    }
  }
  return;
}

/* @k10d prime_buf_pool_client_on_msg @ 0x104f4e0c
 * name: verified (PrimeBufPoolClient msg handler: dispatch event 0x1100001 across 12 aebuf/aeev ops)
 * unit: settings_buf_mgr_259
 * @end */
void prime_buf_pool_client_on_msg(PrimeBufPoolClient *self, int *msg, uint32_t param_3)
{
    uint32_t *payload;
    void *mgr;
    int *sender;

    (void)param_3;
    if (msg == (int *)0) {
        return;
    }
    if (msg[2] != 0x1100001) {
        goto done_clear_flag;
    }
    mgr = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(mgr, 0x16, 1);
    payload = (uint32_t *)(uintptr_t)msg[1];
    switch (*payload) {
    case 0:
        if (payload[1] == 0U) {
            aebuf_call_helper_with_128_128((int)(uintptr_t)self, (int *)(uintptr_t)payload[2]);
            sender = (int *)(uintptr_t)*msg;
        } else {
            aebuf_allocate_and_dispatch_three_blocks((int)(uintptr_t)self, (int)payload[2], (int)payload[1]);
            sender = (int *)(uintptr_t)*msg;
        }
        break;
    case 1:
        aebuf_select_pair_by_two_flags((int)(uintptr_t)self, (int *)(uintptr_t)payload[2], (uint)payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 2:
        aebuf_compute_scaled_pair_and_call((int)(uintptr_t)self, (int)payload[2], (uint)payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 3:
        aeev_allocate_and_configure_three_buffers_104f7774((int)(uintptr_t)self, (int)payload[2], (int)payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 4:
        aebuf_configure_image_pipeline_buffers((int)(uintptr_t)self, (uint32_t *)(uintptr_t)payload[2], (int)payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 5:
        aebuf_allocate_and_configure_buffer_104f6c38((int)(uintptr_t)self, (int *)(uintptr_t)payload[2]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 6:
        aebuf_allocate_and_dispatch_three_blocks((int)(uintptr_t)self, (int)payload[2], (int)payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 7:
        aebuf_mark_invalid_pixel_pairs((uint32_t)(uintptr_t)self, (int *)(uintptr_t)payload[2]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 8:
        aeev_process_sensor_buffer_blocks((int)(uintptr_t)self, (int)payload[2], payload[1]);
        goto reply_sender;
    case 9:
        aeev_allocate_and_configure_buffer_regions((int)(uintptr_t)self, (int)payload[2], payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 10:
        aebuf_median_smooth_image_rows((uint32_t)(uintptr_t)self, (int)payload[2], payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    case 0xb:
        aeev_allocate_and_init_buffer_struct_104f711e((int)(uintptr_t)self, (int)payload[2], payload[1]);
        sender = (int *)(uintptr_t)*msg;
        break;
    default:
    reply_sender:
        sender = (int *)(uintptr_t)*msg;
    }
    (((vtbl_entry *)(uintptr_t)*sender)[2].fn)(
        (int)(uintptr_t)sender + (int)((vtbl_entry *)(uintptr_t)*sender)[2].adj, 0x1100001, msg[3]);
done_clear_flag:
    mgr = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(mgr, 0x16, 0);
}

/* @k10d empty_stub_104f4d7c @ 0x104f4d7c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 259_settings_buffer_manager (address-natural: after call_helper_with_constant_22 0x104f4d60)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104f4d7c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d prime_buf_pool_client_init @ 0x104f4d30
 * name: verified (PrimeBufPoolClient vslot 2: create event flag and start prio 0xf task)
 * unit: settings_buf_mgr_259
 * @end */
uint32_t prime_buf_pool_client_init(PrimeBufPoolClient *self)
{
    rtos_event_flag_create_auto(&self->event_flag, 0U);
    rtos_task_alloc_and_create(&self->msg_task.task, 0xf, 0x1000, 4);
    return 1U;
}

/* @k10d parse_and_store_buffered_records @ 0x104f499c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Parses a stream of records from a buffer and stores them into an array within the
 *   object.
 * summary:
 *   The function checks if the object is active and the index is valid. It calls
 *   compute_indexed_difference to get the record count, then uses
 *   format_string_to_buffer_10545140 and count_string_bytes to parse records from the
 *   buffer (param_2). It iterates through the parsed records, storing each one into the
 *   object's array at offset 0x30 and incrementing a counter. The specific data type and
 *   subsystem are not identifiable from the pseudocode.
 * @end */

void parse_and_store_buffered_records(int param_1,void *param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  void *pvVar6;
  uint8_t *puVar7;
  char acStack_58 [80];
  
  puVar7 = ((uint8_t *)acStack_58 + 0x50);
  if (((*(char *)(param_1 + 0x40) != '\0') && (param_4 < 4)) &&
     (pvVar6 = (void *)param_4, uVar2 = compute_indexed_difference(param_1,param_4), 9 < uVar2)) {
    if (param_3 == 0) {
      pcVar5 = &DAT_105c3b04/*ROM*/;
    }
    else {
      pcVar5 = &DAT_105c3afc/*ROM*/;
    }
    format_string_to_buffer_10545140(acStack_58,pcVar5,param_2,pvVar6);
    iVar3 = count_string_bytes(acStack_58);
    uVar2 = 0;
    if (iVar3 != 0) {
      iVar3 = param_4 * 4;
      do {
        iVar1 = param_1 + 0x30;
        **(uint8_t **)(iVar1 + iVar3) = puVar7[-0x50];
        puVar7 = puVar7 + 1;
        *(int *)(iVar3 + iVar1) = *(int *)(iVar3 + iVar1) + 1;
        uVar2 = uVar2 + 1;
        uVar4 = count_string_bytes(acStack_58);
      } while (uVar2 < uVar4);
    }
  }
  return;
}

/* @k10d parse_two_string_lists_into_array @ 0x104f4b30
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Parses two comma-separated string lists into a 4-element array at param_1+0x30,
 *   incrementing a counter per token.
 * summary:
 *   Gated on param_1+0x40 being non-null and param_4 < 4, it first calls
 *   compute_indexed_difference and proceeds only if the result exceeds 0x5a. It then uses
 *   format_string_to_buffer_10545140 with the string at 0x105c3b0c and count_string_bytes
 *   to extract tokens, writing each into the array at param_1+0x30 and incrementing the
 *   adjacent counter. A second loop iterates 16 times over bytes of param_3, using the
 *   string at 0x105c3b18 to parse further tokens into the same array. The callees are
 *   unnamed, so the exact string format and array semantics are inferred from the token-
 *   copy and counter-increment pattern.
 * @end */

void parse_two_string_lists_into_array(int param_1,void *param_2,int param_3,void *param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  uint8_t *puVar5;
  int iVar6;
  uint uStack_80;
  char acStack_6c [100];
  
  if (((*(char *)(param_1 + 0x40) != '\0') && ((int)param_4 < 4)) &&
     (pvVar4 = param_4, uVar1 = compute_indexed_difference(param_1,(int)param_4), 0x5a < uVar1)) {
    format_string_to_buffer_10545140(acStack_6c,(char *)0x105c3b0c/*ROM*/,param_2,pvVar4);
    iVar2 = count_string_bytes(acStack_6c);
    uVar1 = 0;
    if (iVar2 != 0) {
      iVar2 = (int)param_4 * 4;
      puVar5 = ((uint8_t *)acStack_6c + 0x64);
      do {
        iVar6 = param_1 + 0x30;
        **(uint8_t **)(iVar6 + iVar2) = puVar5[-100];
        puVar5 = puVar5 + 1;
        *(int *)(iVar2 + iVar6) = *(int *)(iVar2 + iVar6) + 1;
        uVar1 = uVar1 + 1;
        uVar3 = count_string_bytes(acStack_6c);
      } while (uVar1 < uVar3);
    }
    uStack_80 = 0;
    iVar2 = (int)param_4 * 4;
    do {
      format_string_to_buffer_10545140(acStack_6c,(char *)0x105c3b18/*ROM*/,(char *)(uint)*(byte *)(param_3 + uStack_80),pvVar4
                  );
      iVar6 = count_string_bytes(acStack_6c);
      uVar1 = 0;
      puVar5 = ((uint8_t *)acStack_6c + 0x64);
      if (iVar6 != 0) {
        do {
          iVar6 = param_1 + 0x30;
          **(uint8_t **)(iVar6 + iVar2) = puVar5[-100];
          *(int *)(iVar2 + iVar6) = *(int *)(iVar2 + iVar6) + 1;
          uVar1 = uVar1 + 1;
          uVar3 = count_string_bytes(acStack_6c);
          puVar5 = puVar5 + 1;
        } while (uVar1 < uVar3);
      }
      uStack_80 = uStack_80 + 1;
    } while (uStack_80 < 0x10);
  }
  return;
}

/* @k10d read_fourth_word_from_array @ 0x104f4ae6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 4th word (index 3) from a memory block if the index is valid, otherwise
 *   returns 0.
 * summary:
 *   The function takes a base pointer and an index. If the index is less than 4, it
 *   dereferences the pointer at offset 0x10 plus the index times 4. Otherwise, it returns
 *   0. No callees are involved.
 * @end */

uint32_t read_fourth_word_from_array(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 4) {
    uVar1 = *(uint32_t *)(param_1 + 0x10 + param_2 * 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d release_heap_backed_struct @ 0x104f4786
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Frees four heap-allocated sub-blocks referenced by a struct and optionally frees the
 *   struct itself.
 * summary:
 *   If param_1 is non-NULL and its byte at offset 0x40 is set, it releases the pointers
 *   stored at offsets 0x10, 0x14, 0x18, and 0x1c via mempool_release_block against the
 *   system heap, zeroing the corresponding fields and the 0x30-0x3c range. It then clears
 *   the 0x40 flag and, if bit 0 of param_2 is set, frees the struct itself with heap_free.
 *   The struct layout and subsystem role are not identifiable from the code alone.
 * @end */

void release_heap_backed_struct(int param_1,uint param_2)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    if (*(char *)(param_1 + 0x40) != '\0') {
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,*(void **)(param_1 + 0x10));
      *(uint32_t *)(param_1 + 0x30) = 0;
      *(uint32_t *)(param_1 + 0x10) = 0;
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,*(void **)(param_1 + 0x14));
      *(uint32_t *)(param_1 + 0x34) = 0;
      *(uint32_t *)(param_1 + 0x14) = 0;
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,*(void **)(param_1 + 0x18));
      *(uint32_t *)(param_1 + 0x38) = 0;
      *(uint32_t *)(param_1 + 0x18) = 0;
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,*(void **)(param_1 + 0x1c));
      *(uint32_t *)(param_1 + 0x3c) = 0;
      *(uint32_t *)(param_1 + 0x1c) = 0;
    }
    *(uint8_t *)(param_1 + 0x40) = 0;
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d prime_buf_pool_client_on_event @ 0x104f4d7e
 * name: verified (PrimeBufPoolClient event listener: signal event_flag on 7 capture/state events)
 * unit: settings_buf_mgr_259
 * @end */
uint32_t prime_buf_pool_client_on_event(PrimeBufPoolClient *self, int event_id)
{
    if ((((event_id == 0x400001) || (event_id == 0x400003)) || (event_id == 0x300002)) ||
        (((event_id == 0x300001 || (event_id == 0x1010000)) ||
         ((event_id == 0x1130001 || (event_id == 0x900001)))))) {
        rtos_event_flag_set(&self->event_flag, 1U);
    }
    return 0U;
}
