/*
 * SdhcRegs — SDHCI Host Controller Register HAL (0x1044a9a0..0x1044b5ee, 54 functions).
 * Typed consolidation of cpu/src/126_companion_spi_driver/ (Phase B).
 *
 * Every MMIO access is preceded by a write to the FR30 bus-sync barrier
 * register (DAT_00000300 = 0), preserving exact stock bus-sync counts and
 * volatile register access widths.
 */
#include "sdhc_regs.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* @k10d call_helper_with_fixed_args_1044a9a0 @ 0x1044a9a0
 * name: verified (initializes SdhcRegs embedded RtosMutex)
 * unit: hardware
 * @end */
uint32_t sdhc_regs_init_lock(SdhcRegs *self)
{
    rtos_mutex_create_auto(&self->lock, 1, 0x1f);
    return 1U;
}

/* @k10d sdhc_set_block_size @ 0x1044a9ec
 * name: verified (structural evidence: decomp: *(u16*)(regs+4) = (… & 0xf000) | (param_2 & 0xfff))
 * unit: hardware
 * @end */
void sdhc_set_block_size(SdhcRegs *self, uint16_t block_size)
{
    _DAT_00000300 = 0;
    self->mmio->block_size = (uint16_t)((self->mmio->block_size & 0xf000U) | (block_size & 0x0fffU));
}

/* @k10d FUN_1044aa44 @ 0x1044aa44
 * name: verified (writes SDHCI block_count +0x06)
 * unit: hardware
 * @end */
void sdhc_set_block_count(SdhcRegs *self, uint16_t block_count)
{
    DAT_00000300 = 0;
    self->mmio->block_count = block_count;
}

/* @k10d sdhc_write_argument @ 0x1044aa68
 * name: verified (structural evidence: decomp: *(u32*)(regs+8) = param_2)
 * unit: hardware
 * @end */
void sdhc_write_argument(SdhcRegs *self, uint32_t arg)
{
    _DAT_00000300 = 0;
    self->mmio->argument = arg;
}

/* @k10d sdhc_write_transfer_mode @ 0x1044aa88
 * name: verified (structural evidence: decomp: *(u16*)(regs+0xc) = param_2 & 0x37)
 * unit: hardware
 * @end */
void sdhc_write_transfer_mode(SdhcRegs *self, uint16_t mode)
{
    _DAT_00000300 = 0;
    self->mmio->transfer_mode = (uint16_t)(mode & 0x37U);
}

/* @k10d sdhc_write_command @ 0x1044aad2
 * name: verified (structural evidence: decomp: *(u16*)(regs+0xe) = param_2)
 * unit: hardware
 * @end */
void sdhc_write_command(SdhcRegs *self, uint16_t cmd)
{
    _DAT_00000300 = 0;
    self->mmio->command = cmd;
}

/* @k10d sdhc_command_response_bits @ 0x1044aafa
 * name: verified (structural evidence: decomp: *(u16*)(regs+0xe) & 0xf)
 * unit: hardware
 * @end */
uint16_t sdhc_command_response_bits(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (uint16_t)(self->mmio->command & 0x0fU);
}

/* @k10d read_response_word_at_offset_0x10 @ 0x1044ab10
 * name: verified (reads SDHCI response[0] +0x10)
 * unit: hardware
 * @end */
uint32_t sdhc_read_response0(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return self->mmio->response[0];
}

/* @k10d read_pointer_at_offset_0x14 @ 0x1044ab22
 * name: verified (reads SDHCI response[1] +0x14)
 * unit: hardware
 * @end */
uint32_t sdhc_read_response1(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return self->mmio->response[1];
}

/* @k10d read_response_word_at_offset @ 0x1044ab34
 * name: verified (reads SDHCI response[2] +0x18)
 * unit: hardware
 * @end */
uint32_t sdhc_read_response2(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return self->mmio->response[2];
}

/* @k10d read_sdhc_response_word4 @ 0x1044ab46
 * name: verified (reads SDHCI response[3] +0x1c)
 * unit: hardware
 * @end */
uint32_t sdhc_read_response3(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return self->mmio->response[3];
}

/* @k10d sdhc_buffer_port_addr @ 0x1044ab58
 * name: verified (structural evidence: decomp: return *(host+8)+0x20)
 * unit: hardware
 * @end */
int sdhc_buffer_port_addr(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (int)(uintptr_t)&self->mmio->buffer_data_port;
}

/* @k10d FUN_1044ab8a @ 0x1044ab8a
 * name: verified (tests SDHCI present_state DAT[3:0] level bits 20..23)
 * unit: hardware
 * @end */
