/* ---------------------------------------------------------------------------
 * ae_param_mgr.h — ExifPefTagFactory, ExifDngTagFactory & EXIF/PEF/DNG/TIFF
 * builder & imaging helper module (Target #186 Phase B, 184 functions in
 * cpu/src/imaging/ae_param_mgr.c — completes 100% of cpu/src/imaging/)
 * --------------------------------------------------------------------------- */
#ifndef K10D_AE_PARAM_MGR_H
#define K10D_AE_PARAM_MGR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_tag_factory_base.h"

/* ExifPefTagFactory (cls_105d6484, 0x10 bytes; ctor @ 0x1051749a, singleton @ 0x8005a134) */
typedef struct ExifPefTagFactory {
    ExifTagFactoryBase base;         /* +0x00..+0x03: vtable &DAT_105d6484 */
    void              *subifd_ptr;   /* +0x04: SubIFDs (tag 0x014a) */
    void              *exif_ifd_ptr; /* +0x08: ExifOffset (tag 0x8769) */
    void              *gps_ifd_ptr;  /* +0x0c: GPSInfo (tag 0x8825) */
} ExifPefTagFactory;
_Static_assert(sizeof(ExifPefTagFactory) == 0x10, "ExifPefTagFactory size");
_Static_assert(offsetof(ExifPefTagFactory, base)         == 0x00, "ExifPefTagFactory.base");
_Static_assert(offsetof(ExifPefTagFactory, subifd_ptr)   == 0x04, "ExifPefTagFactory.subifd_ptr");
_Static_assert(offsetof(ExifPefTagFactory, exif_ifd_ptr) == 0x08, "ExifPefTagFactory.exif_ifd_ptr");
_Static_assert(offsetof(ExifPefTagFactory, gps_ifd_ptr)  == 0x0c, "ExifPefTagFactory.gps_ifd_ptr");

/* ExifDngTagFactory (cls_105d6524, 0x08 bytes [was 0x10 in structs.h]; ctor @ 0x10517d8a, singleton @ 0x8005a148) */
typedef struct ExifDngTagFactory {
    ExifTagFactoryBase base;        /* +0x00..+0x03: vtable &DAT_105d6524 */
    ExifPefTagFactory *pef_factory; /* +0x04: delegate ExifPefTagFactory singleton */
} ExifDngTagFactory;
_Static_assert(sizeof(ExifDngTagFactory) == 0x08, "ExifDngTagFactory size");
_Static_assert(offsetof(ExifDngTagFactory, base)        == 0x00, "ExifDngTagFactory.base");
_Static_assert(offsetof(ExifDngTagFactory, pef_factory) == 0x04, "ExifDngTagFactory.pef_factory");

/* ExifPefTagFactory (6 methods) */
ExifPefTagFactory  *exif_pef_factory_get_instance(void);
ExifTagFactoryBase *exif_pef_factory_new(ExifPefTagFactory *self);
void                exif_pef_factory_delete(ExifPefTagFactory *self, uint32_t flags);
void                exif_pef_factory_create_tag(ExifPefTagFactory *self, uint32_t tag_id,
                                                uint32_t type_id, int count, uint32_t data);
uint32_t            exif_pef_factory_lookup_spec(ExifPefTagFactory *self, uint32_t tag_id);
uint32_t            exif_pef_factory_set_subifd(ExifPefTagFactory *self, int tag_id, void *ptr);

/* ExifDngTagFactory (9 methods) */
ExifDngTagFactory  *exif_dng_tag_factory_get_instance(void);
ExifTagFactoryBase *exif_dng_tag_factory_new(ExifDngTagFactory *self);
void                exif_dng_tag_factory_delete(ExifDngTagFactory *self, uint32_t flags);
uint32_t            exif_dng_tag_factory_init(ExifDngTagFactory *self);
void                exif_dng_tag_factory_create_tag(ExifDngTagFactory *self, uint32_t tag_id,
                                                uint32_t type_id, int count, uint32_t data);
void                exif_dng_tag_factory_lookup_spec(ExifDngTagFactory *self, int tag_id);
void                exif_dng_tag_factory_is_subifd_tag(ExifDngTagFactory *self, uint32_t tag_id);
void                exif_dng_tag_factory_reset_subifds(ExifDngTagFactory *self);
void                exif_dng_tag_factory_get_subifd(ExifDngTagFactory *self, int tag_id);

