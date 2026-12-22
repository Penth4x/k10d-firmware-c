/* ---------------------------------------------------------------------------
 * exif_ifd_tag_filler_base.c — ExifIfdTagFillerBase (cls_105b6174, 0x30 bytes: ExifIFD + InteropIFD 26-tag value filler base), 45 functions
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "mode_state_ctrl_107.h"
#include "exif_tag_entry.h"
#include "exif_tag_filler_base.h"
#include "exif_datetime_codec.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_info.h"
#include "exif_ifd_tag_filler_base.h"

/* @k10d exif_ifd_tag_filler_base_new @ 0x104a18f4
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b6174; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6174 (vtable 0x105b6174, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b6174; returns param_1
 * @end */
ExifIfdTagFillerBase *exif_ifd_tag_filler_base_new(ExifIfdTagFillerBase *self)

{
  uint32_t uVar1;
  
  if ((self != (ExifIfdTagFillerBase *)0x0) ||
     (self = (ExifIfdTagFillerBase *)heap_alloc((void *)sizeof(ExifIfdTagFillerBase)), self != (ExifIfdTagFillerBase *)0x0)) {
    exif_tag_filler_base_new(&self->base);
    self->base.vtable = 0x105b6174/*ROM*/;
    self->capture_meta = 0;
    self->hdr_info = 0;
    self->ae_info = 0;
    self->time_info = 0;
    self->lens_info = 0;
    self->flash_info = 0;
    self->custom_info = 0;
    self->color_info = 0;
    self->mode_info = (void *)0x0;
    self->helper_singleton = 0;
    uVar1 = get_or_init_heap_block();
    self->helper_singleton = uVar1;
  }
  return self;
}

/* @k10d exif_ifd_tag_filler_base_delete @ 0x104a1960
 * name: verified (structural evidence: stores vtable 0x105b6174 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6174 (vtable 0x105b6174): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6174 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_ifd_tag_filler_base_delete(ExifIfdTagFillerBase *self, uint flags)

{
  if (self != (ExifIfdTagFillerBase *)0x0) {
    self->base.vtable = 0x105b6174/*ROM*/;
    exif_tag_filler_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d exif_ifd_tag_filler_base_init @ 0x104a1998
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after exif_ifd_tag_filler_base_delete 0x104a1960)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_ifd_tag_filler_base_init(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d exif_ifd_tag_filler_base_noop @ 0x104a199c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 205_settings_manager (address-natural: after exif_ifd_tag_filler_base_init 0x104a1998)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_ifd_tag_filler_base_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_ifd_tag_filler_base_fill_tag @ 0x104a199e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_ifd_tag_filler_base_fill_tag(ExifIfdTagFillerBase *self, uint32_t param_2, int param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_3 == 1) {
    uVar1 = (((vtbl_entry*)(self->base.vtable))[9].fn)
                      ((int)&self->base.source + (int)((vtbl_entry*)(self->base.vtable))[9].adj,param_2,param_3);
  }
  else if (param_3 == 2) {
    uVar1 = (((vtbl_entry*)(self->base.vtable))[10].fn)
                      ((int)&self->base.source + (int)((vtbl_entry*)(self->base.vtable))[10].adj,param_2,param_3);
  }
  return uVar1;
}

/* @k10d exif_ifd_tag_filler_base_bind_photo @ 0x104a19dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an init routine, then conditionally calls a query routine on param_1 based on a
 *   status check.
 * summary:
 *   The function first calls exif_ifd_tag_filler_base_clear_ptrs with no arguments. It then calls
 *   an unknown function at 0x104a29d0 with param_1 as an argument. If that call returns 0,
 *   the function returns 0. Otherwise, it calls exif_ifd_tag_filler_base_cache_ptrs with param_1 and
 *   returns its result. The specific roles of the callees are unknown, so the behavior is
 *   described mechanically as a conditional dispatch based on a status check.
 * @end */
uint32_t exif_ifd_tag_filler_base_bind_photo(ExifIfdTagFillerBase *self)

{
  int iVar1;
  uint32_t uVar2;
  
  exif_ifd_tag_filler_base_clear_ptrs(self);
  iVar1 = exif_tag_filler_base_has_source(&self->base);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = exif_ifd_tag_filler_base_cache_ptrs(self);
  }
  return uVar2;
}

/* @k10d exif_ifd_tag_filler_base_clear_ptrs @ 0x104a1a02
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes nine consecutive 32-bit fields at offsets 8 through 0x28 of a structure passed
 *   in param_1.
 * summary:
 *   The function writes zero to nine 4-byte locations within the memory block pointed to by
 *   param_1. It does not touch the first 8 bytes of the structure. No other side effects or
 *   callees are present.
 * @end */
void exif_ifd_tag_filler_base_clear_ptrs(ExifIfdTagFillerBase *self)

{
  self->capture_meta = 0;
  self->hdr_info = 0;
  self->ae_info = 0;
  self->time_info = 0;
  self->lens_info = 0;
  self->flash_info = 0;
  self->custom_info = 0;
  self->color_info = 0;
  self->mode_info = (void *)0x0;
  return;
}

/* @k10d exif_ifd_tag_filler_base_cache_ptrs @ 0x104a1a2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Populates a structure with computed offsets based on a base pointer stored at offset 4.
 * summary:
 *   The function takes a pointer to a structure (param_1), reads an integer value from the
 *   object pointed to by the first field of param_1 (at offset 4), and stores this value
 *   into fields 2 and 3 of param_1. It then calculates several other fields (4 through 10)
 *   by adding fixed hexadecimal offsets (0x30, 0x1c, 0x7c, 0xfc, 0x4bc, 0x164, 0x4a8) to
 *   the value stored in field 2. It returns 1. No callees are invoked.
 * @end */
uint32_t exif_ifd_tag_filler_base_cache_ptrs(ExifIfdTagFillerBase *self)

