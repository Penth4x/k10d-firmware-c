#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_builder_base.h"

/* @k10d cls_105b68b0_new @ 0x104a733e
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b68b0; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b68b0 (vtable 0x105b68b0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b68b0; returns param_1
 * @end */
void exif_builder_base_new(ExifBuilderBase *self)

{
  if ((self != (ExifBuilderBase *)0x0) ||
     (self = (ExifBuilderBase *)heap_alloc((void *)0xc), self != (ExifBuilderBase *)0x0)) {
    self->vtable = 0x105b68b0/*ROM*/;
    self->flags = 0;
    self->ifd0_offset = 8;
  }
  return;
}

/* @k10d cls_105b68b0_delete @ 0x104a736a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b68b0: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Takes a this pointer (param_1) and a flags word (param_2). If the object is non-NULL,
 *   it overwrites the vtable pointer at offset 8 with 0x105b68b0 (the class's own vtable)
 *   to mark the object as destroyed. If bit 0 of param_2 is set, it calls heap_free to
 *   release the object. This is virtual slot 1 of cls_105b68b0, which has only one virtual
 *   slot, making this the deleting destructor. The class is small (0xc bytes) and the
 *   vtable reset is the only member cleanup performed.
 * @end */
void exif_builder_base_delete(ExifBuilderBase *self,uint param_2)

{
  if ((self != (ExifBuilderBase *)0x0) && (self->vtable = 0x105b68b0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d return_1_stub_104a738c @ 0x104a738c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68b0_delete 0x104a736a)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_builder_base_is_ready(void)

{
  return 1;
}

/* @k10d return_1_stub_104a7390 @ 0x104a7390
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68b0_delete 0x104a736a)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_builder_base_is_valid(void)

{
  return 1;
}

/* @k10d empty_stub_104a7394 @ 0x104a7394
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68b0_delete 0x104a736a)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_builder_base_reset(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_104a7396 @ 0x104a7396
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68b0_delete 0x104a736a)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_builder_base_get_aux_0(void)

{
  return 0;
}

/* @k10d return_0_stub_104a739a @ 0x104a739a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68b0_delete 0x104a736a)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_builder_base_get_aux_1(void)

{
  return 0;
}

/* @k10d write_two_byte_status_to_object @ 0x104a739e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Performs a sequence of virtual method calls on an object to write status bytes and a
 *   4-byte value.
 * summary:
 *   The function invokes virtual slot 8 on the object pointed to by param_2. Based on the
 *   return value, it selects one of two 2-byte constants (DAT_105b5ad8 or DAT_105b5ad6) and
 *   writes them via virtual slot 2. It then writes a 1-byte constant (DAT_105b5acc) via
 *   virtual slot 3 and a 4-byte value (param_1 + 4) via virtual slot 4. The specific
 *   meaning of the constants and the object's role are not determinable from the provided
 *   context.
 * @end */
uint32_t exif_builder_base_write_tiff_header(ExifBuilderBase *self,int *param_2)

{
  int iVar1;
  void *puVar2;
  
  iVar1 = (((vtbl_entry*)(*param_2))[8].fn)((int)((vtbl_entry*)(*param_2))[8].adj + (int)param_2,param_2);
  if (iVar1 == 0) {
    puVar2 = &DAT_105b5ad8/*ROM*/;
    iVar1 = *param_2;
  }
  else {
    puVar2 = &DAT_105b5ad6/*ROM*/;
    iVar1 = *param_2;
  }
  (((vtbl_entry*)(iVar1))[2].fn)((int)((vtbl_entry*)(iVar1))[2].adj + (int)param_2,puVar2,2,0);
  (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,&DAT_105b5acc/*ROM*/,1,2);
  (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,&self->ifd0_offset,1,4);
  return 1;
}
