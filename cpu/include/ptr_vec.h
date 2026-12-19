/* ---------------------------------------------------------------------------
 * ptr_vec.h — PtrVec (cls_105a5c2c, 0x18 bytes), PtrVecAllocator (cls_105a5c3c,
 *             0x04 bytes), and PtrVecRevIter (0x04 bytes) — 27 methods in Unit 130
 *
 * Dynamic array of pointer-sized elements (std::vector<void *> equivalent) with
 * pluggable virtual allocator and reverse iterators, used by GuiContainer,
 * GuiItem, GuiComponentFactory, OsdEventMgr, and settings/event registries.
 * --------------------------------------------------------------------------- */
#ifndef PTR_VEC_H
#define PTR_VEC_H

#include "frv_intrinsics.h"
#include <stddef.h>

#define PTR_VEC_VTABLE       ((const vtbl_entry *)(uintptr_t)&DAT_105a5c2c)
#define PTR_VEC_ALLOC_VTABLE ((const vtbl_entry *)(uintptr_t)&DAT_105a5c3c)

/* ---------------------------------------------------------------------------
 * PtrVecAllocator — cls_105a5c3c, 0x04 bytes
 * Vtable slots: [1] delete(this, flags), [2] allocate(this, count),
 *               [3] deallocate(this, block).
 * --------------------------------------------------------------------------- */

typedef struct PtrVecAllocator {
  const vtbl_entry *vtable;          /* +0x00: VT_105a5c3c                    */
} PtrVecAllocator;

typedef char _ptr_vec_alloc_size_check[(sizeof(PtrVecAllocator) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * PtrVec — cls_105a5c2c, 0x18 bytes
 * --------------------------------------------------------------------------- */

typedef struct PtrVec {
  void            **begin;           /* +0x00: start of pointer array         */
  void            **end;             /* +0x04: one-past-last active element   */
  void            **cap_end;         /* +0x08: end of allocated storage       */
  PtrVecAllocator  *allocator;       /* +0x0c: allocator object               */
  uint8_t           owns_allocator;  /* +0x10: 1 if allocator heap-created    */
  uint8_t           _pad_11[3];      /* +0x11..+0x13                          */
  const vtbl_entry *vtable;          /* +0x14: VT_105a5c2c (slot 1 = delete)  */
} PtrVec;

typedef char _ptr_vec_size_check[(sizeof(PtrVec) == 0x18) ? 1 : -1];
typedef char _ptr_vec_off_begin_check[(offsetof(PtrVec, begin) == 0x00) ? 1 : -1];
typedef char _ptr_vec_off_end_check[(offsetof(PtrVec, end) == 0x04) ? 1 : -1];
typedef char _ptr_vec_off_cap_end_check[(offsetof(PtrVec, cap_end) == 0x08) ? 1 : -1];
typedef char _ptr_vec_off_allocator_check[(offsetof(PtrVec, allocator) == 0x0c) ? 1 : -1];
typedef char _ptr_vec_off_owns_check[(offsetof(PtrVec, owns_allocator) == 0x10) ? 1 : -1];
typedef char _ptr_vec_off_vtable_check[(offsetof(PtrVec, vtable) == 0x14) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * PtrVecRevIter — 0x04 bytes (std::reverse_iterator<void **>)
 * --------------------------------------------------------------------------- */

typedef struct PtrVecRevIter {
  void **cur;                        /* +0x00: one-past-current element ptr   */
} PtrVecRevIter;

typedef char _ptr_vec_riter_size_check[(sizeof(PtrVecRevIter) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * Virtual allocator dispatch helpers
 * --------------------------------------------------------------------------- */

static inline void **ptr_vec_alloc_vcall_alloc(PtrVecAllocator *alloc, int count)
{
  const vtbl_entry *vt = alloc->vtable;
  return (void **)(uintptr_t)vt[2].fn((int)alloc + (int)vt[2].adj, count);
}

static inline void ptr_vec_alloc_vcall_free(PtrVecAllocator *alloc, void **buf)
{
  const vtbl_entry *vt = alloc->vtable;
  vt[3].fn((int)alloc + (int)vt[3].adj, (int)buf);
}

static inline void ptr_vec_alloc_vcall_delete(PtrVecAllocator *alloc, uint flags)
{
  const vtbl_entry *vt = alloc->vtable;
  vt[1].fn((int)alloc + (int)vt[1].adj, flags);
}

/* ---------------------------------------------------------------------------
 * PtrVec methods (Unit 130: 0x1045c936..0x1045cd46)
 * --------------------------------------------------------------------------- */

PtrVec  *ptr_vec_new(PtrVec *self, PtrVecAllocator *allocator);
PtrVec  *ptr_vec_new_with_capacity(PtrVec *self, int capacity, PtrVecAllocator *allocator);
void     ptr_vec_delete(PtrVec *self, uint flags);
uint32_t ptr_vec_reserve(PtrVec *self, uint min_cap);
uint32_t ptr_vec_push_back(PtrVec *self, const void *elem_ptr);
void     ptr_vec_pop_back(PtrVec *self);
uint32_t ptr_vec_insert(PtrVec *self, void **pos, const void *elem_ptr);
void   **ptr_vec_erase(PtrVec *self, void **pos);
void     ptr_vec_clear(PtrVec *self);
void     ptr_vec_init_allocator(PtrVec *self);
void     ptr_vec_zero_range(PtrVec *self, void **start, void **end);
void     ptr_vec_copy_forward(PtrVec *self, void **src, void **src_end, void **dst);
void     ptr_vec_copy_backward(PtrVec *self, void **src_start, void **src_end, void **dst_start);
void     ptr_vec_fill_n(PtrVec *self, void **dst, int count, const void *val_ptr);

/* ---------------------------------------------------------------------------
 * PtrVecAllocator methods (Unit 130: 0x1045cd5e..0x1045cdb0)
 * --------------------------------------------------------------------------- */

void     ptr_vec_alloc_new(PtrVecAllocator *self);
void     ptr_vec_alloc_delete(PtrVecAllocator *self, uint flags);
uint32_t ptr_vec_alloc_allocate(PtrVecAllocator *self, int count);
void     ptr_vec_alloc_deallocate(PtrVecAllocator *self, void *block);

/* ---------------------------------------------------------------------------
 * PtrVecRevIter methods (Unit 130: 0x1045cdc0..0x1045ce48)
 * --------------------------------------------------------------------------- */

void     ptr_vec_riter_inc(PtrVecRevIter *self);
void     ptr_vec_riter_post_inc(PtrVecRevIter *out_prev, PtrVecRevIter *self);
void     ptr_vec_riter_dec(PtrVecRevIter *self);
void     ptr_vec_riter_post_dec(uint32_t unused_r8, PtrVecRevIter *self,
                                uint32_t unused_r10, uint32_t unused_r11,
                                PtrVecRevIter *out_prev);
void   **ptr_vec_riter_deref(PtrVecRevIter *self);
void     ptr_vec_const_riter_inc(PtrVecRevIter *self);
void     ptr_vec_const_riter_post_inc(uint32_t unused_r8, PtrVecRevIter *self,
                                      uint32_t unused_r10, uint32_t unused_r11,
                                      PtrVecRevIter *out_prev);
void     ptr_vec_const_riter_dec(PtrVecRevIter *self);
void     ptr_vec_const_riter_post_dec(uint32_t unused_r8, PtrVecRevIter *self,
                                      uint32_t unused_r10, uint32_t unused_r11,
                                      PtrVecRevIter *out_prev);

#endif /* PTR_VEC_H */
