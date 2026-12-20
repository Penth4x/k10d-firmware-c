/* @k10d exif_jpeg_srgb_builder_init_schema @ 0x1049e204
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a 45000 field, calls six init helpers, and invokes two virtual methods on embedded
 *   objects.
 * summary:
 *   Writes the constant 45000 to offset 0x93 of the object. Calls six unnamed helper
 *   functions (exif_jpeg_srgb_builder_build_ifd0 through
 *   exif_jpeg_srgb_builder_layout_offsets) passing the object pointer. Performs two virtual
 *   calls (slot 2) on objects at offsets 0x52 and 0x6b with adjusted this pointers, then
 *   calls a virtual method on an object at offset 0x77. The 45000 value could be a timer or
 *   threshold, but the specific subsystem is not determinable from the available
 *   information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_jpeg_srgb_builder_init_schema(cls_105b5b6c *param_1)

{
  param_1->field_0x24c = 45000;
  exif_jpeg_srgb_builder_build_ifd0((int)(param_1)/* B-3: stock r4 = param_1 */);
  exif_jpeg_srgb_builder_build_exif_ifd((int)param_1);
  exif_jpeg_srgb_builder_build_interop_ifd((int)param_1);
  exif_jpeg_srgb_builder_build_ifd1((int)param_1);
  exif_jpeg_srgb_builder_build_makernote_ifd((int)param_1);
  exif_jpeg_srgb_builder_layout_offsets(param_1);
  (((vtbl_entry*)(param_1->field_0x148))[2].fn)
            ((int)&param_1->field_0x144 + (int)((vtbl_entry*)(param_1->field_0x148))[2].adj,0);
  (((vtbl_entry*)(param_1->field_0x1ac))[2].fn)
            ((int)&param_1->field_0x1a8 + (int)((vtbl_entry*)(param_1->field_0x1ac))[2].adj,0);
  initialize_object_state_104a387c((cls_105b6554 *)&param_1->field_0x1dc);
  return;
}
