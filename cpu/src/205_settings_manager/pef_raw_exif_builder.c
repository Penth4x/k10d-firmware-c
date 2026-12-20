/* ---------------------------------------------------------------------------
 * pef_raw_exif_builder.c — PefRawExifBuilder (cls_105b5c34, 0x240 bytes: Pentax PEF/RAW TIFF+EXIF IFD builder), 13 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_builder_base.h"
#include "exif_image_slot_table.h"
#include "exif_tag_filler_base.h"
#include "pef_exif_ifd_tag_filler.h"
#include "pef_ifd0_tag_filler.h"
#include "pef_raw_exif_builder.h"

/* @k10d pef_raw_exif_builder_new @ 0x1049f980
 * name: verified (structural evidence: heap_alloc(0x240) when NULL; stores vtable 0x105b5c34; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5c34 (vtable 0x105b5c34, 0x240 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x240) when NULL; stores vtable 0x105b5c34; returns param_1
 * @end */
PefRawExifBuilder *pef_raw_exif_builder_new(PefRawExifBuilder *self)

{
  if ((self != (PefRawExifBuilder *)0x0) ||
     (self = (PefRawExifBuilder *)heap_alloc((void *)sizeof(PefRawExifBuilder)), self != (PefRawExifBuilder *)0x0)) {
    exif_builder_base_new((ExifBuilderBase *)self);
    self->vtable = 0x105b5c34/*ROM*/;
    cls_105b6a00_new(self->ifd0_tbl,0x13);
    cls_105b6a00_new(self->exif_ifd_tbl,0x16);
    cls_105b6a00_new(self->ifd1_tbl,8);
    cls_105b6a00_new(self->ifd2_tbl,8);
    cls_105b6aa0_new((cls_105b6aa0 *)&self->mn_hdr_base,0);
    cls_105b6a00_new(self->makernote_tbl,0x5b);
    self->exif_ifd_tag = (void *)0x0;
    self->makernote_tag = (void *)0x0;
    pef_ifd0_tag_filler_new((PefIfd0TagFiller *)&self->ifd0_filler_base);
    pef_exif_ifd_tag_filler_new((PefExifIfdTagFiller *)&self->exif_filler_base);
    cls_105b6554_new((cls_105b6554 *)self->mn_filler);
  }
  return self;
}

/* @k10d pef_raw_exif_builder_delete @ 0x1049fa42
 * name: verified (structural evidence: stores vtable 0x105b5c34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5c34 (vtable 0x105b5c34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5c34 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void pef_raw_exif_builder_delete(PefRawExifBuilder *self, uint flags)

{
  if (self != (PefRawExifBuilder *)0x0) {
    self->vtable = 0x105b5c34/*ROM*/;
    cls_105b6554_delete((cls_105b6554 *)self->mn_filler,2);
    pef_exif_ifd_tag_filler_delete((PefExifIfdTagFiller *)&self->exif_filler_base, 2);
    pef_ifd0_tag_filler_delete((PefIfd0TagFiller *)&self->ifd0_filler_base, 2);
    destroy_cls_105b6a00_members(self->makernote_tbl,2);
    cls_105b6aa0_delete((cls_105b6aa0 *)&self->mn_hdr_base,2);
    destroy_cls_105b6a00_members(self->ifd2_tbl,2);
    destroy_cls_105b6a00_members(self->ifd1_tbl,2);
    destroy_cls_105b6a00_members(self->exif_ifd_tbl,2);
    destroy_cls_105b6a00_members(self->ifd0_tbl,2);
    exif_builder_base_delete((ExifBuilderBase *)self,(uint)(0));
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d pef_raw_exif_builder_init_schema @ 0x1049fafe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a sequence of setup routines and two virtual methods
 *   on embedded sub-objects.
 * summary:
 *   The function takes an object pointer (param_1) and calls six unnamed helper functions,
 *   passing the object or a derived pointer. It then invokes virtual slot 2 on two sub-
 *   objects located at offsets 0x50 and 0x69 within the main object, passing adjusted
 *   'this' pointers and a zero argument. Finally, it calls virtual slot 2 on a sub-object
 *   at offset 0x74. The pattern suggests a comprehensive initialization or reset sequence
 *   for a composite object with multiple embedded components.
 * @end */
