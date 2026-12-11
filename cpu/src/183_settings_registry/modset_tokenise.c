/* @k10d modset_tokenise @ 0x10487418
 * name: verified (structural evidence: decomp)
 * unit: 183_settings_registry (unit names are model-proposed)
 * purpose:
 *   Opens C:\MODSET.TXT (name XOR-0x29 at 0x105b2fc8), reads [TOKEN] bracketed lines (stops
 *   at '!' or ';'), each token -> match_service_token.
 * summary:
 *   VERIFIED: decomp
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x1048749c) overlaps instruction at (ram,0x1048749a)
    */

uint32_t modset_tokenise(uint32_t *param_1,uint8_t *param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  void *pvVar6;
  int iVar7;
  char *pcVar8;
  int *piVar9;
  int iVar10;
  uintptr_t sp;
  char *pcStack_5c;
  uint32_t uStack_58;
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    cls_105ab468 cStack_48;  /* +0x00 */
    uint8_t _pad_20[1];  /* +0x20 */
    uint8_t uStack_27;  /* +0x21 */
    uint8_t uStack_26;  /* +0x22 */
    uint8_t uStack_25;  /* +0x23 */
    uint8_t uStack_24;  /* +0x24 */
    uint8_t uStack_23;  /* +0x25 */
    uint8_t uStack_22;  /* +0x26 */
    uint8_t uStack_21;  /* +0x27 */
    uint8_t uStack_20;  /* +0x28 */
    uint8_t uStack_1f;  /* +0x29 */
    uint8_t uStack_1e;  /* +0x2a */
    uint8_t uStack_1d;  /* +0x2b */
    uint8_t uStack_1c;  /* +0x2c */
    uint8_t uStack_1b;  /* +0x2d */
    uint8_t uStack_1a;  /* +0x2e */
    uint8_t uStack_19;  /* +0x2f */
    uint8_t uStack_18;  /* +0x30 */
    uint8_t uStack_17;  /* +0x31 */
    uint8_t uStack_16;  /* +0x32 */
    uint8_t uStack_15;  /* +0x33 */
    uint8_t uStack_14;  /* +0x34 */
    uint8_t uStack_13;  /* +0x35 */
    uint8_t uStack_12;  /* +0x36 */
    uint8_t uStack_11;  /* +0x37 */
    uint32_t auStack_10[2];  /* +0x38 */
  } _cfg_48;
  
  (*(int *)&_cfg_48.auStack_10[0]) = 0;
  bVar2 = false;
  pcVar4 = (char *)heap_alloc_2(0x400);
  iVar5 = heap_alloc_2(0x80);
  pvVar6 = (void *)heap_alloc_2(0xf);
  FUN_10486a2c((uint32_t)(param_1), (int)(0x105b2fc8/*ROM*/), (int)(pvVar6), (int)(0xf));
  iVar7 = get_or_create_camera_object();
  piVar9 = *(int **)(iVar7 + 0xc);
  cls_105ab468_new(&_cfg_48.cStack_48);
  iVar7 = call_with_offset_lock_1048101c(piVar9,pvVar6,&_cfg_48.cStack_48);
  if (iVar7 == 0) {
    uStack_58 = 0;
  }
  else {
    _cfg_48.auStack_10[1] = 0;
    iVar7 = (((vtbl_entry*)(*piVar9))[5].fn)
                      ((int)((vtbl_entry*)(*piVar9))[5].adj + (int)piVar9,pvVar6,1,&_cfg_48.auStack_10[1]);
    if (iVar7 == 0) {
      uStack_58 = 0;
    }
    else {
      pcVar8 = (char *)heap_alloc_2(_cfg_48.cStack_48.field_0x10 + 1);
      uStack_58 = (((vtbl_entry*)(*piVar9))[7].fn)
                            ((int)((vtbl_entry*)(*piVar9))[7].adj + (int)piVar9,_cfg_48.auStack_10[1],pcVar8,
                             _cfg_48.cStack_48.field_0x10);
      (((vtbl_entry*)(*piVar9))[6].fn)((int)((vtbl_entry*)(*piVar9))[6].adj + (int)piVar9,_cfg_48.auStack_10[1]);
      pcVar8[_cfg_48.cStack_48.field_0x10] = '\0';
      _cfg_48.uStack_27 = 0;
      pcStack_5c = pcVar8;
      _cfg_48.uStack_26 = _cfg_48.uStack_27;
      _cfg_48.uStack_25 = _cfg_48.uStack_27;
      _cfg_48.uStack_24 = _cfg_48.uStack_27;
      _cfg_48.uStack_23 = _cfg_48.uStack_27;
      _cfg_48.uStack_22 = _cfg_48.uStack_27;
      _cfg_48.uStack_21 = _cfg_48.uStack_27;
      _cfg_48.uStack_20 = _cfg_48.uStack_27;
      _cfg_48.uStack_1f = _cfg_48.uStack_27;
      _cfg_48.uStack_1e = _cfg_48.uStack_27;
      _cfg_48.uStack_1d = _cfg_48.uStack_27;
      _cfg_48.uStack_1c = _cfg_48.uStack_27;
      _cfg_48.uStack_1b = _cfg_48.uStack_27;
      _cfg_48.uStack_1a = _cfg_48.uStack_27;
      _cfg_48.uStack_19 = _cfg_48.uStack_27;
      _cfg_48.uStack_18 = _cfg_48.uStack_27;
      _cfg_48.uStack_17 = _cfg_48.uStack_27;
      _cfg_48.uStack_16 = _cfg_48.uStack_27;
      _cfg_48.uStack_15 = _cfg_48.uStack_27;
      _cfg_48.uStack_14 = _cfg_48.uStack_27;
      _cfg_48.uStack_13 = _cfg_48.uStack_27;
      _cfg_48.uStack_12 = _cfg_48.uStack_27;
      _cfg_48.uStack_11 = _cfg_48.uStack_27;
      while (iVar7 = copy_line_until_crlf(*param_1,pcStack_5c,(int *)&_cfg_48.auStack_10[0],pcVar4), iVar7 != 0) {
        iVar7 = 0;
        cVar1 = *pcVar4;
        while (cVar1 != '\0') {
          cVar1 = pcVar4[iVar7];
          if (cVar1 == '[') {
            iVar3 = iVar7 + 1;
            iVar10 = 0;
            cVar1 = pcVar4[iVar3];
            while (cVar1 != '\0') {
              if (pcVar4[iVar3] == ']') {
                *(uint8_t *)(iVar5 + iVar10) = 0;
                bVar2 = true;
                iVar10 = iVar10 + 1;
                break;
              }
              *(char *)(iVar5 + iVar10) = pcVar4[iVar3];
              iVar3 = iVar3 + 1;
              iVar10 = iVar10 + 1;
              cVar1 = pcVar4[iVar3];
            }
            if (bVar2) {
              match_service_token(param_1,(void*)(iVar5),param_2);
              bVar2 = false;
            }
            iVar7 = iVar7 + iVar10;
          }
          else if ((cVar1 == '!') || (cVar1 == ';')) break;
          iVar7 = iVar7 + 1;
          cVar1 = pcVar4[iVar7];
        }
        pcStack_5c = pcStack_5c + (*(int *)&_cfg_48.auStack_10[0]);
      }
      heap_free_2((void *)pcVar8);
    }
  }
  heap_free_2((void *)pcVar4);
  heap_free_2((cls_105c0074 *)iVar5);
  heap_free_2((void *)pvVar6);
  cls_105ab468_delete(&_cfg_48.cStack_48,2);
  return uStack_58;
}
