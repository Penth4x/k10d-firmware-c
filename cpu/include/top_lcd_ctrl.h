#ifndef K10D_TOP_LCD_CTRL_H
#define K10D_TOP_LCD_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_status_channel.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TopLcdCtrl {
    uint32_t vtable;                /* +0x00 (0x105b6d94, derives cls_1059e4e0) */
    uint32_t vtable_listener;       /* +0x04 (0x105b6ddc, derives cls_1059e458) */
    uint32_t vtable_reply;          /* +0x08 (0x105b6dfc, derives cls_1059e478) */
    union {                         /* +0x0c..+0x13 (cls_105a2a8c timer base) */
        cls_105a2a8c timer;
        struct {
            uint32_t timer_id;      /* +0x0c */
            uint32_t vtable_timer;  /* +0x10 (0x105b6e14) */
        };
    };
    int timer_ms;                   /* +0x14 */
    uint8_t timer_expired;          /* +0x18 */
    uint8_t pad_19[3];              /* +0x19..+0x1b */
    CpucomCtrlChannel *ctrl_ch;     /* +0x1c */
    CpucomStatusChannel *status_ch; /* +0x20 */
    void *listeners[4];             /* +0x24..+0x33 ([0]=0xb0001,[1]=0xb0002,[2]=timer,[3]=0xa0014) */
    uint8_t lcd_buf[8];             /* +0x34..+0x3b (8B CPUCOM cmd 0x70 payload) */
    uint32_t pkt_x_field0;          /* +0x3c */
    int pkt_x_field2;               /* +0x40 */
    int pkt_x_field1;               /* +0x44 */
    uint32_t pkt_x_field3;          /* +0x48 */
} TopLcdCtrl;

_Static_assert(sizeof(TopLcdCtrl) == 0x4c, "TopLcdCtrl size");
_Static_assert(offsetof(TopLcdCtrl, vtable_timer) == 0x10, "TopLcdCtrl.vtable_timer");
_Static_assert(offsetof(TopLcdCtrl, timer_ms) == 0x14, "TopLcdCtrl.timer_ms");
_Static_assert(offsetof(TopLcdCtrl, timer_expired) == 0x18, "TopLcdCtrl.timer_expired");
_Static_assert(offsetof(TopLcdCtrl, ctrl_ch) == 0x1c, "TopLcdCtrl.ctrl_ch");
_Static_assert(offsetof(TopLcdCtrl, status_ch) == 0x20, "TopLcdCtrl.status_ch");
_Static_assert(offsetof(TopLcdCtrl, listeners) == 0x24, "TopLcdCtrl.listeners");
_Static_assert(offsetof(TopLcdCtrl, lcd_buf) == 0x34, "TopLcdCtrl.lcd_buf");
_Static_assert(offsetof(TopLcdCtrl, pkt_x_field0) == 0x3c, "TopLcdCtrl.pkt_x_field0");
_Static_assert(offsetof(TopLcdCtrl, pkt_x_field3) == 0x48, "TopLcdCtrl.pkt_x_field3");

TopLcdCtrl *top_lcd_ctrl_new(TopLcdCtrl *self);
void top_lcd_ctrl_delete(TopLcdCtrl *self, uint param_2);
uint32_t top_lcd_ctrl_init(TopLcdCtrl *self);
uint32_t top_lcd_ctrl_is_ready(void);
uint32_t top_lcd_ctrl_shutdown(uint32_t param_1);
uint32_t top_lcd_ctrl_on_event_noop(void);
uint32_t top_lcd_ctrl_on_cpucom_event(TopLcdCtrl *self, int param_2, uint32_t param_3);
uint32_t top_lcd_ctrl_on_reply_noop(void);
uint32_t top_lcd_ctrl_set_listener(TopLcdCtrl *self, int param_2, uint32_t param_3);
void top_lcd_ctrl_start_timer(TopLcdCtrl *self);
void top_lcd_ctrl_stop_timer(TopLcdCtrl *self);
void top_lcd_ctrl_set_timer_ms(TopLcdCtrl *self, uint32_t param_2);
uint8_t top_lcd_ctrl_is_timer_expired(TopLcdCtrl *self);
void top_lcd_ctrl_set_backlight(TopLcdCtrl *self, uint8_t param_2, int param_3);
void top_lcd_ctrl_set_mode_flag(TopLcdCtrl *self, uint8_t param_2);
uint32_t top_lcd_ctrl_get_mode_flag(TopLcdCtrl *self);
void top_lcd_ctrl_set_header_fields(TopLcdCtrl *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void top_lcd_ctrl_set_icon_pair(TopLcdCtrl *self, int param_2);
void top_lcd_ctrl_set_numeric_pair(TopLcdCtrl *self, uint param_2, uint param_3);
void top_lcd_ctrl_get_numeric_pair(TopLcdCtrl *self, ushort *param_2, ushort *param_3);
void top_lcd_ctrl_flush(TopLcdCtrl *self);
uint32_t top_lcd_ctrl_get_pkt_x_field0(TopLcdCtrl *self);
uint32_t top_lcd_ctrl_get_pkt_x_flags(TopLcdCtrl *self);
uint32_t top_lcd_ctrl_get_pkt_x_field3(TopLcdCtrl *self);
void top_lcd_ctrl_on_timer(TopLcdCtrl *self);
void top_lcd_ctrl_set_bitfield(TopLcdCtrl *self, int param_2, int param_3);
int top_lcd_ctrl_get_bitfield(TopLcdCtrl *self, int param_2);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint32_t * cls_105b6d94_new(uint32_t *param_1);
void cls_105b6d94_delete(cls_105b6d94 *param_1,uint param_2);
uint32_t initialize_object_from_context(cls_105b6d94 *param_1);
uint32_t return_true_constant_104a9e7e(void);
uint32_t dispatch_event_to_object_slots(cls_105b6d94 *param_1,int param_2,uint32_t param_3);
uint32_t write_field_at_offset_104a9fbe(void *param_1,int param_2,uint32_t param_3);
void finalize_object_with_count(int param_1);
void call_helper_with_offset_pointer_104aa00e(int param_1);
uint8_t get_flag_if_count_positive(int param_1);
void call_two_helpers_with_flag(uint32_t param_1,uint8_t param_2,int param_3);
void call_helper_with_constant_three_104aa08c(uint32_t param_1,uint8_t param_2);
uint32_t call_subroutine_with_arg3(uint32_t param_1);
void write_three_values_to_target_104aa0a4(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void set_two_bit_flags(uint32_t param_1,int param_2);
void write_two_words_to_channel(uint32_t param_1,uint param_2,uint param_3);
void read_two_16bit_values(uint32_t param_1,ushort *param_2,ushort *param_3);
void forward_three_struct_fields(int param_1);
void set_flag_and_invoke_virtual_slot_104aa1f4(cls_105b6d94 *param_1);
void set_bitfield_in_table_entry(int param_1,int param_2,int param_3);
int extract_bitfield_from_table(int param_1,int param_2);

#endif /* K10D_TOP_LCD_CTRL_H */