void pef_raw_exif_builder_init_schema(PefRawExifBuilder *self)

{
  pef_raw_exif_builder_build_ifd0(self);
  pef_raw_exif_builder_build_exif_ifd(self);
  pef_raw_exif_builder_build_ifd1(self);
  pef_raw_exif_builder_build_ifd2(self);
  pef_raw_exif_builder_build_makernote_ifd(self);
  pef_raw_exif_builder_layout_offsets(self);
  (((vtbl_entry*)(self->ifd0_filler_vtbl))[2].fn)
            ((int)&self->ifd0_filler_base + (int)((vtbl_entry*)(self->ifd0_filler_vtbl))[2].adj,0);
  (((vtbl_entry*)(self->exif_filler_vtbl))[2].fn)
            ((int)&self->exif_filler_base + (int)((vtbl_entry*)(self->exif_filler_vtbl))[2].adj,0);
  initialize_object_state_104a387c((cls_105b6554 *)self->mn_filler);
  return;
}

/* @k10d pef_raw_exif_builder_is_ready @ 0x1049fb7c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_raw_exif_builder_init_schema 0x1049fafe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_raw_exif_builder_is_ready(void)

{
  return 1;
}

/* @k10d pef_raw_exif_builder_reset_ifds @ 0x1049fb80
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper on five distinct offsets/values within the object pointed to by
 *   param_1.
 * summary:
 *   The function takes a base pointer in param_1 and calls
 *   iterate_and_invoke_virtual_method five times with arguments at offsets 0xc, 0x44, 0x7c,
 *   0xb4, and the value stored at offset 0xf0. The role of
 *   iterate_and_invoke_virtual_method is unknown, so the specific subsystem or operation
 *   cannot be determined. No other side effects are visible in this function.
 * @end */
void pef_raw_exif_builder_reset_ifds(PefRawExifBuilder *self)

{
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->ifd0_tbl);
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->exif_ifd_tbl);
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->ifd1_tbl);
  iterate_and_invoke_virtual_method((uint)(uintptr_t)self->ifd2_tbl);
  iterate_and_invoke_virtual_method(self->mn_ifd_ptr);
  return;
}

/* @k10d pef_raw_exif_builder_emit_tiff @ 0x1049fbca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_raw_exif_builder_emit_tiff(PefRawExifBuilder *self, int *param_2, void *param_3)

{
  int iVar1;
  bool bVar2;
  uint32_t *puVar3;
  
  pef_raw_exif_builder_set_image_offsets(self,param_3);
  puVar3 = &self->ifd0_filler_base;
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(puVar3),param_3);
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(&self->exif_filler_base),param_3);
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(self->mn_filler),param_3);
  iVar1 = exif_builder_base_write_tiff_header((ExifBuilderBase *)self,param_2);
  if ((((iVar1 != 0) && (bVar2 = dispatch_event_to_subscribers((int)self->ifd0_tbl,param_2,(int)puVar3), bVar2))
      && (bVar2 = dispatch_event_to_subscribers((int)self->exif_ifd_tbl,param_2,(int)&self->exif_filler_base), bVar2)
      ) && ((bVar2 = dispatch_event_to_subscribers((int)self->ifd1_tbl,param_2,(int)puVar3), bVar2 &&
            (bVar2 = dispatch_event_to_subscribers((int)self->ifd2_tbl,param_2,(int)puVar3), bVar2)))) {
    check_flag_then_delegate((cls_105b6aa0 *)&self->mn_hdr_base,param_2,self->mn_filler);
  }
  return;
}

/* @k10d pef_raw_exif_builder_build_ifd0 @ 0x1049fc92
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a header from param_1 and fills a struct with results from 18 virtual method
 *   calls on an object obtained from get_or_create_singleton_object_10516ff2.
 * summary:
 *   The function initializes a local array with param_1 and two zeros, then copies 8 bytes
 *   from this local array to offset 0x2c of the param_1 structure. It retrieves a pointer
 *   to an object via get_or_create_singleton_object_10516ff2 and invokes virtual slot 3
 *   (offset 0x24) with various integer arguments (0x100-0x132, 0x8769) and a different
 *   virtual slot (offset 0x1c) with arguments (0x102, 3, 1). Each return value is passed to
 *   forward_two_params_to_helper_104a874a, which likely stores the result into the
 *   structure at offset 0xc. The final call to forward_two_params_to_helper_104a874a is
 *   made without an argument, possibly to finalize or flush the structure.
 * @end */
