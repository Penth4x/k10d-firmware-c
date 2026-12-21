#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdhc_cmd_transfer.h"
#include "sdhc_regs.h"
#include "sdhc_core_io.h"

/* @k10d sdhc_latch_response @ 0x104488ce
 * name: verified (structural evidence: decomp: four accessors, stored at 0x3b4/0x3b8/0x3bc/0x3c0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies the four SDHCI response words (+0x10..+0x1c) into host+0x3b4..+0x3c0.
 * summary:
 *   VERIFIED: decomp: four accessors, stored at 0x3b4/0x3b8/0x3bc/0x3c0
 * @end */
void sdhc_latch_response(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = sdhc_read_response0((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  *(uint32_t *)((int)param_1 + 0x3b4) = uVar1;
  uVar1 = sdhc_read_response1((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  *(uint32_t *)((int)param_1 + 0x3b8) = uVar1;
  uVar1 = sdhc_read_response2((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  *(uint32_t *)((int)param_1 + 0x3bc) = uVar1;
  uVar1 = sdhc_read_response3((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  *(uint32_t *)((int)param_1 + 0x3c0) = uVar1;
  return;
}

/* @k10d copy_indirect_byte_table @ 0x10448926
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 10 bytes from param_1 using a fixed offset table into param_2 and null-
 *   terminates.
 * summary:
 *   Iterates twice, reading 5 bytes per iteration from param_1 + offset + 0x3b4, where
 *   offsets come from a 10-byte table at 0x105a198c. Writes the results sequentially to
 *   param_2 and sets the 11th byte to 0. No callees are invoked. The role of the offset
 *   table and the data being copied is not determinable from the pseudocode alone.
 * @end */
void sdhc_copy_response_bytes(void *param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 2;
  do {
    *(uint8_t *)(iVar1 + (int)param_2) =
         *(uint8_t *)((int)param_1 + *(byte *)(iVar1 + 0x105a198c/*ROM*/) + 0x3b4);
    *(uint8_t *)(iVar1 + 1 + (int)param_2) =
         *(uint8_t *)((int)param_1 + *(byte *)(iVar1 + 0x105a198d/*ROM*/) + 0x3b4);
    *(uint8_t *)(iVar1 + 2 + (int)param_2) =
         *(uint8_t *)((int)param_1 + *(byte *)(iVar1 + 0x105a198e/*ROM*/) + 0x3b4);
    *(uint8_t *)(iVar1 + 3 + (int)param_2) =
         *(uint8_t *)((int)param_1 + *(byte *)(iVar1 + 0x105a198f/*ROM*/) + 0x3b4);
    *(uint8_t *)((int)param_2 + iVar1 + 4) =
         *(uint8_t *)((int)param_1 + *(byte *)(iVar1 + 0x105a1990/*ROM*/) + 0x3b4);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 5;
  } while (-1 < iVar2);
  *(uint8_t *)((int)param_2 + iVar1) = 0;
  return;
}

/* @k10d reset_sdhc_controller_regs @ 0x1044898a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of reset/acknowledge values to SDHCI controller registers via a
 *   context pointer.
 * summary:
 *   The function takes a context pointer, extracts a sub-structure at offset 0x110, and
 *   calls a series of SDHCI register access functions. It first acknowledges interrupt
 *   status bits 0x81ff, then writes 0xfb to a register, and finally writes 0x1ff to four
 *   other registers, passing a masked value from offset 0x100 to one of them. The sequence
 *   of writes suggests a controller reset or initialization routine.
 * @end */
void reset_sdhc_controller_regs(void *param_1)

{
  sdhc_ack_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x81ff);
  sdhc_enable_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0xfb);
  sdhc_enable_int_signal((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),*(ushort *)((int)param_1 + 0x100) & 0x1ff);
  sdhc_ack_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x1ff);
  sdhc_enable_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x1ff);
  sdhc_disable_err_int_signal((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x1ff);
  return;
}

/* @k10d sdhc_wait_int_status @ 0x10448a08
 * name: verified (structural evidence: decomp: loop on sdhc_read_int_status & mask, then sdhc_ack_int_status(mask))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls the SDHCI interrupt status (+0x30) until a bit in mask param_2 is set (timeout
 *   param_3*70 polls, aborts if the card is removed, host+0xdc), then acknowledges those
 *   bits (write-1-to-clear).
 * summary:
 *   VERIFIED: decomp: loop on sdhc_read_int_status & mask, then sdhc_ack_int_status(mask)
 * @end */
uint32_t sdhc_wait_int_status(void *param_1,uint param_2,int param_3)

{
  ushort uVar1;
  uint uVar2;
  uint32_t uStack_c;
  
  uStack_c = 0;
  uVar2 = 0;
  if ((param_3 * 0x46 != 0) && (*(char *)((int)param_1 + 0xdc) == '\0')) {
    while (uVar1 = sdhc_read_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), (uVar1 & param_2) == 0) {
      sdhc_delay_10us(param_1);
      uVar2 = uVar2 + 1;
      if ((uint)(param_3 * 0x46) <= uVar2) {
        return 0;
      }
      if (*(char *)((int)param_1 + 0xdc) != '\0') {
        return 0;
      }
    }
    sdhc_ack_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),(ushort)param_2);
    uStack_c = 1;
  }
  return uStack_c;
}

/* @k10d wait_for_sdhc_data_ready @ 0x10448a74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t sdhc_wait_data_ready(void *param_1,int param_2)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  
  uVar3 = 0;
  if ((param_2 * 0x46 != 0) && (*(char *)((int)param_1 + 0xdc) == '\0')) {
    while( true ) {
      uVar1 = sdhc_read_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((uVar1 & 2) != 0) {
        sdhc_ack_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),2);
        return 1;
      }
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar2) break;
      sdhc_delay_10us(param_1);
      uVar3 = uVar3 + 1;
      if ((uint)(param_2 * 0x46) <= uVar3) {
        return 0;
      }
      if (*(char *)((int)param_1 + 0xdc) != '\0') {
        return 0;
      }
    }
  }
  return 0;
}