{
  uint32_t uVar1;
  
  uVar1 = *(uint32_t *)((char *)self->base.source + 4);
  self->capture_meta = uVar1;
  self->hdr_info = uVar1;
  self->ae_info = self->capture_meta + 0x30;
  self->time_info = self->capture_meta + 0x1c;
  self->lens_info = self->capture_meta + 0x7c;
  self->flash_info = self->capture_meta + 0xfc;
  self->custom_info = self->capture_meta + 0x4bc;
  self->color_info = self->capture_meta + 0x164;
  self->mode_info = (void *)(uintptr_t)(self->capture_meta + 0x4a8);
  return 1;
}

/* @k10d exif_ifd_tag_filler_base_on_exif_tag @ 0x104a1a96
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of ~26 handler functions based on a 16-bit event code in param_2.
 * summary:
 *   Reads the first ushort of param_2 and performs a binary-search-style comparison against
 *   a set of hardcoded event codes (0x829a through 0xa500). For each matching code, it
 *   calls a corresponding handler function and returns 1. If no code matches, it returns 0.
 *   The callees are all unnamed, so the specific subsystem (e.g., UI, sensor, lens) cannot
 *   be determined from the code alone.
 * @end */
/* WARNING: Instruction at (ram,0x104a1aac) overlaps instruction at (ram,0x104a1aaa)
    */

uint32_t exif_ifd_tag_filler_base_on_exif_tag(ExifIfdTagFillerBase *self,ushort *param_2)

