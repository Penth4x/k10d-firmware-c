/* ---------------------------------------------------------------------------
 * exif_tag_parser.c — ExifTagParser (vtable 0x105b55fc @+0x04, 0x18 bytes: EXIF IFD0/IFD1/ExifIFD/InteropIFD tag parser), 11 functions (Unit 202)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "exif_tag_entry.h"
#include "exif_photo_info.h"
#include "exif_tag_parser.h"
#include "imaging_ctx_ops.h"

/* @k10d exif_tag_parser_new @ 0x10498b68
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b55fc; returns param_1)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b55fc (vtable 0x105b55fc, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b55fc; returns param_1
 * @end */
ExifTagParser *exif_tag_parser_new(ExifTagParser *self)

{
  if ((self != (ExifTagParser *)0x0) ||
     (self = (ExifTagParser *)heap_alloc((void *)sizeof(ExifTagParser)), self != (ExifTagParser *)0x0)) {
    cls_105b9734_new((cls_105b9734 *)self);
    self->vtable = 0x105b55fc/*ROM*/;
    self->photo_info = (ExifPhotoInfo *)0x0;
    self->sub2 = (ExifSubImage *)0x0;
    self->sub0 = (ExifSubImage *)0x0;
    exif_tag_value_decoder_new(&self->tag_helper);
  }
  return self;
}

