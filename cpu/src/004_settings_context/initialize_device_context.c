/* @k10d initialize_device_context @ 0x10365696
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 004_settings_context (unit names are model-proposed)
 * purpose:
 *   Initializes a device context structure by setting up flags, calling setup routines, and
 *   registering three handlers.
 * summary:
 *   The function takes a context pointer, calls query_state_and_flag_range to check a state
 *   (expecting 1), and if successful, proceeds to initialize fields at offsets 0x74-0x81
 *   based on flags from init_sram_block_and_store_param. It then calls
 *   check_and_send_status_message and, if successful, invokes
 *   retry_operation_five_times_1036602e three times with indices 0, 1, and 2, passing fixed
 *   SDRAM addresses (0x80015af0, 0x800158dc, 0x80018058, 0x80015d04). Finally, it calls
 *   write_second_field_via_helper_1036c486 with argument 0xfa. On failure paths, it calls
 *   get_or_create_singleton_object_1036c796 and read_array_element_bounded to handle errors
 *   or cleanup.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105576e0 * initialize_device_context(cls_105576e0 *ctx)

{
  uint8_t enable_byte;
  int status;
  uint32_t singleton_id;
  uint32_t sram_flags;
  uint array_index;
  cls_105576e0 *result;
  uint32_t sram_pair[2];
  int flag_out;

  flag_out = 5;
  status = query_state_and_flag_range(&ctx->base_10557c88, &flag_out);
  if (status == 0) {
    if (flag_out == 1) {
      init_object_with_state_three_10365dc4((void *)(uint32_t)ctx);
      return ctx;
    }
    status = dispatch_event_and_return_offset(&ctx->base_10557c88, &ctx->field_0x70, 0xffffffff);
    if (status == 1) {
      if (*(char *)(ctx->field_0x70 + 0x28) == '\0') {
        sram_flags = init_sram_block_and_store_param(ctx);
        ctx->field_0x74 = sram_flags;
        ctx->field_0x78 = 0xffffffff;
        ctx->field_0x7c = 0xffffffff;
        if ((sram_flags & 1) != 0) {
          ctx->field_0x78 = 0;
        }
        if ((ctx->field_0x74 & 2) != 0) {
          ctx->field_0x78 = 1;
        }
        if ((ctx->field_0x74 & 4) != 0) {
          ctx->field_0x7c = 2;
        }
        if ((ctx->field_0x74 & 8) != 0) {
          ctx->field_0x7c = 3;
        }
        if ((ctx->field_0x78 == 0xffffffffu) || (enable_byte = 1, ctx->field_0x7c == 0xffffffffu)) {
          enable_byte = 0;
        }
        ctx->field_0x80 = enable_byte;
        write_exposure_params_to_object((int)ctx);
        status = check_and_send_status_message(ctx);
        if (status == 1) {
          sram_pair[0] = 0x80015af0;
          sram_pair[1] = 0x800158dc;
          status = retry_operation_five_times_1036602e((int)ctx, 0,
                    (void *)0x80018058, (uint32_t)0x80015d04,
                    (uint32_t)sram_pair[0], (uint32_t)sram_pair[1]);
          if (status == 0) {
            sram_pair[0] = 0x80015af0;
            sram_pair[1] = 0x800158dc;
            status = retry_operation_five_times_1036602e((int)ctx, 1,
                      (void *)0x80018058, (uint32_t)0x80015d04,
                      (uint32_t)sram_pair[0], (uint32_t)sram_pair[1]);
            if (status == 0) {
              sram_pair[0] = 0x80015af0;
              sram_pair[1] = 0x800158dc;
              status = retry_operation_five_times_1036602e((int)ctx, 2,
                        (void *)0x80018058, (uint32_t)0x80015d04,
                        (uint32_t)sram_pair[0], (uint32_t)sram_pair[1]);
              if (status == 0) {
                invoke_virtual_slot_two_on_four_objects_1036b766();
              }
            }
          }
        }
        else if (status == 2) {
          init_object_with_three_params_10365f02((void *)ctx);
        }
        configure_subobject_with_state((int)ctx);
        init_object_with_subroutine_calls((cls_10558b34 *)ctx);
        ctx->field_0x81 = 0;
        write_second_field_via_helper_1036c486(ctx, 0xfa);
        return ctx;
      }
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 2;
    }
    else {
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 1;
    }
  }
  else {
    singleton_id = get_or_create_singleton_object_1036c796();
    array_index = 1;
  }
  result = (cls_105576e0 *)read_array_element_bounded((void *)singleton_id, array_index);
  return result;
}
