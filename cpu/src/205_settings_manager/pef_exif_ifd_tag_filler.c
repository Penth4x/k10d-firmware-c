/* ---------------------------------------------------------------------------
 * pef_exif_ifd_tag_filler.c — PefExifIfdTagFiller (cls_105b5cbc, 0x30 bytes: PEF ExifIFD tag filler incl. 0xA302 CFAPattern), 7 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "pef_exif_ifd_tag_filler.h"

/* @k10d pef_exif_ifd_tag_filler_new @ 0x104a135e
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b5cbc; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5cbc (vtable 0x105b5cbc, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b5cbc; returns param_1
 * @end */
cls_105b6174 * pef_exif_ifd_tag_filler_new(cls_105b5cbc *param_1)

{
  if ((param_1 != (cls_105b5cbc *)0x0) ||
     (param_1 = (cls_105b5cbc *)heap_alloc((void *)0x30), (cls_105b6174 *)param_1 != (cls_105b6174 *)0x0)) {
    cls_105b6174_new((cls_105b6174 *)param_1);
    ((cls_105b6174 *)param_1)->field_0x4 = 0x105b5cbc/*ROM*/;
  }
  return (cls_105b6174 *)param_1;
}

/* @k10d pef_exif_ifd_tag_filler_delete @ 0x104a1394
 * name: verified (structural evidence: stores vtable 0x105b5cbc to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5cbc (vtable 0x105b5cbc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5cbc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void pef_exif_ifd_tag_filler_delete(cls_105b5cbc *param_1,uint param_2)

{
  if (param_1 != (cls_105b5cbc *)0x0) {
    param_1->field_0x4 = 0x105b5cbc/*ROM*/;
    cls_105b6174_delete((cls_105b6174 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d pef_exif_ifd_tag_filler_prepare @ 0x104a13cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_exif_ifd_tag_filler_prepare(cls_105b5cbc *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  (((vtbl_entry*)(param_1->field_0x4))[7].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[7].adj);
  iVar1 = call_init_then_query_param((cls_105b6174 *)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x4))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[8].adj);
  }
  return uVar2;
}

/* @k10d pef_exif_ifd_tag_filler_reset @ 0x104a1410
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 205_settings_manager (address-natural: after pef_exif_ifd_tag_filler_prepare 0x104a13cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_exif_ifd_tag_filler_reset(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d pef_exif_ifd_tag_filler_bind_images @ 0x104a1412
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_exif_ifd_tag_filler_prepare 0x104a13cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_exif_ifd_tag_filler_bind_images(void)

{
  return 1;
}

/* @k10d pef_exif_ifd_tag_filler_on_tag @ 0x104a1416
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status flag and a magic value, then conditionally calls a handler.
 * summary:
 *   The function calls dispatch_event_by_code_104a1a96 to retrieve a status value. If the
 *   status is zero and the first short of param_2 equals 0xa302 (two's complement of
 *   -0x5cfe), it calls pef_exif_ifd_tag_filler_set_cfa_pattern with the original parameters and returns 1.
 *   Otherwise, it returns 0. The specific subsystem is not identifiable from the provided
 *   pseudocode and unknown callees.
 * @end */
uint32_t pef_exif_ifd_tag_filler_on_tag(cls_105b5cbc *param_1,short *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 1;
  iVar1 = dispatch_event_by_code_104a1a96((uint32_t)param_1,(ushort *)(uint32_t)param_2);
  if (iVar1 == 0) {
    if (*param_2 == -0x5cfe) {
      pef_exif_ifd_tag_filler_set_cfa_pattern((uint32_t)param_1,param_2);
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d pef_exif_ifd_tag_filler_set_cfa_pattern @ 0x104a144a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_exif_ifd_tag_filler_set_cfa_pattern(uint32_t param_1,void *param_2)

{
  copy_bytes_to_struct_field((int)param_2,(void *)0x105b5c2c/*ROM*/,8);
  return;
}
