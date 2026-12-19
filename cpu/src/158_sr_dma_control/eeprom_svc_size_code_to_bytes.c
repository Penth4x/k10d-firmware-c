/* @k10d eeprom_svc_size_code_to_bytes @ 0x1046e3d8
 * name: verified (ROM-verified: EEPROM size-code to byte-count mapper)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Maps EEPROM size code to byte count: 1->0x80, 2->0x100, 3->0x200, 4->0x400,
 *   5->0x800, 6->0x1000, 7->0x2000, 8->0x4000.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t eeprom_svc_size_code_to_bytes(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint32_t size_code;
  cls_105a6f84 eeprom_cfg;

  cls_105a6f84_new(&eeprom_cfg);
  copy_eight_bytes_from_struct((int)self->eeprom_cfg,&eeprom_cfg);
  size_code = invoke_virtual_slot_two_10460a5c((void *)&eeprom_cfg);
  cls_105a6f84_delete(&eeprom_cfg,2);

  switch(size_code) {
    case 1:  return 0x80;
    case 2:  return 0x100;
    case 3:  return 0x200;
    case 4:  return 0x400;
    case 5:  return 0x800;
    case 6:  return 0x1000;
    case 7:  return 0x2000;
    case 8:  return 0x4000;
    default: return 0;
  }
}