bool sdhc_dat_lines_nonzero(SdhcRegs *self)
{
    DAT_00000300 = 0;
    return (self->mmio->present_state & 0x00f00000U) != 0U;
}

/* @k10d layout_ready_chk @ 0x1044ac48
 * name: verified (tests SDHCI present_state bit 17: Card State Stable)
 * unit: hardware
 * @end */
bool sdhc_is_card_state_stable(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->present_state & 0x00020000U) != 0U;
}

/* @k10d check_bit_19_of_nested_ptr @ 0x1044ac66
 * name: verified (tests SDHCI present_state bit 19 == 0: Write Protect active low)
 * unit: hardware
 * @end */
bool sdhc_is_write_protected(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->present_state & 0x00080000U) == 0U;
}

/* @k10d layout_ready_chk2 @ 0x1044ac84
 * name: verified (tests SDHCI present_state bit 16: Card Inserted)
 * unit: hardware
 * @end */
bool sdhc_is_card_inserted(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->present_state & 0x00010000U) != 0U;
}

/* @k10d check_bit1_of_nested_ptr @ 0x1044ad36
 * name: verified (tests SDHCI present_state bit 1 == 0: Command Inhibit DAT clear)
 * unit: hardware
 * @end */
bool sdhc_is_dat_ready(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->present_state & 0x00000002U) == 0U;
}

/* @k10d check_flag_bit_in_nested_struct @ 0x1044ad52
 * name: verified (tests SDHCI present_state bit 0 == 0: Command Inhibit CMD clear)
 * unit: hardware
 * @end */
bool sdhc_is_cmd_ready(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->present_state & 0x00000001U) == 0U;
}

/* @k10d FUN_1044ad6e @ 0x1044ad6e
 * name: verified (reads SDHCI present_state masked 0x01ff0f07)
 * unit: hardware
 * @end */
uint32_t sdhc_read_present_state(SdhcRegs *self)
{
    DAT_00000300 = 0;
    return self->mmio->present_state & 0x01ff0f07U;
}

/* @k10d set_object_flag_bit2_1044ad88 @ 0x1044ad88
 * name: verified (sets/clears SDHCI host_control +0x28 bit 2 High Speed under lock)
 * unit: hardware
 * @end */
void sdhc_set_high_speed(SdhcRegs *self, int enable)
{
    uint8_t val;

    rtos_mutex_lock(&self->lock);
    DAT_00000300 = 0;
    if (enable == 0) {
        val = (uint8_t)(self->mmio->host_control & 0xfbU);
    } else {
        val = (uint8_t)(self->mmio->host_control | 0x04U);
    }
    DAT_00000300 = 0;
    self->mmio->host_control = val;
    rtos_mutex_unlock(&self->lock);
}

/* @k10d sdhc_set_data_width @ 0x1044add4
 * name: verified (structural evidence: decomp: *(regs+0x28) = (… & 0xfd) | (param_2 & 2))
 * unit: hardware
 * @end */
void sdhc_set_data_width(SdhcRegs *self, uint8_t width_bits)
{
    rtos_mutex_lock(&self->lock);
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->host_control = (uint8_t)((self->mmio->host_control & 0xfdU) | (width_bits & 0x02U));
    rtos_mutex_unlock(&self->lock);
}

/* @k10d toggle_bit0_in_object_field @ 0x1044ae1c
 * name: verified (sets/clears SDHCI host_control +0x28 bit 0 LED under lock)
 * unit: hardware
 * @end */
void sdhc_set_led(SdhcRegs *self, int enable)
{
    uint8_t val;

    rtos_mutex_lock(&self->lock);
    DAT_00000300 = 0;
    if (enable == 0) {
        val = (uint8_t)(self->mmio->host_control & 0xfeU);
    } else {
        val = (uint8_t)(self->mmio->host_control | 0x01U);
    }
    DAT_00000300 = 0;
    self->mmio->host_control = val;
    rtos_mutex_unlock(&self->lock);
}

/* @k10d read_flag_bit_from_param_1044ae68 @ 0x1044ae68
 * name: verified (reads SDHCI host_control +0x28 bit 2 High Speed under lock)
 * unit: hardware
 * @end */
uint8_t sdhc_get_high_speed(SdhcRegs *self)
{
    uint8_t val;

    rtos_mutex_lock(&self->lock);
    _DAT_00000300 = 0;
    val = self->mmio->host_control;
    rtos_mutex_unlock(&self->lock);
    return (uint8_t)(val & 0x04U);
}

