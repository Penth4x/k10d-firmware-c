#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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

/* @k10d cls_105d3f20_delete @ 0x104f4cbc
 * name: verified (structural evidence: stores vtable 0x105d3f20 to *this; heap_free(this) under (param_2 & 1))
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d3f20 (vtable 0x105d3f20): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d3f20 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d3f20_delete(cls_105d3f20 *param_1,uint param_2)

{
  if (param_1 != (cls_105d3f20 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d3f20/*ROM*/);
    param_1->field_0x4 = 0x105d3f58/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d3f70/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x38), 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x8,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d3f20_new @ 0x104f4c3a
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105d3f20; returns param_1)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d3f20 (vtable 0x105d3f20, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105d3f20; returns param_1
 * @end */

uint32_t * cls_105d3f20_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x40), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d3f20/*ROM*/;
    param_1[1] = 0x105d3f58/*ROM*/;
    param_1[6] = 0x105d3f70/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xe))));
  }
  return param_1;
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

/* @k10d dispatch_event_by_type_104f4e0c @ 0x104f4e0c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches an event to a type-specific handler based on a switch statement, then
 *   invokes a virtual callback.
 * summary:
 *   The function checks if the event type (param_2[2]) is 0x1100001. If so, it acquires a
 *   lock (update_camera_state_flags with 1), switches on the event subtype (param_2[1][0])
 *   to call one of 12 different handler functions, and then calls a virtual method (slot 2)
 *   on the object pointed to by param_2[0]. Finally, it releases the lock
 *   (update_camera_state_flags with 0).
 * @end */

/* WARNING: Instruction at (ram,0x104f4e1e) overlaps instruction at (ram,0x104f4e1c)
    */

void dispatch_event_by_type_104f4e0c(cls_105d3f20 *param_1,int *param_2, uint32_t param_3)
{
  uint32_t *puVar1;
  void *pvVar2;
  int *piVar3;
  
  if (param_2 == (int *)0x0) {
    return;
  }
  if (param_2[2] != 0x1100001) goto code_r0x104f4f7e;
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar2,0x16,1);
  puVar1 = (uint32_t *)param_2[1];
  switch(*puVar1) {
  case 0:
    if (puVar1[1] == 0) {
      aebuf_call_helper_with_128_128((int)(param_1),(int *)(puVar1[2]));
      piVar3 = (int *)*param_2;
    }
    else {
      aebuf_allocate_and_dispatch_three_blocks((int)(param_1),(int)(puVar1[2]),(int)(puVar1[1]));
      piVar3 = (int *)*param_2;
    }
    break;
  case 1:
    aebuf_select_pair_by_two_flags((int)(param_1),(int *)(puVar1[2]),(uint)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 2:
    aebuf_compute_scaled_pair_and_call((int)(param_1),(int)(puVar1[2]),(uint)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 3:
    aeev_allocate_and_configure_three_buffers_104f7774((int)(param_1),(int)(puVar1[2]),(int)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 4:
    aebuf_configure_image_pipeline_buffers((int)(param_1),(uint32_t *)(puVar1[2]),(int)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 5:
    aebuf_allocate_and_configure_buffer_104f6c38((int)param_1,(int *)puVar1[2]);
    piVar3 = (int *)*param_2;
    break;
  case 6:
    aebuf_allocate_and_dispatch_three_blocks((int)(param_1),(int)(puVar1[2]),(int)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 7:
    aebuf_mark_invalid_pixel_pairs((uint32_t)(param_1),(int *)puVar1[2]);
    piVar3 = (int *)*param_2;
    break;
  case 8:
    aeev_process_sensor_buffer_blocks((int)(param_1),(int)(puVar1[2]),(uint32_t)(puVar1[1]));
    goto code_r0x104f4f60;
  case 9:
    aeev_allocate_and_configure_buffer_regions((int)(param_1),(int)(puVar1[2]),(uint32_t)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 10:
    aebuf_median_smooth_image_rows((uint32_t)(param_1),(int)(puVar1[2]),(uint32_t)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  case 0xb:
    aeev_allocate_and_init_buffer_struct_104f711e((int)(param_1),(int)(puVar1[2]),(uint32_t)(puVar1[1]));
    piVar3 = (int *)*param_2;
    break;
  default:
code_r0x104f4f60:
    piVar3 = (int *)*param_2;
  }
  (((vtbl_entry*)(*piVar3))[2].fn)((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[2].adj,0x1100001,param_2[3]);
code_r0x104f4f7e:
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar2,0x16,0);
  return;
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

/* @k10d init_object_fields_and_buffer @ 0x104f4d30
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a field at offset 0x38 and a buffer at offset 8 within the object.
 * summary:
 *   This function takes an object pointer (param_1) and performs two initialization steps.
 *   It calls wait_flg_obj on the field at offset 0x38 with a zero argument, likely clearing
 *   or resetting it. It then calls rtos_task_alloc_and_create on the field at offset 8 with
 *   parameters 0xf, 0x1000, and 4, which appears to initialize a buffer or array of 15
 *   elements with a size of 4096 and a type/flag of 4. The function returns 1, indicating
 *   success.
 * @end */

uint32_t init_object_fields_and_buffer(cls_105d3f20 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x38), 0);
  rtos_task_alloc_and_create((RtosTask *)&param_1->field_0x8,0xf,0x1000,4);
  return 1;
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

/* @k10d set_flag_for_event_ids @ 0x104f4d7e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 259_settings_buffer_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x38 of an object if the event ID matches one of eight specific
 *   values.
 * summary:
 *   Checks param_2 against a hardcoded list of eight event identifiers (0x400001, 0x400003,
 *   0x300002, 0x300001, 0x1010000, 0x1130001, 0x900001). If a match is found, it calls
 *   set_flg_obj on the pointer at param_1 + 0x38. Returns 0 unconditionally.
 * @end */

uint32_t set_flag_for_event_ids(cls_105d3f20 *param_1,int param_2)

{
  if ((((param_2 == 0x400001) || (param_2 == 0x400003)) || (param_2 == 0x300002)) ||
     (((param_2 == 0x300001 || (param_2 == 0x1010000)) ||
      ((param_2 == 0x1130001 || (param_2 == 0x900001)))))) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x38), 0x1);
  }
  return 0;
}