/* @k10d exif_tag_parser_delete @ 0x10498bb8
 * name: verified (structural evidence: stores vtable 0x105b55fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b55fc (vtable 0x105b55fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b55fc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_tag_parser_delete(ExifTagParser *self, uint flags)

{
  if (self != (ExifTagParser *)0x0) {
    self->vtable = 0x105b55fc/*ROM*/;
    exif_tag_value_decoder_delete(&self->tag_helper, 2U);
    imaging_ctx_reset_vtable_and_free_if_flagged((cls_105b55fc *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d exif_tag_parser_bind_record @ 0x10498bfe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Initializes object fields by storing an offset and two values from a helper call.
 * summary:
 *   Checks if the first field of the object is non-zero. If so, it sets the third field to
 *   the first field plus 0xf4. It then calls exif_image_rec_get_subimage twice with the
 *   first field and indices 2 and 0, storing the results in the fourth and fifth fields
 *   respectively. Returns true if the first field was non-zero.
 * @end */
bool exif_tag_parser_bind_record(ExifTagParser *self)

{
  ExifImageRecord *rec;
  
  rec = self->record;
  if (rec != (ExifImageRecord *)0x0) {
    self->photo_info = &rec->photo_info;
    self->sub2 = exif_image_rec_get_subimage(rec, 2);
    self->sub0 = exif_image_rec_get_subimage(self->record, 0);
  }
  return rec != (ExifImageRecord *)0x0;
}

/* @k10d exif_tag_parser_on_tag @ 0x10498c3c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of three helper functions based on the value of param_3, returning 1
 *   for unknown values.
 * summary:
 *   This function acts as a simple switch dispatcher. It checks the integer parameter
 *   param_3: if 0, it calls exif_tag_parser_on_ifd0_ifd1_tag with the other arguments; if 1,
 *   it calls exif_tag_parser_on_exif_ifd_tag; if 2, it calls
 *   exif_tag_parser_on_interop_tag; otherwise it returns 1. It is virtual method slot
 *   3 of class cls_105b55fc.
 * @end */
uint32_t exif_tag_parser_on_tag(ExifTagParser *self, uint32_t tag, int ifd_group, uint32_t ifd_idx)

{
  uint32_t uVar1;
  
  if (ifd_group == 0) {
    uVar1 = exif_tag_parser_on_ifd0_ifd1_tag(self, tag, (int)ifd_idx);
  }
  else if (ifd_group == 1) {
    uVar1 = exif_tag_parser_on_exif_ifd_tag(self, (ushort *)(uintptr_t)tag, (int)ifd_idx);   /* stock: mov r7,r6 in the beq:d delay slot, every arm */
  }
  else if (ifd_group == 2) {
    uVar1 = exif_tag_parser_on_interop_tag(self, (short *)(uintptr_t)tag, (int)ifd_idx);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d exif_tag_parser_is_sub_ifd_tag @ 0x10498c66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 202_ae_event_dispatch (address-natural: after exif_tag_parser_on_tag 0x10498c3c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_tag_parser_is_sub_ifd_tag(ExifTagParser *self, int tag_id)

{
  uint32_t uVar1;
  
  (void)self;
  if ((tag_id == 0x8769) || (tag_id == 0xa005)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d exif_tag_parser_on_ifd0_ifd1_tag @ 0x10498c7e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Selects and calls one of two helper functions based on a 0/1 mode index, returning 1
 *   for other values.
 * summary:
 *   The function branches on param_3: if 0 it calls exif_tag_parser_on_ifd0_tag, if 1 it
 *   calls exif_tag_parser_on_ifd1_tag, otherwise it returns the constant 1. The
 *   return value of the selected helper is passed back to the caller. It is invoked as
 *   virtual method slot 3 of class cls_105b55fc.
 * @end */
uint32_t exif_tag_parser_on_ifd0_ifd1_tag(ExifTagParser *self, uint32_t tag, int ifd_idx)

{
  uint32_t uVar1;
  
  if (ifd_idx == 0) {
    uVar1 = exif_tag_parser_on_ifd0_tag(self, (short *)(uintptr_t)tag);
  }
  else if (ifd_idx == 1) {
    uVar1 = exif_tag_parser_on_ifd1_tag(self, (short *)(uintptr_t)tag);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d exif_tag_parser_on_ifd0_tag @ 0x10498c9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of three handler functions based on a 16-bit code read from param_2.
 * summary:
 *   Reads the first short from param_2 and compares it against 0x112, 0x110, and 0x131.
 *   Depending on the match, it calls one of three distinct functions
 *   (query_mode_state_if_type_three, process_type2_event_and_store_result, or
 *   dispatch_param3_handler), passing param_1 + 0x14 and the value at param_1 + 8 as
 *   arguments. Returns 1 unconditionally.
 * @end */
uint32_t exif_tag_parser_on_ifd0_tag(ExifTagParser *self, short *param_2)

{
  short sVar1;
  
  sVar1 = *param_2;
  if (sVar1 == 0x112) {
    query_mode_state_if_type_three((uint32_t)(uintptr_t)&self->tag_helper,(int *)self->photo_info,(uint)param_2);
  }
  else if (sVar1 == 0x110) {
    process_type2_event_and_store_result((uint32_t)(uintptr_t)&self->tag_helper,(uint32_t)(uintptr_t)self->photo_info,(int)param_2);
  }
  else if (sVar1 == 0x131) {
    dispatch_param3_handler((uint32_t)(uintptr_t)&self->tag_helper,(uint32_t)(uintptr_t)self->photo_info,(int)param_2);
  }
  return 1;
}

/* @k10d exif_tag_parser_on_ifd1_tag @ 0x10498d02
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Dispatches a message based on its type code, calling specific handlers for types 0x103,
 *   0x201, and 0x202.
 * summary:
 *   The function reads a 16-bit type code from param_2. If the code is 0x103, it calls
 *   query_status_code_and_map with an offset pointer and a value from param_1. If the code
 *   is 0x201, it calls compute_offset_if_type_four with similar parameters plus the message
 *   pointer and 0. If the code is 0x202, it calls check_object_type_and_query. It returns 1
 *   in all cases. The callees are not named, so the specific subsystem is unknown.
 * @end */
uint32_t exif_tag_parser_on_ifd1_tag(ExifTagParser *self, short *param_2)

{
  short sVar1;
  
  sVar1 = *param_2;
  if (sVar1 == 0x103) {
    query_status_code_and_map((uint32_t)(uintptr_t)&self->tag_helper,(uint32_t)(uintptr_t)self->sub0,(int)param_2);
  }
  else if (sVar1 == 0x201) {
    compute_offset_if_type_four((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->sub0,param_2,0);
  }
  else if (sVar1 == 0x202) {
    check_object_type_and_query((uint32_t)(uintptr_t)&self->tag_helper,(uint32_t)(uintptr_t)self->sub0,param_2);
  }
  return 1;
}

/* @k10d exif_tag_parser_on_exif_ifd_tag @ 0x10498d6a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Routes an event based on its type code to one of ten handler functions.
 * summary:
 *   Checks if param_3 is zero and reads the event type from param_2. Uses a series of
 *   if/else comparisons to match the type against specific constants (e.g., 0x9003, 0x829a,
 *   0xa002). Calls the corresponding handler function, passing a pointer offset from
 *   param_1, a value from param_1, and the event data. Returns 1 if the event was
 *   processed, 0 otherwise.
 * @end */
/* WARNING: Instruction at (ram,0x10498d7a) overlaps instruction at (ram,0x10498d78)
    */

uint32_t exif_tag_parser_on_exif_ifd_tag(ExifTagParser *self, ushort *param_2, int param_3)

{
  ushort uVar1;
  uint32_t uVar2;
  
  if (param_3 == 0) {
    uVar1 = *param_2;
    if (uVar1 == 0x9003) {
      check_and_copy_if_type_two((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x9004) {
      if (uVar1 == 0x829a) {
        check_type_and_copy_two_values_1051e070((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x829d) {
        check_type_and_copy_two_values_1051e0ac((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x8827) {
        check_type_and_store_result((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x9000) {
        parse_two_byte_ascii_values((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0x920a) {
      check_and_copy_two_values((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x920b) {
      if (uVar1 == 0x9204) {
        check_and_extract_pair_values((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x9207) {
        map_mode_status_to_code((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->photo_info,param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0xa002) {
      query_param_by_type((uint32_t)(uintptr_t)&self->tag_helper,(int *)self->sub2,param_2);
      uVar2 = 1;
    }
    else if (uVar1 == 0xa003) {
      read_value_by_type_1051e246((uint32_t)(uintptr_t)&self->tag_helper,(int)(uintptr_t)self->sub2,param_2);
      uVar2 = 1;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d exif_tag_parser_on_interop_tag @ 0x10498ee2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Returns 1 if param_3 is zero, calling exif_tag_parser_parse_interop_index when param_2 points to
 *   value 1.
 * summary:
 *   The function tests param_3 for zero. If it is zero and the short at param_2 equals 1,
 *   it calls exif_tag_parser_parse_interop_index. It then returns 1 in that case, otherwise 0. It is
 *   invoked as virtual method slot 3 of cls_105b55fc.
 * @end */
uint32_t exif_tag_parser_on_interop_tag(ExifTagParser *self, short *param_2, int param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_3 == 0) {
    if (*param_2 == 1) {
      exif_tag_parser_parse_interop_index(self, (uint32_t)(uintptr_t)param_2);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d exif_tag_parser_parse_interop_index @ 0x10498efa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Queries two 4-byte status values via a helper and stores a 0/1/2 result code in a
 *   struct field.
 * summary:
 *   The function calls an indirect function pointer at 0x104a8c94 to resolve a handle from
 *   param_2, then calls compare_byte_arrays twice with different 4-byte data pointers
 *   (DAT_105b5aa4 and DAT_105b5aa0). Based on the return values of these calls, it sets a
 *   local variable to 1, 2, or 0. This value is then written to offset 0x18 of the object
 *   pointed to by *(param_1 + 8). The specific meaning of the status flags and the object
 *   structure is not determinable from the provided pseudocode and callees.
 * @end */
void exif_tag_parser_parse_interop_index(ExifTagParser *self, uint32_t param_2)

{
  uint32_t uVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  
  pvVar2 = (void *)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  iVar3 = compare_byte_arrays(pvVar2,&DAT_105b5aa4/*ROM*/,4);
  if (iVar3 == 0) {
    iVar3 = (int)(uintptr_t)self->photo_info;
    uVar1 = 1;
  }
  else {
    pvVar2 = (void *)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
    iVar4 = compare_byte_arrays(pvVar2,&DAT_105b5aa0/*ROM*/,4);
    iVar3 = (int)(uintptr_t)self->photo_info;
    if (iVar4 == 0) {
      uVar1 = 2;
    }
    else {
      uVar1 = 0;
    }
  }
  *(uint32_t *)(iVar3 + 0x18) = uVar1;
  return;
}
