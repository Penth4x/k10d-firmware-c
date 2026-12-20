/* @k10d fwupdater_draw_yes_no @ 0x1046919e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fwupdater_draw_yes_no(void *param_1,int param_2)

{
  short sVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  uint16_t *puVar4_h;
  uint32_t auStackY_1c[2];   /* grown: written through an alias up to +8 */
  
  
  puVar4_h = (uint16_t *)auStackY_1c;
  if (param_2 == 0) {
    uVar2 = 0xff;
    uVar3 = 2;
  }
  else {
    uVar2 = 2;
    uVar3 = 0xff;
  }
  fwupdater_draw_text_color(param_1,3,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 3),(void *)&DAT_105a809c/*ROM*/,7,uVar2);
  sVar1 = _DAT_800042d0/*SDRAM*/;
  puVar4_h[1] = 7;
  puVar4_h[3] = uVar3;
  fwupdater_draw_text_color(param_1,4,(uint)(ushort)(sVar1 + 3),(void *)&DAT_105a80a4/*ROM*/,puVar4_h[1],
               puVar4_h[3]);
  return;
}