{
  ushort uVar1;
  
  uVar1 = *param_2;
  if (uVar1 == 0xa001) {
    exif_ifd_fill_color_space(self, (uint32_t)param_2);
    return 1;
  }
  if (uVar1 < 0xa002) {
    if (uVar1 == 0x9004) {
      exif_ifd_fill_datetime_digitized(self, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0x9005) {
      if (uVar1 == 0x8822) {
        exif_ifd_fill_exposure_program(self, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x8823) {
        if (uVar1 == 0x829a) {
          exif_ifd_fill_exposure_time(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x829d) {
          exif_ifd_fill_fnumber(self, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x8827) {
          exif_ifd_fill_iso_speed(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x9000) {
          exif_ifd_fill_exif_version(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x9003) {
          exif_ifd_fill_datetime_orig(self, (uint32_t)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0x9209) {
        exif_ifd_fill_flash(self, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x920a) {
        if (uVar1 == 0x9204) {
          exif_ifd_fill_exposure_bias(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x9207) {
          exif_ifd_fill_metering_mode(self, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x920a) {
          exif_ifd_fill_focal_length(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x927c) {
          exif_ifd_fill_makernote_noop(0);
          return 1;
        }
        if (uVar1 == 0xa000) {
          exif_ifd_fill_flashpix_version(self, (uint32_t)param_2);
          return 1;
        }
      }
    }
  }
  else {
    if (uVar1 == 0xa405) {
      exif_ifd_fill_focal_len_35mm(self, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0xa406) {
      if (uVar1 == 0xa301) {
        exif_ifd_fill_scene_type(self, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xa302) {
        if (uVar1 == 0xa217) {
          exif_ifd_fill_sensing_method(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa300) {
          exif_ifd_fill_file_source(self, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xa401) {
          exif_ifd_fill_custom_rendered(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa402) {
          exif_ifd_fill_exposure_mode(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa403) {
          exif_ifd_fill_white_balance(self, (uint32_t)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0xa409) {
        exif_ifd_fill_saturation(self, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xa40a) {
        if (uVar1 == 0xa406) {
          exif_ifd_fill_scene_capture_type(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa408) {
          exif_ifd_fill_contrast(self, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xa40a) {
          exif_ifd_fill_sharpness(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa40c) {
          exif_ifd_fill_subject_dist_range(self, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa500) {
          exif_ifd_fill_gamma(self, (uint32_t)param_2);
          return 1;
        }
      }
    }
  }
  return 0;
}

/* @k10d exif_ifd_tag_filler_base_on_interop_tag @ 0x104a1cf0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Checks a short flag and calls one of two handlers based on its value, returning 1 on
 *   match or 0 otherwise.
 * summary:
 *   The function reads the first short of param_2. If it equals 1, it calls
 *   exif_ifd_fill_interop_index; if it equals 2, it calls exif_ifd_fill_interop_version. In
 *   both matching cases it returns 1, and returns 0 for any other value. param_1 is unused
 *   in the visible logic.
 * @end */
uint32_t exif_ifd_tag_filler_base_on_interop_tag(ExifIfdTagFillerBase *self,short *param_2)

{
  uint32_t uVar1;
  
  if (*param_2 == 1) {
    exif_ifd_fill_interop_index(self, (uint32_t)param_2);
    uVar1 = 1;
  }
  else if (*param_2 == 2) {
    exif_ifd_fill_interop_version(self, (uint32_t)param_2);
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d exif_ifd_fill_exposure_time @ 0x104a1d24
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Computes two 8-bit values based on a state query and writes them to two slots of
 *   param_2.
 * summary:
 *   The function queries a state via exif_ifd_get_capture_mode. If the state is 9 or
 *   0xc, it derives values from a field at param_1+0x508. If 0x10 or 0x11, it uses
 *   constants 1 and 0xb4. Otherwise, it calls virtual methods on an object at param_1+0x14
 *   and exif_ifd_is_green_mode to compute values, passing them to
 *   validate_and_lookup_pair. Finally, it writes the two resulting bytes to param_2 using
 *   write_to_dynamic_array.
 * @end */
void exif_ifd_fill_exposure_time(ExifIfdTagFillerBase *self,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_30[3];
    uint8_t pad_0_[24];
    ushort auStack_c[2];
  } frame_;
  piVar6 = (int *)frame_.auStack_30;
  iVar1 = exif_ifd_get_capture_mode(self);
  if ((iVar1 == 9) || (iVar1 == 0xc)) {
    uVar3 = (*(int *)((int)self->capture_meta + 0x508) + 5U) / 10;
    uVar4 = 100;
  }
  else if ((iVar1 == 0x10) || (iVar1 == 0x11)) {
    uVar3 = 1;
    uVar4 = 0xb4;
  }
  else {
    frame_.auStack_c[0] = 0;
    frame_.auStack_c[1] = 0;
    uVar2 = self->helper_singleton;
    iVar1 = (*(int *)(uintptr_t)self->time_info);
    uVar3 = (((vtbl_entry*)(iVar1))[2].fn)
                      ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar1))[2].adj,0);
    uVar4 = exif_ifd_is_green_mode(self);
    iVar1 = (*(int *)(uintptr_t)self->time_info);
    uVar5 = (((vtbl_entry*)(iVar1))[2].fn)
                      ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar1))[2].adj,5);
    iVar1 = (int)self->lens_info;
    *piVar6 = (int)&frame_.auStack_c[0];
    piVar6[1] = (int)&frame_.auStack_c[1];
    piVar6[2] = iVar1;
    validate_and_lookup_pair(uVar2,uVar3 & 0xff,uVar4,uVar5 & 0xff,(uint16_t *)*piVar6,(uint16_t *)piVar6[1]
                 ,(int *)piVar6[2]);
    uVar3 = (uint)frame_.auStack_c[0];
    uVar4 = (uint)frame_.auStack_c[1];
  }
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar3);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,uVar4);
  return;
}

/* @k10d exif_ifd_fill_fnumber @ 0x104a1e42
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Gathers status values from two object pointers and sends them via a helper function.
 * summary:
 *   The function reads a pointer from param_1+0x14 and param_1+0x10. It performs virtual
 *   calls (slot 2) on these objects to retrieve several byte/short values (arguments 1,
 *   0x12, 0x29, 8, 0x13). It also calls exif_ifd_is_green_mode and a virtual call
 *   (slot 3) on the first object. These values are packed into a local buffer and passed to
 *   dispatch_rtos_call_with_conditional_args. The result is then sent to param_2 via two
 *   calls to write_to_dynamic_array (indices 0 and 1).
 * @end */
void exif_ifd_fill_fnumber(ExifIfdTagFillerBase *self,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  uint8_t uVar4;
  uint8_t uVar5;
  uint8_t uVar6;
  uint16_t uVar3;
  uint8_t uVar7;
  uint32_t uVar8;
  int iVar9;
  int iVar10;
  uint8_t *puVar11;
  uint16_t *puVar11_h;
  uint32_t auStack_48[5];
  
  puVar11 = (uint8_t *)auStack_48;
  
  puVar11_h = (uint16_t *)auStack_48;
  uVar8 = self->helper_singleton;
  iVar9 = (*(int *)(uintptr_t)self->time_info);
  uVar1 = (((vtbl_entry*)(iVar9))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar9))[2].adj,1);
  uVar2 = exif_ifd_is_green_mode(self);
  iVar9 = (*(int *)(uintptr_t)self->time_info);
  iVar9 = (((vtbl_entry*)(iVar9))[3].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar9))[3].adj,0x10);
  iVar10 = (*(int *)(uintptr_t)self->time_info);
  uVar4 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar10))[2].adj,0x12);
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar5 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,0x29);
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar6 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,1);
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar3 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,8);
  iVar10 = (*(int *)(uintptr_t)self->time_info);
  uVar7 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar10))[2].adj,0x13);
  puVar11[3] = uVar4;
  puVar11[7] = uVar5;
  puVar11[0xb] = uVar6;
  puVar11_h[7] = uVar3;
  puVar11[0x13] = uVar7;
  uVar2 = dispatch_rtos_call_with_conditional_args(uVar8,uVar1 & 0xff,uVar2,iVar9,puVar11[3],puVar11[7],puVar11[0xb],
                       puVar11_h[7],puVar11[0x13]);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,10);
  return;
}

/* @k10d exif_ifd_fill_exposure_program @ 0x104a1f5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_fill_exposure_program(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  uVar1 = exif_ifd_get_capture_mode(self);
  switch(uVar1) {
  case 0:
  case 1:
  case 2:
    iVar3 = (*(int *)(uintptr_t)self->time_info);
    uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                      ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar3))[2].adj,8);
    switch(uVar1) {
    case 0:
    case 4:
    case 9:
    case 10:
    case 0x11:
    case 0x12:
      goto switchD_104a1faa_caseD_0;
    case 1:
    case 8:
    case 0xf:
    case 0x10:
      uVar2 = 6;
      break;
    case 2:
    case 7:
    case 0xd:
      uVar2 = 5;
      break;
    case 3:
      goto switchD_104a1faa_caseD_3;
    case 5:
      uVar2 = 7;
      break;
    case 6:
    case 0xb:
    case 0xc:
    case 0xe:
      uVar2 = 8;
    default:
      break;
    }
    break;
  case 3:
switchD_104a1faa_caseD_0:
    uVar2 = 2;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
  case 7:
  case 10:
    uVar2 = 3;
    break;
  case 6:
    uVar2 = 4;
    break;
  case 8:
  case 9:
  case 0xb:
  case 0xc:
  case 0x10:
  case 0x11:
    uVar2 = 1;
    break;
  case 0xd:
  case 0xe:
  case 0xf:
switchD_104a1faa_caseD_3:
    uVar2 = 0;
    break;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d exif_ifd_fill_iso_speed @ 0x104a1fe6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Gathers parameters from an object and a virtual call, then dispatches them to a helper
 *   function.
 * summary:
 *   The function reads fields from the object pointed to by param_1, including a virtual
 *   call on an object at offset 0x14 with argument 2. It calls exif_ifd_get_scene_mode and
 *   settings_getter to gather more data, then performs another virtual call on an object at
 *   offset 0xc with argument 0. These values are passed to
 *   lookup_two_byte_table_entry_1045a6c0, and the result is passed to
 *   write_word_to_dynamic_array along with param_2 and 0.
 * @end */
void exif_ifd_fill_iso_speed(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  byte bVar4;
  uint8_t uVar5;
  uint16_t uVar3;
  int iVar6;
  int iVar7;
  uint8_t *puVar8;
  uint8_t auStack_28 [4];
  
  puVar8 = auStack_28;
  uVar1 = self->helper_singleton;
  iVar6 = (*(int *)(uintptr_t)self->time_info);
  uVar2 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar6))[2].adj,2);
  iVar6 = exif_ifd_get_scene_mode(self);
  bVar4 = settings_getter((int)self->color_info,0xb2);
  iVar7 = (*(int *)(uintptr_t)self->hdr_info);
  uVar5 = (((vtbl_entry*)(iVar7))[2].fn)
                    ((int)((int *)(uintptr_t)self->hdr_info) + (int)((vtbl_entry*)(iVar7))[2].adj,0);
  puVar8[3] = uVar5;
  uVar3 = lookup_two_byte_table_entry_1045a6c0(uVar1,uVar2 & 0xff,iVar6,(uint)bVar4,puVar8[3]);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar3);
  return;
}

