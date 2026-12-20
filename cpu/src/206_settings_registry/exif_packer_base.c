/* ---------------------------------------------------------------------------
 * exif_packer_base.c — ExifPackerBase (cls_105b6358, 0x20 bytes: abstract EXIF/TIFF multi-segment output packer base), 12 functions
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_packer_base.h"

/* @k10d exif_packer_base_new @ 0x104a2a8e
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b6358; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6358 (vtable 0x105b6358, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b6358; returns param_1
 * @end */
cls_105b6358 * exif_packer_base_new(cls_105b6358 *param_1)

{
  if ((param_1 != (cls_105b6358 *)0x0) ||
     (param_1 = (cls_105b6358 *)heap_alloc((void *)0x20), param_1 != (cls_105b6358 *)0x0)) {
    param_1->field_0x1c = 0x105b6358/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    param_1->field_0xc = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
  }
  return param_1;
}

/* @k10d exif_packer_base_delete @ 0x104a2acc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b6358: resets the vtable and frees the object when
 *   the flags word has bit 0 set.
 * summary:
 *   Takes the object pointer (param_1) and a flags word (param_2). If the pointer is non-
 *   NULL, it overwrites the vtable pointer at offset 0x1c with 0x105b6358 (the class's own
 *   vtable) to mark the object as destroyed. If bit 0 of param_2 is set, it calls heap_free
 *   to release the object. This is virtual slot 1 of cls_105b6358 and follows the standard
 *   Cfront deleting-destructor pattern seen in the other verified callers.
 * @end */
void exif_packer_base_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x1c) = 0x105b6358/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d exif_packer_base_set_buffer @ 0x104a2aee
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_delete 0x104a2acc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_set_buffer(void)

{
  return 1;
}

/* @k10d exif_packer_base_init_header @ 0x104a2af2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_delete 0x104a2acc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_init_header(void)

{
  return 1;
}

/* @k10d exif_packer_base_noop @ 0x104a2af6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_init_header 0x104a2af2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_packer_base_pack_capture @ 0x104a2af8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_init_header 0x104a2af2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_pack_capture(void)

{
  return 0;
}

/* @k10d exif_packer_base_pack_reencode @ 0x104a2afc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_init_header 0x104a2af2)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_pack_reencode(void)

{
  return 0;
}

/* @k10d exif_packer_base_get_hdr_size @ 0x104a2b00
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_init_header 0x104a2af2)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_get_hdr_size(void)

{
  return 0xffffffff;
}

/* @k10d exif_packer_base_write_segments @ 0x104a2b06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint exif_packer_base_write_segments(cls_105d6574 *param_1)

{
  int iVar1;
  uint32_t *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint32_t uVar6;
  
  uVar6 = *(uint32_t*)(param_1->field_0xc);
  iVar1 = (((vtbl_entry*)(param_1->field_0x1c))[10].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[10].adj);
  uVar3 = (uint)(iVar1 != 0);
  uVar5 = 0;
  if ((uVar3 == 1) &&
     (iVar1 = (((vtbl_entry*)(param_1->field_0x1c))[10].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[10].adj),
     iVar1 != 0)) {
    do {
      puVar2 = (uint32_t *)
               (**(code **)(param_1->field_0x1c + 0x4c))
                         ((int)&param_1->field_0x0 + (int)*(short *)(param_1->field_0x1c + 0x48),
                          uVar5);
      iVar1 = *(int *)param_1->field_0x10;
      iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                        ((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[6].adj,uVar6,*puVar2,0);
      if (iVar1 == 0) {
        uVar3 = 0;
      }
      else {
        iVar1 = *(int *)param_1->field_0x10;
        uVar3 = (((vtbl_entry*)(iVar1))[5].fn)
                          ((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[5].adj,uVar6,puVar2[1],
                           puVar2[2]);
      }
      uVar5 = uVar5 + 1;
    } while ((uVar3 == 1) &&
            (uVar4 = (((vtbl_entry*)(param_1->field_0x1c))[10].fn)
                               ((int)&param_1->field_0x0 +
                                (int)((vtbl_entry*)(param_1->field_0x1c))[10].adj), uVar5 < uVar4));
  }
  return uVar3;
}

/* @k10d exif_packer_base_get_segment @ 0x104a2bd6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_write_segments 0x104a2b06)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_get_segment(void)

{
  return 0;
}

/* @k10d exif_packer_base_get_seg_count @ 0x104a2bda
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_packer_base_write_segments 0x104a2b06)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_packer_base_get_seg_count(void)

{
  return 0;
}

/* @k10d exif_packer_base_zero_out_buf @ 0x104a2bde
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a helper with the object's field at offset 0x14, zero, and field at offset
 *   0x18.
 * summary:
 *   The function reads two pointers/ints from the object pointed to by param_1 (at offsets
 *   0x14 and 0x18) and passes them, along with a constant 0, to fill_byte_array. It
 *   performs no other operations and returns void. The specific role of the object or the
 *   callee is not determinable from the provided pseudocode and unknown callee name.
 * @end */
void exif_packer_base_zero_out_buf(int param_1)

{
  fill_byte_array(*(void **)(param_1 + 0x14),0,*(int *)(param_1 + 0x18));
  return;
}
