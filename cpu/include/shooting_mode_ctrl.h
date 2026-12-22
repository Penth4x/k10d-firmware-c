#ifndef K10D_SHOOTING_MODE_CTRL_H
#define K10D_SHOOTING_MODE_CTRL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "object_base.h"
#include "irq_driver_base.h"
#include "rtos_task.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"

typedef struct ShootingSubEntry {
    uint32_t word0;   /* +0x00 */
    uint8_t  flag4;   /* +0x04 */
    uint8_t  flag5;   /* +0x05 */
    uint8_t  _pad[2]; /* +0x06..+0x07 */
} ShootingSubEntry;
_Static_assert(sizeof(ShootingSubEntry) == 8, "ShootingSubEntry size");

/* ShootingModeCtrl (cls_1059c10c, 0x15d4 bytes): core camera shooting-mode state machine */
typedef struct ShootingModeCtrl {
    uint32_t          vtable_0;           /* +0x0000: 0x1059c10c */
    uint32_t          vtable_4;           /* +0x0004: 0x1059c1cc */
    uint8_t           _base_pad_08[0x10]; /* +0x0008..+0x0017 */
    uint32_t          vtable_18;          /* +0x0018: 0x1059c1ec */
    RtosTask          task;               /* +0x001c..+0x002f: vtable 0x1059c21c at +0x002c */
    uint32_t          vtable_30;          /* +0x0030: 0x1059c234 */
    uint32_t          vtable_34;          /* +0x0034: 0x1059c254 */
    uint8_t           _base_pad_38[8];    /* +0x0038..+0x003f */
    StateListenerBase state_listener;     /* +0x0040..+0x0043: vtable 0x1059c294 */
    IrqSourceSlot     irq_slot;           /* +0x0044..+0x004b: vtable 0x1059c2ac */
    uint32_t          field_0x4c;         /* +0x004c */
    uint32_t          field_0x50;         /* +0x0050 */
    uint32_t          field_0x54;         /* +0x0054 */
    uint32_t          field_0x58;         /* +0x0058 */
    uint32_t          field_0x5c;         /* +0x005c */
    cls_105c2050      event_router;       /* +0x0060..+0x007b (0x1c B; field_0x18 at +0x78) */
    uint32_t          settings_ctx;       /* +0x007c */
    uint8_t           field_0x80;         /* +0x0080 */
    uint8_t           _pad_81[3];
    uint32_t          field_0x84;         /* +0x0084 */
    uint32_t          field_0x88;         /* +0x0088 */
    uint32_t          field_0x8c;         /* +0x008c */
    uint8_t           field_0x90;         /* +0x0090 */
    uint8_t           field_0x91;         /* +0x0091 */
    uint8_t           field_0x92;         /* +0x0092 */
    uint8_t           field_0x93;         /* +0x0093 */
    uint8_t           field_0x94;         /* +0x0094 */
    uint8_t           _pad_95[3];
    uint32_t          field_0x98;         /* +0x0098 */
    uint8_t           slot_bufs[16][0x142]; /* +0x009c..+0x14bb (16 x 0x142 = 0x1420 B) */
    cls_105d54e0      sub_14bc;           /* +0x14bc..+0x14df (0x24 B) */
    uint32_t          field_0x14e0;       /* +0x14e0 */
    uint32_t          field_0x14e4;       /* +0x14e4 */
    uint32_t          field_0x14e8;       /* +0x14e8 */
    uint32_t          field_0x14ec;       /* +0x14ec */
    uint32_t          field_0x14f0;       /* +0x14f0 */
    uint8_t           field_0x14f4;       /* +0x14f4 */
    uint8_t           _pad_14f5[3];
    uint32_t          field_0x14f8;       /* +0x14f8 */
    uint8_t           field_0x14fc;       /* +0x14fc */
    uint8_t           field_0x14fd;       /* +0x14fd */
    uint8_t           _pad_14fe[2];
    uint32_t          field_0x1500;       /* +0x1500 */
    uint32_t          field_0x1504;       /* +0x1504 */
    uint32_t          field_0x1508;       /* +0x1508 */
    uint8_t           field_0x150c;       /* +0x150c */
    uint8_t           field_0x150d;       /* +0x150d */
    uint8_t           field_0x150e;       /* +0x150e */
    uint8_t           field_0x150f;       /* +0x150f */
    uint8_t           field_0x1510;       /* +0x1510 (stock stb/ldub) */
    uint8_t           _pad_1511[3];
    uint32_t          field_0x1514;       /* +0x1514 */
    uint32_t          field_0x1518;       /* +0x1518 */
    uint8_t           field_0x151c;       /* +0x151c */
    uint8_t           field_0x151d;       /* +0x151d */
    uint8_t           field_0x151e;       /* +0x151e */
    uint8_t           field_0x151f;       /* +0x151f */
    uint8_t           field_0x1520;       /* +0x1520 */
    uint8_t           field_0x1521;       /* +0x1521 */
    uint8_t           field_0x1522;       /* +0x1522 */
    uint8_t           _pad_1523;
    uint32_t          field_0x1524;       /* +0x1524 */
    uint32_t          field_0x1528;       /* +0x1528 */
    uint32_t          field_0x152c;       /* +0x152c */
    uint32_t          field_0x1530;       /* +0x1530 */
    uint8_t           field_0x1534;       /* +0x1534 */
    uint8_t           field_0x1535;       /* +0x1535 */
    uint8_t           _pad_1536[2];
    RtosEventFlag     flag_a;             /* +0x1538..+0x153f */
    RtosEventFlag     flag_b;             /* +0x1540..+0x1547 */
    RtosEventFlag     flag_c;             /* +0x1548..+0x154f */
    RtosMutex         mutex_a;            /* +0x1550..+0x1557 */
    RtosMutex         mutex_b;            /* +0x1558..+0x155f */
    uint32_t          field_0x1560;       /* +0x1560 */
    uint32_t          field_0x1564;       /* +0x1564 */
    uint32_t          field_0x1568;       /* +0x1568 */
    uint32_t          field_0x156c;       /* +0x156c */
    uint8_t           field_0x1570;       /* +0x1570 */
    uint8_t           field_0x1571;       /* +0x1571 */
    uint16_t          field_0x1572;       /* +0x1572 */
    uint16_t          field_0x1574;       /* +0x1574 */
    uint8_t           field_0x1576;       /* +0x1576 */
    uint8_t           _pad_1577;
    uint32_t          field_0x1578;       /* +0x1578: init 1000 */
    uint32_t          field_0x157c;       /* +0x157c: init 0x2000 */
    uint16_t          field_0x1580;       /* +0x1580: init 0x200 */
    uint8_t           field_0x1582;       /* +0x1582 */
    uint8_t           _pad_1583;
    uint32_t          field_0x1584;       /* +0x1584 */
    ShootingSubEntry  sub_entries[9];     /* +0x1588..+0x15cf (9 x 8 B) */
    uint32_t          field_0x15d0;       /* +0x15d0: init 100 */
} ShootingModeCtrl;

