/* @k10d evaluate_state_gate_flags @ 0x000e69ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a complex boolean condition on DAT_0003cxxx globals and sets bits 0 and 1 of
 *   DAT_0003c038 accordingly.
 * summary:
 *   The function checks multiple bit flags in DAT_0003c000, DAT_0003c410, and other
 *   DAT_0003cxxx globals, along with return values from check_two_flag_conditions_000e6c7e
 *   and check_three_flag_conditions. If the combined condition is true, it returns 1 and
 *   conditionally sets bit 1 (if DAT_0003c000 bit 2 is set) or bit 0 (if DAT_0003c000 bit 1
 *   is clear or DAT_0003c410 bit 2 is clear) in DAT_0003c038. It also clears bit 1 of
 *   DAT_0003c038 if DAT_0003c000 bit 1 and DAT_0003c410 bit 2 are both set. The specific
 *   meaning of these flags is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t evaluate_state_gate_flags(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((((((BITS8(0x3c000).b2 == 0)) ||
        ((((((IO8(0x3c440) == '\x11' && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) &&
           (((BITS8(0x3c000).b1 == 0) || ((BITS8(0x3c410).b2 == 0))))) &&
          (((BITS8(0x3c038).b0 == 0) && ((BITS8(0x3c393).b4 == 0))))) &&
         ((((BITS8(0x3c129).b0 == 0) || ((BITS8(0x3c127).b0 == 0))) || (IO8(0x3c3b5) == '\x01'))))))
       && (((bVar1 = IO8(0x1), (bVar1 & 4) == 0 && ((BITS8(0x3c021).b1 == 0))) &&
           (((BITS8(0x3f3e1).b7 != 0) ||
            ((bVar1 = IO8(0x5), (bVar1 & 4) == 0 && (iVar2 = check_two_flag_conditions_000e6c7e(), iVar2 == 0))))))))
      && (iVar2 = check_three_flag_conditions(), iVar2 == 0)) &&
     ((((BITS8(0x3ce01).b0 == 0) && ((BITS8(0x3ce06).b0 == 0))) ||
      ((IO8(0x3c4a4) == '\x01' && ((BITS8(0x3c000).b2 == 0))))))) {
    uVar3 = 1;
    if ((BITS8(0x3c000).b2 != 0)) {
      BITS8(0x3c4d2).b0 = 0;
      IO8(0x3c038) = IO8(0x3c038) | 2;
    }
    if (((BITS8(0x3c000).b1 == 0)) || ((BITS8(0x3c410).b2 == 0))) {
      IO8(0x3c038) = IO8(0x3c038) | 1;
    }
  }
  if (((BITS8(0x3c000).b1 != 0)) && ((BITS8(0x3c410).b2 != 0))) {
    IO8(0x3c038) = IO8(0x3c038) & 0xfe;
  }
  return uVar3;
}
