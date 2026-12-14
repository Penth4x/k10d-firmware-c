/* @k10d poll_status_with_retry_000e4a6c @ 0x000e4a6c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status condition with a retry loop, updating control flags and calling helper
 *   functions until a timeout or success.
 * summary:
 *   The function checks several bit flags in DAT_0003c021, DAT_0003c07e, and DAT_0003c193
 *   to determine an execution path. It then enters a loop (up to 4 iterations) that calls
 *   dispatch_on_flag_bits_000e7846 and check_and_run_gated_sequence, while checking
 *   DAT_0003c022 and DAT_0003c330 bits and calling test_and_clear_bit to test for a
 *   condition. It updates various DAT_0000xxxx and DAT_0003c0xx flags during the process
 *   and returns 1 if the final status check indicates a specific state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t poll_status_with_retry_000e4a6c(void)

{
  volatile uint8_t standby_rd;   /* fcc drops a discarded volatile read */
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  short sVar4;
  undefined4 uVar5;
  
  sVar4 = 4;
  uVar5 = 0;
  if ((IO8(0x3c193) & 0x80) == 0) {
    if ((((IO8(0x3c021) & 0x10) == 0) && ((IO8(0x3c07e) & 0x20) != 0)) &&
       (dispatch_on_flag_bits_000e7846(), (IO8(0x3c021) & 0x80) != 0)) {
      if ((IO8(0x3f50e) & 2) == 0) {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 | 1;
      }
      else {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 & 0xfe;
      }
    }
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xfe;
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 | 0x40;
    IO8(0x401) = (IO8(0x3c034) | 0x70) ^ 0xff;
    IO8(0x501) = IO8(0x3c034);
    call_d5678_with_0x14();
    if (((IO8(0x3c021) & 0x10) == 0) && ((IO8(0x3c07e) & 0x20) != 0)) {
      if (((IO8(0x3c393) & 1) == 0) || ((IO8(0x3c067) & 0x10) == 0)) {
        IO8(0x40) = 0;
        IO8(0x41) = IO8(0x3c034);
      }
      else {
        IO8(0x41) = 0;
      }
      do {
        sVar4 = sVar4 + -1;
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 | 0x40;
        IO8(0x3c05d) = IO8(0x3c05d) | 8;
        dispatch_on_flag_bits_000e7846();
        IO8(0x481) = 0x91;
        standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
        standby_rd = IO8(0x481);
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        __asm("\tNOP");
        IO8(0x3c05d) = IO8(0x3c05d) & 0xf7;
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0xbf;
        bVar1 = IO8(0x48c);
        while ((bVar1 & 0x80) == 0) {
          check_and_run_gated_sequence();
          if (((((IO8(0x3c022) & 0x40) != 0) || ((IO8(0x3c330) & 1) != 0)) ||
              ((IO8(0x3c330) & 2) != 0)) ||
             (((IO8(0x3c330) & 4) != 0 || (iVar3 = test_and_clear_bit(), iVar3 != 0)))) {
            uVar5 = 1;
            sVar4 = 0;
            break;
          }
          bVar1 = IO8(0x48c);
        }
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
      } while (sVar4 != 0);
      IO8(0x41) = 0;
      __EI();
    }
    else {
      IO8(0x40) = 0;
      IO8(0x41) = IO8(0x3c034) | 0x10;
      do {
        sVar4 = sVar4 + -1;
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 | 0x40;
        IO8(0x481) = 0x51;
        uVar2 = IO8(0x481);
        uVar2 = IO8(0x481);
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0xbf;
        __EI();
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0xbf;
        bVar1 = IO8(0x48c);
        while ((bVar1 & 0x80) == 0) {
          check_and_run_gated_sequence();
          if ((((IO8(0x3c022) & 0x40) != 0) || ((IO8(0x3c330) & 1) != 0)) ||
             (((IO8(0x3c330) & 2) != 0 ||
              (((IO8(0x3c330) & 4) != 0 || (iVar3 = test_and_clear_bit(), iVar3 != 0)))))) {
            uVar5 = 1;
            sVar4 = 0;
            break;
          }
          bVar1 = IO8(0x48c);
        }
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
      } while (sVar4 != 0);
      IO8(0x41) = 0;
      __EI();
    }
    check_and_run_gated_sequence();
    if ((((IO8(0x3c022) & 0x40) != 0) || ((IO8(0x3c330) & 1) != 0)) ||
       (((IO8(0x3c330) & 2) != 0 ||
        (((IO8(0x3c330) & 4) != 0 || (iVar3 = test_and_clear_bit(), iVar3 != 0)))))) {
      uVar5 = 1;
    }
    IO8(0x1) = 0;
    IO8(0x401) = 0x8f;
    IO8(0x501) = 0;
    bVar1 = IO8(0x40);
    if ((bVar1 & 0x40) != 0) {
      bVar1 = IO8(0x40);
      IO8(0x40) = bVar1 & 0xbf;
      IO8(0x3c02b) = IO8(0x3c02b) | 2;
    }
    bVar1 = IO8(0x3);
    if (((((bVar1 & 4) != 0) && (bVar1 = IO8(0x3), (bVar1 & 8) != 0)) &&
        (bVar1 = IO8(0x3), (bVar1 & 0x20) != 0)) && (bVar1 = IO8(0x3), (bVar1 & 0x40) != 0))
    {
      IO8(0x3c02b) = IO8(0x3c02b) & 0xfd;
    }
  }
  return uVar5;
}