/* @k10d exif_ifd_fill_exif_version @ 0x104a2072
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a helper function with a second argument of a fixed ROM address and a third
 *   argument of 4.
 * summary:
 *   The function takes two parameters and calls copy_bytes_to_struct_field, passing the
 *   second parameter, the constant address 0x105b5aac, and the integer 4. It then returns
 *   immediately. The specific role of the helper and the data at the fixed address are
 *   unknown.
 * @end */
void exif_ifd_fill_exif_version(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105b5aac/*ROM*/,4);
  return;
}

/* @k10d exif_ifd_fill_datetime_orig @ 0x104a208c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a field from param_1 and copies it into a local buffer via helper calls.
 * summary:
 *   Calls exif_datetime_codec_get_instance to get a context, then exif_datetime_codec_format to
 *   extract data from param_1+0x28 into a stack buffer, and finally
 *   copy_bytes_to_struct_field to process that buffer with param_2 and length 0x14. The
 *   specific subsystem is unclear without callee details.
 * @end */
void exif_ifd_fill_datetime_orig(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t uVar1;
  char acStack_1c [20];
  
  uVar1 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
  exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar1),self->mode_info,acStack_1c);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),acStack_1c,0x14);
  return;
}

/* @k10d exif_ifd_fill_datetime_digitized @ 0x104a20c8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a field from an object and copies it into a local buffer via helper calls.
 * summary:
 *   Calls exif_datetime_codec_get_instance to obtain a handle, then passes that handle, the
 *   value at param_1+0x28, and a local stack buffer to exif_datetime_codec_format. Finally, it
 *   passes param_2, the local buffer, and the constant 0x14 to copy_bytes_to_struct_field.
 *   The specific roles of the callees and the data being manipulated are unknown.
 * @end */
void exif_ifd_fill_datetime_digitized(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t uVar1;
  char acStack_1c [20];
  
  uVar1 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
  exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar1),self->mode_info,acStack_1c);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),acStack_1c,0x14);
  return;
}

/* @k10d exif_ifd_fill_exposure_bias @ 0x104a2104
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Extracts two values from param_1 via a helper and writes them to indices 0 and 1 of
 *   param_2.
 * summary:
 *   Calls exif_ifd_calc_sv_apex with param_1 and a stack buffer to retrieve two 32-bit
 *   values. It then calls write_to_dynamic_array twice, passing param_2 as the first
 *   argument, the index (0 then 1) as the second, and the retrieved values as the third.
 *   This pattern suggests setting two fields in a structure or array pointed to by param_2.
 * @end */
void exif_ifd_fill_exposure_bias(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t auStack_10[2];
  
  exif_ifd_calc_sv_apex(self,&auStack_10[0]);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,auStack_10[0]);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,auStack_10[1]);
  return;
}

/* @k10d exif_ifd_fill_flash @ 0x104a2136
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries an object's state via virtual calls and assembles a 16-bit flag word.
 * summary:
 *   The function reads a vtable pointer from param_1+0x18 and invokes virtual slots 2 and 3
 *   with specific integer arguments (4, 10, 6, 3). Based on the return values, it sets bits
 *   in a ushort (uVar1) representing different states (e.g., 0x10, 8, 0x18, 0x40, 1).
 *   Finally, it passes this computed flag word to write_word_to_dynamic_array along with
 *   param_2 and 0. The specific meaning of the flags and the target of
 *   write_word_to_dynamic_array are not determinable from the provided context.
 * @end */
void exif_ifd_fill_flash(ExifIfdTagFillerBase *self,int param_2)

