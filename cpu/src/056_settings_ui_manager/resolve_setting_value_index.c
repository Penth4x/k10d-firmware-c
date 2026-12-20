/* @k10d resolve_setting_value_index @ 0x103c5cf8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 056_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Maps a setting ID and its current value to an index by comparing against RAM globals.
 * summary:
 *   The function takes an object pointer and a setting ID. If the ID is 0x10b0038, it maps
 *   a character at offset 0x21 to a different ID. Otherwise, it calls setting_get to
 *   retrieve the current value for the given ID. It then compares this value against a
 *   series of RAM globals (bRam10595324-bRam10595332) to determine an index (0-4). Finally,
 *   it uses this index to select a value from a local stack array.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

uint32_t resolve_setting_value_index(cls_10595334 *param_1,int param_2)

{
  struct {   /* the stock frame: SP-0x44 .. SP+0x0, every local at its stock offset */
    uint32_t auStack_44[15];
    uint8_t _pad_3c[8];
  } _frm;
  int iVar1;
  uint32_t uVar2 = 0;
  uint uVar3;
  signed char cVar4;
  
  if (param_2 == 0x10b0038) {
    cVar4 = param_1->field_0x21;
    if (cVar4 == '[') {
      uVar2 = 0x10b001c;
    }
    else if (cVar4 == 'M') {
      uVar2 = 0x10b0021;
    }
    else if (cVar4 == 'N') {
      uVar2 = 0x10b0026;
    }
    else if (cVar4 == 'F') {
      uVar2 = 0x10b002b;
    }
    else if ((cVar4 == 'O') || (cVar4 == '\x17')) {
      uVar2 = 0x10b0030;
    }
    else {
      uVar2 = 0x10b0017;
    }
  }
  else {
    if (param_2 == 0x10b0017) {
      _frm.auStack_44[0] = 0x010b0019;
      _frm.auStack_44[1] = 0x010b001a;
      uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xc9);
      iVar1 = 0xff;
      if (bRam10595324 == uVar3) {
        iVar1 = 0;
      }
      if (bRam10595325 == uVar3) {
        iVar1 = 1;
      }
      cVar4 = -0x3c;
    }
    else if (param_2 == 0x10b001c) {
      _frm.auStack_44[2] = 0x010b001e;
      _frm.auStack_44[3] = 0x010b001f;
      uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xca);
      iVar1 = 0xff;
      if (bRam10595326 == uVar3) {
        iVar1 = 0;
      }
      if (bRam10595327 == uVar3) {
        iVar1 = 1;
      }
      cVar4 = -0x34;
    }
    else if (param_2 == 0x10b0021) {
      _frm.auStack_44[4] = 0x010b0023;
      _frm.auStack_44[5] = 0x010b0024;
      uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xcb);
      iVar1 = 0xff;
      if (bRam10595328 == uVar3) {
        iVar1 = 0;
      }
      if (bRam10595329 == uVar3) {
        iVar1 = 1;
      }
      cVar4 = -0x2c;
    }
    else if (param_2 == 0x10b0026) {
      _frm.auStack_44[6] = 0x010b0028;
      _frm.auStack_44[7] = 0x010b0029;
      uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xcc);
      iVar1 = 0xff;
      if (bRam1059532a == uVar3) {
        iVar1 = 0;
      }
      if (bRam1059532b == uVar3) {
        iVar1 = 1;
      }
      cVar4 = -0x24;
    }
    else if (param_2 == 0x10b002b) {
      _frm.auStack_44[8] = 0x010b002d;
      _frm.auStack_44[9] = 0x010b002e;
      uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xcd);
      iVar1 = 0xff;
      if (bRam1059532c == uVar3) {
        iVar1 = 0;
      }
      if (bRam1059532d == uVar3) {
        iVar1 = 1;
      }
      cVar4 = -0x1c;
    }
    else {
      if (param_2 != 0x10b0030) {
        return 0;
      }
      _frm.auStack_44[10] = 0x010b0032;
      _frm.auStack_44[11] = 0x010b0033;
      _frm.auStack_44[12] = 0x010b0034;
      _frm.auStack_44[13] = 0x010b0035;
      _frm.auStack_44[14] = 0x010b0036;
      uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xce);
      iVar1 = 0xff;
      if (bRam1059532e == uVar3) {
        iVar1 = 0;
      }
      if (bRam1059532f == uVar3) {
        iVar1 = 1;
      }
      if (bRam10595330 == uVar3) {
        iVar1 = 2;
      }
      if (bRam10595331 == uVar3) {
        iVar1 = 3;
      }
      if (bRam10595332 == uVar3) {
        iVar1 = 4;
      }
      cVar4 = -0x14;
    }
    if (iVar1 != 0xff) { uVar2 = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x3c)) + 0x0) + (int)cVar4 + iVar1 * 4); }
  }
  return uVar2;
}
