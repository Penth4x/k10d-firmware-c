/*
 * UiCtxOpsB (75 UI context helpers from 099_, VA 0x1042296e..0x10422d46)
 * Consolidated from 099_settings_menu_ui (75 functions).
 * VA range: 0x1042296e..0x10422d46.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_ctx_ops_b.h"
#include "ui_ctx_ops_a.h"

/* @k10d return_0_stub_1042296e @ 0x1042296e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042296e(void)

{
  return 0;
}

/* @k10d return_0_stub_10422972 @ 0x10422972
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422972(void)

{
  return 0;
}

/* @k10d return_0_stub_10422976 @ 0x10422976
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422976(void)

{
  return 0;
}

/* @k10d return_0_stub_1042297a @ 0x1042297a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042297a(void)

{
  return 0;
}

/* @k10d return_0_stub_1042297e @ 0x1042297e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042297e(void)

{
  return 0;
}

/* @k10d return_1_stub_10422982 @ 0x10422982
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10422982(void)

{
  return 1;
}

/* @k10d return_0_stub_10422986 @ 0x10422986
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_10422986(void)

{
  return 0;
}

/* @k10d return_0_stub_1042298a @ 0x1042298a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 099_settings_menu_ui (address-natural: after store_vtable_and_free_if_flagged_1042282e 0x1042282e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_0_stub_1042298a(void)

{
  return 0;
}

/* @k10d cls_1059d9d0_new @ 0x1042298e
 * name: verified (structural evidence: heap_alloc(0xc0) when NULL; stores vtable 0x1059d9d0; returns param_1)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059d9d0 (vtable 0x1059d9d0, 0xc0 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc0) when NULL; stores vtable 0x1059d9d0; returns param_1
 * @end */

cls_1059d9d0 * cls_1059d9d0_new(cls_1059d9d0 *param_1)

{
  cls_1059d9d0 *pcVar1;
  
  if ((param_1 != (cls_1059d9d0 *)0x0) ||
     (param_1 = (cls_1059d9d0 *)heap_alloc((void *)0xc0), param_1 != (cls_1059d9d0 *)0x0)) {
    pcVar1 = param_1;
    if ((param_1 != (cls_1059d9d0 *)0x0) ||
       (pcVar1 = (cls_1059d9d0 *)heap_alloc((void *)4), pcVar1 != (cls_1059d9d0 *)0x0)) {
      pcVar1->field_0x0 = 0x1059d740/*ROM*/;
    }
    param_1->field_0x0 = 0x1059d9d0/*ROM*/;
    param_1->field_0x4 = 0xf60;
    param_1->field_0x6 = 0xa40;
    param_1->field_0x8 = 0xf20;
    param_1->field_0xa = 0xa20;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 1;
    param_1->field_0x11 = 0;
    param_1->field_0x12 = 1;
    param_1->field_0x13 = 0;
    param_1->field_0x14 = 2;
    param_1->field_0x18 = 0x160;
    param_1->field_0x1a = 0xc4;
    param_1->field_0x1c = 0xcc;
    param_1->field_0x1e = 0x6b;
    param_1->field_0x20 = 0xa40;
    param_1->field_0x22 = 0x3d0;
    param_1->field_0x24 = 0x16e0;
    param_1->field_0x26 = 0x7b0;
    param_1->field_0x28 = 0x2b0;
    param_1->field_0x2c = 0x500;
    param_1->field_0x30 = 1;
    param_1->field_0x32 = 0;
    param_1->field_0x34 = 0;
    param_1->field_0x36 = 0xa40;
    param_1->field_0x38 = 0x3d0;
    param_1->field_0x3a = 2;
    param_1->field_0x3c = 1;
    param_1->field_0x40 = 0x80000000/*SDRAM*/;
    param_1->field_0x44 = 0;
    param_1->field_0x48 = 0x80000000/*SDRAM*/;
    param_1->field_0x4c = 0;
    param_1->field_0x50 = 0x40000000;
    param_1->field_0x54 = 0;
    param_1->field_0x58 = 0x40000000;
    param_1->field_0x5c = 0;
    param_1->field_0x60 = 0x80000000/*SDRAM*/;
    param_1->field_0x64 = 0;
    param_1->field_0x68 = 1;
    param_1->field_0x6c = 1;
    param_1->field_0x70 = 0;
    param_1->field_0x71 = 0;
    param_1->field_0x72 = 0;
    param_1->field_0x74 = 0;
    param_1->field_0x76 = 1;
    param_1->field_0x78 = 0;
    param_1->field_0x7a = 0;
    param_1->field_0x7c = 0;
    param_1->field_0x7e = 0;
    param_1->field_0x80 = 0x4a;
    param_1->field_0x82 = 0x28;
    param_1->field_0x84 = 0x6e;
    param_1->field_0x86 = 0x24;
    param_1->field_0x88 = 0x20;
    param_1->field_0x8a = 0x40;
    param_1->field_0x8c = 0x6e;
    param_1->field_0x8e = 0x24;
    param_1->field_0x90 = 0x6e;
    param_1->field_0x92 = 0x24;
    param_1->field_0x94 = 0xb9a;
    param_1->field_0x96 = 0;
    param_1->field_0x98 = 0xcc;
    param_1->field_0x9a = 0x6b;
    param_1->field_0x9c = 0xe;
    param_1->field_0x9e = 0x3d0;
    param_1->field_0xa0 = 0x4a;
    param_1->field_0xa2 = 0x3d0;
    param_1->field_0xa4 = 0xc;
    param_1->field_0xa6 = 8;
    param_1->field_0xa8 = 0xf40;
    param_1->field_0xaa = 0xa40;
    param_1->field_0xac = 1;
    param_1->field_0xae = 0x160;
    param_1->field_0xb0 = 0;
    param_1->field_0xb2 = 0xcc;
    param_1->field_0xb4 = 0x6b;
    param_1->field_0xb6 = 0xa48;
    param_1->field_0xb8 = 0x3d0;
    param_1->field_0xba = 1;
    param_1->field_0xbc = 0x3c;
    param_1->field_0xbe = 0x14;
  }
  return param_1;
}