_Static_assert(sizeof(ShootingModeCtrl) == 0x15d4, "ShootingModeCtrl size");
_Static_assert(offsetof(ShootingModeCtrl, task)           == 0x001c, "task");
_Static_assert(offsetof(ShootingModeCtrl, state_listener) == 0x0040, "state_listener");
_Static_assert(offsetof(ShootingModeCtrl, irq_slot)       == 0x0044, "irq_slot");
_Static_assert(offsetof(ShootingModeCtrl, event_router)   == 0x0060, "event_router");
_Static_assert(offsetof(ShootingModeCtrl, settings_ctx)   == 0x007c, "settings_ctx");
_Static_assert(offsetof(ShootingModeCtrl, slot_bufs)      == 0x009c, "slot_bufs");
_Static_assert(offsetof(ShootingModeCtrl, sub_14bc)       == 0x14bc, "sub_14bc");
_Static_assert(offsetof(ShootingModeCtrl, field_0x14f4)   == 0x14f4, "field_0x14f4");
_Static_assert(offsetof(ShootingModeCtrl, field_0x1510)   == 0x1510, "field_0x1510");
_Static_assert(offsetof(ShootingModeCtrl, flag_a)         == 0x1538, "flag_a");
_Static_assert(offsetof(ShootingModeCtrl, mutex_a)        == 0x1550, "mutex_a");
_Static_assert(offsetof(ShootingModeCtrl, field_0x1578)   == 0x1578, "field_0x1578");
_Static_assert(offsetof(ShootingModeCtrl, sub_entries)    == 0x1588, "sub_entries");
_Static_assert(offsetof(ShootingModeCtrl, field_0x15d0)   == 0x15d0, "field_0x15d0");

