/* ---------------------------------------------------------------------------
 * exif_write_subsystem.c — ExifWriteSubsystem (cls_105b6424, 0x3c bytes: EXIF/TIFF/PEF/DNG writer subsystem singleton @0x80049020), 15 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_write_task.h"
#include "print_im_srgb_block.h"
#include "exif_jpeg_packer.h"
#include "exif_jpeg_srgb_builder.h"
#include "print_im_adobergb_block.h"
#include "exif_jpeg_adobergb_builder.h"
#include "pef_raw_exif_builder.h"
#include "pef_tiff_packer.h"
#include "exif_write_subsystem.h"

/* @k10d exif_write_subsystem_get_instance @ 0x104a2fde
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_write_subsystem_get_instance(void)

{
  if (iRam8004905c == 0) {
    iRam8004905c = 1;
    exif_write_subsystem_new((cls_105b6424 *)0x80049020/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800105b0/*SDRAM*/);
  }
  return 0x80049020/*SDRAM*/;
}

/* @k10d exif_write_subsystem_init @ 0x104a3010
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x30000-byte block from heap pool 2 and stores it at offset 0x38, then
 *   calls five initializers.
 * summary:
 *   Retrieves the system heap descriptor and requests a 0x30000-byte block from pool index
 *   2 via mempool_get_block. The returned pointer is stored at param_1 + 0x38. The function
 *   then sequentially calls five unnamed helper functions (exif_write_subsystem_init_jpegs
 *   through exif_write_subsystem_init_task) passing param_1 as the sole argument. As
 *   virtual slot 2 of cls_105b6424, this likely serves as a post-construction
 *   initialization routine that sets up a large memory buffer and configures associated
 *   state.
 * @end */
void exif_write_subsystem_init(cls_105b6424 *param_1)

{
  void *pvVar1;
  void *puVar2;
  
  pvVar1 = (void *)get_system_heap();
  puVar2 = (void *)mempool_get_block(pvVar1,(void *)0x30000,2);
  param_1->field_0x38 = (uintptr_t)(puVar2);
  exif_write_subsystem_init_jpegs((int)(param_1));
  exif_write_subsystem_init_pef((int)(param_1));
  exif_write_subsystem_init_dng((int)(param_1));
  exif_write_subsystem_init_raw_packer((int)(param_1));
  exif_write_subsystem_init_task((int)(param_1));
  return;
}

/* @k10d exif_write_subsystem_start @ 0x104a304a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_subsystem_start(cls_105b6424 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x8 + 0x1c);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0x8 + ((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)(param_1->field_0xc + 0x1c);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0xc + ((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)(param_1->field_0x10 + 0x1c);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0x10 + ((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)(param_1->field_0x14 + 0x1c);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0x14 + ((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)(param_1->field_0x18 + 0x1c);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0x18 + ((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d exif_write_subsystem_stop @ 0x104a30e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_subsystem_stop(cls_105b6424 *param_1)

{
  int *piVar1;
  void *puVar2;
  void *pvVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1->field_0x24 + 8);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x24 + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x20 + 8);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x20 + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0xc + 0x1c);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0xc + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x1c + 8);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x1c + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x8 + 0x1c);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x8 + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x28 + 8);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x28 + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x10 + 0x1c);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x10 + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x2c + 8);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x2c + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)(param_1->field_0x14 + 0x1c);
  (((vtbl_entry*)(iVar4))[4].fn)(param_1->field_0x14 + ((vtbl_entry*)(iVar4))[4].adj);
  iVar4 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar4))[4].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar4))[4].adj));
  piVar1 = (int *)param_1->field_0x30;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x34;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x24));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 8) + 8),3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x20));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 8) + 8),3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0xc));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 0x1c)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 0x1c) + 8),3)
    ;
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x1c));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 8) + 8),3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x8));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 0x1c)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 0x1c) + 8),3)
    ;
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x28));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 8) + 8),3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x10));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 0x1c)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 0x1c) + 8),3)
    ;
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x2c));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 8) + 8),3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x14));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 0x1c)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 0x1c) + 8),3)
    ;
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x18));
  if (puVar2 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 0x1c)))[1].fn)((char*)puVar2 + *(short *)(*(int *)((char*)puVar2 + 0x1c) + 8),3)
    ;
  }
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  pvVar3 = (void *)get_system_heap();
  mempool_release_block((void *)(pvVar3),(void *)(param_1->field_0x38));
  return;
}

/* @k10d exif_write_subsystem_diag_stack @ 0x104a3346
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 4 of the object, adds 8, and passes the result to a
 *   helper function.
 * summary:
 *   This is virtual slot 5 of cls_105b6424. It reads the integer at param_1 + 4, adds 8 to
 *   it, and passes the resulting address as the sole argument to kernel_diag_taskstack. The
 *   function acts as a thin wrapper that forwards a derived pointer to a callee.
 * @end */
