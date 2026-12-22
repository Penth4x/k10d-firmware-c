/* ---------------------------------------------------------------------------
 * pentax_oem_check.c — PentaxOemCheck (0x01 bytes: singleton checking if camera Make string is "PENTAX Corporation" @0x105b60c8), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "pentax_oem_check.h"

/* @k10d pentax_oem_check_get_instance @ 0x104a184c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM region, initializing it once on first call.
 * summary:
 *   Checks a global flag (iRam8004901c) to see if initialization has occurred. If not, sets
 *   the flag to 1, calls two unknown initialization functions with specific SDRAM addresses
 *   (0x80049018 and 0x8001059c), and then returns the address 0x80049018. This is a
 *   standard lazy-initialization pattern for a memory buffer or state structure.
 * @end */
PentaxOemCheck *pentax_oem_check_get_instance(void)

{
  if (iRam8004901c == 0) {
    iRam8004901c = 1;
    pentax_oem_check_new((PentaxOemCheck *)0x80049018/*SDRAM*/);
    prepend_to_singly_linked_list((void*)0x8001059c/*SDRAM*/);
  }
  return (PentaxOemCheck *)0x80049018/*SDRAM*/;
}

/* @k10d pentax_oem_check_is_pentax_make @ 0x104a187e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a file or resource exists by opening it and verifying the result.
 * summary:
 *   The function initializes a local handle, attempts to open a resource using a pointer to
 *   a constant string at 0x105b60c8, and cleans up the handle. It returns true if the open
 *   operation succeeded (returned 0). The specific resource is unknown without resolving
 *   the constant string.
 * @end */
bool pentax_oem_check_is_pentax_make(void)

{
  void *pvVar1;
  int iVar2;
  uint8_t uStack_9;
  
  camera_model_info_new((int)&uStack_9);
  pvVar1 = (void *)camera_model_info_get_maker_corp((int)&uStack_9);
  iVar2 = compare_null_terminated_strings(pvVar1,(void *)0x105b60c8/*ROM*/);
  camera_model_info_delete(&uStack_9,2);
  return iVar2 == 0;
}

/* @k10d pentax_oem_check_new @ 0x104a18c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pentax_oem_check_new(PentaxOemCheck *self)

{
  if (self == (PentaxOemCheck *)0x0) {
    heap_alloc((void *)sizeof(PentaxOemCheck));
  }
  return;
}

/* @k10d pentax_oem_check_delete @ 0x104a18dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pentax_oem_check_delete(PentaxOemCheck *self, uint flags)

{
  if ((self != (PentaxOemCheck *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
