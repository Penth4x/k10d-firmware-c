/* ---------------------------------------------------------------------------
 * exif_jpeg_adobergb_builder.c — ExifJpegAdobeRgbBuilder (cls_105b5b0c, 0x250 bytes: DCF 2.0 AdobeRGB EXIF IFD builder), 13 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_builder_base.h"
#include "exif_image_slot_table.h"
#include "exif_tag_filler_base.h"
#include "pentax_oem_check.h"
#include "exif_jpeg_adobergb_builder.h"

/* @k10d exif_jpeg_adobergb_builder_new @ 0x1049cb1c
 * name: verified (structural evidence: heap_alloc(0x250) when NULL; stores vtable 0x105b5b0c; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5b0c (vtable 0x105b5b0c, 0x250 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x250) when NULL; stores vtable 0x105b5b0c; returns param_1
 * @end */
ExifJpegAdobeRgbBuilder *exif_jpeg_adobergb_builder_new(ExifJpegAdobeRgbBuilder *self)

{
  if ((self != (ExifJpegAdobeRgbBuilder *)0x0) ||
     (self = (ExifJpegAdobeRgbBuilder *)heap_alloc((void *)sizeof(ExifJpegAdobeRgbBuilder)), self != (ExifJpegAdobeRgbBuilder *)0x0)) {
    exif_builder_base_new((ExifBuilderBase *)self);
    self->vtable = 0x105b5b0c/*ROM*/;
    cls_105b6a00_new(self->ifd0_tbl,0xe);
    cls_105b6a00_new(self->exif_ifd_tbl,0x1f);
    cls_105b6a00_new(self->interop_ifd_tbl,2);
    cls_105b6a00_new(self->ifd1_tbl,6);
    cls_105b6aa0_new((cls_105b6aa0 *)&self->mn_hdr_base,0);
    cls_105b6a00_new(self->makernote_tbl,0x48);
    self->exif_ifd_tag = (void *)0x0;
    self->interop_ifd_tag = (void *)0x0;
    self->makernote_tag = (void *)0x0;
    self->printim_block = (void *)0x0;
    cls_105d6ce0_new((cls_105d6ce0 *)&self->ifd0_filler_base);
    cls_105d6c88_new((cls_105d6c88 *)&self->exif_filler_base);
    cls_105b6554_new((cls_105b6554 *)self->mn_filler);
    self->max_app1_size = 0;
  }
  return self;
}

/* @k10d exif_jpeg_adobergb_builder_delete @ 0x1049cbec
 * name: verified (structural evidence: stores vtable 0x105b5b0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5b0c (vtable 0x105b5b0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5b0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_jpeg_adobergb_builder_delete(ExifJpegAdobeRgbBuilder *self, uint flags)

{
  if (self != (ExifJpegAdobeRgbBuilder *)0x0) {
    self->vtable = 0x105b5b0c/*ROM*/;
    cls_105b6554_delete((cls_105b6554 *)self->mn_filler,2);
    cls_105d6c88_delete((cls_105d6c88 *)&self->exif_filler_base,2);
    cls_105d6ce0_delete((cls_105d6ce0 *)&self->ifd0_filler_base,2);
    destroy_cls_105b6a00_members(self->makernote_tbl,2);
    cls_105b6aa0_delete((cls_105b6aa0 *)&self->mn_hdr_base,2);
    destroy_cls_105b6a00_members(self->ifd1_tbl,2);
    destroy_cls_105b6a00_members(self->interop_ifd_tbl,2);
    destroy_cls_105b6a00_members(self->exif_ifd_tbl,2);
    destroy_cls_105b6a00_members(self->ifd0_tbl,2);
    exif_builder_base_delete((ExifBuilderBase *)self,(uint)(0));
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d exif_jpeg_adobergb_builder_init_schema @ 0x1049cca8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a 45000ms field, calls six init helpers, and invokes virtual slot 2 on two
 *   embedded objects.
 * summary:
 *   Writes 45000 to offset 0x93 of the object. Calls
 *   exif_jpeg_adobergb_builder_build_ifd0 and five other functions passing the object
 *   pointer. Performs virtual calls to slot 2 on objects at offsets 0x52 and 0x6b with
 *   adjusted this pointers. Finally calls initialize_object_state_104a387c on a sub-object
 *   at offset 0x77.
 * @end */