/* @k10d read_flag_bit_from_param_1044ae9e @ 0x1044ae9e
 * name: verified (reads SDHCI host_control +0x28 bit 1 Data Width under lock)
 * unit: hardware
 * @end */
uint8_t sdhc_get_data_width(SdhcRegs *self)
{
    uint8_t val;

    rtos_mutex_lock(&self->lock);
    _DAT_00000300 = 0;
    val = self->mmio->host_control;
    rtos_mutex_unlock(&self->lock);
    return (uint8_t)(val & 0x02U);
}

/* @k10d read_bit_from_object_field @ 0x1044aed4
 * name: verified (reads SDHCI host_control +0x28 bit 0 LED under lock)
 * unit: hardware
 * @end */
uint8_t sdhc_get_led(SdhcRegs *self)
{
    uint8_t val;

    rtos_mutex_lock(&self->lock);
    _DAT_00000300 = 0;
    val = self->mmio->host_control;
    rtos_mutex_unlock(&self->lock);
    return (uint8_t)(val & 0x01U);
}

/* @k10d set_bit_3_in_offset_0x29 @ 0x1044af0a
 * name: verified (sets SDHCI power_control +0x29 bits 1..3 Bus Voltage)
 * unit: hardware
 * @end */
void sdhc_set_bus_voltage(SdhcRegs *self, uint8_t volt_bits)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->power_control = (uint8_t)((self->mmio->power_control & 0xf1U) | (volt_bits & 0x0eU));
}

/* @k10d toggle_bit0_of_struct_field_1044af4a @ 0x1044af4a
 * name: verified (sets/clears SDHCI power_control +0x29 bit 0 Bus Power)
 * unit: hardware
 * @end */
void sdhc_set_bus_power(SdhcRegs *self, int enable)
{
    uint8_t val;

    DAT_00000300 = 0;
    if (enable == 0) {
        val = (uint8_t)(self->mmio->power_control & 0xfeU);
    } else {
        val = (uint8_t)(self->mmio->power_control | 0x01U);
    }
    DAT_00000300 = 0;
    self->mmio->power_control = val;
}

/* @k10d set_high_byte_of_struct_field @ 0x1044b13a
 * name: verified (sets SDHCI clock_control +0x2c high byte SDCLK Frequency Select)
 * unit: hardware
 * @end */
void sdhc_set_clock_divider(SdhcRegs *self, int16_t divider)
{
    volatile uint16_t *reg = &self->mmio->clock_control;

    DAT_00000300 = 0;
    DAT_00000300 = 0;
    *reg = (uint16_t)CONCAT21(divider, (char)*reg);
}

/* @k10d toggle_bit2_in_struct_field @ 0x1044b172
 * name: verified (sets/clears SDHCI clock_control +0x2c bit 2 SD Clock Enable)
 * unit: hardware
 * @end */
void sdhc_set_sd_clock_enable(SdhcRegs *self, int enable)
{
    uint16_t val;

    DAT_00000300 = 0;
    if (enable == 0) {
        val = (uint16_t)(self->mmio->clock_control & 0xfffbU);
    } else {
        val = (uint16_t)(self->mmio->clock_control | 0x0004U);
    }
    DAT_00000300 = 0;
    self->mmio->clock_control = val;
}

/* @k10d check_bit2_of_nested_struct @ 0x1044b1a0
 * name: verified (tests SDHCI clock_control +0x2c bit 2 SD Clock Enable)
 * unit: hardware
 * @end */
bool sdhc_is_sd_clock_enabled(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->clock_control & 0x0004U) != 0U;
}

/* @k10d check_flag_bit1_in_nested_struct @ 0x1044b1bc
 * name: verified (tests SDHCI clock_control +0x2c bit 1 Internal Clock Stable)
 * unit: hardware
 * @end */
bool sdhc_is_internal_clock_stable(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->clock_control & 0x0002U) != 0U;
}

/* @k10d toggle_bit0_of_struct_field_1044b1d8 @ 0x1044b1d8
 * name: verified (sets/clears SDHCI clock_control +0x2c bit 0 Internal Clock Enable)
 * unit: hardware
 * @end */
void sdhc_set_internal_clock_enable(SdhcRegs *self, int enable)
{
    uint16_t val;

    DAT_00000300 = 0;
    if (enable == 0) {
        val = (uint16_t)(self->mmio->clock_control & 0xfffeU);
    } else {
        val = (uint16_t)(self->mmio->clock_control | 0x0001U);
    }
    DAT_00000300 = 0;
    self->mmio->clock_control = val;
}

/* @k10d FUN_1044b222 @ 0x1044b222
 * name: verified (writes SDHCI timeout_control +0x2e bits 0..3)
 * unit: hardware
 * @end */
