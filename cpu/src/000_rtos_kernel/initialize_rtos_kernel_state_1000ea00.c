/* @k10d initialize_rtos_kernel_state_1000ea00 @ 0x1000ea00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same
   address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void initialize_rtos_kernel_state_1000ea00(void)

{
  int vtbl_fn_off;
  int loop_count;
  uint16_t *fill_ptr;
  int stride_off;
  uint cb_result;
  int data_off;
  int cb_tbl_off;
  int cb_tbl_off2;

  _DAT_6a003758 = 0;
  if (DAT_10011d4c/*ROM*/ < 0) {
    kernel_panic(1, (int)DAT_10011d4c/*ROM*/);
  }
  if (DAT_10011d4a/*ROM*/ < 0) {
    kernel_panic(2, (int)DAT_10011d4a/*ROM*/);
  }
  if (DAT_10011d48/*ROM*/ < 0) {
    kernel_panic(4, (int)DAT_10011d48/*ROM*/);
  }
  if (DAT_10011d46/*ROM*/ < 0) {
    kernel_panic(8, (int)DAT_10011d46/*ROM*/);
  }
  if (DAT_10011d44/*ROM*/ < 0) {
    kernel_panic(0x10, (int)DAT_10011d44/*ROM*/);
  }
  if (DAT_10011d42/*ROM*/ < 0) {
    kernel_panic(0x20, (int)DAT_10011d42/*ROM*/);
  }
  if (DAT_10011d40/*ROM*/ < 0) {
    kernel_panic(0x40, (int)DAT_10011d40/*ROM*/);
  }
  if (DAT_10011d3e/*ROM*/ < 0) {
    kernel_panic(0x80, (int)DAT_10011d3e/*ROM*/);
  }
  if (DAT_10011d3c/*ROM*/ < 0) {
    kernel_panic(0x100, (int)DAT_10011d3c/*ROM*/);
  }
  if (DAT_10011d3a/*ROM*/ < 0) {
    kernel_panic(0x200, (int)DAT_10011d3a/*ROM*/);
  }
  if (DAT_10011d38/*ROM*/ < 0) {
    kernel_panic(0x400, (int)DAT_10011d38/*ROM*/);
  }
  if (DAT_10011d36/*ROM*/ < 0) {
    kernel_panic(0x800, (int)DAT_10011d36/*ROM*/);
  }
  if (DAT_10011c38/*ROM*/ < 0x60) {
    kernel_panic(0x1000, DAT_10011c38/*ROM*/);
  }
  if ((DAT_10011c38/*ROM*/ & 3) != 0) {
    kernel_panic(0x1000, DAT_10011c38/*ROM*/);
  }
  if (DAT_10011d1a/*ROM*/ < 0) {
    kernel_panic(0x2000, (int)DAT_10011d1a/*ROM*/);
  }
  if (-1 < DAT_10011d18/*ROM*/) {
    kernel_sched_setup();
    _DAT_6a003754 = 0;
    stride_off = (int)DAT_10011d4c/*ROM*/;
    loop_count = ((int)(((uint)(stride_off >> 4) >> 0x1b) + stride_off) >> 5)
                 + (uint)(stride_off < 0x400);
    if (0 < loop_count) {
      loop_count = loop_count + -3;
      data_off = 0;
      if (2 < loop_count) {
        do {
          *(uint32_t *)(data_off + 0x6a003750) = 0;
          *(uint32_t *)(&DAT_6a003754 + data_off) = 0;
          *(uint32_t *)(&DAT_6a003758 + data_off) = 0;
          loop_count = loop_count + -3;
          data_off = data_off + 0xc;
        } while (-1 < loop_count);
      }
      for (loop_count = loop_count + 2; -1 < loop_count; loop_count = loop_count + -1) {
        *(uint32_t *)(data_off + 0x6a003750) = 0;
        data_off = data_off + 4;
      }
    }
    stride_off = stride_off + (uint)(stride_off < 0x400);
    if (-1 < stride_off + -1) {
      stride_off = stride_off + -3;
      loop_count = 0;
      if (2 < stride_off) {
        do {
          *(uint16_t *)(loop_count + 0x6a0036d2) = 0xffff;
          *(uint16_t *)(loop_count + 0x6a0036d0) = 0xffff;
          *(uint16_t *)(loop_count + 0x6a0036d6) = 0xffff;
          *(uint16_t *)(loop_count + 0x6a0036d4) = 0xffff;
          *(uint16_t *)(loop_count + 0x6a0036da) = 0xffff;
          *(uint16_t *)(loop_count + 0x6a0036d8) = 0xffff;
          stride_off = stride_off + -3;
          loop_count = loop_count + 0xc;
        } while (-1 < stride_off);
      }
      for (stride_off = stride_off + 2; -1 < stride_off; stride_off = stride_off + -1) {
        *(uint16_t *)(loop_count + 0x6a0036d2) = 0xffff;
        *(uint16_t *)(loop_count + 0x6a0036d0) = 0xffff;
        loop_count = loop_count + 4;
      }
    }
    zero_two_word_struct((uint32_t *)0x6a0036c8);
    _DAT_6a0036c6 = 0xffff;
    _DAT_6a0036c4 = 0xffff;
    _DAT_6a0036c0 = (uintptr_t)(&DAT_6a0036bc);
    _DAT_6a0036bc = (uintptr_t)(&DAT_6a0036bc);
    init_kernel_timer_struct();
    if (0 < DAT_10011d4a/*ROM*/) {
      stride_off = 0x44;
      loop_count = (int)DAT_10011d4a/*ROM*/;
      do {
        fill_ptr = (uint16_t *)(stride_off + 0x6a001be8);
        stride_off = stride_off + 0x44;
        *fill_ptr = 0xfffe;
      } while (stride_off <= loop_count * 0x44);
    }
    loop_count = 1;
    if (0 < DAT_10011d32/*ROM*/) {
      stride_off = 0x1c;
      do {
        cb_result = (*(code *)PTR_FUN_10011cb4)
                          ((int)*(short *)(&DAT_10011c24/*ROM*/ + stride_off),
                           (int)&DAT_10011c28/*ROM*/ + stride_off);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xfffffbff,
                                         (int)*(short *)(&DAT_10011c24/*ROM*/ + stride_off));
        }
        loop_count = loop_count + 1;
        stride_off = stride_off + 0x1c;
      } while (loop_count <= DAT_10011d32/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d30/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011cb0/*ROM*/)((int)*(short *)((char *)SUB_10011ce8 + stride_off),
                                (short *)((char *)SUB_10011ce8 + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffe5ff,
                                         (int)*(short *)((char *)SUB_10011ce8 + stride_off));
        }
        loop_count = loop_count + 1;
        stride_off = stride_off + 0xc;
      } while (loop_count < DAT_10011d30/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d48/*ROM*/) {
      stride_off = 0;
      do {
        loop_count = loop_count + 1;
        *(uint16_t *)(DAT_10011d14/*ROM*/ + stride_off) = 0xfffe;
        stride_off = stride_off + 10;
      } while (loop_count < DAT_10011d48/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d2e/*ROM*/) {
      cb_tbl_off2 = 0;
      do {
        cb_result = (*DAT_10011cac/*ROM*/)((int)*(short *)(DAT_10011ce4/*ROM*/ + cb_tbl_off2),
                                (short *)(DAT_10011ce4/*ROM*/ + cb_tbl_off2) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffdfff,
                                         (int)*(short *)(DAT_10011ce4/*ROM*/ + cb_tbl_off2));
        }
        cb_tbl_off2 = cb_tbl_off2 + 0x10;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d2e/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d46/*ROM*/) {
      stride_off = 0;
      do {
        loop_count = loop_count + 1;
        *(uint16_t *)(DAT_10011d10/*ROM*/ + stride_off) = 0xfffe;
        stride_off = stride_off + 0xc;
      } while (loop_count < DAT_10011d46/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d2c/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011ca8/*ROM*/)((int)*(short *)(DAT_10011ce0/*ROM*/ + stride_off),
                                (short *)(DAT_10011ce0/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffd7ff,
                                         (int)*(short *)(DAT_10011ce0/*ROM*/ + stride_off));
        }
        loop_count = loop_count + 1;
        stride_off = stride_off + 0xc;
      } while (loop_count < DAT_10011d2c/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d44/*ROM*/) {
      stride_off = 0;
      do {
        *(uint16_t *)(DAT_10011d0c/*ROM*/ + stride_off) = 0xfffe;
        loop_count = loop_count + 1;
        stride_off = stride_off + 0x1c;
      } while (loop_count < DAT_10011d44/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d2a/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011ca4/*ROM*/)((int)*(short *)(DAT_10011cdc/*ROM*/ + stride_off),
                                (short *)(DAT_10011cdc/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffcfff,
                                         (int)*(short *)(DAT_10011cdc/*ROM*/ + stride_off));
        }
        loop_count = loop_count + 1;
        stride_off = stride_off + 0x10;
      } while (loop_count < DAT_10011d2a/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d42/*ROM*/) {
      stride_off = 0;
      do {
        *(uint16_t *)(DAT_10011d08/*ROM*/ + stride_off) = 0xfffe;
        loop_count = loop_count + 1;
        stride_off = stride_off + 0x10;
      } while (loop_count < DAT_10011d42/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d28/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011ca0/*ROM*/)((int)*(short *)(DAT_10011cd8/*ROM*/ + stride_off),
                                (short *)(DAT_10011cd8/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffc3ff,
                                         (int)*(short *)(DAT_10011cd8/*ROM*/ + stride_off));
        }
        stride_off = stride_off + 0xc;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d28/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d40/*ROM*/) {
      stride_off = 0;
      do {
        loop_count = loop_count + 1;
        *(uint16_t *)(DAT_10011d04/*ROM*/ + stride_off) = 0xfffe;
        stride_off = stride_off + 0xe;
      } while (loop_count < DAT_10011d40/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d26/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011c9c/*ROM*/)((int)*(short *)(DAT_10011cd4/*ROM*/ + stride_off),
                                (short *)(DAT_10011cd4/*ROM*/ + stride_off) + 1);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffff7fff,
                                         (int)*(short *)(DAT_10011cd4/*ROM*/ + stride_off));
        }
        stride_off = stride_off + 6;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d26/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d3e/*ROM*/) {
      stride_off = 0;
      do {
        *(uint16_t *)(DAT_10011d00/*ROM*/ + stride_off) = 0xfffe;
        loop_count = loop_count + 1;
        stride_off = stride_off + 0x24;
      } while (loop_count < DAT_10011d3e/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d24/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011c98/*ROM*/)((int)*(short *)(DAT_10011cd0/*ROM*/ + stride_off),
                                (short *)(DAT_10011cd0/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffff77ff,
                                         (int)*(short *)(DAT_10011cd0/*ROM*/ + stride_off));
        }
        stride_off = stride_off + 0x14;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d24/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d3c/*ROM*/) {
      stride_off = 0;
      do {
        fill_ptr = (uint16_t *)(DAT_10011cfc/*ROM*/ + stride_off);
        stride_off = stride_off + 0x18;
        *fill_ptr = 0xfffe;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d3c/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d22/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*LAB_10011c94)((int)*(short *)(DAT_10011ccc/*ROM*/ + stride_off),
                                (short *)(DAT_10011ccc/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffbbff,
                                         (int)*(short *)(DAT_10011ccc/*ROM*/ + stride_off));
        }
        stride_off = stride_off + 0x14;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d22/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d3a/*ROM*/) {
      stride_off = 0;
      do {
        loop_count = loop_count + 1;
        *(uint16_t *)(DAT_10011cf8/*ROM*/ + stride_off) = 0xfffe;
        stride_off = stride_off + 0x20;
      } while (loop_count < DAT_10011d3a/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d20/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011c90/*ROM*/)((int)*(short *)(DAT_10011cc8/*ROM*/ + stride_off),
                                (short *)(DAT_10011cc8/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffff5fff,
                                         (int)*(short *)(DAT_10011cc8/*ROM*/ + stride_off));
        }
        stride_off = stride_off + 0x14;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d20/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d38/*ROM*/) {
      stride_off = 0;
      do {
        *(uint32_t *)(DAT_10011cf4/*ROM*/ + stride_off) = 0;
        stride_off = stride_off + 0x1c;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d38/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d1e/*ROM*/) {
      cb_tbl_off = 0;
      do {
        cb_result = (*DAT_10011c8c/*ROM*/)((int)*(short *)(DAT_10011cc4/*ROM*/ + cb_tbl_off),
                                (short *)(DAT_10011cc4/*ROM*/ + cb_tbl_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffffb1ff,
                                         (int)*(short *)(DAT_10011cc4/*ROM*/ + cb_tbl_off));
        }
        cb_tbl_off = cb_tbl_off + 0x18;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d1e/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d36/*ROM*/) {
      stride_off = 0;
      do {
        *(uint32_t *)(DAT_10011cf0/*ROM*/ + stride_off) = 0;
        stride_off = stride_off + 0x18;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d36/*ROM*/);
    }
    loop_count = 0;
    if (0 < DAT_10011d1c/*ROM*/) {
      stride_off = 0;
      do {
        cb_result = (*DAT_10011c88/*ROM*/)((int)*(short *)(DAT_10011cc0/*ROM*/ + stride_off),
                                (short *)(DAT_10011cc0/*ROM*/ + stride_off) + 2);
        if (cb_result != 0) {
          iterate_virtual_callback_table(cb_result & 0xffff57ff,
                                         (int)*(short *)(DAT_10011cc0/*ROM*/ + stride_off));
        }
        stride_off = stride_off + 0x10;
        loop_count = loop_count + 1;
      } while (loop_count < DAT_10011d1c/*ROM*/);
    }
    _DAT_6a000030 = 0x6a000000;
    loop_count = 1;
    stride_off = 0;
    do {
      *(int *)(stride_off + 0x6a000000) = stride_off + 0x6a000000;
      *(int *)(stride_off + 0x6a000008) = stride_off + 0x6a000008;
      *(int *)(stride_off + 0x6a000010) = stride_off + 0x6a000010;
      loop_count = loop_count + -1;
      stride_off = stride_off + 0x18;
    } while (-1 < loop_count);
    loop_count = 0;
    if (0 < DAT_10011d1a/*ROM*/) {
      stride_off = 0;
      do {
        data_off = stride_off + 4;
        vtbl_fn_off = stride_off + 8;
        stride_off = stride_off + 0xc;
        (**(code **)((char *)PTR_DAT_10011cbc + vtbl_fn_off))
          (*(uint32_t *)((char *)PTR_DAT_10011cbc + data_off));
      } while (loop_count < DAT_10011d1a/*ROM*/);
    }
    svc_raise_dicr_thunk();
    return;
  }
  kernel_panic(0x4000, (int)DAT_10011d18/*ROM*/);
}