void exif_jpeg_adobergb_builder_init_schema(ExifJpegAdobeRgbBuilder *self)

{
  self->max_app1_size = 45000;
  exif_jpeg_adobergb_builder_build_ifd0(self);
  exif_jpeg_adobergb_builder_build_exif_ifd(self);
  exif_jpeg_adobergb_builder_build_interop_ifd(self);
  exif_jpeg_adobergb_builder_build_ifd1(self);
  exif_jpeg_adobergb_builder_build_makernote_ifd(self);
  exif_jpeg_adobergb_builder_layout_offsets(self);
  (((vtbl_entry*)(self->ifd0_filler_vtbl))[2].fn)
            ((int)&self->ifd0_filler_base + (int)((vtbl_entry*)(self->ifd0_filler_vtbl))[2].adj,0);
  (((vtbl_entry*)(self->exif_filler_vtbl))[2].fn)
            ((int)&self->exif_filler_base + (int)((vtbl_entry*)(self->exif_filler_vtbl))[2].adj,0);
  initialize_object_state_104a387c((cls_105b6554 *)self->mn_filler);
  return;
}

/* @k10d exif_jpeg_adobergb_builder_is_ready @ 0x1049cd36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_adobergb_builder_init_schema 0x1049cca8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_adobergb_builder_is_ready(void)

{
  return 1;
}

/* @k10d exif_jpeg_adobergb_builder_reset_ifds @ 0x1049cd3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper on five offsets/values within a structure pointed to by
 *   param_1.
 * summary:
 *   The function takes a base pointer in param_1 and calls
 *   iterate_and_invoke_virtual_method five times with arguments at offsets 0xc, 0x44, 0x7c,
 *   and 0xb4, plus the value stored at offset 0xf0. The role of
 *   iterate_and_invoke_virtual_method is unknown, so the specific subsystem cannot be
 *   determined. The pattern suggests initializing or processing five distinct members of a
 *   larger data structure.
 * @end */
void exif_jpeg_adobergb_builder_reset_ifds(ExifJpegAdobeRgbBuilder *self)

{
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->ifd0_tbl);
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->exif_ifd_tbl);
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->interop_ifd_tbl);
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->ifd1_tbl);
  iterate_and_invoke_virtual_method(self->mn_ifd_ptr);
  return;
}

/* @k10d exif_jpeg_adobergb_builder_emit_exif @ 0x1049cd84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes several fields of an object and conditionally invokes a virtual method if
 *   validation checks pass.
 * summary:
 *   The function calls an initializer (exif_jpeg_adobergb_builder_set_image_offsets) and then sets
 *   three specific offsets (0x51, 0x6a, 0x77) in the object pointed to by param_1 using
 *   exif_tag_filler_base_set_source. It then performs a series of validation
 *   checks using write_two_byte_status_to_object and dispatch_event_to_subscribers on
 *   various fields. If all checks succeed, it calls the virtual method slot 2
 *   (check_flag_then_delegate) on the object.
 * @end */
void exif_jpeg_adobergb_builder_emit_exif(ExifJpegAdobeRgbBuilder *self, int *param_2, void *param_3)

{
  int iVar1;
  bool bVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  
  exif_jpeg_adobergb_builder_set_image_offsets(self,param_3);
  puVar4 = &self->ifd0_filler_base;
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(puVar4),param_3);
  puVar3 = &self->exif_filler_base;
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(puVar3),param_3);
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(self->mn_filler),param_3);
  iVar1 = exif_builder_base_write_tiff_header((ExifBuilderBase *)self,param_2);
  if ((((iVar1 != 0) && (bVar2 = dispatch_event_to_subscribers((int)self->ifd0_tbl,param_2,(int)puVar4), bVar2))
      && (bVar2 = dispatch_event_to_subscribers((int)self->exif_ifd_tbl,param_2,(int)puVar3), bVar2)) &&
     ((bVar2 = dispatch_event_to_subscribers((int)self->interop_ifd_tbl,param_2,(int)puVar3), bVar2 &&
      (bVar2 = dispatch_event_to_subscribers((int)self->ifd1_tbl,param_2,(int)puVar4), bVar2)))) {
    check_flag_then_delegate((cls_105b6aa0 *)&self->mn_hdr_base,param_2,self->mn_filler);
  }
  return;
}

