/* @k10d gui_factory_new_focus_container @ 0x10495eda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 0x68 bytes from the heap and constructs an object at that address.
 * summary:
 *   Calls heap_alloc to obtain a 0x68-byte block. If allocation succeeds, invokes
 *   gui_focus_container_new to initialize the object in place. Returns the pointer to the
 *   allocated and constructed memory, or NULL if allocation failed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b47b4 * gui_factory_new_focus_container(uint32_t param_x0)

{
  cls_105b47b4 *pcVar1;
  
  pcVar1 = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (pcVar1 == (cls_105b47b4 *)0x0) {
    pcVar1 = (cls_105b47b4 *)0x0;
  }
  else {
    gui_focus_container_new(pcVar1);
  }
  return pcVar1;
}
