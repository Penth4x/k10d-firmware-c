/* @k10d nv_settings_subsystem_init @ 0x10483ff8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a 0x88-byte object, then registers 30 event handlers via
 *   virtual calls.
 * summary:
 *   Allocates a 0x88-byte block and constructs an object of class cls_105ab8ac. It stores
 *   the pointer in param_1+4, invokes virtual slot 2 with argument 0, and then calls
 *   nv_settings_mgr_set_module 30 times with indices 0-29 and descending negative constants.
 *   The callees nv_settings_mgr_set_block0, nv_settings_mgr_set_block1, and nv_settings_mgr_set_module
 *   are unnamed, preventing definitive identification of the specific camera subsystem
 *   (e.g., AE, AF, or OSDC) being configured.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t nv_settings_subsystem_init(void *param_1)

{
  int *piVar1;
  uint32_t uVar2 = 0;
  
  piVar1 = (int *)heap_alloc((void *)0x88);
  *(int **)((int)param_1 + 4) = piVar1;
  if (piVar1 != (int *)0x0) {
    nv_settings_mgr_new(piVar1);
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0);
  }
  nv_settings_mgr_set_block0(*(void **)((int)param_1 + 4),-0x7ffb7784);
  nv_settings_mgr_set_block1(*(void **)((int)param_1 + 4),-0x7ffb7780);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0,-0x7ffb777c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),1,-0x7ffb7778);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),2,-0x7ffb7774);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),3,-0x7ffb7770);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),4,-0x7ffb776c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),5,-0x7ffb7768);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),6,-0x7ffb7764);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),7,-0x7ffb7760);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),8,-0x7ffb775c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),9,-0x7ffb7758);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),10,-0x7ffb7754);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xb,-0x7ffb7750);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xc,-0x7ffb774c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xd,-0x7ffb7748);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xe,-0x7ffb7744);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xf,-0x7ffb7740);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x10,-0x7ffb773c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x11,-0x7ffb7738);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x12,-0x7ffb7734);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x13,-0x7ffb7730);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x14,-0x7ffb772c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x15,-0x7ffb7728);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x16,-0x7ffb7724);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x17,-0x7ffb7720);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x18,-0x7ffb771c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x19,-0x7ffb7718);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1a,-0x7ffb7714);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1b,-0x7ffb7710);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1c,-0x7ffb770c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1d,-0x7ffb7708);
  return uVar2;
}