/* @k10d exif_jpeg_adobergb_builder_build_ifd0 @ 0x1049ce4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_jpeg_adobergb_builder_build_ifd0(ExifJpegAdobeRgbBuilder *self)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t *puVar8;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[1];
    uint8_t pad_0_[20];
    uint32_t auStack_14[3];
  } frame_;
  puVar8 = (uint32_t *)frame_.auStack_2c;
  piVar3 = (int *)get_or_create_singleton_object_10516ff2();
  frame_.auStack_14[0] = 0;
  frame_.auStack_14[1] = 0;
  frame_.auStack_14[2] = 0;
  iVar6 = (int)(uintptr_t)self->ifd0_tbl;
  iVar5 = 8;
  do {
    iVar7 = iVar5 + -4;
    *(uint32_t *)(iVar7 + (int)(uintptr_t)&self->ifd0_tbl[8]) = *(uint32_t *)((int)frame_.auStack_14 + iVar5);
    iVar5 = iVar7;
  } while (iVar7 != 0);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x10f);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x110);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x112);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x11a);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x11b);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x128);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x131);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x132);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x13e);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x13f);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x211);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x213);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x8769);
  self->exif_ifd_tag = (void *)(uintptr_t)(uVar4);
  forward_two_params_to_helper_104a874a(iVar6,uVar4);
  pentax_oem_check_get_instance();
  iVar5 = pentax_oem_check_is_pentax_make();
  if (iVar5 != 0) {
    iVar5 = *piVar3;
    iVar7 = *(int *)self->printim_block;
    sVar1 = *(short *)(iVar5 + 0x18);
    uVar4 = (((vtbl_entry*)(iVar7))[2].fn)
                      ((int)(uintptr_t)self->printim_block + (int)((vtbl_entry*)(iVar7))[2].adj);
    pcVar2 = *(code **)(iVar5 + 0x1c);
    *puVar8 = frame_.auStack_14[0];
    uVar4 = (*pcVar2)((int)sVar1 + (int)piVar3,0xc4a5,7,uVar4,*puVar8);
    forward_two_params_to_helper_104a874a(iVar6,uVar4);
    self->ifd0_printim_slot = self->printim_block;
  }
  return;
}

/* @k10d exif_jpeg_adobergb_builder_build_exif_ifd @ 0x1049d09e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_jpeg_adobergb_builder_build_exif_ifd(ExifJpegAdobeRgbBuilder *self)

{
  short sVar1;
  code *pcVar2;
  int *piVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint32_t *puVar8;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[1];
    uint8_t pad_0_[16];
    uint32_t auStack_14[3];
  } frame_;
  int iVar7;
  
  puVar8 = (uint32_t *)frame_.auStack_28;
  piVar3 = (int *)get_or_init_sram_object_104a7cf2();
  frame_.auStack_14[1] = 1;
  frame_.auStack_14[0] = 0;
  frame_.auStack_14[2] = 0;
  iVar5 = (int)(uintptr_t)self->exif_ifd_tbl;
  iVar7 = 8;
  do {
    iVar6 = iVar7 + -4;
    *(uint32_t *)((char *)&self->exif_ifd_tbl[8] + iVar6) = *(uint32_t *)((int)frame_.auStack_14 + iVar7);
    iVar7 = iVar6;
  } while (iVar6 != 0);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x829a);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x829d);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x8822);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x8827);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9000);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9003);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9004);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9101);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9204);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9207);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x9209);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0x920a);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = *(uint32_t *)((int)(uintptr_t)&self->max_app1_size);
  sVar1 = *(short *)(*piVar3 + 0x18);
  pcVar2 = *(code **)(*piVar3 + 0x1c);
  *puVar8 = frame_.auStack_14[0];
  uVar4 = (*pcVar2)((int)sVar1 + (int)piVar3,0x927c,7,uVar4,*puVar8);
  self->makernote_tag = (void *)(uintptr_t)(uVar4);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa000);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa001);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa002);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa003);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa005);
  self->interop_ifd_tag = (void *)(uintptr_t)(uVar4);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa217);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa300);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa301);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa401);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa402);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa403);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa405);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa406);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa408);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa409);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa40a);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa40c);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  uVar4 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0xa500);
  forward_two_params_to_helper_104a874a(iVar5,uVar4);
  return;
}

/* @k10d exif_jpeg_adobergb_builder_build_interop_ifd @ 0x1049d4d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_jpeg_adobergb_builder_build_interop_ifd(ExifJpegAdobeRgbBuilder *self)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x2, 0x0 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  piVar1 = (int *)get_or_init_sram_object_104a7cf2();
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(iVar3 + (int)(uintptr_t)&self->interop_ifd_tbl[8]) = *(uint32_t *)((uint8_t *)pair_ + (iVar4 - 4));
    iVar4 = iVar3;
  } while (iVar3 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,1);
  forward_two_params_to_helper_104a874a((int)(uintptr_t)self->interop_ifd_tbl,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,2);
  forward_two_params_to_helper_104a874a((int)(uintptr_t)self->interop_ifd_tbl,uVar2);
  return;
}

/* @k10d exif_jpeg_adobergb_builder_build_ifd1 @ 0x1049d54e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies four stack words to param_1+0xd4 and calls a virtual method with six integer
 *   IDs, passing results to forward_two_params_to_helper_104a874a.
 * summary:
 *   The function first copies four 32-bit values from the stack (offsets 0x4, 0x8, 0xc,
 *   0x10 relative to the stack frame) into the memory region starting at param_1 + 0xd4. It
 *   then retrieves a pointer via get_or_create_singleton_object_10516ff2 and invokes
 *   virtual slot 4 (offset 0x24) of that object six times with IDs 0x103, 0x11a, 0x11b,
 *   0x128, 0x201, and 0x202. Each return value is passed along with param_1 + 0xb4 to
 *   forward_two_params_to_helper_104a874a. The specific camera subsystem is not
 *   identifiable from the available context.
 * @end */