void pef_raw_exif_builder_build_ifd0(PefRawExifBuilder *self)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  uint32_t *puVar8;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[1];
    uint8_t pad_0_[16];
    int aiStack_14[3];
  } frame_;
  int iVar7;
  
  puVar8 = (uint32_t *)frame_.auStack_28;
  frame_.aiStack_14[0] = (int)(uintptr_t)self;
  piVar2 = (int *)get_or_create_singleton_object_10516ff2();
  frame_.aiStack_14[1] = 0;
  frame_.aiStack_14[2] = 0;
  iVar4 = frame_.aiStack_14[0] + 0xc;
  iVar7 = 8;
  do {
    iVar6 = iVar7 + -4;
    *(uint32_t *)(iVar6 + frame_.aiStack_14[0] + 0x2c) = *(uint32_t *)((int)frame_.aiStack_14 + iVar7);
    iVar7 = iVar6;
  } while (iVar6 != 0);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x100);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x101);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  sVar1 = *(short *)(*piVar2 + 0x18);
  pcVar5 = *(code **)(*piVar2 + 0x1c);
  *puVar8 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x102,3,1,*puVar8);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x103);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x106);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x10f);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x110);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x111);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x112);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x115);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x116);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x117);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11a);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11b);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11c);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x128);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x131);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x132);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x8769);
  *(uint32_t *)(frame_.aiStack_14[0] + 0x134) = uVar3;
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  return;
}

/* @k10d pef_raw_exif_builder_build_exif_ifd @ 0x1049ff3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_raw_exif_builder_build_exif_ifd(PefRawExifBuilder *self)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  uint32_t *puVar8;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[1];
    uint8_t pad_0_[16];
    int aiStack_14[3];
  } frame_;
  int iVar7;
  
  puVar8 = (uint32_t *)frame_.auStack_28;
  frame_.aiStack_14[0] = (int)(uintptr_t)self;
  piVar2 = (int *)get_or_init_sram_object_104a7cf2();
  frame_.aiStack_14[1] = 1;
  frame_.aiStack_14[2] = 0;
  iVar4 = frame_.aiStack_14[0] + 0x44;
  iVar7 = 8;
  do {
    iVar6 = iVar7 + -4;
    *(uint32_t *)(iVar6 + frame_.aiStack_14[0] + 100) = *(uint32_t *)((int)frame_.aiStack_14 + iVar7);
    iVar7 = iVar6;
  } while (iVar6 != 0);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x829a);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x829d);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x8822);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x8827);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x9003);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x9004);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x9204);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x9207);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x9209);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x920a);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  sVar1 = *(short *)(*piVar2 + 0x18);
  pcVar5 = *(code **)(*piVar2 + 0x1c);
  *puVar8 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x927c,7,0x13000,*puVar8);
  *(uint32_t *)(frame_.aiStack_14[0] + 0x138) = uVar3;
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa217);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa302);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa401);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa402);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa403);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa405);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa406);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa408);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa409);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa40a);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xa40c);
  forward_two_params_to_helper_104a874a(iVar4,uVar3);
  return;
}

/* @k10d pef_raw_exif_builder_build_ifd1 @ 0x104a0250
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack words to a struct offset and invokes virtual slot 3 with 9 specific
 *   integer arguments.
 * summary:
 *   The function first copies 8 32-bit values from the stack into memory at param_1 + 0x9c.
 *   It then retrieves a pointer via get_or_create_singleton_object_10516ff2 and performs 9
 *   virtual calls (slot 3) on that object, passing arguments 0x100, 0x101, 0x103, 0x11a,
 *   0x11b, 0x128, 0x201, and 0x202. The return value of each virtual call is passed to
 *   forward_two_params_to_helper_104a874a along with param_1 + 0x7c.
 * @end */