{
  ushort uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = (*(int *)(uintptr_t)self->lens_info);
  iVar2 = (((vtbl_entry*)(iVar2))[3].fn)
                    ((int)((int *)(uintptr_t)self->lens_info) + (int)((vtbl_entry*)(iVar2))[3].adj,4);
  if ((iVar2 == 0) &&
     (iVar2 = (*(int *)(uintptr_t)self->lens_info),
     iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                       ((int)((int *)(uintptr_t)self->lens_info) + (int)((vtbl_entry*)(iVar2))[2].adj,10),
     iVar2 == 0)) {
    uVar1 = 0x10;
  }
  else {
    iVar2 = (*(int *)(uintptr_t)self->lens_info);
    iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                      ((int)((int *)(uintptr_t)self->lens_info) + (int)((vtbl_entry*)(iVar2))[2].adj,6);
    switch(iVar2) {
    case 0:
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
      uVar1 = 8;
      break;
    case 2:
    case 3:
      uVar1 = 0x18;
      break;
    case 4:
      uVar1 = 0x10;
    default:
      break;
    }
    if (((iVar2 == 1) || (iVar2 == 3)) || (iVar2 == 9)) {
      uVar1 = uVar1 | 0x40;
    }
    iVar2 = (*(int *)(uintptr_t)self->lens_info);
    iVar2 = (((vtbl_entry*)(iVar2))[3].fn)
                      ((int)((int *)(uintptr_t)self->lens_info) + (int)((vtbl_entry*)(iVar2))[3].adj,3);
    if (iVar2 != 0) {
      uVar1 = uVar1 | 1;
    }
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d exif_ifd_fill_metering_mode @ 0x104a21fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_fill_metering_mode(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = (*(int *)(uintptr_t)self->time_info);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar3))[2].adj,0x15);
  switch(uVar1) {
  case 0:
    uVar2 = 5;
    break;
  case 1:
    uVar2 = 2;
    break;
  case 2:
    uVar2 = 3;
    break;
  case 3:
    uVar2 = 1;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 6;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d exif_ifd_fill_focal_length @ 0x104a2254
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls exif_ifd_calc_ev_bias_rational to compute two values, then writes them to indices 0
 *   and 1 of param_2 via write_to_dynamic_array.
 * summary:
 *   The function takes param_1 and a destination pointer/array param_2. It invokes
 *   exif_ifd_calc_ev_bias_rational with param_1 and a stack buffer to retrieve two 32-bit
 *   values. It then calls write_to_dynamic_array twice, passing param_2 and the respective
 *   index (0 and 1) along with the computed values. The specific roles of the callees and
 *   the data are unknown, so the function acts as a generic two-element writer.
 * @end */
void exif_ifd_fill_focal_length(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t auStack_10[2];
  
  exif_ifd_calc_ev_bias_rational(self,&auStack_10[0]);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,auStack_10[0]);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,auStack_10[1]);
  return;
}

/* @k10d exif_ifd_fill_makernote_noop @ 0x104a2286
 * name: model (proposed by the local model from the decompile, confidence 1.00)
 * purpose:
 *   Returns immediately without performing any operation.
 * summary:
 *   The function contains only a return statement and no executable logic. It has no
 *   callees and does not access any memory or registers. It serves as a placeholder or
 *   stub.
 * @end */
uint32_t exif_ifd_fill_makernote_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_ifd_fill_flashpix_version @ 0x104a2288
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Writes the second argument to a fixed memory address via a helper function.
 * summary:
 *   The function takes two parameters and calls copy_bytes_to_struct_field with the second
 *   parameter, a fixed address 0x105b5ab8, and the value 4. The first parameter is unused.
 *   The callee's specific behavior is unknown, but the pattern suggests a memory write or
 *   configuration operation.
 * @end */
void exif_ifd_fill_flashpix_version(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105b5ab8/*ROM*/,4);
  return;
}

/* @k10d exif_ifd_fill_color_space @ 0x104a22a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Converts a boolean result into a 16-bit word (1 or 0xffff) and writes it via a helper.
 * summary:
 *   Calls exif_ifd_is_adobe_rgb with param_1 to obtain a boolean. Sets a local 16-bit
 *   value to 1 if true, otherwise 0xffff. Passes param_2, 0, and that value to
 *   write_word_to_dynamic_array. No camera-specific subsystem is evident from the code or
 *   callees.
 * @end */
void exif_ifd_fill_color_space(ExifIfdTagFillerBase *self,int param_2)

{
  bool bVar1;
  uint16_t uVar2;
  
  bVar1 = exif_ifd_is_adobe_rgb(self);
  uVar2 = 1;
  if (!bVar1) {
    uVar2 = 0xffff;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d exif_ifd_fill_sensing_method @ 0x104a22c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the second argument, zero, and two.
 * summary:
 *   This function is a thin wrapper that forwards its second parameter to
 *   write_word_to_dynamic_array along with the constants 0 and 2. It does not perform any
 *   local computation or memory access. The role of the callee is unknown, so the specific
 *   subsystem cannot be determined.
 * @end */
void exif_ifd_fill_sensing_method(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,2);
  return;
}

/* @k10d exif_ifd_fill_file_source @ 0x104a22dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_2, a fixed ROM address, and the constant 1.
 * summary:
 *   The function forwards its first argument (param_2) and a hardcoded pointer to
 *   0x105b5abc (within the ROM region) to copy_bytes_to_struct_field, passing 1 as the
 *   third argument. It does not use param_1. The specific role of the helper and the data
 *   at the fixed address are unknown.
 * @end */
void exif_ifd_fill_file_source(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105b5abc/*ROM*/,1);
  return;
}

/* @k10d exif_ifd_fill_scene_type @ 0x104a22f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_2, a fixed ROM address, and the constant 1.
 * summary:
 *   The function forwards its first argument to copy_bytes_to_struct_field along with the
 *   fixed pointer 0x105b5abd and the integer 1. It performs no other operations and returns
 *   immediately. The role of the callee and the fixed string is unknown.
 * @end */
void exif_ifd_fill_scene_type(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105b5abd/*ROM*/,1);
  return;
}

/* @k10d exif_ifd_fill_custom_rendered @ 0x104a2310
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing param_2 and two zero arguments.
 * summary:
 *   The function is a thin wrapper that invokes write_word_to_dynamic_array with the second
 *   argument from the caller and two hardcoded zero values. It does not perform any local
 *   computation or memory access. The specific role of the callee is unknown, so the
 *   wrapper's behavior is described mechanically.
 * @end */
void exif_ifd_fill_custom_rendered(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,0);
  return;
}