void exif_jpeg_adobergb_builder_build_ifd1(ExifJpegAdobeRgbBuilder *self)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x0, 0x1 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)get_or_create_singleton_object_10516ff2();
  iVar3 = (int)(uintptr_t)self->ifd1_tbl;
  iVar5 = 8;
  do {
    iVar4 = iVar5 + -4;
    *(uint32_t *)(iVar4 + (int)(uintptr_t)&self->ifd1_tbl[8]) = *(uint32_t *)((uint8_t *)pair_ + (iVar5 - 4));
    iVar5 = iVar4;
  } while (iVar4 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x103);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x11a);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x11b);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x128);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x201);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x202);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  return;
}

/* @k10d exif_jpeg_adobergb_builder_build_makernote_ifd @ 0x1049d648
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values to param_1+0x11c and writes ~60 virtual object values to
 *   param_1+0xfc via forward_two_params_to_helper_104a874a.
 * summary:
 *   The function first copies 8 words from the stack to the memory region at param_1+0x11c.
 *   It then retrieves an object pointer from get_or_create_singleton_object_104a93d0 and
 *   iterates through a hardcoded list of virtual method indices (slot 2, offset 0x24). For
 *   each index, it calls the virtual method and passes the result to
 *   forward_two_params_to_helper_104a874a along with the base address param_1+0xfc. This
 *   appears to be a serialization or state-snapshot operation for a complex object
 *   structure.
 * @end */
void exif_jpeg_adobergb_builder_build_makernote_ifd(ExifJpegAdobeRgbBuilder *self)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x4, 0x0 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)get_or_create_singleton_object_104a93d0();
  iVar4 = (int)(uintptr_t)self->makernote_tbl;
  iVar3 = 8;
  do {
    iVar5 = iVar3 + -4;
    *(uint32_t *)(iVar5 + (int)(uintptr_t)&self->makernote_tbl[8]) = *(uint32_t *)((uint8_t *)pair_ + (iVar3 - 4));
    iVar3 = iVar5;
  } while (iVar5 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,1);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,2);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,3);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,4);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,5);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,6);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,7);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,8);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xc);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xd);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xe);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x12);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x13);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x14);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x16);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x17);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x18);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x19);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1a);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1f);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x22);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x23);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x24);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x25);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x26);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x27);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x28);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x2d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x32);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x33);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x34);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x37);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3e);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3f);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x40);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x41);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x47);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x48);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x49);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x4d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x4f);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x50);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5c);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x62);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x200);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x201);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x205);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x206);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x207);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x208);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x209);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  iVar3 = (int)(uintptr_t)self->makernote_tbl;
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20a);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20b);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20d);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20e);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20f);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x210);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x211);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x212);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x213);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x214);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x215);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x216);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21f);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x222);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3ff);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  self->mn_ifd_ptr = (uint32_t)iVar3;
  return;
}