void exif_write_subsystem_diag_stack(cls_105b6424 *param_1)

{
  kernel_diag_taskstack((cls_105a2c1c *)((param_1->field_0x4 + 8)));
  return;
}

/* @k10d exif_write_subsystem_ensure_ready @ 0x104a335a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
int exif_write_subsystem_ensure_ready(int *param_1)

{
  int iVar1;
  
  if (param_1[1] == 0) {
    iVar1 = (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0);
    if ((iVar1 == 0) ||
       (iVar1 = (((vtbl_entry*)(*param_1))[3].fn)((int)((vtbl_entry*)(*param_1))[3].adj + (int)param_1,0),
       iVar1 == 0)) {
      return 0;
    }
    (((vtbl_entry*)(*param_1))[5].fn)((int)((vtbl_entry*)(*param_1))[5].adj + (int)param_1);
  }
  return param_1[1];
}

/* @k10d exif_write_subsystem_init_jpegs @ 0x104a33b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a new object via cls_105c1268_new, stores it at offset 0x24, then calls two
 *   initialization helpers.
 * summary:
 *   The function takes a pointer param_1, calls cls_105c1268_new with a null argument to
 *   allocate a new object, and stores the returned pointer at param_1 + 0x24. It then
 *   invokes exif_write_subsystem_init_srgb and exif_write_subsystem_init_adobergb,
 *   both passing param_1 as the sole argument, likely performing further initialization
 *   steps on the object. The caller is a virtual method (slot 2) of class cls_105b6424,
 *   suggesting this is a constructor or initialization routine for that class.
 * @end */
void exif_write_subsystem_init_jpegs(int param_1)

{
  int iVar1;
  
  iVar1 = cls_105c1268_new((cls_105c1268 *)0x0);
  *(int *)(param_1 + 0x24) = iVar1;
  exif_write_subsystem_init_srgb(param_1);
  exif_write_subsystem_init_adobergb(param_1);
  return;
}

/* @k10d exif_write_subsystem_init_srgb @ 0x104a33da
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates and links three C++ objects into a parent structure, returning success if
 *   initialization succeeds.
 * summary:
 *   The function calls three `new` constructors (cls_105b5bd0, cls_105b5b6c, cls_105b609c)
 *   to create objects. It performs virtual calls on the first two objects, likely for
 *   initialization or configuration, passing parameters from `param_1`. On success, it
 *   stores the pointers to these objects in `param_1` at offsets 0x8, 0x1c, and 0x30, and
 *   returns 1. If initialization fails, it returns 0 but still stores the pointers. The
 *   specific subsystem is not identifiable from the provided pseudocode and callees.
 * @end */
uint32_t exif_write_subsystem_init_srgb(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t uVar5;
  uint32_t auStack_10[2];
  
  iVar1 = (uint32_t)(exif_jpeg_packer_new((ExifJpegPacker *)0x0));
  iVar2 = (int)(uintptr_t)exif_jpeg_srgb_builder_new((ExifJpegSrgbBuilder *)0x0);
  uVar3 = (uint32_t)(print_im_srgb_block_new((PrintImSrgbBlock *)0x0));
  auStack_10[0] = *(uint32_t *)(param_1 + 0x38);
  uVar5 = 0;
  auStack_10[1] = 0x30000;
  iVar4 = (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].adj + iVar1,&auStack_10[0]);
  if (iVar4 != 0) {
    *(uint32_t *)(iVar2 + 0x140) = uVar3;
    iVar4 = (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].fn)
                      (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].adj + iVar2,0);
    if (iVar4 != 0) {
      *(int *)(iVar1 + 0x20) = iVar2;
      uVar5 = 1;
      *(uint32_t *)(iVar1 + 0x24) = *(uint32_t *)(param_1 + 0x24);
    }
  }
  *(int *)(param_1 + 8) = iVar1;
  *(int *)(param_1 + 0x1c) = iVar2;
  *(uint32_t *)(param_1 + 0x30) = uVar3;
  return uVar5;
}