/* @k10d exif_ifd_fill_exposure_mode @ 0x104a2324
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_fill_exposure_mode(ExifIfdTagFillerBase *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  int iVar3;
  int aiStack_10 [2];
  
  iVar3 = (*(int *)(uintptr_t)self->hdr_info);
  iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                    ((int)((int *)(uintptr_t)self->hdr_info) + (int)((vtbl_entry*)(iVar3))[3].adj,0xf);
  if (iVar3 == 0) {
    exif_ifd_calc_sv_apex(self,aiStack_10);
    if ((aiStack_10[0] == 0) &&
       (iVar3 = (*(int *)(uintptr_t)self->hdr_info),
       iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                         ((int)((int *)(uintptr_t)self->hdr_info) + (int)((vtbl_entry*)(iVar3))[3].adj,0x10),
       iVar3 == 0)) {
      uVar1 = exif_ifd_get_capture_mode(self);
      switch(uVar1) {
      case 8:
      case 9:
      case 0xb:
      case 0xc:
      case 0x10:
      case 0x11:
        uVar2 = 1;
        break;
      default:
        uVar2 = 0;
      }
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 2;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d exif_ifd_fill_white_balance @ 0x104a23aa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Checks a condition via a helper and virtual call, then reports a boolean result to a
 *   callback.
 * summary:
 *   The function first checks if a byte at offset 0x50c in a sub-object is zero. If so, it
 *   calls settings_getter with argument 0xba and checks the result. If that succeeds, it
 *   performs a virtual call on an object at param_1+0x18 with argument 3. If the virtual
 *   call returns non-zero, the result flag is set to 1. Otherwise, it calls settings_getter
 *   with argument 0xd and sets the flag based on whether the result is non-zero. Finally,
 *   it calls write_word_to_dynamic_array with param_2, 0, and the computed flag.
 * @end */
void exif_ifd_fill_white_balance(ExifIfdTagFillerBase *self,int param_2)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  
  if (((*(char *)((int)self->capture_meta + 0x50c) == '\0') &&
      (cVar1 = settings_getter((int)self->color_info,0xba), cVar1 == '\x01')) &&
     (iVar3 = (*(int *)(uintptr_t)self->lens_info),
     iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                       ((int)((int *)(uintptr_t)self->lens_info) + (int)((vtbl_entry*)(iVar3))[3].adj,3),
     iVar3 != 0)) {
    uVar2 = 1;
  }
  else {
    cVar1 = settings_getter((int)self->color_info,0xd);
    uVar2 = (ushort)(cVar1 != '\0');
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d exif_ifd_fill_focal_len_35mm @ 0x104a241c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Computes a 16-bit ratio from two values and stores the result via a helper.
 * summary:
 *   Calls exif_ifd_calc_ev_bias_rational to extract two values into stack variables.
 *   Calculates a 16-bit value using the formula ((*(int *)&auStack_10[0]) + (auStack_10[1] >> 1)) / auStack_10[1],
 *   which represents a rounded division or ratio. Passes this computed value to
 *   write_word_to_dynamic_array along with param_2 and a zero argument. The specific camera
 *   subsystem is not identifiable from the available information.
 * @end */
void exif_ifd_fill_focal_len_35mm(ExifIfdTagFillerBase *self,int param_2)

{
  uint16_t uVar1;
  uint32_t auStack_10[2];
  
  exif_ifd_calc_ev_bias_rational(self,(int *)&auStack_10[0]);
  uVar1 = allocate_heap_block_and_mask_result(self->helper_singleton,
                       ((*(int *)&auStack_10[0]) + (auStack_10[1] >> 1)) / auStack_10[1] & 0xffff);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d exif_ifd_fill_scene_capture_type @ 0x104a24a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_fill_scene_capture_type(ExifIfdTagFillerBase *self,int param_2)

{
  int iVar1;
  uint16_t uVar2;
  
  /* stock passes the member's VALUE: ld @(0xc,r9),r4 / ld @(0x14,r9),r4 in each call's delay slot */
  iVar1 = cpucom_body_status_get_mode((CpucomBodyStatus *)(uintptr_t)((int *)(int)self->hdr_info));
  if (((iVar1 == 0) || (iVar1 == 1)) || (uVar2 = 0, iVar1 == 2)) {
    iVar1 = cpucom_ae_get_aeb_xvd((CpucomAeInfo *)((int *)(int)self->time_info));
    if (iVar1 == 5) {
      uVar2 = 2;
    }
    else if (iVar1 == 6) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
      if (iVar1 == 9) {
        uVar2 = 3;
      }
    }
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d exif_ifd_fill_contrast @ 0x104a24fc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries two mode flags from an object and maps them to a state index passed to a
 *   setter.
 * summary:
 *   The function reads an integer pointer from offset 0x24 of param_1 and passes it to
 *   settings_getter with arguments 0x50 and 0x5a/0x57. Based on the return value of the
 *   second call, it sets a local variable to 1 or 2 (defaulting to 0). Finally, it calls
 *   write_word_to_dynamic_array with param_2, 0, and this mapped state value. The specific
 *   meaning of the flags and the target state is not determinable from the provided
 *   pseudocode and unknown callees.
 * @end */
void exif_ifd_fill_contrast(ExifIfdTagFillerBase *self,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter((int)self->color_info,0x50);
  uVar4 = 0;
  if (cVar1 == '\0') {
    iVar3 = 0x5a;
  }
  else {
    iVar3 = 0x57;
  }
  uVar2 = settings_getter((int)self->color_info,iVar3);
  switch(uVar2) {
  case 0:
  case 1:
  case 2:
    uVar4 = 1;
    break;
  case 4:
  case 5:
  case 6:
    uVar4 = 2;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}

/* @k10d exif_ifd_fill_saturation @ 0x104a2554
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two status flags from an object and maps them to a 1-3 class code passed to a
 *   setter.
 * summary:
 *   The function calls settings_getter twice with the pointer at param_1+0x24 and offsets
 *   0x50 and 0x55 (or 0x58). It interprets the second return value as a mode index (0-2
 *   maps to 1, 4-6 maps to 2) and passes this derived value to write_word_to_dynamic_array
 *   along with param_2. The specific camera subsystem (e.g., APEX mode) is not explicitly
 *   confirmed by the callees.
 * @end */
void exif_ifd_fill_saturation(ExifIfdTagFillerBase *self,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter((int)self->color_info,0x50);
  uVar4 = 0;
  if (cVar1 == '\0') {
    iVar3 = 0x58;
  }
  else {
    iVar3 = 0x55;
  }
  uVar2 = settings_getter((int)self->color_info,iVar3);
  switch(uVar2) {
  case 0:
  case 1:
  case 2:
    uVar4 = 1;
    break;
  case 4:
  case 5:
  case 6:
    uVar4 = 2;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}

/* @k10d exif_ifd_fill_sharpness @ 0x104a25ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_fill_sharpness(ExifIfdTagFillerBase *self,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter((int)self->color_info,0x50);
  uVar4 = 0;
  if (cVar1 == '\0') {
    iVar3 = 0x59;
  }
  else {
    iVar3 = 0x56;
  }
  uVar2 = settings_getter((int)self->color_info,iVar3);
  switch(uVar2) {
  case 0:
  case 1:
  case 2:
    uVar4 = 1;
    break;
  case 4:
  case 5:
  case 6:
    uVar4 = 2;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}

/* @k10d exif_ifd_fill_subject_dist_range @ 0x104a2604
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Performs a virtual query on an object and reports the result via a callback.
 * summary:
 *   The function retrieves a pointer from param_1+0x10 and invokes virtual slot 2 (offset
 *   0x14) with argument 1. If the result is non-zero, it invokes the same virtual slot with
 *   argument 0xc and passes the result to classify_heap_alloc_result along with a value
 *   from param_1+0x2c. Finally, it calls write_word_to_dynamic_array with param_2, 0, and
 *   the result from the previous step (or 0 if the first query failed).
 * @end */
void exif_ifd_fill_subject_dist_range(ExifIfdTagFillerBase *self,int param_2)

{
  uint8_t uVar2;
  uint16_t uVar1;
  int iVar3;
  
  uVar1 = 0;
  iVar3 = (*(int *)(uintptr_t)self->ae_info);
  iVar3 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar3))[2].adj,1);
  if (iVar3 != 0) {
    iVar3 = (*(int *)(uintptr_t)self->ae_info);
    uVar2 = (((vtbl_entry*)(iVar3))[2].fn)
                      ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar3))[2].adj,0xc);
    uVar1 = classify_heap_alloc_result(self->helper_singleton,uVar2);
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d exif_ifd_fill_gamma @ 0x104a2666
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects a 4-byte table based on a flag and writes its entries into a buffer pointed to
 *   by param_2.
 * summary:
 *   Calls exif_ifd_is_adobe_rgb(param_1) to get a boolean flag. If true, uses table at
 *   0x105b60dc, otherwise 0x105b60e4. Reads a count from *(param_2 + 4) and loops, calling
 *   write_to_dynamic_array(param_2, index, table_value) for each entry. The loop runs count
 *   * 2 times, suggesting each table entry might correspond to two operations or the count
 *   is in a different unit. No camera-specific subsystem is evident from the code alone.
 * @end */
void exif_ifd_fill_gamma(ExifIfdTagFillerBase *self,int param_2)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = exif_ifd_is_adobe_rgb(self);
  if (bVar1) {
    iVar4 = 0x105b60dc/*ROM*/;
  }
  else {
    iVar4 = 0x105b60e4/*ROM*/;
  }
  uVar2 = 0;
  if ((*(uint *)(param_2 + 4) & 0x7fffffff) != 0) {
    iVar3 = 0;
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar2,*(uint32_t *)(iVar4 + iVar3));
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar2 < (uint)(*(int *)(param_2 + 4) << 1));
  }
  return;
}

