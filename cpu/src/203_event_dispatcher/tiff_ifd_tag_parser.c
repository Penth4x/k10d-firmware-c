/* ---------------------------------------------------------------------------
 * tiff_ifd_tag_parser.c — TiffIfdTagParser (vtable 0x105b5668 @+0x04, 0x1c bytes: TIFF/RAW IFD0/IFD1/SubIFD/ExifIFD tag parser), 10 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"
#include "tiff_ifd_tag_parser.h"

/* @k10d tiff_ifd_tag_parser_new @ 0x1049956a
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b5668; returns param_1)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5668 (vtable 0x105b5668, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b5668; returns param_1
 * @end */
int tiff_ifd_tag_parser_new(cls_105b5668 *param_1)

{
  if ((param_1 != (cls_105b5668 *)0x0) ||
     (param_1 = (cls_105b5668 *)heap_alloc((void *)0x1c), param_1 != (cls_105b5668 *)0x0)) {
    cls_105b9734_new((cls_105b9734 *)param_1);
    param_1->field_0x4 = 0x105b5668/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    cls_105d6dc8_new((cls_105d6dc8 *)&param_1->field_0x18);
  }
  return (int)param_1;
}

/* @k10d tiff_ifd_tag_parser_delete @ 0x104995be
 * name: verified (structural evidence: stores vtable 0x105b5668 to *this; heap_free(this) under (param_2 & 1))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5668 (vtable 0x105b5668): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5668 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void tiff_ifd_tag_parser_delete(cls_105b5668 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5668 *)0x0) {
    param_1->field_0x4 = 0x105b5668/*ROM*/;
    cls_105d6dc8_delete((void *)&param_1->field_0x18,2);
    reset_vtable_and_free_if_flagged_104cee74(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d tiff_ifd_tag_parser_bind_record @ 0x10499604
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Populates fields 2-5 of an object from a base pointer and three calls to
 *   exif_image_rec_get_subimage.
 * summary:
 *   Checks if the first field of the object is non-null. If so, it sets field 2 to the base
 *   pointer plus 0xf4, and then calls exif_image_rec_get_subimage with the base pointer and
 *   indices 2, 0, and 3, storing the results in fields 3, 4, and 5 respectively. Returns
 *   true if the initial pointer was non-null. The specific role of
 *   exif_image_rec_get_subimage is unknown, so the subsystem is not identifiable.
 * @end */
bool tiff_ifd_tag_parser_bind_record(cls_105b5668 *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1->field_0x0;
  if (iVar1 != 0) {
    param_1->field_0x8 = iVar1 + 0xf4;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)iVar1,2);
    param_1->field_0xc = iVar2;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)param_1->field_0x0,0);
    param_1->field_0x10 = iVar2;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)param_1->field_0x0,3);
    param_1->field_0x14 = iVar2;
  }
  return iVar1 != 0;
}

/* @k10d tiff_ifd_tag_parser_on_tag @ 0x10499652
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Selects one of two helper functions based on a mode parameter and returns its result.
 * summary:
 *   The function branches on param_3: if 0 it calls tiff_ifd_tag_parser_on_main_ifd_tag, if 1 it
 *   calls tiff_ifd_tag_parser_on_exif_ifd_tag, otherwise it returns 1. It is virtual slot 3 of
 *   cls_105b5668. The callees are unnamed, so the specific subsystem role is not
 *   determinable from this code alone.
 * @end */