void sdhc_set_timeout_counter(SdhcRegs *self, uint8_t timeout_val)
{
    DAT_00000300 = 0;
    self->mmio->timeout_control = (uint8_t)(timeout_val & 0x0fU);
}

/* @k10d FUN_1044b24e @ 0x1044b24e
 * name: verified (sets/clears SDHCI software_reset +0x2f bit 2 Reset DAT)
 * unit: hardware
 * @end */
void sdhc_set_reset_dat(SdhcRegs *self, int assert_rst)
{
    uint8_t val;

    DAT_00000300 = 0;
    if (assert_rst == 0) {
        val = (uint8_t)(self->mmio->software_reset & 0xfbU);
    } else {
        val = (uint8_t)(self->mmio->software_reset | 0x04U);
    }
    DAT_00000300 = 0;
    self->mmio->software_reset = val;
}

/* @k10d FUN_1044b27c @ 0x1044b27c
 * name: verified (tests SDHCI software_reset +0x2f bit 2 Reset DAT)
 * unit: hardware
 * @end */
bool sdhc_is_reset_dat_active(SdhcRegs *self)
{
    DAT_00000300 = 0;
    return (self->mmio->software_reset & 0x04U) != 0U;
}

/* @k10d FUN_1044b298 @ 0x1044b298
 * name: verified (sets/clears SDHCI software_reset +0x2f bit 1 Reset CMD)
 * unit: hardware
 * @end */
void sdhc_set_reset_cmd(SdhcRegs *self, int assert_rst)
{
    uint8_t val;

    DAT_00000300 = 0;
    if (assert_rst == 0) {
        val = (uint8_t)(self->mmio->software_reset & 0xfdU);
    } else {
        val = (uint8_t)(self->mmio->software_reset | 0x02U);
    }
    self->mmio->software_reset = val;
}

/* @k10d FUN_1044b2c6 @ 0x1044b2c6
 * name: verified (tests SDHCI software_reset +0x2f bit 1 Reset CMD)
 * unit: hardware
 * @end */
bool sdhc_is_reset_cmd_active(SdhcRegs *self)
{
    DAT_00000300 = 0;
    return (self->mmio->software_reset & 0x02U) != 0U;
}

/* @k10d toggle_bit0_of_struct_field_1044b2e2 @ 0x1044b2e2
 * name: verified (sets/clears SDHCI software_reset +0x2f bit 0 Reset All)
 * unit: hardware
 * @end */
void sdhc_set_reset_all(SdhcRegs *self, int assert_rst)
{
    uint8_t val;

    DAT_00000300 = 0;
    if (assert_rst == 0) {
        val = (uint8_t)(self->mmio->software_reset & 0xfeU);
    } else {
        val = (uint8_t)(self->mmio->software_reset | 0x01U);
    }
    DAT_00000300 = 0;
    self->mmio->software_reset = val;
}

/* @k10d check_flag_in_nested_struct @ 0x1044b310
 * name: verified (tests SDHCI software_reset +0x2f bit 0 Reset All)
 * unit: hardware
 * @end */
bool sdhc_is_reset_all_active(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->software_reset & 0x01U) != 0U;
}

/* @k10d sdhc_read_int_status @ 0x1044b32c
 * name: verified (structural evidence: decomp: *(u16*)(regs+0x30) & 0x81ff)
 * unit: hardware
 * @end */
uint16_t sdhc_read_int_status(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (uint16_t)(self->mmio->normal_int_status & 0x81ffU);
}

/* @k10d sdhc_ack_int_status @ 0x1044b346
 * name: verified (structural evidence: decomp: *(u16*)(regs+0x30) = param_2 & 0x81ff)
 * unit: hardware
 * @end */
void sdhc_ack_int_status(SdhcRegs *self, uint16_t mask)
{
    _DAT_00000300 = 0;
    self->mmio->normal_int_status = (uint16_t)(mask & 0x81ffU);
}

/* @k10d sdhc_error_interrupt_pending @ 0x1044b35e
 * name: verified (structural evidence: decomp: *(u16*)(regs+0x30) & 0x8000)
 * unit: hardware
 * @end */
bool sdhc_error_interrupt_pending(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->normal_int_status & 0x8000U) != 0U;
}

/* @k10d rearui_draw_flags @ 0x1044b37c
 * name: verified (reads SDHCI error_int_status +0x32 masked 0x1ff)
 * unit: hardware
 * @end */
uint16_t sdhc_read_err_int_status(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (uint16_t)(self->mmio->error_int_status & 0x01ffU);
}