/* @k10d exif_ifd_fill_interop_index @ 0x104a26b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_fill_interop_index(ExifIfdTagFillerBase *self,int param_2)

{
  bool bVar1;
  void *puVar2;
  
  bVar1 = exif_ifd_is_adobe_rgb(self);
  if (bVar1) {
    puVar2 = &DAT_105b5aa4/*ROM*/;
  }
  else {
    puVar2 = &DAT_105b5aa0/*ROM*/;
  }
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),puVar2,4);
  return;
}

/* @k10d exif_ifd_fill_interop_version @ 0x104a26e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper to write four bytes from a fixed address using a parameter value.
 * summary:
 *   The function takes two parameters and immediately calls copy_bytes_to_struct_field with
 *   param_2, the address of DAT_105b5aa8, and the constant 4. It then returns. The specific
 *   role of the helper and the data at DAT_105b5aa8 is unknown, so the function is named
 *   for its mechanical action of delegating a four-byte operation.
 * @end */
void exif_ifd_fill_interop_version(ExifIfdTagFillerBase *self,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),&DAT_105b5aa8/*ROM*/,4);
  return;
}

/* @k10d exif_ifd_calc_sv_apex @ 0x104a26fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two virtual slots from an object, sums them, and stores the result with a
 *   constant in an output pair.
 * summary:
 *   The function retrieves a 4-byte value from offset 0x2c of param_1 and calls
 *   exif_ifd_is_green_mode. It then performs two virtual calls (slot 2) on the
 *   object pointed to by *(param_1 + 0x14), passing arguments 3 and 4 respectively. The sum
 *   of these two return values is passed to lookup_two_byte_table_entry_1045a89c along with
 *   the other two values. The result is stored in *param_2, and param_2[1] is set to 10.
 * @end */
void exif_ifd_calc_sv_apex(ExifIfdTagFillerBase *self,uint32_t *param_2)

