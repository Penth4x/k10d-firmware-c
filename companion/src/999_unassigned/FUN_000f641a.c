/* @k10d FUN_000f641a @ 0x000f641a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f641a(void)

{
  ushort uVar1;
  uintptr_t sp;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_18;
    int iStack_14;
    int iStack_10;
    int iStack_c;
  } frame_;
  if ((DAT_0003c392 == '\x02') && ((DAT_0003c391 & 8) == 0)) {
    if (DAT_0003c4a5 == '\0') {
      FUN_000f667c();
    }
    else {
      FUN_000f66a6();
    }
  }
  else if ((DAT_0003c393 & 0x40) == 0) {
    if (((DAT_0003c410 & 0x80) != 0) && ((DAT_0003c410 & 1) != 0)) {
      if ((DAT_0003c4dd & 0x80) == 0) {
        DAT_0003c4bc = DAT_0003c4bc | 4;
        DAT_0003c4b0 = DAT_0003c4b0 | 0x51;
      }
      else {
        uVar1 = _DAT_0003c398;
        if (((DAT_0003c030 & 1) == 0) && (DAT_0003c3af == '\x01')) {
          uVar1 = (ushort)DAT_0003c39b;
        }
        split_value_into_digits(uVar1,&frame_.iStack_18,(DAT_0003c4d0 & 3) >> 1);
        or_bytes_into_four_globals_000f6ad6(((uint8_t *)&DAT_000faa82)[frame_.iStack_18],((uint8_t *)&DAT_000faa91)[frame_.iStack_18],
                     ((uint8_t *)&DAT_000faaa0)[frame_.iStack_18],((uint8_t *)&DAT_000faaaf)[frame_.iStack_18]);
        or_bytes_into_four_globals_000f6ad6(((uint8_t *)&DAT_000faabe)[frame_.iStack_14],((uint8_t *)&DAT_000faacd)[frame_.iStack_14],
                     ((uint8_t *)&DAT_000faadc)[frame_.iStack_14],((uint8_t *)&DAT_000faaeb)[frame_.iStack_14]);
        or_bytes_into_four_globals_000f6ad6(((uint8_t *)&DAT_000faafa)[frame_.iStack_10],((uint8_t *)&DAT_000fab09)[frame_.iStack_10],
                     ((uint8_t *)&DAT_000fab18)[frame_.iStack_10],((uint8_t *)&DAT_000fab27)[frame_.iStack_10]);
        or_bytes_into_four_globals_000f6ad6(((uint8_t *)&DAT_000fab36)[frame_.iStack_c],((uint8_t *)&DAT_000fab45)[frame_.iStack_c],((uint8_t *)&DAT_000fab54)[frame_.iStack_c],
                     ((uint8_t *)&DAT_000fab63)[frame_.iStack_c]);
      }
    }
  }
  else {
    DAT_0003c4bc = DAT_0003c4bc | 4;
    DAT_0003c4b0 = DAT_0003c4b0 | 0x51;
  }
  return;
}