/* @k10d exif_write_subsystem_init_adobergb @ 0x104a347e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates and links three new objects into a parent structure, returning success if
 *   initialization completes.
 * summary:
 *   The function calls three `cls_*_new` constructors to create objects. It performs
 *   virtual calls on the first two objects, likely for initialization or configuration,
 *   passing parameters from `param_1` and stack variables. On success, it stores the
 *   pointers to these new objects in specific offsets of `param_1` (0xc, 0x20, 0x34) and
 *   returns 1; otherwise, it returns 0. The specific subsystem is not identifiable from the
 *   provided pseudocode and lack of named callees.
 * @end */
uint32_t exif_write_subsystem_init_adobergb(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t uVar5;
  uint32_t auStack_10[2];
  
  iVar1 = (uint32_t)(exif_jpeg_packer_new((ExifJpegPacker *)0x0));
  iVar2 = (int)(uintptr_t)exif_jpeg_adobergb_builder_new((ExifJpegAdobeRgbBuilder *)0x0);
  uVar3 = (uint32_t)(print_im_adobergb_block_new((PrintImAdobeRgbBlock *)0x0));
  auStack_10[0] = *(uint32_t *)(param_1 + 0x38);
  uVar5 = 0;
  auStack_10[1] = 0x30000;
  iVar4 = (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].adj + iVar1,&auStack_10[0]);
  if (iVar4 != 0) {
    *(uint32_t *)(iVar2 + 0x140) = uVar3;
    iVar4 = (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].fn)
                      (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].adj + iVar2,0);
    if (iVar4 != 0) {
      *(int *)(iVar1 + 0x20) = iVar2;
      uVar5 = 1;
      *(uint32_t *)(iVar1 + 0x24) = *(uint32_t *)(param_1 + 0x24);
    }
  }
  *(int *)(param_1 + 0xc) = iVar1;
  *(int *)(param_1 + 0x20) = iVar2;
  *(uint32_t *)(param_1 + 0x34) = uVar3;
  return uVar5;
}

/* @k10d exif_write_subsystem_init_pef @ 0x104a3522
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates two sub-objects, stores them in the parent structure, and attempts to link
 *   them via virtual calls.
 * summary:
 *   The function creates instances of cls_105b5d3c and cls_105b5c34, storing their pointers
 *   at offsets 0x10 and 0x28 of the input object. It then invokes virtual method slot 2 on
 *   both sub-objects, passing a stack-allocated structure containing a pointer and the
 *   value 0x30000 to the first, and 0 to the second. If both virtual calls succeed (return
 *   non-zero), it links the second object into the first at offset 0x20 and returns 1,
 *   otherwise 0.
 * @end */
