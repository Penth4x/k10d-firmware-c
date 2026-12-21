/* Target #94 Phase A: SdhcCmdTransfer verbatim consolidation (17 -> 1).
 * 0x10447ea4..0x104482da from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdhc_regs.h"
#include "sdhc_core_io.h"

/* @k10d write_buffer_via_virtual_io @ 0x10447ea4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_buffer_via_virtual_io(void *param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)((int)param_1 + 0x10c) + 4);
  uVar1 = (((vtbl_entry*)(iVar3))[13].fn)
                    (*(int *)((int)param_1 + 0x10c) + (int)((vtbl_entry*)(iVar3))[13].adj,param_2);
  for (; param_2 != 0; param_2 = param_2 - uVar2) {
    uVar2 = clamp_value_to_max_1044742e(param_2,uVar1);
    iVar3 = *(int *)(*(int *)((int)param_1 + 0x10c) + 4);
    (((vtbl_entry*)(iVar3))[7].fn)
              (*(int *)((int)param_1 + 0x10c) + (int)((vtbl_entry*)(iVar3))[7].adj,uVar2 & 0xffff);
  }
  return;
}

/* @k10d invoke_virtual_method_with_100 @ 0x10447efe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void invoke_virtual_method_with_100(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x10c) + 4);
  (((vtbl_entry*)(iVar1))[6].fn)(*(int *)(param_1 + 0x10c) + (int)((vtbl_entry*)(iVar1))[6].adj,100);
  return;
}

/* @k10d layout_pump @ 0x10447f1e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed invoke_virtual_slot_5)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a virtual call to slot 5 of an object found at offset 0x10c in param_1,
 *   passing constant 10.
 * summary:
 *   The function dereferences param_1 at offset 0x10c to get a pointer, then reads the
 *   vtable pointer at offset 4 of that object. It calls the function at vtable offset 0x34
 *   (slot 5) with the object pointer (adjusted by the this-adjustment at vtable offset
 *   0x30) and the integer constant 10. No specific camera subsystem or hardware register is
 *   identified from the code alone.
 * @end */

void layout_pump(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)((int)param_1 + 0x10c) + 4);
  (((vtbl_entry*)(iVar1))[6].fn)(*(int *)((int)param_1 + 0x10c) + (int)((vtbl_entry*)(iVar1))[6].adj,10);
  return;
}

/* @k10d sdhc_send_command @ 0x10447f3e
 * name: verified (structural evidence: decomp: accessors write SDHCI +0x08/+0x0C/+0x0E, wait on +0x30 bit 0; command words seen: 0x0802 CMD8, 0x371a CMD55, 0x2902 ACMD41, 0x333a ACMD51, 0x061a ACMD6, 0x0909 CMD9, 0x031a CMD3, 0x101a CMD16)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues one SD command on the SDHCI host at *(host+0x110): argument (+0x08), transfer
 *   mode (+0x0C), command register (+0x0E, index<<8 | response/flags); waits for command-
 *   complete (status bit 0), latches the response into host+0x3b4..+0x3c0, returns 1 unless
 *   the error-interrupt bit (status bit 15) is set.
 * summary:
 *   VERIFIED: decomp: accessors write SDHCI +0x08/+0x0C/+0x0E, wait on +0x30 bit 0; command
 *   words seen: 0x0802 CMD8, 0x371a CMD55, 0x2902 ACMD41, 0x333a ACMD51, 0x061a ACMD6,
 *   0x0909 CMD9, 0x031a CMD3, 0x101a CMD16
 * @end */