/* @k10d destructor_free_if_flagged_10422ba6 @ 0x10422ba6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Sets the object's vtable pointer to the class vtable and frees the heap block if the
 *   low bit of param_2 is set.
 * summary:
 *   This is virtual slot 1 of cls_1059d9d0, acting as a C++ deleting destructor. It first
 *   writes the class vtable address 0x1059d740 into the object header (param_1). If the low
 *   bit of param_2 is set, it calls heap_free on the object, which is the standard operator
 *   delete pattern. The object size is 0xc0 bytes.
 * @end */

__attribute__((noinline, noipa)) void destructor_free_if_flagged_10422ba6(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x1059d740/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d FUN_10422bc6 @ 0x10422bc6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422bc6(int param_1)

{
  return *(uint16_t *)(param_1 + 4);
}

/* @k10d FUN_10422bcc @ 0x10422bcc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422bcc(int param_1)

{
  return *(uint16_t *)(param_1 + 6);
}

/* @k10d FUN_10422bd2 @ 0x10422bd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422bd2(int param_1)

{
  return *(uint16_t *)(param_1 + 8);
}

/* @k10d FUN_10422bd8 @ 0x10422bd8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422bd8(int param_1)

{
  return *(uint16_t *)(param_1 + 10);
}

/* @k10d FUN_10422bde @ 0x10422bde
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_10422bde(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d FUN_10422be4 @ 0x10422be4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bde 0x10422bde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422be4(int param_1)

{
  return *(uint8_t *)(param_1 + 0x10);
}

/* @k10d FUN_10422bea @ 0x10422bea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bde 0x10422bde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422bea(int param_1)

{
  return *(uint8_t *)(param_1 + 0x11);
}

/* @k10d FUN_10422bf0 @ 0x10422bf0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bde 0x10422bde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422bf0(int param_1)

{
  return *(uint8_t *)(param_1 + 0x12);
}

/* @k10d FUN_10422bf6 @ 0x10422bf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bde 0x10422bde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422bf6(int param_1)

{
  return *(uint8_t *)(param_1 + 0x13);
}

/* @k10d FUN_10422bfc @ 0x10422bfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_10422bfc(int param_1)

{
  return *(uint32_t *)(param_1 + 0x14);
}

/* @k10d FUN_10422c02 @ 0x10422c02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c02(int param_1)

{
  return *(uint16_t *)(param_1 + 0x18);
}

/* @k10d FUN_10422c08 @ 0x10422c08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c08(int param_1)

{
  return *(uint16_t *)(param_1 + 0x1a);
}

/* @k10d FUN_10422c0e @ 0x10422c0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c0e(int param_1)

{
  return *(uint16_t *)(param_1 + 0x1c);
}

/* @k10d FUN_10422c14 @ 0x10422c14
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c14(int param_1)

{
  return *(uint16_t *)(param_1 + 0x1e);
}

/* @k10d FUN_10422c1a @ 0x10422c1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c1a(int param_1)

{
  return *(uint16_t *)(param_1 + 0x20);
}

/* @k10d FUN_10422c20 @ 0x10422c20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint16_t FUN_10422c20(int param_1)

{
  return *(uint16_t *)(param_1 + 0x22);
}

/* @k10d FUN_10422c26 @ 0x10422c26
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422c20 0x10422c20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c26(int param_1)

{
  return *(uint16_t *)(param_1 + 0x24);
}

/* @k10d FUN_10422c2c @ 0x10422c2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint16_t FUN_10422c2c(int param_1)

{
  return *(uint16_t *)(param_1 + 0x26);
}

/* @k10d FUN_10422c32 @ 0x10422c32
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422c2c 0x10422c2c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c32(int param_1)

{
  return *(uint32_t *)(param_1 + 0x28);
}

/* @k10d FUN_10422c38 @ 0x10422c38
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422c2c 0x10422c2c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c38(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2c);
}

/* @k10d FUN_10422c3e @ 0x10422c3e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422c3e(int param_1)

{
  return *(uint8_t *)(param_1 + 0x30);
}

/* @k10d FUN_10422c44 @ 0x10422c44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c44(int param_1)

{
  return *(uint16_t *)(param_1 + 0x32);
}

/* @k10d FUN_10422c4a @ 0x10422c4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c4a(int param_1)

{
  return *(uint16_t *)(param_1 + 0x34);
}

/* @k10d FUN_10422c50 @ 0x10422c50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c50(int param_1)

{
  return *(uint16_t *)(param_1 + 0x36);
}

/* @k10d FUN_10422c56 @ 0x10422c56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c56(int param_1)

{
  return *(uint16_t *)(param_1 + 0x38);
}

/* @k10d FUN_10422c5c @ 0x10422c5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c5c(int param_1)

{
  return *(uint16_t *)(param_1 + 0x3a);
}

/* @k10d FUN_10422c62 @ 0x10422c62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422c62(int param_1)

{
  return *(uint16_t *)(param_1 + 0x3c);
}

/* @k10d FUN_10422c68 @ 0x10422c68
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c68(int param_1)

{
  return *(uint32_t *)(param_1 + 0x40);
}

/* @k10d FUN_10422c6e @ 0x10422c6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c6e(int param_1)

{
  return *(uint32_t *)(param_1 + 0x44);
}

/* @k10d FUN_10422c74 @ 0x10422c74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c74(int param_1)

{
  return *(uint32_t *)(param_1 + 0x48);
}

/* @k10d FUN_10422c7a @ 0x10422c7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c7a(int param_1)

{
  return *(uint32_t *)(param_1 + 0x4c);
}

/* @k10d FUN_10422c80 @ 0x10422c80
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c80(int param_1)

{
  return *(uint32_t *)(param_1 + 0x50);
}

/* @k10d FUN_10422c86 @ 0x10422c86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c86(int param_1)

{
  return *(uint32_t *)(param_1 + 0x54);
}

/* @k10d FUN_10422c8c @ 0x10422c8c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c8c(int param_1)

{
  return *(uint32_t *)(param_1 + 0x58);
}

/* @k10d FUN_10422c92 @ 0x10422c92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c92(int param_1)

{
  return *(uint32_t *)(param_1 + 0x5c);
}

/* @k10d FUN_10422c98 @ 0x10422c98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c98(int param_1)

{
  return *(uint32_t *)(param_1 + 0x60);
}

/* @k10d FUN_10422c9e @ 0x10422c9e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422c9e(int param_1)

{
  return *(uint32_t *)(param_1 + 100);
}

/* @k10d FUN_10422ca4 @ 0x10422ca4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422ca4(int param_1)

{
  return *(uint32_t *)(param_1 + 0x68);
}

/* @k10d FUN_10422caa @ 0x10422caa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint8_t FUN_10422caa(int param_1)

{
  return *(uint8_t *)(param_1 + 0x70);
}

/* @k10d FUN_10422cb0 @ 0x10422cb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10422cb0(int param_1)

{
  return *(uint32_t *)(param_1 + 0x6c);
}

/* @k10d FUN_10422cb6 @ 0x10422cb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422cb6(int param_1)

{
  return *(uint8_t *)(param_1 + 0x71);
}

/* @k10d FUN_10422cbc @ 0x10422cbc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cbc(int param_1)

{
  return *(uint16_t *)(param_1 + 0x72);
}

/* @k10d FUN_10422cc2 @ 0x10422cc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cc2(int param_1)

{
  return *(uint16_t *)(param_1 + 0x74);
}

/* @k10d FUN_10422cc8 @ 0x10422cc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422cc8(int param_1)

{
  return *(uint8_t *)(param_1 + 0x76);
}

/* @k10d FUN_10422cce @ 0x10422cce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cce(int param_1)

{
  return *(uint16_t *)(param_1 + 0x78);
}

/* @k10d FUN_10422cd4 @ 0x10422cd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cd4(int param_1)

{
  return *(uint16_t *)(param_1 + 0x7a);
}

/* @k10d FUN_10422cda @ 0x10422cda
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cda(int param_1)

{
  return *(uint16_t *)(param_1 + 0x7c);
}

/* @k10d FUN_10422ce0 @ 0x10422ce0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422caa 0x10422caa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422ce0(int param_1)

{
  return *(uint16_t *)(param_1 + 0x7e);
}

/* @k10d FUN_10422ce6 @ 0x10422ce6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422ce6(int param_1)

{
  return *(uint16_t *)(param_1 + 0x80);
}

/* @k10d FUN_10422cec @ 0x10422cec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cec(int param_1)

{
  return *(uint16_t *)(param_1 + 0x82);
}

/* @k10d FUN_10422cf2 @ 0x10422cf2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cf2(int param_1)

{
  return *(uint16_t *)(param_1 + 0x84);
}

/* @k10d FUN_10422cf8 @ 0x10422cf8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cf8(int param_1)

{
  return *(uint16_t *)(param_1 + 0x86);
}

/* @k10d FUN_10422cfe @ 0x10422cfe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422cfe(int param_1)

{
  return *(uint16_t *)(param_1 + 0x88);
}

/* @k10d FUN_10422d04 @ 0x10422d04
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d04(int param_1)

{
  return *(uint16_t *)(param_1 + 0x8a);
}

/* @k10d FUN_10422d0a @ 0x10422d0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d0a(int param_1)

{
  return *(uint16_t *)(param_1 + 0x8c);
}

/* @k10d FUN_10422d10 @ 0x10422d10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d10(int param_1)

{
  return *(uint16_t *)(param_1 + 0x8e);
}

/* @k10d FUN_10422d16 @ 0x10422d16
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d16(int param_1)

{
  return *(uint16_t *)(param_1 + 0x90);
}

/* @k10d FUN_10422d1c @ 0x10422d1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d1c(int param_1)

{
  return *(uint16_t *)(param_1 + 0x92);
}

/* @k10d FUN_10422d22 @ 0x10422d22
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint16_t FUN_10422d22(int param_1)

{
  return *(uint16_t *)(param_1 + 0x94);
}

/* @k10d FUN_10422d28 @ 0x10422d28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422d22 0x10422d22)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d28(int param_1)

{
  return *(uint16_t *)(param_1 + 0x96);
}

/* @k10d FUN_10422d2e @ 0x10422d2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d2e(int param_1)

{
  return *(uint16_t *)(param_1 + 0x98);
}

/* @k10d FUN_10422d34 @ 0x10422d34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d34(int param_1)

{
  return *(uint16_t *)(param_1 + 0x9a);
}

/* @k10d FUN_10422d3a @ 0x10422d3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d3a(int param_1)

{
  return *(uint16_t *)(param_1 + 0x9c);
}

/* @k10d FUN_10422d40 @ 0x10422d40
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d40(int param_1)

{
  return *(uint16_t *)(param_1 + 0x9e);
}

/* @k10d FUN_10422d46 @ 0x10422d46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d46(int param_1)

{
  return *(uint16_t *)(param_1 + 0xa0);
}