/* EXIF/PEF/TIFF builders, readers, allocators & imaging helpers (169 functions) */
uint32_t FUN_10516a20(int param_1);
uint32_t FUN_105170ec(uint32_t param_1,int param_2);
uint32_t FUN_10517110(uint32_t param_1,int param_2);
uint32_t FUN_1051713a(int param_1,int param_2);
bool FUN_10517624(uint32_t param_1,int param_2);
uint32_t FUN_10517f70(int param_1);
int FUN_10517f78(int param_1,int param_2);
uint32_t FUN_1051a950(int param_1);
uint32_t FUN_1051b046(uint32_t param_1,int param_2);
uint8_t FUN_1051b656(int param_1);
void FUN_1051b65c(int param_1,uint32_t param_2);
uint32_t FUN_1051b662(int param_1);
void accumulate_lens_data_values(int param_1,int param_2);
void alloc_and_zero_small_struct_10516a66(uint32_t *param_1);
void alloc_and_zero_twelve_bytes_10516f56(uint32_t *param_1);
void alloc_and_zero_twelve_bytes_10517dfa(uint32_t *param_1);
void alloc_one_byte_if_null_10516fc6(int param_1);
int allocate_and_bind_resource(int param_1,int param_2);
uint32_t allocate_buffer_segment(int param_1,uint param_2,uint param_3);
bool allocate_or_reallocate_heap_block(int *param_1);
void allocate_pool_block_by_index(uint32_t param_1,int param_2);
void append_word_to_dynamic_array(char *param_1,uint16_t param_2);
void build_status_bitmask_and_notify(int param_1,int *param_2,int param_3);
uint32_t call_four_initializers_1051aac0(int param_1);
uint32_t call_helper_if_check_passes_10519ffa(cls_105d6608 *param_1);
void call_helper_on_five_slots(int param_1);
void call_helper_three_times_with_indices(uint32_t param_1,int param_2);
void call_helper_twice_with_indices_1051a398(uint32_t param_1,int param_2);
void call_helper_twice_with_indices_1051a804(uint32_t param_1,int param_2);
void call_helper_with_fixed_args_1051a654(uint32_t param_1,int param_2);
void call_helper_with_fixed_args_1051a668(uint32_t param_1,int param_2);
void call_helper_with_shifted_mask(int param_1,int param_2);
void call_helper_with_two_args_1051a384(uint32_t param_1,int param_2);
void call_helper_with_two_args_1051a82c(uint32_t param_1,int param_2);
void call_single_helper_1051b986(cls_105d67fc *param_1);
void call_subroutine_on_offset_field_1051654c(int param_1, uint32_t param_x1);
void call_with_field_at_offset_0x70(cls_105d6608 *param_1);
uint8_t check_and_set_status_flags_1051aadc(int param_1);
uint8_t check_and_set_struct_flag(int param_1);
uint8_t check_and_set_struct_flags(int param_1);
uint8_t check_object_state_flags_1051ab82(int param_1);
uint32_t check_range_within_bounds(int param_1,uint param_2,int param_3);
void clear_byte_at_offset_eight(int param_1);
void clear_five_word_fields(cls_105d6608 *param_1);
void cls_105d6574_delete(cls_105d6574 *param_1,uint param_2);
cls_105b6358 * cls_105d6574_new(cls_105d6574 *param_1);
void cls_105d65d0_delete(cls_105d65d0 *param_1,uint param_2);
int cls_105d65d0_new(cls_105d65d0 *param_1);
void cls_105d6608_delete(cls_105d6608 *param_1,uint param_2);
cls_105d6608 * cls_105d6608_new(cls_105d6608 *param_1);
void cls_105d6684_delete(cls_105d6684 *param_1,uint param_2);
cls_105b56ec * cls_105d6684_new(cls_105d6684 *param_1);
void cls_105d66dc_delete(cls_105d66dc *param_1,uint param_2);
int cls_105d66dc_new(cls_105d66dc *param_1);
void cls_105d677c_delete(cls_105d677c *param_1,uint param_2);
cls_105b999c * cls_105d677c_new(cls_105d677c *param_1);
void cls_105d67cc_delete(cls_105d67cc *param_1,uint param_2);
int cls_105d67cc_new(cls_105d67cc *param_1);
void cls_105d67dc_delete(cls_105d67dc *param_1,uint param_2);
cls_105a5c3c * cls_105d67dc_new(cls_105d67dc *param_1);
void cls_105d67fc_delete(cls_105d67fc *param_1,uint param_2);
cls_105d67fc * cls_105d67fc_new(cls_105d67fc *param_1);
void cls_105d6afc_delete(cls_105d6afc *param_1,uint param_2);
uint16_t * cls_105d6afc_new(uint16_t *param_1);
void compute_cumulative_offsets_10519cb4(cls_105d65d0 *_self_p1);
void compute_four_buffer_offsets(cls_105d65d0 *_self_p1,void *param_2);
uint construct_specialized_object(uint32_t param_1,int param_2);
uint32_t convert_bytes_to_uint_array(cls_105d677c *param_1,uint *param_2,int param_3,int param_4);
uint32_t copy_bytes_from_object_offset(cls_105d677c *param_1,int param_2,int param_3,int param_4);
uint32_t copy_bytes_with_byte_swap(cls_105d677c *param_1,uint16_t *param_2,int param_3,int param_4);
uint32_t copy_string_to_heap_field(cls_105d6608 *param_1);
void copy_two_buffers_and_pack_metadata_10517fcc(int param_1);
uint32_t copy_two_words_and_init_field(cls_105d6574 *param_1,uint32_t *param_2);
uint32_t dispatch_by_two_flags(int param_1,void *param_2,int param_3,int param_4);
uint dispatch_class_constructor_by_id_10517404(uint32_t param_1,int param_2);
uint32_t dispatch_event_by_code_1051a08a(cls_105d6608 *param_1,ushort *param_2,uint *param_3,uint32_t param_4);
uint dispatch_event_to_class_ctor(uint32_t param_1,uint param_2);
uint32_t dispatch_event_to_object_10517672(uint32_t param_1,int param_2);
uint32_t dispatch_message_by_type_1051b110(int param_1,ushort *param_2);
uint dispatch_mode_transition_1051a964(cls_105d6684 *param_1,int param_2);
uint32_t dispatch_on_mode_param(cls_105d66dc *param_1,void *param_2,int param_3,int param_4,int param_5);
uint32_t dispatch_on_short_code(int param_1,short *param_2);
uint dispatch_on_two_byte_code(uint param_1,int param_2,uint16_t *param_3);
uint dispatch_param2_to_cls_constructor(uint32_t param_1,uint param_2);
void dispatch_param_update_by_type(int param_1,int param_2);
bool dispatch_three_param_via_vtable(int param_1,void *param_2,int param_3);
void dispatch_two_value_update(int param_1,int param_2);
uint32_t dispatch_virtual_call_on_param1_1051ad02(int param_1,int param_2,uint32_t param_3);
uint32_t dispatch_virtual_event_handler(int param_1,int param_2,uint32_t param_3);
void dispatch_virtual_method_on_object_1051aa68(cls_105d6684 *param_1,int param_2);
uint32_t dispatch_virtual_method_on_object_1051ae58(int param_1);
uint32_t dispatch_virtual_slot_9_10519f72(cls_105d6608 *param_1,uint32_t param_2,int param_3,int param_4);
uint32_t empty_stub_10517f30(uint32_t param_1);
uint32_t empty_stub_1051a962(uint32_t param_1);
uint32_t empty_stub_1051b900(uint32_t param_1);
void empty_stub_1051b902(void);
uint32_t empty_stub_1051b982(uint32_t param_1);
uint32_t empty_stub_1051b984(uint32_t param_1);
uint32_t empty_stub_1051ba8e(uint32_t param_1);
uint32_t empty_stub_1051ba90(uint32_t param_1);
void enable_two_channels_1051a7dc(uint32_t param_1,int param_2);
void enable_two_channels_1051a840(uint32_t param_1,int param_2);
void enable_two_channels_1051a868(uint32_t param_1,int param_2);
int fill_array_with_source_value(int param_1);
void forward_object_field_to_helper(int param_1,int param_2);
void free_heap_if_flag_set_10516a8c(int param_1,uint param_2);
void free_heap_if_flag_set_10516f7c(int param_1,uint param_2);
void free_heap_if_flag_set_10516fda(int param_1,uint param_2);
void free_heap_if_flag_set_10517e1e(int param_1,uint param_2);
uint32_t get_field_at_offset_four_10516bec(int param_1);
uint32_t get_or_create_singleton_1051b824(void);
uint32_t get_or_init_sram_block_10516f94(void);
int increment_callee_result_10519fe6(int param_1);
void init_object_and_check_fields(cls_105d65d0 *param_1,int *param_2,void *param_3);
int init_object_with_callback_1051aa12(cls_105d6684 *param_1,uint32_t param_2);
uint32_t init_object_with_pointer_and_virtual_call(cls_105d6574 *param_1,int *param_2);
bool init_object_with_three_offsets_1051afd6(cls_105d66dc *param_1);
uint32_t initialize_object_from_source_1051ac4e(int param_1,int param_2);
uint32_t initialize_object_subcomponents_10518232(cls_105d65d0 *param_1);
void initialize_struct_fields_105182a6(cls_105d65d0 *param_1);
uint32_t invoke_dual_object_slot2(int param_1,uint32_t param_2,uint32_t param_3);
void invoke_two_callbacks_on_struct(char *param_1);
bool invoke_virtual_method_on_object_10517f8c(int param_1);
void invoke_virtual_slot_5_if_flag_set(cls_105d6afc *param_1);
void iterate_and_call_with_deref_values_1051a67c(int param_1,int param_2);
void iterate_and_call_with_deref_values_1051a6ba(int param_1,int param_2);
void iterate_and_release_entry_list(int param_1);
void iterate_over_double_length_array(uint32_t param_1,int param_2);
void iterate_over_structured_entries(uint32_t param_1,int param_2);
uint32_t iterate_struct_array_for_nonzero(int param_1);
void map_mode_to_flag_and_send(uint32_t param_1,int param_2,int param_3);
void populate_event_handler_table(int param_1);
uint32_t populate_struct_from_object(cls_105d6608 *param_1);
void populate_struct_from_virtual_slots(int param_1);
void populate_struct_with_virtual_queries(int param_1);
bool process_event_queue_and_check_status(int param_1,int param_2);
void query_camera_property_table(int param_1);
uint query_status_if_magic_id(uint32_t param_1,int param_2);
uint8_t read_byte_at_offset_0x20_1051b650(cls_105d677c *param_1);
uint8_t read_first_byte_10516be8(const void *param_1);
void register_twelve_event_handlers(int param_1);
void release_heap_block_1051b878(uint32_t param_1,void *param_2);
void release_heap_block_and_null(int *param_1);
void release_object_if_allocated_1051655c(int param_1);
void remove_entry_from_array_105169e8(int param_1,int param_2);
uint32_t reset_sram_flag_at_0x8005a15c(void);
uint32_t return_0_stub_1051710c(void);
uint32_t return_0_stub_1051766e(void);
uint32_t return_1_stub_10517f2c(void);
uint32_t return_1_stub_105182a2(void);
uint32_t return_1_stub_1051a95e(void);
uint32_t return_3_stub_10517f88(void);
uint return_max_of_two_1051b2a4(uint param_1,uint param_2);
uint32_t return_one_stub_10517024(void);
uint32_t return_zero_stub_1051746e(void);
void set_byte_at_offset_0x20_1051b64a(cls_105d677c *param_1,uint8_t param_2);
bool set_flag_and_return_was_zero(int param_1);
uint32_t set_flag_on_event_0x10f0001(uint32_t param_1,int param_2);
void set_two_flags_and_call_helper(char *param_1);
void store_three_words_at_offset_0x14(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void store_two_words_at_offset(int param_1,uint32_t param_2,uint32_t param_3);
void update_object_link_and_flags(int param_1,int param_2);
void write_four_bytes_to_fixed_address(uint32_t param_1,int param_2);
void write_four_bytes_to_rodata(uint32_t param_1,int param_2);
void write_four_values_by_mode(int param_1,int param_2);
void write_six_values_to_target(int param_1,int param_2);
void write_two_values_to_object(int param_1,int param_2);
void zero_initialize_struct_fields(void *param_1);
void zero_struct_and_set_flag(int param_1);

#endif /* K10D_AE_PARAM_MGR_H */