/* @k10d write_masked_value_to_struct_offset_1044b396 @ 0x1044b396
 * name: verified (acknowledges SDHCI error_int_status +0x32 masked 0x1ff)
 * unit: hardware
 * @end */
void sdhc_ack_err_int_status(SdhcRegs *self, uint16_t mask)
{
    _DAT_00000300 = 0;
    self->mmio->error_int_status = (uint16_t)(mask & 0x01ffU);
}

/* @k10d set_flag_bits_in_struct_1044b3ae @ 0x1044b3ae
 * name: verified (enables SDHCI normal_int_stat_en +0x34 bits masked 0x81ff)
 * unit: hardware
 * @end */
void sdhc_enable_int_status(SdhcRegs *self, uint16_t mask)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->normal_int_stat_en = (uint16_t)(self->mmio->normal_int_stat_en | (mask & 0x81ffU));
}

/* @k10d set_flag_in_nested_struct @ 0x1044b416
 * name: verified (enables SDHCI normal_int_sig_en +0x38 bits masked 0x81ff)
 * unit: hardware
 * @end */
void sdhc_enable_int_signal(SdhcRegs *self, uint16_t mask)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->normal_int_sig_en = (uint16_t)(self->mmio->normal_int_sig_en | (mask & 0x81ffU));
}

/* @k10d clear_flag_in_struct_field @ 0x1044b43a
 * name: verified (disables SDHCI normal_int_sig_en +0x38 bits masked 0x81ff)
 * unit: hardware
 * @end */
void sdhc_disable_int_signal(SdhcRegs *self, uint16_t mask)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->normal_int_sig_en = (uint16_t)(self->mmio->normal_int_sig_en & ((mask & 0x81ffU) ^ 0xffffU));
}

/* @k10d set_flag_bits_in_struct_1044b47e @ 0x1044b47e
 * name: verified (enables SDHCI error_int_stat_en +0x36 bits masked 0x1ff)
 * unit: hardware
 * @end */
void sdhc_enable_err_int_status(SdhcRegs *self, uint16_t mask)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->error_int_stat_en = (uint16_t)(self->mmio->error_int_stat_en | (mask & 0x01ffU));
}

/* @k10d FUN_1044b4a2 @ 0x1044b4a2
 * name: verified (disables SDHCI error_int_stat_en +0x36 bits masked 0x1ff)
 * unit: hardware
 * @end */
void sdhc_disable_err_int_status(SdhcRegs *self, uint16_t mask)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->error_int_stat_en = (uint16_t)(self->mmio->error_int_stat_en & ((mask & 0x01ffU) ^ 0xffffU));
}

/* @k10d clear_status_bit_mask @ 0x1044b50a
 * name: verified (disables SDHCI error_int_sig_en +0x3a bits masked 0x1ff)
 * unit: hardware
 * @end */
void sdhc_disable_err_int_signal(SdhcRegs *self, uint16_t mask)
{
    DAT_00000300 = 0;
    DAT_00000300 = 0;
    self->mmio->error_int_sig_en = (uint16_t)(self->mmio->error_int_sig_en & ((mask & 0x01ffU) ^ 0xffffU));
}

/* @k10d check_bit7_of_nested_pointer @ 0x1044b580
 * name: verified (tests SDHCI capabilities_lo +0x40 bit 7 Timeout Clock Unit)
 * unit: hardware
 * @end */
bool sdhc_cap_timeout_clk_mhz(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->capabilities_lo & 0x0080U) != 0U;
}

/* @k10d check_bit10_of_nested_struct @ 0x1044b5b2
 * name: verified (tests SDHCI capabilities_hi +0x42 bit 10 Voltage Support 1.8V)
 * unit: hardware
 * @end */
bool sdhc_cap_voltage_1v8(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->capabilities_hi & 0x0400U) != 0U;
}

/* @k10d check_bit9_of_nested_pointer @ 0x1044b5d0
 * name: verified (tests SDHCI capabilities_hi +0x42 bit 9 Voltage Support 3.0V)
 * unit: hardware
 * @end */
bool sdhc_cap_voltage_3v0(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->capabilities_hi & 0x0200U) != 0U;
}

/* @k10d check_bit_8_of_nested_pointer @ 0x1044b5ee
 * name: verified (tests SDHCI capabilities_hi +0x42 bit 8 Voltage Support 3.3V)
 * unit: hardware
 * @end */
bool sdhc_cap_voltage_3v3(SdhcRegs *self)
{
    _DAT_00000300 = 0;
    return (self->mmio->capabilities_hi & 0x0100U) != 0U;
}