uint32_t exif_write_subsystem_init_pef(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t auStack_10[2];
  
  iVar1 = (uint32_t)(pef_tiff_packer_new((PefTiffPacker *)0x0));
  iVar2 = (int)(uintptr_t)pef_raw_exif_builder_new((PefRawExifBuilder *)0x0);
  *(int *)(param_1 + 0x10) = iVar1;
  *(int *)(param_1 + 0x28) = iVar2;
  auStack_10[0] = *(uint32_t *)(param_1 + 0x38);
  uVar4 = 0;
  auStack_10[1] = 0x30000;
  iVar3 = (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].adj + iVar1,&auStack_10[0]);
  if ((iVar3 != 0) &&
     (iVar3 = (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].fn)
                        (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].adj + iVar2,0), iVar3 != 0)) {
    *(int *)(iVar1 + 0x20) = iVar2;
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d exif_write_subsystem_init_dng @ 0x104a35a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates two sub-objects, stores them in the parent, and links them via virtual calls.
 * summary:
 *   Creates instances of cls_105d6574 and cls_105d65d0, storing their pointers at offsets
 *   0x14 and 0x2c of the input object. It then invokes virtual method slot 2 on the first
 *   sub-object's internal pointer (offset 0x1c) and slot 2 on the second sub-object's
 *   internal pointer (offset 8). If both calls succeed, it links the second sub-object into
 *   the first at offset 0x20 and returns 1, otherwise 0.
 * @end */
/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

uint32_t exif_write_subsystem_init_dng(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t auStack_10[2];
  
  iVar1 = (uint32_t)(cls_105d6574_new((cls_105d6574 *)0x0));
  iVar2 = cls_105d65d0_new((cls_105d65d0 *)0x0);
  *(int *)(param_1 + 0x14) = iVar1;
  *(int *)(param_1 + 0x2c) = iVar2;
  auStack_10[0] = *(uint32_t *)(param_1 + 0x38);
  uVar4 = 0;
  auStack_10[1] = 0x30000;
  iVar3 = (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].adj + iVar1,&auStack_10[0]);
  if ((iVar3 != 0) &&
     (iVar3 = (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].fn)
                        (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].adj + iVar2,0), iVar3 != 0)) {
    *(int *)(iVar1 + 0x20) = iVar2;
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d exif_write_subsystem_init_raw_packer @ 0x104a3622
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a new cls_105b6858 object, stores its pointer at param_1+0x18, and invokes
 *   its virtual slot 2 with argument 0.
 * summary:
 *   The function calls cls_105b6858_new(0) to create an instance. It stores the returned
 *   pointer in the field at offset 0x18 of the object pointed to by param_1. It then
 *   performs a virtual call to slot 2 (offset 0x14 in the vtable) of the newly created
 *   object, passing 0 as the second argument. This appears to be a constructor or
 *   initialization routine for a composite object.
 * @end */
void exif_write_subsystem_init_raw_packer(int param_1)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(cls_105b6858_new((cls_105b6858 *)0x0));
  *(int *)(param_1 + 0x18) = iVar1;
  (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].adj,0);
  return;
}

/* @k10d exif_write_subsystem_init_task @ 0x104a3652
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Creates a new object, stores it in param_1, and populates it with five values if
 *   initialization succeeds.
 * summary:
 *   Allocates a new instance of cls_105b63b0 and stores the pointer at param_1+4. Calls
 *   virtual slot 2 of the new object with argument 0. If the call returns non-zero, invokes
 *   the function at 0x104a2dd6 five times to set values at indices 0-4 (and 5) using data
 *   from param_1. Returns the success status of the virtual call.
 * @end */
bool exif_write_subsystem_init_task(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)exif_write_task_new(0);
  *(int **)(param_1 + 4) = piVar1;
  iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  if (iVar2 != 0) {
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(0), (uint32_t)(*(uint32_t *)(param_1 + 8)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(1), (uint32_t)(*(uint32_t *)(param_1 + 0xc)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(2), (uint32_t)(*(uint32_t *)(param_1 + 0x10)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(3), (uint32_t)(*(uint32_t *)(param_1 + 0x14)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(4), (uint32_t)(*(uint32_t *)(param_1 + 0x18)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(5), (uint32_t)(*(uint32_t *)(param_1 + 0x18)));
  }
  return iVar2 != 0;
}

/* @k10d exif_write_subsystem_new @ 0x104a36f4
 * name: verified (structural evidence: heap_alloc(0x3c) when NULL; stores vtable 0x105b6424; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6424 (vtable 0x105b6424, 0x3c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3c) when NULL; stores vtable 0x105b6424; returns param_1
 * @end */
cls_1059e380 * exif_write_subsystem_new(cls_105b6424 *param_1)

{
  if ((param_1 != (cls_105b6424 *)0x0) ||
     (param_1 = (cls_105b6424 *)heap_alloc((void *)0x3c), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)param_1);
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105b6424/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field5_0x14 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field6_0x18 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field7_0x1c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field8_0x20 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field9_0x24 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field10_0x28 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field11_0x2c = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field12_0x30 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field13_0x34 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field14_0x38 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d exif_write_subsystem_delete @ 0x104a3762
 * name: verified (structural evidence: stores vtable 0x105b6424 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6424 (vtable 0x105b6424): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6424 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_write_subsystem_delete(cls_105b6424 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6424 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105b6424/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
