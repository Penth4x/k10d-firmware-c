/* CameraModelInfo (flat 1-byte stateless ROM-header accessor class, 13 methods) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"

/* @k10d heap_alloc_one_byte_1045926e @ 0x1045926e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a single byte from the system heap, or returns the provided pointer if non-
 *   NULL.
 * summary:
 *   Checks if param_1 is zero; if so, calls heap_alloc(1) to obtain a one-byte allocation.
 *   Returns the resulting pointer in r4. This is a thin convenience wrapper around
 *   heap_alloc for the common case of allocating a single byte, used by several class
 *   constructors and other functions in the rtos_wrappers_and_heap module.
 * @end */
int camera_model_info_new(int existing_ptr)
{
  void *pv_alloc_;
  if (existing_ptr == 0) {
    pv_alloc_ = heap_alloc((void *)1);
    existing_ptr = (uintptr_t)pv_alloc_;
  }
  return existing_ptr;
}

/* @k10d heap_free_if_flagged @ 0x10459282
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void camera_model_info_delete(void *block_ptr,uint flags)
{
  /* free the block only when bit 0 of flags is set */
  if ((block_ptr != 0) && ((flags & 1) != 0)) {
    heap_free((void *)block_ptr);
  }
  return;
}

/* @k10d get_kernel_object_id @ 0x1045929a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the value stored at DAT_10000010, likely a kernel object identifier.
 * summary:
 *   The function simply loads and returns the 32-bit value at address 0x10000010. Given the
 *   source module is 'rtos_wrappers_and_heap' and the brief notes that one-call wrappers
 *   put a kernel object id in r4, this likely returns a specific RTOS object handle (such
 *   as a task, mailbox, or semaphore ID). The value is located in the ROM region,
 *   suggesting it is a static configuration or initialization constant.
 * @end */
uint32_t camera_model_info_get_model_id(uint32_t unused_arg)
{
  return DAT_10000010/*ROM*/;
}

/* @k10d return_kernel_object_id_104592a4 @ 0x104592a4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the value stored at DAT_10000014 as a kernel object identifier.
 * summary:
 *   The function loads and returns the 32-bit value at DAT_10000014. Given the module
 *   context of RTOS wrappers and the typical use of such globals for kernel object IDs
 *   (tasks, mailboxes, etc.), this likely returns a specific kernel object handle. No side
 *   effects or callees are present.
 * @end */
uint32_t camera_model_info_get_hw_rev(uint32_t param_x0)
{
  return DAT_10000014/*ROM*/;
}

/* @k10d return_global_word_104592ce @ 0x104592ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at DAT_1000001c.
 * summary:
 *   The function loads the 16-bit value from the global symbol DAT_1000001c and returns it
 *   in r4. It has no callees and performs no side effects. The role of DAT_1000001c is not
 *   determinable from the provided pseudocode or brief.
 * @end */
uint16_t camera_model_info_get_fw_major(void)
{
  /* lduh @0x1000001c: zero-extended 16-bit ROM field, returned in r4 */
  return DAT_1000001c/*ROM*/;
}

/* @k10d return_global_word_104592d8 @ 0x104592d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
uint16_t camera_model_info_get_fw_minor(uint32_t param_x0)
{
  return DAT_1000001e;
}

/* @k10d return_kernel_object_id_104592e2 @ 0x104592e2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the value stored at DAT_10000020, likely a kernel object identifier.
 * summary:
 *   The function simply loads and returns the 32-bit value at address 0x10000020. Given the
 *   source module is 'rtos_wrappers_and_heap' and the brief notes that one-call wrappers
 *   put a kernel object id in r4, this likely returns a pre-configured kernel object ID
 *   (such as a task, mailbox, or semaphore ID) for use by the caller. The specific object
 *   type cannot be determined from the pseudocode alone.
 * @end */
uint32_t camera_model_info_get_rom_field_20(uint32_t param_x0)
{
  return DAT_10000020/*ROM*/;
}

/* @k10d return_pentax_k10d_string_104592f4 @ 0x104592f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
char * camera_model_info_get_model_name(uint32_t param_x0)
{
  return s_PENTAX_K10D_10000045;
}

/* @k10d get_ram_byte_at_10000068 @ 0x10459304
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
uint8_t camera_model_info_get_subver_hi(uint32_t param_x0)
{
  return uRam10000068;
}

/* @k10d get_ram_byte_at_10000069 @ 0x1045930e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
uint8_t camera_model_info_get_subver_lo(uint32_t param_x0)
{
  return uRam10000069;
}

/* @k10d return_pentax_corp_string_ptr @ 0x10459336
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
char * camera_model_info_get_maker_corp(uint32_t unused_arg)
{
  return s_oPENTAX_Corporation_1000006f + 1;
}

/* @k10d return_pentax_string_ptr @ 0x1045933e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
char * camera_model_info_get_maker_short(uint32_t str_key)
{
  return s_PENTAX_10000083;
}

/* @k10d return_pentax_k10d_string_10459378 @ 0x10459378
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
char * camera_model_info_get_exif_model(uint32_t param_x0)
{
  return s_PENTAX_K10D_100000b0;
}