void pef_raw_exif_builder_build_ifd1(PefRawExifBuilder *self)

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
    *(uint32_t *)((char *)&self->ifd1_tbl[8] + iVar4) = *(uint32_t *)((uint8_t *)pair_ + (iVar5 - 4));
    iVar5 = iVar4;
  } while (iVar4 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x100);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x101);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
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

/* @k10d pef_raw_exif_builder_build_ifd2 @ 0x104a038a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_raw_exif_builder_build_ifd2(PefRawExifBuilder *self)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x0, 0x2 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)get_or_create_singleton_object_10516ff2();
  iVar3 = (int)(uintptr_t)self->ifd2_tbl;
  iVar5 = 8;
  do {
    iVar4 = iVar5 + -4;
    *(uint32_t *)((char *)&self->ifd2_tbl[8] + iVar4) = *(uint32_t *)((uint8_t *)pair_ + (iVar5 - 4));
    iVar5 = iVar4;
  } while (iVar4 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x100);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x101);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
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

/* @k10d pef_raw_exif_builder_build_makernote_ifd @ 0x104a04c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values into a struct and fills ~80 fields by calling a virtual getter on
 *   an object.
 * summary:
 *   The function first copies 8 words from the stack into param_1+0x11c. It then retrieves
 *   an object pointer via get_or_create_singleton_object_104a93d0 and repeatedly invokes
 *   virtual slot 3 (offset 0x24) of that object with various integer indices (0-0x5d,
 *   0x200-0x224, 0x3ff, 0x405). Each return value is passed to
 *   forward_two_params_to_helper_104a874a along with a pointer to param_1+0xfc (or +0xf0
 *   for the last few calls). Finally, it stores the last pointer value into param_1+0xf0.
 *   This appears to be a constructor or initializer that populates a large structure with
 *   data retrieved from a virtual interface.
 * @end */
void pef_raw_exif_builder_build_makernote_ifd(PefRawExifBuilder *self)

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
    *(uint32_t *)((char *)&self->makernote_tbl[8] + iVar5) = *(uint32_t *)((uint8_t *)pair_ + (iVar3 - 4));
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
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x33);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x34);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x35);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x37);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x38);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x39);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3e);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3f);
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
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x53);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x54);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x55);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x56);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x57);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x58);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x59);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5a);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5c);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5d);
  forward_two_params_to_helper_104a874a(iVar4,uVar2);
  iVar3 = (int)(uintptr_t)self->makernote_tbl;
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x62);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x200);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x201);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x205);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x206);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x207);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x208);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x209);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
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
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21a);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21b);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21c);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21d);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21e);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21f);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x220);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x221);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x222);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x223);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x224);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3ff);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x404);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x405);
  forward_two_params_to_helper_104a874a(iVar3,uVar2);
  self->mn_ifd_ptr = (uint32_t)iVar3;
  return;
}