ShootingModeCtrl *smc_new(ShootingModeCtrl *self); /* 0x10412a46 */
void smc_delete(ShootingModeCtrl *self, uint32_t flags); /* 0x10412d92 */
uint32_t smc_init(ShootingModeCtrl *param_1); /* 0x10412fc0 */
uint32_t smc_bind_events(ShootingModeCtrl *param_1); /* 0x10413058 */
uint32_t smc_empty_stub_104130a4(uint32_t param_1); /* 0x104130a4 */
uint32_t smc_return_0_stub_104130a6(void); /* 0x104130a6 */
uint32_t smc_dispatch_event(ShootingModeCtrl *param_1,int param_2,uint32_t param_3); /* 0x104130aa */
uint32_t smc_return_1_stub_10413562(void); /* 0x10413562 */
uint32_t smc_mode_nav_request(ShootingModeCtrl *param_1,int param_2,int param_3); /* 0x10413566 */
uint32_t smc_return_1_stub_104136cc(void); /* 0x104136cc */
uint32_t smc_poll_input(ShootingModeCtrl *param_1,int *param_2); /* 0x104136d0 */
uint8_t smc_check_status(ShootingModeCtrl *param_1); /* 0x10413968 */
uint32_t smc_empty_noop_function_104139c4(uint32_t param_1); /* 0x104139c4 */
void smc_trigger_flag_one(ShootingModeCtrl *param_1); /* 0x104139c6 */
uint32_t smc_empty_stub_104139d0(uint32_t param_1); /* 0x104139d0 */
void smc_run_event_loop(ShootingModeCtrl *param_1); /* 0x104139d2 */
void smc_set_flag_and_init(ShootingModeCtrl *param_1); /* 0x10414132 */
void smc_init_system_if_flagged(uint32_t param_1,int param_2); /* 0x10414152 */
void smc_init_object_state_once(int param_1); /* 0x10414196 */
void smc_populate_sequential_config_tables(int param_1); /* 0x104142da */
void smc_store_word_at_offset_0x1500(int param_1,uint32_t param_2); /* 0x104165b6 */
void smc_clear_linked_object_and_flags(int param_1); /* 0x104165be */
uint32_t smc_configure_exposure_state(int param_1); /* 0x1041668e */
void smc_set_flag_and_call_helper_10416bd2(int param_1); /* 0x10416bd2 */
uint32_t smc_empty_stub_10416bf8(uint32_t param_x0); /* 0x10416bf8 */
uint32_t smc_empty_stub_10416bfa(uint32_t param_x0); /* 0x10416bfa */
void smc_FUN_10416bfc(int param_1); /* 0x10416bfc */
void smc_invoke_virtual_and_check_flag(int param_1); /* 0x10416c1e */
uint32_t smc_check_and_handle_mode_transition(int param_1); /* 0x10416c66 */
uint32_t smc_poll_until_flag_clear_10416cbc(int param_1); /* 0x10416cbc */
uint32_t smc_empty_stub_10416d0c(uint32_t param_1); /* 0x10416d0c */
uint32_t smc_empty_stub_10416d0e(uint32_t param_1); /* 0x10416d0e */
uint32_t smc_check_and_trigger_pending_action(int param_1); /* 0x10416d10 */
void smc_set_object_flag_and_notify(int param_1,int param_2); /* 0x10416d46 */
void smc_finalize_and_clear_object_state(int param_1); /* 0x10416da0 */
uint32_t smc_set_state_flag_and_notify(int param_1, int param_2); /* 0x10416eb2 */
void smc_store_word_at_offset_0x1504(int param_1,uint32_t param_2); /* 0x10416f2c */
void smc_process_mode_event_flags_10416f34(int param_1); /* 0x10416f34 */
uint32_t smc_empty_stub_104173f8(uint32_t param_1); /* 0x104173f8 */
uint32_t smc_check_mode_state_and_dispatch(int param_1); /* 0x104173fa */
uint32_t smc_empty_stub_1041745c(uint32_t param_1); /* 0x1041745c */
void smc_process_mode_event_flags_1041745e(int param_1); /* 0x1041745e */
uint32_t smc_check_and_init_object_state(int param_1); /* 0x1041775c */
uint32_t smc_check_and_log_exposure_params(int param_1); /* 0x104177be */
uint32_t smc_check_and_dispatch_state_flags(int param_1); /* 0x104178bc */
uint32_t smc_allocate_and_init_subobject_1041792e(int param_1); /* 0x1041792e */
int smc_allocate_mempool_blocks(int param_1); /* 0x10417a62 */
uint32_t smc_check_and_init_mode_state(int param_1); /* 0x10417c36 */
void smc_check_and_set_flag_if_zero_10417ce6(int param_1); /* 0x10417ce6 */
void smc_compute_image_size_divisor(int param_1,uint8_t param_2); /* 0x10417d08 */
void smc_send_exposure_timer_command(int param_1); /* 0x10418028 */
void smc_set_status_flags_by_condition(int param_1); /* 0x104180e2 */
uint32_t smc_allocate_pool_block_for_object_1041812a(int param_1,int param_2); /* 0x1041812a */
uint32_t smc_allocate_pool_block_for_object_1041819e(int param_1,int param_2); /* 0x1041819e */
uint32_t smc_allocate_and_init_buffer_1041820a(int param_1,int param_2); /* 0x1041820a */
bool smc_init_mode_state_and_check(int param_1); /* 0x10418276 */
void smc_clear_flag_and_dispatch_event(int param_1); /* 0x104182a4 */
uint32_t smc_empty_stub_10418340(uint32_t param_x0); /* 0x10418340 */
void smc_check_and_trigger_event(int param_1); /* 0x10418342 */
uint32_t smc_toggle_state_flag_0x20000000(int param_1); /* 0x104183aa */
void smc_set_flag_and_toggle_state(int param_1,int param_2); /* 0x10418444 */
uint32_t smc_set_mode_state_flag(int param_1,int param_2,int param_3); /* 0x1041846c */
uint32_t smc_check_state_flag_at_offset(int param_1); /* 0x1041852c */
uint32_t smc_classify_mode_from_flags(int param_1); /* 0x1041854a */
uint32_t smc_call_single_helper_104185ec(void); /* 0x104185ec */
void smc_check_mode_transition_preconditions(int param_1,uint32_t param_2); /* 0x104185fe */
void smc_increment_counter_and_reset_flag(int param_1); /* 0x10418720 */
void smc_release_mode_event_resources(int param_1,uint32_t *param_2); /* 0x10418764 */
void smc_initialize_settings_context(int param_1); /* 0x104188aa */
void smc_init_event_queue_and_send_msg(int param_1); /* 0x1041892a */
bool smc_check_flag_and_log_if_clear(int param_1); /* 0x10418984 */
void smc_reset_state_and_copy_buffer(int param_1); /* 0x104189a4 */
void smc_wait_for_event_and_update_setting(int param_1); /* 0x10418a24 */
uint32_t smc_check_flag_and_call_helper_10418b5a(int param_1); /* 0x10418b5a */
uint32_t smc_check_state_and_dispatch_10418b7a(int param_1,int param_2); /* 0x10418b7a */
void smc_process_mode_event_flags_10418c04(int param_1); /* 0x10418c04 */
uint32_t smc_init_object_buffers_and_dispatch(int param_1, uint32_t param_x1); /* 0x10418c94 */
void smc_init_object_and_wait_for_idle(int param_1); /* 0x10418f52 */
void smc_release_object_resources_10419108(int param_1); /* 0x10419108 */
void smc_copy_flagged_data_blocks(int param_1); /* 0x104192c6 */
void smc_allocate_and_configure_buffer_1041941c(int param_1); /* 0x1041941c */
void smc_dispatch_mode_event_flags(int param_1); /* 0x104194dc */
void smc_check_two_flags_and_write_values(int param_1); /* 0x104195a0 */
char smc_process_sensor_readout_data(int param_1,uint32_t param_2,int param_3,uint16_t param_4); /* 0x1041962c */
uint32_t smc_wait_sensor_and_trigger(int param_1,int param_2); /* 0x104199e0 */
void smc_invoke_virtual_method_on_object_10419afe(int param_1,void *param_2); /* 0x10419afe */
bool smc_check_virtual_slot_15_result(int param_1); /* 0x10419b22 */
void smc_invoke_virtual_method_on_object_10419b48(int param_1,uint16_t param_2); /* 0x10419b48 */
uint32_t smc_invoke_virtual_slot_10_10419b66(int param_1); /* 0x10419b66 */
void smc_run_test_mode_sequence(int param_1); /* 0x10419b82 */
int smc_store_and_call_helper(int param_1,uint32_t param_2,int param_3,uint16_t param_4); /* 0x10419e46 */
void smc_invoke_virtual_if_flag_clear(int param_1); /* 0x10419e74 */
uint32_t smc_release_mode_entries(int param_1,int param_2,int param_3); /* 0x10419ea6 */
uint32_t smc_read_field_by_index(int param_1,int param_2); /* 0x1041a612 */
uint32_t smc_check_three_status_flags(int param_1); /* 0x1041a638 */
void smc_copy_six_fields_from_struct(int param_1,uint32_t *param_2); /* 0x1041a6d2 */
void smc_alloc_and_zero_small_struct_1041a71a(uint32_t *param_1); /* 0x1041a71a */
void smc_free_heap_if_flag_set_1041a740(int param_1,uint32_t param_2); /* 0x1041a740 */
void smc_alloc_and_zero_12_bytes(uint32_t *param_1); /* 0x1041a758 */
void smc_free_heap_if_flag_set_1041a77e(int param_1,uint32_t param_2); /* 0x1041a77e */
void smc_cls_1059c2d4_delete(cls_1059e2e0 *param_1,uint32_t param_2); /* 0x1041a796 */
void smc_free_object_if_flag_set_1041a7d8(int param_1,uint32_t param_2); /* 0x1041a7d8 */
void smc_store_vtable_and_free_if_flagged_1041a7fa(uint32_t *param_1,uint32_t param_2); /* 0x1041a7fa */
uint32_t smc_return_0_stub_1041a81a(void); /* 0x1041a81a */
uint32_t smc_return_0_stub_1041a81e(void); /* 0x1041a81e */
uint32_t smc_return_0_stub_1041a822(void); /* 0x1041a822 */
uint32_t smc_return_0_stub_1041a826(void); /* 0x1041a826 */
uint32_t smc_return_0_stub_1041a82a(void); /* 0x1041a82a */
uint32_t smc_return_1_stub_1041a82e(void); /* 0x1041a82e */
uint32_t smc_return_1_stub_1041a832(void); /* 0x1041a832 */
uint32_t smc_return_1_stub_1041a836(void); /* 0x1041a836 */
uint32_t smc_return_1_stub_1041a83a(void); /* 0x1041a83a */
uint32_t smc_return_2_stub_1041a83e(void); /* 0x1041a83e */
uint32_t smc_return_0_stub_1041a842(void); /* 0x1041a842 */
uint32_t smc_return_0_stub_1041a846(void); /* 0x1041a846 */
uint32_t smc_return_0_stub_1041a84a(void); /* 0x1041a84a */
uint32_t smc_return_0_stub_1041a84e(void); /* 0x1041a84e */
uint32_t smc_return_0_stub_1041a852(void); /* 0x1041a852 */
uint32_t smc_return_0_stub_1041a856(void); /* 0x1041a856 */
uint32_t smc_return_0_stub_1041a85a(void); /* 0x1041a85a */
uint32_t smc_return_0_stub_1041a85e(void); /* 0x1041a85e */
uint32_t smc_return_0_stub_1041a862(void); /* 0x1041a862 */
uint32_t smc_return_0_stub_1041a866(void); /* 0x1041a866 */
uint32_t smc_return_1_stub_1041a86a(void); /* 0x1041a86a */
uint32_t smc_return_0_stub_1041a86e(void); /* 0x1041a86e */
uint32_t smc_return_0_stub_1041a872(void); /* 0x1041a872 */
uint32_t smc_return_0_stub_1041a876(void); /* 0x1041a876 */
uint32_t smc_return_0_stub_1041a87a(void); /* 0x1041a87a */
uint32_t smc_return_0_stub_1041a87e(void); /* 0x1041a87e */
uint32_t smc_return_0_stub_1041a882(void); /* 0x1041a882 */
uint32_t smc_return_0_stub_1041a886(void); /* 0x1041a886 */
uint32_t smc_return_0_stub_1041a88a(void); /* 0x1041a88a */
uint32_t smc_return_0_stub_1041a88e(void); /* 0x1041a88e */
uint32_t smc_return_0_stub_1041a892(void); /* 0x1041a892 */
uint32_t smc_return_0_stub_1041a896(void); /* 0x1041a896 */
uint32_t smc_return_0_stub_1041a89a(void); /* 0x1041a89a */
uint32_t smc_return_0_stub_1041a89e(void); /* 0x1041a89e */
uint32_t smc_return_0_stub_1041a8a2(void); /* 0x1041a8a2 */
uint32_t smc_return_0_stub_1041a8a6(void); /* 0x1041a8a6 */
uint32_t smc_return_0_stub_1041a8aa(void); /* 0x1041a8aa */
uint32_t smc_return_0_stub_1041a8ae(void); /* 0x1041a8ae */
uint32_t smc_return_1_stub_1041a8b2(void); /* 0x1041a8b2 */
uint32_t smc_return_0_stub_1041a8b6(void); /* 0x1041a8b6 */
uint32_t smc_return_1_stub_1041a8ba(void); /* 0x1041a8ba */
uint32_t smc_return_0_stub_1041a8be(void); /* 0x1041a8be */
uint32_t smc_return_0_stub_1041a8c2(void); /* 0x1041a8c2 */
uint32_t smc_return_1_stub_1041a8c6(void); /* 0x1041a8c6 */
uint32_t smc_return_0_stub_1041a8ca(void); /* 0x1041a8ca */
uint32_t smc_return_0_stub_1041a8ce(void); /* 0x1041a8ce */
uint32_t smc_return_0_stub_1041a8d2(void); /* 0x1041a8d2 */
uint32_t smc_return_0_stub_1041a8d6(void); /* 0x1041a8d6 */
uint32_t smc_return_0_stub_1041a8da(void); /* 0x1041a8da */
uint32_t smc_return_0_stub_1041a8de(void); /* 0x1041a8de */
uint32_t smc_return_0_stub_1041a8e2(void); /* 0x1041a8e2 */
uint32_t smc_return_0_stub_1041a8e6(void); /* 0x1041a8e6 */
uint32_t smc_return_0_stub_1041a8ea(void); /* 0x1041a8ea */
uint32_t smc_return_0_stub_1041a8ee(void); /* 0x1041a8ee */
uint32_t smc_return_0_stub_1041a8f2(void); /* 0x1041a8f2 */
uint32_t smc_return_0_stub_1041a8f6(void); /* 0x1041a8f6 */
uint32_t smc_return_0_stub_1041a8fa(void); /* 0x1041a8fa */
uint32_t smc_return_0_stub_1041a8fe(void); /* 0x1041a8fe */
uint32_t smc_return_0_stub_1041a902(void); /* 0x1041a902 */
uint32_t smc_return_0_stub_1041a906(void); /* 0x1041a906 */
uint32_t smc_return_0_stub_1041a90a(void); /* 0x1041a90a */
uint32_t smc_return_0_stub_1041a90e(void); /* 0x1041a90e */
uint32_t smc_return_0_stub_1041a912(void); /* 0x1041a912 */
uint32_t smc_return_0_stub_1041a916(void); /* 0x1041a916 */
uint32_t smc_return_0_stub_1041a91a(void); /* 0x1041a91a */
uint32_t smc_return_0_stub_1041a91e(void); /* 0x1041a91e */
uint32_t smc_return_0_stub_1041a922(void); /* 0x1041a922 */
uint32_t smc_return_0_stub_1041a926(void); /* 0x1041a926 */
uint32_t smc_return_0_stub_1041a92a(void); /* 0x1041a92a */
uint32_t smc_return_0_stub_1041a92e(void); /* 0x1041a92e */
uint32_t smc_return_1_stub_1041a932(void); /* 0x1041a932 */
uint32_t smc_return_0_stub_1041a936(void); /* 0x1041a936 */
uint32_t smc_return_0_stub_1041a93a(void); /* 0x1041a93a */
uint32_t smc_return_0_stub_1041a93e(void); /* 0x1041a93e */
uint32_t smc_return_0_stub_1041a942(void); /* 0x1041a942 */
uint32_t smc_return_0_stub_1041a946(void); /* 0x1041a946 */
uint32_t smc_return_0_stub_1041a94a(void); /* 0x1041a94a */
uint32_t smc_return_1_stub_1041a94e(void); /* 0x1041a94e */
uint32_t smc_return_0_stub_1041a952(void); /* 0x1041a952 */
uint32_t smc_return_0_stub_1041a956(void); /* 0x1041a956 */
void smc_alloc_and_zero_struct_1041a95a(uint32_t *param_1); /* 0x1041a95a */
void smc_free_heap_block_if_flagged_1041a992(void *param_1,uint32_t param_2); /* 0x1041a992 */
void smc_cls_1059c7b8_delete(cls_1059e2e0 *param_1,uint32_t param_2); /* 0x1041a9aa */
void smc_free_object_if_flag_set_1041a9ec(int param_1,uint32_t param_2); /* 0x1041a9ec */
void smc_store_vtable_and_free_if_flagged_1041aa0e(uint32_t *param_1,uint32_t param_2); /* 0x1041aa0e */
uint32_t smc_return_0_stub_1041aa2e(void); /* 0x1041aa2e */
uint32_t smc_return_0_stub_1041aa32(void); /* 0x1041aa32 */
uint32_t smc_return_0_stub_1041aa36(void); /* 0x1041aa36 */
uint32_t smc_return_0_stub_1041aa3a(void); /* 0x1041aa3a */
uint32_t smc_return_0_stub_1041aa3e(void); /* 0x1041aa3e */
uint32_t smc_return_1_stub_1041aa42(void); /* 0x1041aa42 */
uint32_t smc_return_1_stub_1041aa46(void); /* 0x1041aa46 */
uint32_t smc_return_1_stub_1041aa4a(void); /* 0x1041aa4a */
uint32_t smc_return_1_stub_1041aa4e(void); /* 0x1041aa4e */
uint32_t smc_return_2_stub_1041aa52(void); /* 0x1041aa52 */
uint32_t smc_return_0_stub_1041aa56(void); /* 0x1041aa56 */
uint32_t smc_return_0_stub_1041aa5a(void); /* 0x1041aa5a */
uint32_t smc_return_0_stub_1041aa5e(void); /* 0x1041aa5e */
uint32_t smc_return_0_stub_1041aa62(void); /* 0x1041aa62 */
uint32_t smc_return_0_stub_1041aa66(void); /* 0x1041aa66 */
uint32_t smc_return_0_stub_1041aa6a(void); /* 0x1041aa6a */
uint32_t smc_return_0_stub_1041aa6e(void); /* 0x1041aa6e */
uint32_t smc_return_0_stub_1041aa72(void); /* 0x1041aa72 */
uint32_t smc_return_0_stub_1041aa76(void); /* 0x1041aa76 */
uint32_t smc_return_0_stub_1041aa7a(void); /* 0x1041aa7a */
uint32_t smc_return_1_stub_1041aa7e(void); /* 0x1041aa7e */
uint32_t smc_return_0_stub_1041aa82(void); /* 0x1041aa82 */
uint32_t smc_return_0_stub_1041aa86(void); /* 0x1041aa86 */
uint32_t smc_return_0_stub_1041aa8a(void); /* 0x1041aa8a */
uint32_t smc_return_0_stub_1041aa8e(void); /* 0x1041aa8e */
uint32_t smc_return_0_stub_1041aa92(void); /* 0x1041aa92 */
uint32_t smc_return_0_stub_1041aa96(void); /* 0x1041aa96 */
uint32_t smc_return_0_stub_1041aa9a(void); /* 0x1041aa9a */
uint32_t smc_return_0_stub_1041aa9e(void); /* 0x1041aa9e */
uint32_t smc_return_0_stub_1041aaa2(void); /* 0x1041aaa2 */
uint32_t smc_return_0_stub_1041aaa6(void); /* 0x1041aaa6 */
uint32_t smc_return_0_stub_1041aaaa(void); /* 0x1041aaaa */
uint32_t smc_return_0_stub_1041aaae(void); /* 0x1041aaae */
uint32_t smc_return_0_stub_1041aab2(void); /* 0x1041aab2 */
uint32_t smc_return_0_stub_1041aab6(void); /* 0x1041aab6 */
uint32_t smc_return_0_stub_1041aaba(void); /* 0x1041aaba */
uint32_t smc_return_0_stub_1041aabe(void); /* 0x1041aabe */
uint32_t smc_return_0_stub_1041aac2(void); /* 0x1041aac2 */
uint32_t smc_return_1_stub_1041aac6(void); /* 0x1041aac6 */
uint32_t smc_return_0_stub_1041aaca(void); /* 0x1041aaca */
uint32_t smc_return_1_stub_1041aace(void); /* 0x1041aace */
uint32_t smc_return_0_stub_1041aad2(void); /* 0x1041aad2 */
uint32_t smc_return_0_stub_1041aad6(void); /* 0x1041aad6 */
uint32_t smc_return_1_stub_1041aada(void); /* 0x1041aada */
uint32_t smc_return_0_stub_1041aade(void); /* 0x1041aade */
uint32_t smc_return_0_stub_1041aae2(void); /* 0x1041aae2 */
uint32_t smc_return_0_stub_1041aae6(void); /* 0x1041aae6 */
uint32_t smc_return_0_stub_1041aaea(void); /* 0x1041aaea */
uint32_t smc_return_0_stub_1041aaee(void); /* 0x1041aaee */
uint32_t smc_return_0_stub_1041aaf2(void); /* 0x1041aaf2 */
uint32_t smc_return_0_stub_1041aaf6(void); /* 0x1041aaf6 */
uint32_t smc_return_0_stub_1041aafa(void); /* 0x1041aafa */
uint32_t smc_return_0_stub_1041aafe(void); /* 0x1041aafe */
uint32_t smc_return_0_stub_1041ab02(void); /* 0x1041ab02 */
uint32_t smc_return_0_stub_1041ab06(void); /* 0x1041ab06 */
uint32_t smc_return_0_stub_1041ab0a(void); /* 0x1041ab0a */
uint32_t smc_return_0_stub_1041ab0e(void); /* 0x1041ab0e */
uint32_t smc_return_0_stub_1041ab12(void); /* 0x1041ab12 */
uint32_t smc_return_0_stub_1041ab16(void); /* 0x1041ab16 */
uint32_t smc_return_0_stub_1041ab1a(void); /* 0x1041ab1a */
uint32_t smc_return_0_stub_1041ab1e(void); /* 0x1041ab1e */
uint32_t smc_return_0_stub_1041ab22(void); /* 0x1041ab22 */
uint32_t smc_return_0_stub_1041ab26(void); /* 0x1041ab26 */
uint32_t smc_return_0_stub_1041ab2a(void); /* 0x1041ab2a */
uint32_t smc_return_0_stub_1041ab2e(void); /* 0x1041ab2e */
uint32_t smc_return_0_stub_1041ab32(void); /* 0x1041ab32 */
uint32_t smc_return_0_stub_1041ab36(void); /* 0x1041ab36 */
uint32_t smc_return_0_stub_1041ab3a(void); /* 0x1041ab3a */
uint32_t smc_return_0_stub_1041ab3e(void); /* 0x1041ab3e */
uint32_t smc_return_0_stub_1041ab42(void); /* 0x1041ab42 */
uint32_t smc_return_1_stub_1041ab46(void); /* 0x1041ab46 */
uint32_t smc_return_0_stub_1041ab4a(void); /* 0x1041ab4a */
uint32_t smc_return_0_stub_1041ab4e(void); /* 0x1041ab4e */
uint32_t smc_return_0_stub_1041ab52(void); /* 0x1041ab52 */
uint32_t smc_return_0_stub_1041ab56(void); /* 0x1041ab56 */
uint32_t smc_return_0_stub_1041ab5a(void); /* 0x1041ab5a */
uint32_t smc_return_0_stub_1041ab5e(void); /* 0x1041ab5e */
uint32_t smc_return_1_stub_1041ab62(void); /* 0x1041ab62 */
uint32_t smc_return_0_stub_1041ab66(void); /* 0x1041ab66 */
uint32_t smc_return_0_stub_1041ab6a(void); /* 0x1041ab6a */
int find_index_in_struct_array(int param_1,int param_2);

#endif /* K10D_SHOOTING_MODE_CTRL_H */
