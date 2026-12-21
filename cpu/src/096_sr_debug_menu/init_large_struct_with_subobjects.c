/* @k10d init_large_struct_with_subobjects @ 0x1040c4e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_alarm.h"

/* WARNING: Instruction at (ram,0x1040c50c) overlaps instruction at (ram,0x1040c50a)
    */

cls_105643d0 * init_large_struct_with_subobjects(cls_105643d0 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  struct {
    cls_105643d0 * pcStack_14;
    int iStack_10;
    int iStack_c;
  } _cfg_14;
  int iVar1;
  int iVar2;
  _cfg_14.pcStack_14 = param_1;
  if ((param_1 != (cls_105643d0 *)0x0) ||
     (_cfg_14.pcStack_14 = (cls_105643d0 *)heap_alloc((void *)0x638), _cfg_14.pcStack_14 != (cls_105643d0 *)0x0)) {
    cls_105643d0_new(_cfg_14.pcStack_14);
    rtos_alarm_new((cls_105a2a8c *)&_cfg_14.pcStack_14->field40_0x40);
    _cfg_14.pcStack_14->field_0x0 = (uintptr_t)((void *)0x1059a3b4/*ROM*/);
    /* constant initialisation exactly as stock 0x1040c4e6 stores it (offset, width, value) */
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x44) = 0x1059a454;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x48) = 0x0;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x4c) = 0x0;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x50) = 0xc8;
    *(uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x54) = 0x1;
    *(uint16_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x56) = 0x0;
    *(uint16_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x58) = 0x0;
    *(uint16_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x5a) = 0x0;
    *(uint16_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x5c) = 0x0;
    *(uint16_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x5e) = 0x0;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x178) = 0x0;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x17c) = 0xc8;
    *(uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x180) = 0x1;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x224) = 0x0;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x228) = 0xc8;
    *(uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x22c) = 0x1;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x2d4) = 0xc8;
    *(uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x2d8) = 0x1;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x37c) = 0x0;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x380) = 0xc8;
    *(uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x384) = 0x1;
    *(uint32_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x518) = 0xc8;
    *(uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x51c) = 0x1;
    iVar2 = 3;
    iVar1 = 0;
    do {
      format_string_to_buffer_10545140((uint8_t *)((int)&_cfg_14.pcStack_14->field66_0x60 + iVar1),(char *)0x1059a46c/*ROM*/,param_3
                   ,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)&_cfg_14.pcStack_14->field73_0x6e + iVar1),(char *)0x1059a46c/*ROM*/,param_3
                   ,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)&_cfg_14.pcStack_14->field81_0x7c + iVar1),(char *)0x1059a46c/*ROM*/,param_3
                   ,param_4);
      format_string_to_buffer_10545140((uint8_t *)&_cfg_14.pcStack_14->field91_0x8a + iVar1,(char *)0x1059a46c/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)&_cfg_14.pcStack_14->field102_0x98 + iVar1,(char *)0x1059a46c/*ROM*/,param_3,param_4);
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x46;
    } while (-1 < iVar2);
    iVar2 = 3;
    iVar1 = 0;
    do {
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x181) + iVar1,(char *)0x1059a474/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x18a) + iVar1 + 1),(char *)0x1059a474/*ROM*/,
                   param_3,param_4);
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x195) + iVar1,(char *)0x1059a474/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x19e) + iVar1 + 1),(char *)0x1059a474/*ROM*/,
                   param_3,param_4);
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x28;
    } while (-1 < iVar2);
    iVar2 = 3;
    iVar1 = 0;
    do {
      format_string_to_buffer_10545140(((uint8_t *)((uint8_t *)_cfg_14.pcStack_14 + 0x22a) + 3) + iVar1,(char *)0x1059a47c/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x237) + iVar1,(char *)0x1059a47c/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x241) + iVar1,(char *)0x1059a47c/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x24a) + iVar1 + 1),(char *)0x1059a47c/*ROM*/
                   ,param_3,param_4);
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x28;
    } while (-1 < iVar2);
    format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x2d8) + 1),(char *)0x1059a484/*ROM*/,param_3,
                 param_4);
    format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x2e2) + 1),(char *)0x1059a484/*ROM*/,param_3,
                 param_4);
    format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x2ec) + 1),(char *)0x1059a484/*ROM*/,param_3,
                 param_4);
    format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x2f6) + 1),(char *)0x1059a484/*ROM*/,param_3,
                 param_4);
    _cfg_14.iStack_10 = 1;
    iVar1 = 0;
    do {
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x384) + iVar1 + 1),(char *)0x1059a48c/*ROM*/
                   ,param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x3ac) + iVar1 + 1),(char *)0x1059a48c/*ROM*/
                   ,param_3,param_4);
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x3d5) + iVar1,(char *)0x1059a48c/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x3fd) + iVar1,(char *)0x1059a48c/*ROM*/,param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x424) + iVar1 + 1),(char *)0x1059a48c/*ROM*/,
                   param_3,param_4);
      iVar1 = iVar1 + 200;
      _cfg_14.iStack_10 = _cfg_14.iStack_10 + -1;
    } while (-1 < _cfg_14.iStack_10);
    _cfg_14.iStack_c = 1;
    iVar1 = 0;
    do {
      iVar2 = iVar1;
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x51c) + iVar2 + 1),(char *)0x1059a494/*ROM*/,
                   param_3,param_4);
      format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x544) + iVar2 + 1),(char *)0x1059a494/*ROM*/,
                   param_3,param_4);
      format_string_to_buffer_10545140(((uint8_t *)_cfg_14.pcStack_14 + 0x56d) + iVar2,(char *)0x1059a494/*ROM*/,param_3,param_4);
      _cfg_14.iStack_c = _cfg_14.iStack_c + -1;
      iVar1 = iVar2 + 0x78;
    } while (-1 < _cfg_14.iStack_c);
    format_string_to_buffer_10545140((uint8_t *)((int)((uint8_t *)_cfg_14.pcStack_14 + 0x594) + iVar2 + 1),(char *)0x1059a494/*ROM*/,
                 param_3,param_4);
  }
  return _cfg_14.pcStack_14;
}