/* @k10d pef_raw_exif_builder_layout_offsets @ 0x104a0ffa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes cumulative sums of four sub-block sizes and stores them as offsets within a
 *   structure.
 * summary:
 *   The function reads a base value from param_1[1] and then iteratively calculates four
 *   cumulative offsets by calling sum_two_values_plus_six on four distinct sub-structures
 *   (at offsets 3, 0x11, 0x1f, and 0x2d). It stores these running totals into fields 0xd,
 *   0x1b, 0x29, and 0x37 of the main structure. It also updates pointers at 0xe and 0x2a,
 *   calls a helper store_pointer_in_array_and_notify with the second sub-structure and the
 *   first cumulative sum, and finally sets the first field of the structure to the total
 *   size (sum of all four sub-block sizes plus 8).
 * @end */
void pef_raw_exif_builder_layout_offsets(PefRawExifBuilder *self)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  
  iVar7 = (int)self->tiff_hdr_size;
  piVar1 = (int *)self->ifd0_tbl;
  self->ifd0_tbl[10] = iVar7;
  layout_list_items_sequentially((int)piVar1);
  iVar2 = sum_two_values_plus_six(piVar1);
  iVar7 = iVar7 + iVar2;
  piVar3 = (int *)self->exif_ifd_tbl;
  self->exif_ifd_tbl[10] = iVar7;
  layout_list_items_sequentially((int)piVar3);
  iVar2 = sum_two_values_plus_six(piVar3);
  piVar8 = (int *)self->ifd1_tbl;
  self->ifd1_tbl[10] = iVar2 + iVar7;
  layout_list_items_sequentially((int)piVar8);
  iVar4 = sum_two_values_plus_six(piVar8);
  piVar5 = (int *)self->ifd2_tbl;
  self->ifd2_tbl[10] = iVar2 + iVar7 + iVar4;
  layout_list_items_sequentially((int)piVar5);
  store_pointer_in_array_and_notify(self->exif_ifd_tag,piVar3,iVar7,0);
  self->ifd0_tbl[11] = (int)piVar8;
  self->ifd1_tbl[11] = (int)piVar5;
  update_object_field_and_notify_104a91aa((cls_105b6aa0 *)&self->mn_hdr_base,*(int *)((char *)self->makernote_tag + 8));
  iVar2 = sum_two_values_plus_six(piVar1);
  iVar4 = sum_two_values_plus_six(piVar3);
  iVar7 = sum_two_values_plus_six(piVar8);
  iVar6 = sum_two_values_plus_six(piVar5);
  self->total_size = iVar2 + 8 + iVar4 + iVar7 + iVar6;
  return;
}

/* @k10d pef_raw_exif_builder_set_image_offsets @ 0x104a10e2
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes computed 32-bit values into offset 0x30 of four objects obtained via
 *   exif_image_slot_table_get_slot.
 * summary:
 *   Calls exif_image_slot_table_get_slot(param_2, idx) for indices 0,1,3,2 to obtain
 *   four object pointers, then stores a value at each object's +0x30. The values are
 *   derived from *param_1, a field at param_1[0x4e]+8, a virtual call
 *   sum_two_helper_results(param_1+0x3b), and the +0x18 fields of the previously fetched
 *   objects (with a +3 & 0xfffffffc alignment). No camera-specific subsystem is evident
 *   from the code alone.
 * @end */
void pef_raw_exif_builder_set_image_offsets(PefRawExifBuilder *self, void *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),0);
  *(int *)(iVar1 + 0x30) = (int)self->total_size;
  iVar2 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),1);
  iVar4 = *(int *)((char *)self->makernote_tag + 8);
  iVar3 = sum_two_helper_results((cls_105b6aa0 *)&self->mn_hdr_base);
  *(int *)(iVar2 + 0x30) = iVar4 + iVar3;
  iVar2 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),3);
  *(uint *)(iVar2 + 0x30) = (int)self->total_size + (*(int *)(iVar1 + 0x18) + 3U & 0xfffffffc);
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),2);
  *(uint *)(iVar1 + 0x30) = *(int *)(iVar2 + 0x30) + (*(int *)(iVar2 + 0x18) + 3U & 0xfffffffc);
  return;
}