uint32_t sdhc_send_command(void *param_1,uint param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  ushort uVar2;
  bool bVar3;
  uint32_t uVar4;
  
  uVar4 = 0;
  iVar1 = check_sd_command_allowed(param_1,param_2);
  if (iVar1 != 0) {
    sdhc_write_argument((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),param_3);
    sdhc_write_transfer_mode((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),((uint16_t)param_4));
    sdhc_write_command((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),(short)param_2);
    iVar1 = sdhc_wait_int_status(param_1,1,1);
    if (iVar1 != 0) {
      uVar2 = sdhc_command_response_bits((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (uVar2 != 0) {
        sdhc_latch_response(param_1);
        *(uint32_t *)((int)param_1 + 0x3c8) = *(uint32_t *)((int)param_1 + 0x3b4);
      }
      bVar3 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar3) {
        rearui_draw_active_screen(param_1);
        uVar4 = 0;
      }
      else {
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}

/* @k10d check_sd_command_allowed @ 0x10447fee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a boolean indicating whether an SD command with the given flags is permitted
 *   based on host state.
 * summary:
 *   Reads a state flag from the SDHCI host object at offset 0x110 via
 *   check_flag_bit_in_nested_struct. If that flag is set, it checks the command flags in
 *   param_2: if the low 2 bits are zero or the high 2 bits (0xc0) are set, it returns 1;
 *   otherwise it queries a second state via check_bit1_of_nested_ptr and returns that
 *   result. If the initial flag is clear, it returns 0.
 * @end */

uint check_sd_command_allowed(void *param_1,uint param_2)

{
  bool bVar1;
  uint uVar2;
  
  bVar1 = sdhc_is_cmd_ready((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  uVar2 = 0;
  if (bVar1) {
    if (((param_2 & 3) == 0) || ((param_2 & 0xc0) != 0)) {
      uVar2 = 1;
    }
    else {
      bVar1 = sdhc_is_dat_ready((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      uVar2 = (uint)bVar1;
    }
  }
  return uVar2;
}

/* @k10d sdhc_send_cmd0 @ 0x10448034
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sdhc_send_cmd0(void *param_1)

{
  sdhc_send_command(param_1,0,0,0);
  return;
}

/* @k10d sdhc_send_command_209 @ 0x10448042
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SDHC command 0x209 and, on success, invokes a follow-up handler with a context
 *   pointer.
 * summary:
 *   Calls sdhc_send_command with command index 0x209 and zero arguments. If the command
 *   succeeds, it selects a context pointer based on the value at param_1+0x3c4 (calling
 *   return_r4_passthrough_1044ba22 if zero, otherwise a function at 0x10446fb6 with
 *   param_1+0x194) and passes it to copy_indirect_byte_table. Returns 1 on success, 0 on
 *   failure.
 * @end */

uint32_t sdhc_send_command_209(void *param_1)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  
  iVar1 = sdhc_send_command(param_1,0x209,0,0);
  uVar3 = 0;
  if (iVar1 != 0) {
    if (*(int *)((int)param_1 + 0x3c4) == 0) {
      pvVar2 = (void *)return_r4_passthrough_1044ba22((int)param_1 + 0x165);
    }
    else {
      pvVar2 = (void *)empty_stub_10446fb6((uint32_t)((int)param_1 + 0x194));
    }
    sdhc_copy_response_bytes(param_1,pvVar2);
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d sd_cmd12_stop_transfer @ 0x10448098
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SD command 0x31a (CMD12) to the SDHCI host to stop an ongoing data transfer.
 * summary:
 *   Calls sdhc_send_command with the host pointer, command index 0x31a, and zero
 *   arguments/modes. This corresponds to the standard SD/MMC CMD12 STOP_TRANSMISSION
 *   command, which aborts a multi-block read or write operation. The caller is part of the
 *   SD card initialization sequence.
 * @end */

uint32_t sd_cmd12_stop_transfer(void *param_1)

{
  return sdhc_send_command(param_1,0x31a,0,0);
}

/* @k10d sdhc_read_one_block @ 0x104480a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_read_one_block(int param_1,uint32_t param_2,void *param_3)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110)),0x40);
  iVar1 = sdhc_send_command((void *)param_1,0x63a,param_2,0x10);
  uVar3 = 0;
  if ((iVar1 != 0) && (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110))), !bVar2)) {
    sdhc_read_buffer((void *)param_1,param_3,0x40);
    iVar1 = sdhc_wait_data_ready((void *)param_1,100);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d sdhc_select_card @ 0x1044810e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SDHC CMD7 (select/deselect card) with the block address in param_2 and validates
 *   the response.
 * summary:
 *   Selects or deselects an SD card by calling sdhc_send_command with command index 0x700
 *   (CMD7) or 0x71b (CMD7 with response) and the block address shifted left by 16 bits. It
 *   returns 1 on success unless the card is selected (param_2 != 0) and the response word
 *   at host+0x3c8 indicates an error (bits masked by 0xfdf90008). The function is part of
 *   the SDHC/SD card driver stack.
 * @end */

uint32_t sdhc_select_card(void *param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  
  if (param_2 == 0) {
    uVar2 = 0x700;
  }
  else {
    uVar2 = 0x71b;
  }
  uVar1 = sdhc_send_command(param_1,uVar2,param_2 << 0x10,0);
  if ((param_2 != 0) && (uVar1 = 1, (*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) != 0)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d sd_cmd8_send_if_cond @ 0x10448158
 * name: verified (structural evidence: decomp: command word 0x802, arg param_2<<8|0xaa, response byte0 compared to 0xaa)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   SD CMD8 SEND_IF_COND with argument (voltage<<8 | 0xAA); succeeds when the R7 response
 *   echoes the 0xAA check pattern, returns the accepted-voltage nibble in *param_3.
 * summary:
 *   VERIFIED: decomp: command word 0x802, arg param_2<<8|0xaa, response byte0 compared to
 *   0xaa
 * @end */

uint32_t sd_cmd8_send_if_cond(void *param_1,int param_2,ushort *param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t uStack_a;
  
  iVar1 = sdhc_send_command(param_1,0x802,param_2 << 8 | 0xaa,0);
  uVar2 = 0;
  if (iVar1 != 0) {
    if ((*(uint *)((int)param_1 + 0x3b4) & 0xff) == 0xaa) {
      uStack_a = (byte)(*(uint *)((int)param_1 + 0x3b4) >> 8);
      *param_3 = uStack_a & 0xf;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d sdhc_send_command_0x909 @ 0x104481a0
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues SD command 0x909 via sdhc_send_command and, on success, invokes a follow-up
 *   handler.
 * summary:
 *   Calls sdhc_send_command(param_1, 0x909, param_2<<0x10, 0). If the command succeeds
 *   (non-zero return), it selects a handler: return_r4_passthrough_1044bb2e when
 *   *(param_1+0x3c4)==0, otherwise a function pointer at 0x104470cc applied to
 *   param_1+0x1a4, and passes the result to copy_indirect_byte_table. Returns 1 on success,
 *   0 otherwise. The specific SD command 0x909 and the role of copy_indirect_byte_table are
 *   not identified in the brief.
 * @end */

uint32_t sdhc_send_command_0x909(void *param_1,int param_2)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  
  iVar1 = sdhc_send_command(param_1,0x909,param_2 << 0x10,0);
  uVar3 = 0;
  if (iVar1 != 0) {
    if (*(int *)((int)param_1 + 0x3c4) == 0) {
      pvVar2 = (void *)return_r4_passthrough_1044bb2e((int)param_1 + 0x17d);
    }
    else {
      pvVar2 = (void *)empty_stub_104470cc((uint32_t)((int)param_1 + 0x1a4));
    }
    sdhc_copy_response_bytes(param_1,pvVar2);
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d check_sdhc_command_success @ 0x104481f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends an SDHC command and returns 1 if it completed without an error flag in the host
 *   status.
 * summary:
 *   Calls sdhc_send_command with the given host pointer and command code 0xcdb. It then
 *   inspects the host status word at offset 0x3c8, masking with 0xfdf90008, and returns 1
 *   only if the command call succeeded and none of the masked status bits are set. The
 *   function acts as a small success predicate around a single SDHC command transaction.
 * @end */

uint32_t check_sdhc_command_success(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0xcdb,0,0);
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sdhc_send_cmd_0xd1a @ 0x10448226
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues SD command 0xd1a via sdhc_send_command and returns 1 if it succeeded and a host
 *   status word is clear.
 * summary:
 *   Calls sdhc_send_command(param_1, 0xd1a, param_2<<0x10, 0). If the command returns non-
 *   zero and the 32-bit word at param_1+0x3c8 has no bits set in mask 0xfdf90008, returns
 *   1; otherwise returns 0. The meaning of the 0x3c8 status word is not established by the
 *   given code.
 * @end */

uint32_t sdhc_send_cmd_0xd1a(void *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0xd1a,param_2 << 0x10,0);
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sdhc_send_command_check_status @ 0x1044825c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends an SDHC command and returns success only if the command completes without error
 *   and specific status bits are clear.
 * summary:
 *   Calls sdhc_send_command with a fixed command code 0x101a and the provided argument.
 *   Checks the return value and inspects bits in the host structure at offset 0x3c8.
 *   Returns 1 if the command succeeded and the status mask (0xfdf90008) is zero, otherwise
 *   returns 0.
 * @end */

uint32_t sdhc_send_command_check_status(void *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0x101a,param_2,0);
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sdhc_send_command_with_flag_10448290 @ 0x10448290
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues an SD command with a flag derived from a host field and returns success if no
 *   error bit is set.
 * summary:
 *   Calls sdhc_send_command with a fixed command index 0x113a and a flag that ORs 0x10 with
 *   a bit from host+0x160. It then checks the host status word at +0x3c8 against a mask to
 *   determine if an error occurred, returning 1 on success and 0 on failure. The specific
 *   SD command type is not identifiable from the index alone without the SDHCI command
 *   table.
 * @end */

uint32_t sdhc_send_command_with_flag_10448290(void *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0x113a,param_2,*(char *)((int)param_1 + 0x160) != '\0' | 0x10);
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sdhc_send_cmd_123a @ 0x104482da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues SD command 0x123a via sdhc_send_command with a flag derived from a one-time
 *   initialized state byte.
 * summary:
 *   Selects a 16-bit value (0x36 or 0x32) based on param_3 and stores it in uRam8002efd8 if
 *   iRam8002efdc is zero. Calls sdhc_send_command with command 0x123a, passing a boolean
 *   flag computed from the stored value ORed with a byte at param_1+0x160. Returns 1 if the
 *   command succeeded and a specific bit pattern at param_1+0x3c8 is zero, otherwise 0.
 * @end */

uint32_t sdhc_send_cmd_123a(void *param_1,uint32_t param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  uint32_t uVar3;
  
  if (param_3 == 0) {
    uVar1 = 0x36;
  }
  else {
    uVar1 = 0x32;
  }
  if (iRam8002efdc == 0) {
    iRam8002efdc = 1;
    uRam8002efd8 = uVar1;
  }
  iVar2 = sdhc_send_command(param_1,0x123a,param_2,
                       (uint)(ushort)(uRam8002efd8 | *(char *)((int)param_1 + 0x160) != '\0'));
  uVar3 = 0;
  if ((iVar2 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar3 = 1;
  }
  return uVar3;
}
