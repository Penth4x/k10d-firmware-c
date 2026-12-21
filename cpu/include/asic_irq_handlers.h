/* ---------------------------------------------------------------------------
 * asic_irq_handlers.h — AsicIrqHandlers (7 flat ASIC IRQ-source handler funcs)
 * Unit 262: cpu/src/262_event_dispatcher/ consolidated into cpu/src/hardware/
 *
 * All 7 take `void *irq_obj` (cast `cls_105d4190 *obj = (cls_105d4190 *)irq_obj;`
 * inside each body, accessing `obj->field_0x108` cleanly). ZERO inheritance,
 * ZERO vtables, ZERO cpu/gen refs.
 * ------------------------------------------------------------------------- */
#ifndef K10D_ASIC_IRQ_HANDLERS_H
#define K10D_ASIC_IRQ_HANDLERS_H

#include <stdint.h>

/* AsicIrqHandlers (7 functions, consolidated from 262_event_dispatcher) */
uint32_t asic_irq_handle_watch_counter(void *irq_obj);   /* watch_counter_isr @ 0x104fae06 */
uint32_t asic_irq_handle_400d(void *irq_obj);            /* check_and_acknowledge_irq_source_104fae56 @ 0x104fae56 */
uint32_t asic_irq_handle_rtc(void *irq_obj);             /* clock_rtc_handler @ 0x104faea6 */
uint32_t asic_irq_handle_400e(void *irq_obj);            /* poll_and_ack_irq_source @ 0x104faef8 */
uint32_t asic_irq_handle_4007(void *irq_obj);            /* check_and_acknowledge_irq_source_104faf48 @ 0x104faf48 */
uint32_t asic_irq_handle_4005(void *irq_obj);            /* read_and_ack_irq_status_104faf98 @ 0x104faf98 */
uint32_t asic_irq_handle_4004(void *irq_obj);            /* read_and_ack_irq_status_104fafea @ 0x104fafea */

#endif /* K10D_ASIC_IRQ_HANDLERS_H */
