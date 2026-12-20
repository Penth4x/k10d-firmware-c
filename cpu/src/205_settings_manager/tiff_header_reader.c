/* ---------------------------------------------------------------------------
 * tiff_header_reader.c — TiffHeaderReader (0x01 bytes: derives TiffIfdWalker; validates 0x002A TIFF magic & walks IFD0), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "tiff_ifd_walker.h"
#include "tiff_header_reader.h"

/* @k10d tiff_header_reader_new @ 0x1049c2dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 1-byte object if param_1 is NULL, then calls tiff_ifd_walker_new to
 *   initialize it, returning the pointer.
 * summary:
 *   Follows the standard Cfront constructor idiom: if the this pointer (param_1) is null,
 *   it allocates memory via heap_alloc and then invokes tiff_ifd_walker_new to perform
 *   initialization. The function returns the object pointer in r4. It is called by three
 *   verified class constructors (jpeg_exif_reader_new, raw_tiff_reader_new, cls_105d6684_new),
 *   suggesting it is a shared base-class constructor or a common initialization routine for
 *   these related classes.
 * @end */
int tiff_header_reader_new(void *param_1)

{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)1), param_1 != 0)) {
    tiff_ifd_walker_new((TiffIfdWalker *)(uintptr_t)(param_1));
  }
  return (int)param_1;
}

/* @k10d tiff_header_reader_delete @ 0x1049c308
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a member cleanup routine on the object, then frees the heap block if the flag bit
 *   is set.
 * summary:
 *   Takes an object pointer and a flags word. If the pointer is non-null, it calls
 *   tiff_ifd_walker_delete with the object and the constant 2, then checks bit 0 of
 *   the flags parameter. If set, it calls heap_free to release the object. This pattern
 *   matches a C++ deleting destructor that performs member cleanup before freeing the
 *   allocation.
 * @end */
void tiff_header_reader_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) && (tiff_ifd_walker_delete((TiffIfdWalker *)(uintptr_t)(param_1),2), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d tiff_header_reader_read_ifd0 @ 0x1049c336
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object if a predicate check passes, passing a result
 *   code and a third parameter.
 * summary:
 *   The function first calls tiff_header_reader_match_magic with the first two
 *   arguments to determine a boolean condition. If true, it performs a virtual call (slot
 *   4) on the object pointed to by param_2, passing a local integer initialized to 0. If
 *   the virtual call returns a non-zero value, it stores param_3 into a local variable and
 *   calls tiff_ifd_walker_walk_ifd with the first argument, a null pointer, the
 *   virtual call's return value, the second argument, and a pointer to the stored param_3.
 *   The final return value is either 0 or the result of tiff_ifd_walker_walk_ifd.
 * @end */
int tiff_header_reader_read_ifd0(char *param_1,int *param_2,uint32_t param_3)

{
  bool bVar1;
  int iVar2;
  uint32_t *puVar3;
  uint8_t local_20 [4];
  int iStack_c;
  
  puVar3 = (uint32_t *)local_20;
  iVar2 = 0;
  bVar1 = tiff_header_reader_match_magic(param_1,param_2);
  if (bVar1) {
    iStack_c = 0;
    (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,&iStack_c,1,4);
    if (iStack_c != 0) {
      *puVar3 = param_3;
      iVar2 = tiff_ifd_walker_walk_ifd((TiffIfdWalker *)(uintptr_t)(param_1),(int *)0x0,iStack_c,param_2,(int *)*puVar3);
    }
  }
  return iVar2;
}

/* @k10d tiff_header_reader_free_tree @ 0x1049c38e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void tiff_header_reader_free_tree(void *param_1,uint32_t param_2)

{
  tiff_ifd_walker_free_tree((TiffIfdWalker *)(uintptr_t)(param_1),param_2);
  return;
}

/* @k10d tiff_header_reader_match_magic @ 0x1049c39c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool tiff_header_reader_match_magic(void *param_1,int *param_2)

{
  short sStack_a;
  
  sStack_a = 0;
  (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,&sStack_a,1,2);
  return _DAT_105b5acc/*ROM*/ == sStack_a;
}
