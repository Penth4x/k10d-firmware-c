/* @k10d create_and_link_eighty_eight_children @ 0x10388490
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates 88 child objects under a parent handle and links each to the parent with a
 *   shared config pair.
 * summary:
 *   Initializes the parent object at param_1+0x24 via gui_factory_register_info_table. Calls
 *   gui_factory_create_component 88 times with sequential IDs (0x3100000-0x3100058) and varying
 *   size/offset parameters to create child objects. Each created object is passed to
 *   gui_container_add_child along with pointers to DAT_00000080 and DAT_00000048,
 *   likely registering them or setting common properties. Finally, calls
 *   ui_screen_set_event_ctx with the original parent and the first created child.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void create_and_link_eighty_eight_children(cls_10559760 *parent, uint32_t reserved, void *range_lo, void *range_hi)

{
  void *child_0;
  void *child_1;
  void *child_2;
  void *child_3;
  void *child_4;
  void *child_5;
  void *child_6;
  void *child_7;
  void *child_8;
  void *child_9;
  void *child_10;
  void *child_11;
  void *child_12;
  void *child_13;
  void *child_14;
  void *child_15;
  void *child_16;
  void *child_17;
  void *child_18;
  void *child_19;
  void *child_20;
  void *child_21;
  void *child_22;
  void *child_23;
  void *child_24;
  void *child_25;
  void *child_26;
  void *child_27;
  void *child_28;
  void *child_29;
  void *child_30;
  void *child_31;
  void *child_32;
  void *child_33;
  void *child_34;
  void *child_35;
  void *child_36;
  void *child_37;
  void *child_38;
  void *child_39;
  void *child_40;
  void *child_41;
  void *child_42;
  void *child_43;
  void *child_44;
  void *child_45;
  void *child_46;
  void *child_47;
  void *child_48;
  void *child_49;
  void *child_50;
  void *child_51;
  void *child_52;
  void *child_53;
  void *child_54;
  void *child_55;
  void *child_56;
  void *child_57;
  void *child_58;
  void *child_59;
  void *child_60;
  void *child_61;
  void *child_62;
  void *child_63;
  void *child_64;
  void *child_65;
  void *child_66;
  void *child_67;
  void *child_68;
  void *child_69;
  void *child_70;
  void *child_71;
  void *child_72;
  void *child_73;
  void *child_74;
  void *child_75;
  void *child_76;
  void *child_77;
  void *child_78;
  void *child_79;
  void *child_80;
  void *child_81;
  void *child_82;
  void *child_83;
  void *child_84;
  void *child_85;
  void *child_86;
  void *child_87;
  void *child_88;
  uint8_t *cfg_pair_lo;
  uint8_t *cfg_pair_hi;

  gui_factory_register_info_table((GuiComponentFactory *)parent->field_0x24, (uint *)0x1055fb58, range_lo, range_hi);

  child_0  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100000, (void *)0x0,   (void *)0x0);
  child_1  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100001, (void *)0x20,  (void *)0x10);
  child_2  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100002, (void *)0x20,  (void *)0x18);
  child_3  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100003, (void *)0x20,  (void *)0x18);
  child_4  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100004, (void *)0x20,  (void *)0x18);
  child_5  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100005, (void *)0x20,  (void *)0xd8);
  child_6  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100006, (void *)0x20,  (void *)0xd8);
  child_7  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100007, (void *)0x20,  (void *)0xd8);
  child_8  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100008, (void *)0x20,  (void *)0xd8);
  child_9  = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100009, (void *)0x20,  (void *)0xd8);
  child_10 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310000a, (void *)0x20,  (void *)0xd8);
  child_11 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310000b, (void *)0x20,  (void *)0xd8);
  child_12 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310000c, (void *)0x20,  (void *)0xd8);
  child_13 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310000d, (void *)0x20,  (void *)0xd8);
  child_14 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310000e, (void *)0x1a0, (void *)0x18);
  child_15 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310000f, (void *)0x1e8, (void *)0x18);
  child_16 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100010, (void *)0x200, (void *)0x18);
  child_17 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100011, (void *)0x1d0, (void *)0x48);
  child_18 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100012, (void *)0x218, (void *)0x48);
  child_19 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100013, (void *)0x80,  (void *)0xd8);
  child_20 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100014, (void *)0x1d0, (void *)0xd8);
  child_21 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100015, (void *)0x80,  (void *)0x108);
  child_22 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100016, (void *)0x188, (void *)0x78);
  child_23 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100017, (void *)0x188, (void *)0x78);
  child_24 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100018, (void *)0x188, (void *)0x78);
  child_25 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100019, (void *)0x128, (void *)0x18);
  child_26 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310001a, (void *)0x128, (void *)0x18);
  child_27 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310001b, (void *)0x128, (void *)0x18);
  child_28 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310001c, (void *)0x128, (void *)0x48);
  child_29 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310001d, (void *)0x128, (void *)0x78);
  child_30 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310001e, (void *)0x128, (void *)0x78);
  child_31 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310001f, (void *)0x128, (void *)0x78);
  child_32 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100020, (void *)0x128, (void *)0x78);
  child_33 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100021, (void *)0x128, (void *)0x78);
  child_34 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100022, (void *)0x128, (void *)0x78);
  child_35 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100023, (void *)0x128, (void *)0xa8);
  child_36 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100024, (void *)0x128, (void *)0xa8);
  child_37 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100025, (void *)0x170, (void *)0xa8);
  child_38 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100026, (void *)0x170, (void *)0xa8);
  child_39 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100027, (void *)0x170, (void *)0xa8);
  child_40 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100028, (void *)0x170, (void *)0xa8);
  child_41 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100029, (void *)0x128, (void *)0xd8);
  child_42 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310002a, (void *)0x158, (void *)0xd8);
  child_43 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310002b, (void *)0xe0,  (void *)0x138);
  child_44 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310002c, (void *)0xe0,  (void *)0x138);
  child_45 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310002d, (void *)0xe0,  (void *)0x138);
  child_46 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310002e, (void *)0xe0,  (void *)0x138);
  child_47 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310002f, (void *)0xe0,  (void *)0x138);
  child_48 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100030, (void *)0xe0,  (void *)0x138);
  child_49 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100031, (void *)0xe0,  (void *)0x138);
  child_50 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100032, (void *)0xe0,  (void *)0x138);
  child_51 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100033, (void *)0xe0,  (void *)0x138);
  child_52 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100034, (void *)0xe0,  (void *)0x138);
  child_53 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100035, (void *)0xe0,  (void *)0x138);
  child_54 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100036, (void *)0xc8,  (void *)0x138);
  child_55 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100037, (void *)0xc8,  (void *)0x138);
  child_56 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100038, (void *)0x158, (void *)0x138);
  child_57 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100039, (void *)0x1a0, (void *)0x138);
  child_58 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310003a, (void *)0x128, (void *)0x108);
  child_59 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310003b, (void *)0x158, (void *)0x108);
  child_60 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310003c, (void *)0x1e8, (void *)0x78);
  child_61 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310003d, (void *)0x1e8, (void *)0x78);
  child_62 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310003e, (void *)0x1e8, (void *)0x78);
  child_63 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310003f, (void *)0x1e8, (void *)0x78);
  child_64 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100040, (void *)0x20,  (void *)0x138);
  child_65 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100041, (void *)0x50,  (void *)0x138);
  child_66 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100042, (void *)0x158, (void *)0x168);
  child_67 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100043, (void *)0x1e8, (void *)0x108);
  child_68 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100044, (void *)0x1e8, (void *)0x108);
  child_69 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100045, (void *)0x1d0, (void *)0x138);
  child_70 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100046, (void *)0x1d0, (void *)0x138);
  child_71 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100047, (void *)0x1d0, (void *)0x168);
  child_72 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100048, (void *)0x1d0, (void *)0x168);
  child_73 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100049, (void *)0x1d0, (void *)0x198);
  child_74 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310004a, (void *)0x1d0, (void *)0x198);
  child_75 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310004b, (void *)0x80,  (void *)0x168);
  child_76 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310004c, (void *)0x80,  (void *)0x168);
  child_77 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310004d, (void *)0x80,  (void *)0x168);
  child_78 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310004e, (void *)0xe0,  (void *)0x168);
  child_79 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x310004f, (void *)0xe0,  (void *)0x168);
  child_80 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100050, (void *)0xe0,  (void *)0x168);
  child_81 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100051, (void *)0x20,  (void *)0x198);
  child_82 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100052, (void *)0x128, (void *)0x198);
  child_83 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100053, (void *)0x20,  (void *)0x168);
  child_84 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100054, (void *)0x20,  (void *)0x168);
  child_85 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100055, (void *)0x20,  (void *)0x168);
  child_86 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100056, (void *)0x20,  (void *)0x168);
  child_87 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100057, (void *)0x20,  (void *)0x168);
  cfg_pair_lo = (uint8_t *)0x80;
  cfg_pair_hi = (uint8_t *)0x48;
  child_88 = gui_factory_create_component((GuiComponentFactory *)parent->field_0x24, (void *)0x3100058, (void *)0x80, (void *)0x48);

  gui_container_add_child(child_0, child_1,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_2,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_3,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_4,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_5,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_6,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_7,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_8,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_9,  cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_10, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_11, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_12, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_13, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_14, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_15, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_16, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_17, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_18, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_19, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_20, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_21, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_22, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_23, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_24, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_25, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_26, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_27, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_28, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_29, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_30, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_31, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_32, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_33, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_34, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_35, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_36, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_37, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_38, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_39, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_40, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_41, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_42, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_43, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_44, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_45, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_46, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_47, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_48, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_49, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_50, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_51, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_52, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_53, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_54, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_55, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_56, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_57, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_58, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_59, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_60, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_61, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_62, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_63, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_64, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_65, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_66, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_67, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_68, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_69, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_70, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_71, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_72, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_73, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_74, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_75, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_76, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_77, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_78, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_79, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_80, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_81, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_82, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_83, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_84, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_85, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_86, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_87, cfg_pair_lo, cfg_pair_hi);
  gui_container_add_child(child_0, child_88, cfg_pair_lo, cfg_pair_hi);

  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)parent, child_0);
}