/* @k10d exif_jpeg_adobergb_builder_layout_offsets @ 0x1049df2e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes cumulative sums of four sub-block sizes and stores them as offsets within a
 *   structure.
 * summary:
 *   The function reads four pointers from param_1 (at offsets 3, 0x11, 0x1f, 0x2d). For
 *   each, it calls layout_list_items_sequentially (likely initialization) and
 *   sum_two_values_plus_six (likely size retrieval). It accumulates these sizes to create
 *   running offsets, storing them in the structure at offsets 0xd, 0x1b, 0x29, and 0x37. It
 *   also calls store_pointer_in_array_and_notify twice with these offsets and updates the
 *   total size in param_1[0] by summing the four sizes plus 8.
 * @end */
void exif_jpeg_adobergb_builder_layout_offsets(ExifJpegAdobeRgbBuilder *self)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  
  iVar6 = (int)self->tiff_hdr_size;
  piVar5 = (int *)self->ifd0_tbl;
  self->ifd0_tbl[10] = iVar6;
  layout_list_items_sequentially((int)piVar5);
  iVar1 = sum_two_values_plus_six(piVar5);
  iVar6 = iVar6 + iVar1;
  piVar2 = (int *)self->exif_ifd_tbl;
  self->exif_ifd_tbl[10] = iVar6;
  layout_list_items_sequentially((int)piVar2);
  iVar1 = sum_two_values_plus_six(piVar2);
  iVar1 = iVar1 + iVar6;
  piVar7 = (int *)self->interop_ifd_tbl;
  self->interop_ifd_tbl[10] = iVar1;
  layout_list_items_sequentially((int)piVar7);
  iVar3 = sum_two_values_plus_six(piVar7);
  piVar8 = (int *)self->ifd1_tbl;
  self->ifd1_tbl[10] = iVar3 + iVar1;
  layout_list_items_sequentially((int)piVar8);
  store_pointer_in_array_and_notify(self->exif_ifd_tag,piVar2,iVar6,0);
  store_pointer_in_array_and_notify(self->interop_ifd_tag,piVar7,iVar1,0);
  self->ifd0_tbl[11] = (int)piVar8;
  update_object_field_and_notify_104a91aa((cls_105b6aa0 *)&self->mn_hdr_base,*(int *)((char *)self->makernote_tag + 8));
  iVar1 = sum_two_values_plus_six(piVar5);
  iVar3 = sum_two_values_plus_six(piVar2);
  iVar6 = sum_two_values_plus_six(piVar7);
  iVar4 = sum_two_values_plus_six(piVar8);
  self->total_size = iVar1 + 8 + iVar3 + iVar6 + iVar4;
  return;
}

/* @k10d exif_jpeg_adobergb_builder_set_image_offsets @ 0x1049e02e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes two computed 32-bit values into buffers obtained via a helper call.
 * summary:
 *   Calls exif_image_slot_table_get_slot twice with param_2 and indices 1 and 0 to
 *   obtain buffer pointers. For the first buffer, it stores the sum of a value from
 *   param_1[0x4f]+8 and the result of virtual method slot 4 (sum_two_helper_results) on
 *   param_1+0x3b at offset 0x30. For the second buffer, it stores the first word of param_1
 *   at offset 0x30.
 * @end */
void exif_jpeg_adobergb_builder_set_image_offsets(ExifJpegAdobeRgbBuilder *self, void *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),1);
  iVar3 = *(int *)((char *)self->makernote_tag + 8);
  iVar2 = sum_two_helper_results((cls_105b6aa0 *)&self->mn_hdr_base);
  *(int *)(iVar1 + 0x30) = iVar3 + iVar2;
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),0);
  *(uint32_t *)(iVar1 + 0x30) = self->total_size;
  return;
}