{
  uint32_t uVar1;
  char cVar2;
  char cVar3;
  uint32_t uVar4;
  int iVar5;
  
  uVar4 = self->helper_singleton;
  uVar1 = exif_ifd_is_green_mode(self);
  iVar5 = (*(int *)(uintptr_t)self->time_info);
  cVar2 = (((vtbl_entry*)(iVar5))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar5))[2].adj,3);
  iVar5 = (*(int *)(uintptr_t)self->time_info);
  cVar3 = (((vtbl_entry*)(iVar5))[2].fn)
                    ((int)((int *)(uintptr_t)self->time_info) + (int)((vtbl_entry*)(iVar5))[2].adj,4);
  uVar1 = lookup_two_byte_table_entry_1045a89c(uVar4,uVar1,cVar2 + cVar3);
  *param_2 = uVar1;
  param_2[1] = 10;
  return;
}

/* @k10d exif_ifd_calc_ev_bias_rational @ 0x104a2760
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_calc_ev_bias_rational(ExifIfdTagFillerBase *self,int *param_2)

{
  uint32_t uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint16_t uVar7;
  int iVar5;
  char cVar8;
  int iVar6;
  byte bVar9;
  int iVar10;
  uint16_t *puVar11_h;
  uint32_t auStack_34[1];
  
  
  puVar11_h = (uint16_t *)auStack_34;
  uVar1 = self->helper_singleton;
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar2 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,0x14);
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar3 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,0x36);
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar4 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,1);
  iVar10 = (*(int *)(uintptr_t)self->ae_info);
  uVar7 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,8);
  puVar11_h[1] = uVar7;
  iVar10 = compute_exposure_value_from_table(uVar1,uVar2 & 0xff,uVar3 & 0xff,uVar4 & 0xff,((int16_t *)puVar11_h)[1]);
  *param_2 = iVar10;
  if (iVar10 == 0) {
    iVar10 = (*(int *)(uintptr_t)self->custom_info);
    iVar5 = (((vtbl_entry*)(iVar10))[3].fn)
                      ((int)((int *)(uintptr_t)self->custom_info) + (int)((vtbl_entry*)(iVar10))[3].adj,7);
    iVar10 = 0;
    if (iVar5 != 0) {
      iVar10 = (*(int *)(uintptr_t)self->ae_info);
      cVar8 = (((vtbl_entry*)(iVar10))[2].fn)
                        ((int)((int *)(uintptr_t)self->ae_info) + (int)((vtbl_entry*)(iVar10))[2].adj,1);
      iVar10 = (*(int *)(uintptr_t)self->hdr_info);
      iVar5 = (((vtbl_entry*)(iVar10))[3].fn)
                        ((int)((int *)(uintptr_t)self->hdr_info) + (int)((vtbl_entry*)(iVar10))[3].adj,5);
      iVar10 = (*(int *)(uintptr_t)self->flash_info);
      iVar6 = (((vtbl_entry*)(iVar10))[3].fn)
                        ((int)((int *)(uintptr_t)self->flash_info) + (int)((vtbl_entry*)(iVar10))[3].adj,0x22);
      iVar10 = iVar5;
      if ((((cVar8 != '\0') && (cVar8 != '\x01')) && (iVar10 = 0, cVar8 == '\x02')) &&
         ((iVar10 = 0, iVar6 == 0 || (iVar5 != 0)))) {
        iVar10 = 1;
      }
    }
    if (iVar10 != 0) {
      bVar9 = settings_getter((int)self->color_info,99);
      *param_2 = *(int *)((uint)bVar9 * 4 + 0x105b60ec/*ROM*/) * 100;
    }
  }
  param_2[1] = 100;
  return;
}

/* @k10d exif_ifd_is_adobe_rgb @ 0x104a28c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns true if a specific flag bit is clear in the object pointed to by param_1.
 * summary:
 *   The function extracts a 32-bit value from offset 0x24 of the object passed in param_1.
 *   It passes this value and the constant 0xc2 to the helper settings_getter. The result of
 *   this helper call is compared to zero, and the boolean result is returned. The specific
 *   role of the flag or the object is not determinable from the provided pseudocode and
 *   unknown callee.
 * @end */
bool exif_ifd_is_adobe_rgb(ExifIfdTagFillerBase *self)

{
  char cVar1;
  
  cVar1 = settings_getter((int)self->color_info,0xc2);
  return cVar1 == '\0';
}

/* @k10d exif_ifd_is_green_mode @ 0x104a28e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
bool exif_ifd_is_green_mode(ExifIfdTagFillerBase *self)

{
  int iVar1;
  
  iVar1 = (*(int *)(uintptr_t)self->hdr_info);
  iVar1 = (((vtbl_entry*)(iVar1))[3].fn)
                    ((int)((int *)(uintptr_t)self->hdr_info) + (int)((vtbl_entry*)(iVar1))[3].adj,3);
  return iVar1 != 0;
}

/* @k10d exif_ifd_get_capture_mode @ 0x104a290e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint8_t exif_ifd_get_capture_mode(ExifIfdTagFillerBase *self)

{
  uint8_t uVar1;
  int iVar2;
  
  iVar2 = (*(int *)(uintptr_t)self->hdr_info);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)((int *)(uintptr_t)self->hdr_info) + (int)((vtbl_entry*)(iVar2))[2].adj,0);
  return uVar1;
}

/* @k10d exif_ifd_get_scene_mode @ 0x104a292e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint8_t exif_ifd_get_scene_mode(ExifIfdTagFillerBase *self)

{
  int iVar1;
  uint8_t uVar2;
  
  iVar1 = exif_ifd_get_capture_mode(self);
  if (((iVar1 == 0xd) || (iVar1 == 0xe)) || (iVar1 == 0xf)) {
    uVar2 = 1;
  }
  else {
    uVar2 = settings_getter((int)self->color_info,0xb3);
  }
  return uVar2;
}
