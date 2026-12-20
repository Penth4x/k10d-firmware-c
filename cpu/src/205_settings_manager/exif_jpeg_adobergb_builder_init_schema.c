/* @k10d exif_jpeg_adobergb_builder_init_schema @ 0x1049cca8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a 45000ms field, calls six init helpers, and invokes virtual slot 2 on two
 *   embedded objects.
 * summary:
 *   Writes 45000 to offset 0x93 of the object. Calls
 *   exif_jpeg_adobergb_builder_build_ifd0 and five other functions passing the object
 *   pointer. Performs virtual calls to slot 2 on objects at offsets 0x52 and 0x6b with
 *   adjusted this pointers. Finally calls initialize_object_state_104a387c on a sub-object
 *   at offset 0x77.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_jpeg_adobergb_builder_init_schema(cls_105b5b0c *param_1)

{
  param_1->field_0x24c = 45000;
  exif_jpeg_adobergb_builder_build_ifd0((int)(param_1)/* B-3: stock r4 = param_1 */);
  exif_jpeg_adobergb_builder_build_exif_ifd((int)param_1);
  exif_jpeg_adobergb_builder_build_interop_ifd((int)param_1);
  exif_jpeg_adobergb_builder_build_ifd1((int)param_1);
  exif_jpeg_adobergb_builder_build_makernote_ifd((int)param_1);
  exif_jpeg_adobergb_builder_layout_offsets(param_1);
  (((vtbl_entry*)(param_1->field_0x148))[2].fn)
            ((int)&param_1->field_0x144 + (int)((vtbl_entry*)(param_1->field_0x148))[2].adj,0);
  (((vtbl_entry*)(param_1->field_0x1ac))[2].fn)
            ((int)&param_1->field_0x1a8 + (int)((vtbl_entry*)(param_1->field_0x1ac))[2].adj,0);
  initialize_object_state_104a387c((cls_105b6554 *)&param_1->field_0x1dc);
  return;
}
