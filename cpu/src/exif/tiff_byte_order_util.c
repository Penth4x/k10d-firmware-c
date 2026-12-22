/* ---------------------------------------------------------------------------
 * tiff_byte_order_util.c — TiffByteOrderUtil (singleton matching TIFF "MM"/"II" byte-order markers @0x105b5ad6/d8), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "tiff_byte_order_util.h"

/* @k10d tiff_byte_order_util_get_instance @ 0x1049c57c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

TiffByteOrderUtil *tiff_byte_order_util_get_instance(void)

{
  /* Lazy-init: on first call, allocate the SRAM buffer node and link it
     into the free-list; subsequent calls skip straight to the return. */
  if (_DAT_8004900c/*SDRAM*/ == 0) {
    _DAT_8004900c/*SDRAM*/ = 1;
    tiff_byte_order_util_new((TiffByteOrderUtil *)0x80049008/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80010574/*SDRAM*/);
  }
  return (TiffByteOrderUtil *)0x80049008/*SDRAM*/;
}

/* @k10d tiff_byte_order_util_type_size @ 0x1049c5ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t tiff_byte_order_util_type_size(TiffByteOrderUtil *self, uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 1:
  case 2:
  case 6:
  case 7:
    uVar1 = 1;
    break;
  case 3:
    uVar1 = 2;
    break;
  case 4:
  case 9:
  case 0xb:
    uVar1 = 4;
    break;
  case 5:
  case 10:
  case 0xc:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 2;
    break;
  default:
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d tiff_byte_order_util_decode @ 0x1049c5d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t tiff_byte_order_util_decode(TiffByteOrderUtil *self, void *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = compare_byte_arrays(param_2,&DAT_105b5ad6/*ROM*/,2);
  if (iVar1 == 0) {
    uVar2 = 1;
  }
  else {
    iVar1 = compare_byte_arrays(param_2,&DAT_105b5ad8/*ROM*/,2);
    uVar2 = 2;
    if (iVar1 != 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d tiff_byte_order_util_new @ 0x1049c618
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void tiff_byte_order_util_new(TiffByteOrderUtil *self)

{
  if (self == (TiffByteOrderUtil *)0x0) {
    heap_alloc((void *)sizeof(TiffByteOrderUtil));
  }
  return;
}

/* @k10d tiff_byte_order_util_delete @ 0x1049c62c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void tiff_byte_order_util_delete(TiffByteOrderUtil *self, uint flags)

{
  if ((self != (TiffByteOrderUtil *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