uint32_t tiff_ifd_tag_parser_on_tag(cls_105b5668 *param_1,ushort *param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = tiff_ifd_tag_parser_on_main_ifd_tag((int)param_1,param_2,param_4);
  }
  else if (param_3 == 1) {
    uVar1 = tiff_ifd_tag_parser_on_exif_ifd_tag((int)param_1,param_2,param_4);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d tiff_ifd_tag_parser_is_sub_ifd_tag @ 0x10499674
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 203_event_dispatcher (address-natural: after tiff_ifd_tag_parser_on_tag 0x10499652)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool tiff_ifd_tag_parser_is_sub_ifd_tag(uint32_t param_1,int param_2)

{
  return param_2 == 0x8769;
}

/* @k10d tiff_ifd_tag_parser_on_main_ifd_tag @ 0x10499682
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Selects and calls one of three helper functions based on the value of param_3,
 *   returning the helper's result or 1 for unknown values.
 * summary:
 *   The function branches on param_3: 0 calls tiff_ifd_tag_parser_on_ifd0_tag, 1 calls
 *   tiff_ifd_tag_parser_on_ifd1_tag, 2 calls tiff_ifd_tag_parser_on_ifd2_tag, and any
 *   other value returns 1. param_1 and param_2 are received but not used in the visible
 *   logic. It is invoked as virtual method slot 3 of class cls_105b5668.
 * @end */
uint32_t tiff_ifd_tag_parser_on_main_ifd_tag(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = tiff_ifd_tag_parser_on_ifd0_tag((uint32_t)param_1,(ushort *)(uint32_t)param_2);
  }
  else if (param_3 == 1) {
    uVar1 = tiff_ifd_tag_parser_on_ifd1_tag((uint32_t)param_1,(short *)(uint32_t)param_2);
  }
  else if (param_3 == 2) {
    uVar1 = tiff_ifd_tag_parser_on_ifd2_tag((uint32_t)param_1,(short *)(uint32_t)param_2);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d tiff_ifd_tag_parser_on_ifd0_tag @ 0x104996aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint32_t tiff_ifd_tag_parser_on_ifd0_tag(int param_1,ushort *param_2)

{
  ushort uVar1;
  
  uVar1 = *param_2;
  if (uVar1 == 0x110) {
    process_type2_event_and_store_result(param_1 + 0x18,*(uint32_t *)(param_1 + 8),(int)param_2);
  }
  else if (uVar1 < 0x111) {
    if (uVar1 == 0x100) {
      dispatch_by_type_field_1051ddee((uint32_t)(param_1 + 0x18),(uint *)(*(uint32_t *)(param_1 + 0x14)),param_2);
    }
    else if (uVar1 == 0x101) {
      read_value_by_type_1051de34(param_1 + 0x18,*(uint32_t *)(param_1 + 0x14),param_2);
    }
    else if (uVar1 == 0x103) {
      query_status_code_and_map(param_1 + 0x18,*(uint32_t *)(param_1 + 0x14),(int)param_2);
    }
    else if (uVar1 == 0x106) {
      check_status_and_set_result(param_1 + 0x18,*(uint32_t *)(param_1 + 0x14),(int)param_2);
    }
  }
  else if (uVar1 == 0x117) {
    accumulate_array_values_by_type(param_1 + 0x18,*(uint32_t *)(param_1 + 0x14),param_2);
  }
  else if (uVar1 < 0x118) {
    if (uVar1 == 0x111) {
      compute_offset_by_type(param_1 + 0x18,*(int *)(param_1 + 0x14),param_2,0);
    }
    else if (uVar1 == 0x112) {
      query_mode_state_if_type_three((uint32_t)(param_1 + 0x18),(int *)(*(uint32_t *)(param_1 + 8)),(uint)param_2);
    }
  }
  else if (uVar1 == 0x11c) {
    check_status_and_set_flag(param_1 + 0x18,*(uint32_t *)(param_1 + 0x14),(int)param_2);
  }
  else if (uVar1 == 0x131) {
    dispatch_param3_handler(param_1 + 0x18,*(uint32_t *)(param_1 + 8),(int)param_2);
  }
  return 1;
}

/* @k10d tiff_ifd_tag_parser_on_ifd1_tag @ 0x104997fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches a command based on the type value in param_2 to one of five handler
 *   functions.
 * summary:
 *   Reads the first short from param_2 and uses it as a switch key. Depending on the value
 *   (0x100, 0x101, 0x103, 0x201, 0x202), it calls a specific handler function, passing
 *   param_1+0x18 and the value at param_1+0x10 as arguments. Returns 1 on success.
 * @end */
uint32_t tiff_ifd_tag_parser_on_ifd1_tag(int param_1,short *param_2)

{
  short sVar1;
  
  sVar1 = *param_2;
  if (sVar1 == 0x100) {
    dispatch_by_type_field_1051ddee((uint32_t)(param_1 + 0x18),(uint *)(*(uint32_t *)(param_1 + 0x10)),(void *)param_2);
  }
  else if (sVar1 == 0x101) {
    read_value_by_type_1051de34(param_1 + 0x18,*(uint32_t *)(param_1 + 0x10),(void *)param_2);
  }
  else if (sVar1 == 0x103) {
    query_status_code_and_map(param_1 + 0x18,*(uint32_t *)(param_1 + 0x10),(int)param_2);
  }
  else if (sVar1 == 0x201) {
    compute_offset_if_type_four(param_1 + 0x18,*(int *)(param_1 + 0x10),param_2,0);
  }
  else if (sVar1 == 0x202) {
    check_object_type_and_query(param_1 + 0x18,*(uint32_t *)(param_1 + 0x10),(void *)param_2);
  }
  return 1;
}

/* @k10d tiff_ifd_tag_parser_on_ifd2_tag @ 0x10499896
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches a command based on the value in param_2 to one of five handler functions.
 * summary:
 *   Reads the first short from param_2 and uses it as a switch key. Depending on the value
 *   (0x100, 0x101, 0x103, 0x201, 0x202), it calls a specific handler function, passing
 *   param_1 + 0x18 and the value at param_1 + 0xc. For the 0x201 case, it also passes
 *   param_2 and 0. Returns 1 unconditionally.
 * @end */
uint32_t tiff_ifd_tag_parser_on_ifd2_tag(int param_1,short *param_2)

{
  short sVar1;
  
  sVar1 = *param_2;
  if (sVar1 == 0x100) {
    dispatch_by_type_field_1051ddee((uint32_t)(param_1 + 0x18),(uint *)(*(uint32_t *)(param_1 + 0xc)),param_2);
  }
  else if (sVar1 == 0x101) {
    read_value_by_type_1051de34(param_1 + 0x18,*(uint32_t *)(param_1 + 0xc),param_2);
  }
  else if (sVar1 == 0x103) {
    query_status_code_and_map(param_1 + 0x18,*(uint32_t *)(param_1 + 0xc),(int)param_2);
  }
  else if (sVar1 == 0x201) {
    compute_offset_if_type_four(param_1 + 0x18,*(int *)(param_1 + 0xc),param_2,0);
  }
  else if (sVar1 == 0x202) {
    check_object_type_and_query(param_1 + 0x18,*(uint32_t *)(param_1 + 0xc),param_2);
  }
  return 1;
}

/* @k10d tiff_ifd_tag_parser_on_exif_ifd_tag @ 0x10499932
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint32_t tiff_ifd_tag_parser_on_exif_ifd_tag(int param_1,ushort *param_2,int param_3)

{
  ushort uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (param_3 == 0) {
    uVar1 = *param_2;
    if (uVar1 == 0x9003) {
      check_and_copy_if_type_two(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x9004) {
      if (uVar1 == 0x829a) {
        check_type_and_copy_two_values_1051e070(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x829d) {
        check_type_and_copy_two_values_1051e0ac(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x8827) {
        check_type_and_store_result(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0x9204) {
      check_and_extract_pair_values(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
      uVar2 = 1;
    }
    else if (uVar1 == 0x9207) {
      map_mode_status_to_code(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
      uVar2 = 1;
    }
    else if (uVar1 == 0x920a) {
      check_and_copy_two_values(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
      uVar2 = 1;
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}
