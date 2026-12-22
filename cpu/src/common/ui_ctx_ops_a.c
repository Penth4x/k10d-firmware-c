/*
 * UiCtxOpsA (75 UI context helpers from 099_, VA 0x104227ca..0x1042296a)
 * Consolidated from 099_settings_menu_ui (75 functions).
 * VA range: 0x104227ca..0x1042296a.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_ctx_ops_a.h"
#include "irq_driver_base.h"

/* @k10d cls_1059d598_delete @ 0x104227ca
 * name: verified (structural evidence: stores vtable 0x1059d598 to *this; heap_free(this) under (param_2 & 1))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059d598 (vtable 0x1059d598): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059d598 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059d598_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x1059d598/*ROM*/;
    param_1->field_0x8 = 0x1059d708/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1042280c @ 0x1042280c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1042280c(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x1059d730/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_1042282e @ 0x1042282e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x1059d740 (a vtable pointer) into
 *   the first word of the object, and if bit 0 of param_2 is set, calls heap_free on the
 *   object. This matches the C++ operator delete idiom where the vtable is set before
 *   freeing a heap block.
 * @end */

__attribute__((noinline, noipa)) void store_vtable_and_free_if_flagged_1042282e(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x1059d740/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_1042284e @ 0x1042284e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042284e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422852 @ 0x10422852
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422852(void)

{
  return 0;
}

/* @k10d return_0_stub_10422856 @ 0x10422856
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422856(void)

{
  return 0;
}

/* @k10d return_0_stub_1042285a @ 0x1042285a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042285a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042285e @ 0x1042285e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042285e(void)

{
  return 0;
}

/* @k10d return_1_stub_10422862 @ 0x10422862
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_10422862(void)

{
  return 1;
}

/* @k10d return_1_stub_10422866 @ 0x10422866
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_10422866(void)

{
  return 1;
}

/* @k10d return_1_stub_1042286a @ 0x1042286a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042286a(void)

{
  return 1;
}

/* @k10d return_1_stub_1042286e @ 0x1042286e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042286e(void)

{
  return 1;
}

/* @k10d return_2_stub_10422872 @ 0x10422872
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_2_stub_10422872(void)

{
  return 2;
}

/* @k10d return_0_stub_10422876 @ 0x10422876
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422876(void)

{
  return 0;
}

/* @k10d return_0_stub_1042287a @ 0x1042287a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042287a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042287e @ 0x1042287e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042287e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422882 @ 0x10422882
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422882(void)

{
  return 0;
}

/* @k10d return_0_stub_10422886 @ 0x10422886
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422886(void)

{
  return 0;
}

/* @k10d return_0_stub_1042288a @ 0x1042288a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042288a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042288e @ 0x1042288e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042288e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422892 @ 0x10422892
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422892(void)

{
  return 0;
}

/* @k10d return_0_stub_10422896 @ 0x10422896
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422896(void)

{
  return 0;
}

/* @k10d return_0_stub_1042289a @ 0x1042289a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042289a(void)

{
  return 0;
}

/* @k10d return_1_stub_1042289e @ 0x1042289e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042289e(void)

{
  return 1;
}

/* @k10d return_0_stub_104228a2 @ 0x104228a2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228a2(void)

{
  return 0;
}

/* @k10d return_0_stub_104228a6 @ 0x104228a6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228a6(void)

{
  return 0;
}

/* @k10d return_0_stub_104228aa @ 0x104228aa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228aa(void)

{
  return 0;
}

/* @k10d return_0_stub_104228ae @ 0x104228ae
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228ae(void)

{
  return 0;
}

/* @k10d return_0_stub_104228b2 @ 0x104228b2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228b2(void)

{
  return 0;
}

/* @k10d return_0_stub_104228b6 @ 0x104228b6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228b6(void)

{
  return 0;
}

/* @k10d return_0_stub_104228ba @ 0x104228ba
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228ba(void)

{
  return 0;
}

/* @k10d return_0_stub_104228be @ 0x104228be
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228be(void)

{
  return 0;
}

/* @k10d return_0_stub_104228c2 @ 0x104228c2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228c2(void)

{
  return 0;
}

/* @k10d return_0_stub_104228c6 @ 0x104228c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228c6(void)

{
  return 0;
}

/* @k10d return_0_stub_104228ca @ 0x104228ca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228ca(void)

{
  return 0;
}

/* @k10d return_0_stub_104228ce @ 0x104228ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228ce(void)

{
  return 0;
}

/* @k10d return_0_stub_104228d2 @ 0x104228d2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228d2(void)

{
  return 0;
}

/* @k10d return_0_stub_104228d6 @ 0x104228d6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228d6(void)

{
  return 0;
}

/* @k10d return_0_stub_104228da @ 0x104228da
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228da(void)

{
  return 0;
}

/* @k10d return_0_stub_104228de @ 0x104228de
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228de(void)

{
  return 0;
}

/* @k10d return_0_stub_104228e2 @ 0x104228e2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228e2(void)

{
  return 0;
}

/* @k10d return_1_stub_104228e6 @ 0x104228e6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_104228e6(void)

{
  return 1;
}

/* @k10d return_0_stub_104228ea @ 0x104228ea
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228ea(void)

{
  return 0;
}

/* @k10d return_1_stub_104228ee @ 0x104228ee
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_104228ee(void)

{
  return 1;
}

/* @k10d return_0_stub_104228f2 @ 0x104228f2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228f2(void)

{
  return 0;
}

/* @k10d return_0_stub_104228f6 @ 0x104228f6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228f6(void)

{
  return 0;
}

/* @k10d return_1_stub_104228fa @ 0x104228fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_104228fa(void)

{
  return 1;
}

/* @k10d return_0_stub_104228fe @ 0x104228fe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_104228fe(void)

{
  return 0;
}

/* @k10d return_0_stub_10422902 @ 0x10422902
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422902(void)

{
  return 0;
}

/* @k10d return_0_stub_10422906 @ 0x10422906
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422906(void)

{
  return 0;
}

/* @k10d return_0_stub_1042290a @ 0x1042290a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042290a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042290e @ 0x1042290e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042290e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422912 @ 0x10422912
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422912(void)

{
  return 0;
}

/* @k10d return_0_stub_10422916 @ 0x10422916
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422916(void)

{
  return 0;
}

/* @k10d return_0_stub_1042291a @ 0x1042291a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042291a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042291e @ 0x1042291e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042291e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422922 @ 0x10422922
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422922(void)

{
  return 0;
}

/* @k10d return_0_stub_10422926 @ 0x10422926
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422926(void)

{
  return 0;
}

/* @k10d return_0_stub_1042292a @ 0x1042292a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042292a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042292e @ 0x1042292e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042292e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422932 @ 0x10422932
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422932(void)

{
  return 0;
}

/* @k10d return_0_stub_10422936 @ 0x10422936
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422936(void)

{
  return 0;
}

/* @k10d return_0_stub_1042293a @ 0x1042293a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042293a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042293e @ 0x1042293e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042293e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422942 @ 0x10422942
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422942(void)

{
  return 0;
}

/* @k10d return_0_stub_10422946 @ 0x10422946
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422946(void)

{
  return 0;
}

/* @k10d return_0_stub_1042294a @ 0x1042294a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042294a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042294e @ 0x1042294e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042294e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422952 @ 0x10422952
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422952(void)

{
  return 0;
}

/* @k10d return_0_stub_10422956 @ 0x10422956
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422956(void)

{
  return 0;
}

/* @k10d return_0_stub_1042295a @ 0x1042295a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042295a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042295e @ 0x1042295e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042295e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422962 @ 0x10422962
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422962(void)

{
  return 0;
}

/* @k10d return_1_stub_10422966 @ 0x10422966
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_10422966(void)

{
  return 1;
}

/* @k10d return_0_stub_1042296a @ 0x1042296a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042296a(void)

{
  return 0;
}

