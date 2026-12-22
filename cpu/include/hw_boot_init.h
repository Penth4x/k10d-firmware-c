/* ---------------------------------------------------------------------------
 * hw_boot_init.h — Early board/SoC boot initialization & app_main_task1
 * (Target #133 Phase B, 0x104393f2..0x10439674 in cpu/src/hardware/hw_boot_init.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_HW_BOOT_INIT_H
#define K10D_HW_BOOT_INIT_H

#include <stdint.h>

/* Early board/SoC hardware init called from initialize_rtos_kernel.asm */
void     hw_boot_obj_105a01fc_delete(void *self, uint32_t flags);
void     init_spi_register_table_15(void);
void     init_dma_buffer_pointers(void);
void     init_dma_config_16(void);
void     init_mmio_ctrl_regs(void);
void     halt_loop_infinite(void); /* companion SPI block 0x40070000 init + ready poll */
void     init_dma_status_regs(void);
uint32_t init_ctrl_block_17(uint32_t arg);
uint32_t noop_stub(uint32_t arg);
void     app_main_task1(void);

#endif /* K10D_HW_BOOT_INIT_H */
