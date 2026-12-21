/* PtrVec (cls_105a5c2c) + PtrVecAllocator (cls_105a5c3c) + PtrVecRevIter — 27 methods in Unit 130. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"

/* @k10d ptr_vec_new @ 0x1045c936
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105a5c2c; returns param_1)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5c2c (vtable 0x105a5c2c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105a5c2c; returns param_1
 * @end */
PtrVec *ptr_vec_new(PtrVec *self, PtrVecAllocator *allocator)
{
  if ((self != NULL) ||
      (self = (PtrVec *)heap_alloc((void *)sizeof(PtrVec)), self != NULL)) {
    self->vtable = PTR_VEC_VTABLE;
    self->begin = NULL;
    self->end = NULL;
    self->cap_end = NULL;
    self->allocator = allocator;
    self->owns_allocator = 0;
    ptr_vec_init_allocator(self);
  }
  return self;
}

/* @k10d ptr_vec_new_with_capacity @ 0x1045c97e
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105a5c2c; returns param_1)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5c2c (vtable 0x105a5c2c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105a5c2c; returns param_1
 * @end */
PtrVec *ptr_vec_new_with_capacity(PtrVec *self, int capacity, PtrVecAllocator *allocator)
{
  if ((self != NULL) ||
      (self = (PtrVec *)heap_alloc((void *)sizeof(PtrVec)), self != NULL)) {
    void **buf;

    self->vtable = PTR_VEC_VTABLE;
    self->begin = NULL;
    self->end = NULL;
    self->cap_end = NULL;
    self->allocator = allocator;
    self->owns_allocator = 0;
    ptr_vec_init_allocator(self);
    buf = ptr_vec_alloc_vcall_alloc(self->allocator, capacity);
    self->begin = buf;
    if (buf != NULL) {
      void *zero = NULL;
      ptr_vec_fill_n(self, buf, capacity, &zero);
      self->end = self->begin;
      self->cap_end = self->begin + capacity;
    }
  }
  return self;
}

/* @k10d ptr_vec_delete @ 0x1045ca06
 * name: verified (structural evidence: stores vtable 0x105a5c2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a5c2c (vtable 0x105a5c2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a5c2c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void ptr_vec_delete(PtrVec *self, uint flags)
{
  if (self != NULL) {
    self->vtable = PTR_VEC_VTABLE;
    ptr_vec_alloc_vcall_free(self->allocator, self->begin);
    if ((self->owns_allocator != 0) && (self->allocator != NULL)) {
      ptr_vec_alloc_vcall_delete(self->allocator, 3);
    }
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d ptr_vec_reserve @ 0x1045ca6c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Expands a dynamic buffer by allocating new memory and copying existing data.
 * summary:
 *   Checks if the requested size exceeds the current capacity of the buffer described by
 *   param_1. If so, it calls a virtual method to allocate memory, copies the existing data
 *   using ptr_vec_fill_n, updates the buffer pointers and size fields, and calls
 *   a virtual method to finalize the update. Returns 1 on success, 0 if no growth was
 *   needed or allocation failed.
 * @end */
uint32_t ptr_vec_reserve(PtrVec *self, uint min_cap)
{
  if ((uint)(self->cap_end - self->begin) < min_cap) {
    void **new_buf = ptr_vec_alloc_vcall_alloc(self->allocator, (int)min_cap);
    if (new_buf == NULL) {
      return 0;
    }
    void *zero = NULL;
    ptrdiff_t count = self->end - self->begin;
    ptr_vec_fill_n(self, new_buf, (int)min_cap, &zero);
    ptr_vec_copy_forward(self, self->begin, self->end, new_buf);
    ptr_vec_zero_range(self, self->begin, self->end);
    ptr_vec_alloc_vcall_free(self->allocator, self->begin);
    self->cap_end = new_buf + min_cap;
    self->end = new_buf + count;
    self->begin = new_buf;
    return 1;
  }
  return 0;
}

/* @k10d ptr_vec_push_back @ 0x1045cb1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes a struct pointer and its second field to a helper, returning the helper's
 *   result.
 * summary:
 *   This is a thin wrapper that extracts param_1[1] and calls ptr_vec_insert
 *   with param_1, that extracted value, and param_2. It returns the callee's return value
 *   unchanged. No other side effects are visible in this function.
 * @end */
uint32_t ptr_vec_push_back(PtrVec *self, const void *elem_ptr)
{
  return ptr_vec_insert(self, self->end, elem_ptr);
}

/* @k10d ptr_vec_pop_back @ 0x1045cb2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1 and a pointer derived from param_1[1] minus 4.
 * summary:
 *   The function takes a single pointer argument and immediately calls ptr_vec_erase
 *   with two arguments: the original pointer and a second pointer computed as param_1[1] -
 *   4. No other operations, side effects, or state changes are visible in this function
 *   itself. The role of the callee is unknown, so the subsystem cannot be determined.
 * @end */
void ptr_vec_pop_back(PtrVec *self)
{
  ptr_vec_erase(self, self->end - 1);
}

/* @k10d ptr_vec_insert @ 0x1045cb38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Expands a dynamic buffer by allocating new memory and copying data when capacity is
 *   exceeded.
 * summary:
 *   The function checks if the current size (param_1[2] - param_1[1]) is less than 1. If
 *   so, it calculates a new size, calls a virtual method (slot 2) on the object at
 *   param_1[3] to allocate memory, and then uses helper functions to copy data and update
 *   pointers. If the buffer is not empty, it calls ptr_vec_copy_backward to handle the existing
 *   data. The logic is consistent with a dynamic array or buffer growth routine.
 * @end */
uint32_t ptr_vec_insert(PtrVec *self, void **pos, const void *elem_ptr)
{
  void **cur_end = self->end;

  if ((self->cap_end - cur_end) < 1) {
    int new_cap = (int)((cur_end - self->begin) * 2);
    if (new_cap == 0) {
      new_cap = 1;
    }
    void **new_buf = ptr_vec_alloc_vcall_alloc(self->allocator, new_cap);
    if (new_buf == NULL) {
      return 0;
    }
    ptrdiff_t prefix = pos - self->begin;
    ptrdiff_t total = self->end - self->begin;
    ptr_vec_copy_forward(self, self->begin, pos, new_buf);
    ptr_vec_fill_n(self, new_buf + prefix, 1, elem_ptr);
    ptr_vec_copy_forward(self, pos, self->end, new_buf + prefix + 1);
    ptr_vec_zero_range(self, self->begin, self->end);
    ptr_vec_alloc_vcall_free(self->allocator, self->begin);
    self->cap_end = new_buf + new_cap;
    self->end = new_buf + total + 1;
    self->begin = new_buf;
  } else {
    ptr_vec_copy_backward(self, pos, cur_end, pos + 1);
    ptr_vec_fill_n(self, pos, 1, elem_ptr);
    self->end = self->end + 1;
  }
  return 1;
}

/* @k10d ptr_vec_erase @ 0x1045cc4a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Removes the top element from a stack-like structure and returns the previous top
 *   pointer.
 * summary:
 *   The function checks if the stack (param_1) is non-empty by comparing the top pointer
 *   (param_1[1]) against the base pointer (*param_1). If non-empty, it calls
 *   ptr_vec_copy_forward to handle the element being removed (likely deallocation or
 *   cleanup) and then decrements the top pointer. It calls ptr_vec_zero_range with the new
 *   top and the old top, possibly for logging or state update. Finally, it returns the
 *   value of param_2, which appears to be the element being popped or a related pointer.
 * @end */
void **ptr_vec_erase(PtrVec *self, void **pos)
{
  void **cur_end = self->end;
  if ((cur_end - self->begin) != 0) {
    if (pos + 1 != cur_end) {
      ptr_vec_copy_forward(self, pos + 1, cur_end, pos);
    }
    cur_end = self->end;
    void **new_end = cur_end - 1;
    self->end = new_end;
    ptr_vec_zero_range(self, new_end, cur_end);
  }
  return pos;
}

/* @k10d ptr_vec_clear @ 0x1045cc8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the object and its first two fields, then copies the first field
 *   into the second.
 * summary:
 *   Takes a pointer param_1, invokes ptr_vec_zero_range passing param_1, *param_1, and
 *   param_1[1]. After the call, it overwrites param_1[1] with the value of *param_1. The
 *   function appears to be a small state-update or initialization routine for a two-word
 *   structure, but the specific role of ptr_vec_zero_range is unknown.
 * @end */
void ptr_vec_clear(PtrVec *self)
{
  ptr_vec_zero_range(self, self->begin, self->end);
  self->end = self->begin;
}

/* @k10d ptr_vec_init_allocator @ 0x1045cca8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_init_allocator(PtrVec *self)
{
  self->cap_end = NULL;
  self->end = NULL;
  self->begin = NULL;
  self->owns_allocator = 0;

  if (self->allocator == NULL) {
    PtrVecAllocator *alloc = (PtrVecAllocator *)heap_alloc((void *)sizeof(PtrVecAllocator));
    if (alloc != NULL) {
      ptr_vec_alloc_new(alloc);
    }
    self->allocator = alloc;
    if (alloc != NULL) {
      self->owns_allocator = 1;
    }
  }
}

/* @k10d ptr_vec_zero_range @ 0x1045ccf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_zero_range(PtrVec *self, void **start, void **end)
{
  (void)self;
  for (; start != end; start++) {
    *start = NULL;
  }
}

/* @k10d ptr_vec_copy_forward @ 0x1045cd06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_copy_forward(PtrVec *self, void **src, void **src_end, void **dst)
{
  (void)self;
  while (src != src_end) {
    *dst = *src;
    src++;
    dst++;
  }
}

/* @k10d ptr_vec_copy_backward @ 0x1045cd18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_copy_backward(PtrVec *self, void **src_start, void **src_end, void **dst_start)
{
  void **dst_ptr = dst_start + (src_end - src_start);
  (void)self;
  while (src_end != src_start) {
    --src_end;
    --dst_ptr;
    *dst_ptr = *src_end;
  }
}

/* @k10d ptr_vec_fill_n @ 0x1045cd46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 32-bit words from param_4 into param_2.
 * summary:
 *   A simple loop that performs a word-wise memcpy of param_3 elements from source pointer
 *   param_4 to destination pointer param_1/param_2. It has no callees and no side effects
 *   beyond the memory writes. param_1 is unused in the body.
 * @end */
void ptr_vec_fill_n(PtrVec *self, void **dst, int count, const void *val_ptr)
{
  void *val = *(void *const *)val_ptr;
  (void)self;
  for (; count != 0; count--) {
    *dst = val;
    dst++;
  }
}

/* @k10d ptr_vec_alloc_new @ 0x1045cd5e
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a5c3c; returns param_1)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5c3c (vtable 0x105a5c3c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a5c3c; returns param_1
 * @end */
void ptr_vec_alloc_new(PtrVecAllocator *self)
{
  if ((self != NULL) ||
      (self = (PtrVecAllocator *)heap_alloc((void *)sizeof(PtrVecAllocator)), self != NULL)) {
    self->vtable = PTR_VEC_ALLOC_VTABLE;
  }
}

/* @k10d ptr_vec_alloc_delete @ 0x1045cd7e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105a5c3c: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the object's first word to the vtable address 0x105a5c3c (marking it as deleted).
 *   If param_2 has bit 0 set, it calls heap_free on the object. It is called by the
 *   deleting destructors of cls_105b6a10 and cls_105d67dc, indicating it is a base-class
 *   destructor. The class has a 4-byte object size and 3 virtual slots.
 * @end */
void ptr_vec_alloc_delete(PtrVecAllocator *self, uint flags)
{
  if (self != NULL) {
    self->vtable = PTR_VEC_ALLOC_VTABLE;
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d ptr_vec_alloc_allocate @ 0x1045cd9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates param_2 elements (4 bytes each) from the system heap via heap_alloc_2.
 * summary:
 *   Computes the byte size as param_2 << 2 and passes it to heap_alloc_2, which obtains a
 *   block from the system heap. The allocated pointer is not returned or stored in this
 *   function's visible code. It is virtual slot 2 of cls_105a5c3c.
 * @end */
uint32_t ptr_vec_alloc_allocate(PtrVecAllocator *self, int count)
{
  (void)self;
  return heap_alloc_2(count << 2);
}

/* @k10d ptr_vec_alloc_deallocate @ 0x1045cdb0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the second argument to a single helper function and returns.
 * summary:
 *   This function is a thin wrapper that calls heap_free_2 with param_2 as its sole
 *   argument. It ignores param_1 entirely. It is virtual method slot 3 of class
 *   cls_105a5c3c.
 * @end */
void ptr_vec_alloc_deallocate(PtrVecAllocator *self, void *block)
{
  (void)self;
  heap_free_2(block);
}

/* @k10d ptr_vec_riter_inc @ 0x1045cdc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Subtracts 4 from the integer value stored at the address given in param_1.
 * summary:
 *   The function dereferences param_1 and decrements the stored value by 4. It has no
 *   callees and no other side effects. The caller is ptr_vec_riter_post_inc, but without
 *   further context the specific role of this decrement is not determinable.
 * @end */
void ptr_vec_riter_inc(PtrVecRevIter *self)
{
  self->cur = self->cur - 1;
}

/* @k10d ptr_vec_riter_post_inc @ 0x1045cdc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_riter_post_inc(PtrVecRevIter *out_prev, PtrVecRevIter *self)
{
  void **prev = self->cur;
  ptr_vec_riter_inc(self);
  out_prev->cur = prev;
}

/* @k10d ptr_vec_riter_dec @ 0x1045cde8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_riter_dec(PtrVecRevIter *self)
{
  self->cur = self->cur + 1;
}

/* @k10d ptr_vec_riter_post_dec @ 0x1045cdf2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Saves the first word of param_2, calls a helper on param_2, then stores the saved word
 *   into param_5.
 * summary:
 *   Reads *param_2 into a local, invokes ptr_vec_riter_dec with param_2 as its
 *   argument, and writes the previously read value to *param_5. param_1, param_3, and
 *   param_4 are unused. The callee's role is unknown, so the overall operation is a save-
 *   call-store sequence on two pointer arguments.
 * @end */
void ptr_vec_riter_post_dec(uint32_t unused_r8, PtrVecRevIter *self,
                            uint32_t unused_r10, uint32_t unused_r11,
                            PtrVecRevIter *out_prev)
{
  void **prev = self->cur;
  (void)unused_r8;
  (void)unused_r10;
  (void)unused_r11;
  ptr_vec_riter_dec(self);
  out_prev->cur = prev;
}

/* @k10d ptr_vec_riter_deref @ 0x1045ce10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void **ptr_vec_riter_deref(PtrVecRevIter *self)
{
  return self->cur - 1;
}

/* @k10d ptr_vec_const_riter_inc @ 0x1045ce16
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Subtracts 4 from the integer value stored at the address given in param_1.
 * summary:
 *   The function dereferences param_1, subtracts 4 from the stored value, and writes the
 *   result back. It has no callees and performs no other side effects. The caller is
 *   ptr_vec_const_riter_post_inc, but without further context the specific role
 *   of this decrement is not determinable.
 * @end */
void ptr_vec_const_riter_inc(PtrVecRevIter *self)
{
  self->cur = self->cur - 1;
}

/* @k10d ptr_vec_const_riter_post_inc @ 0x1045ce20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Saves the first word of param_2, calls ptr_vec_const_riter_inc on param_2,
 *   then stores the saved word into param_5.
 * summary:
 *   The function reads *param_2 into a local, invokes the single callee
 *   ptr_vec_const_riter_inc with param_2 as its argument, and writes the
 *   previously saved value into *param_5. Parameters param_1, param_3, and param_4 are
 *   unused. The callee's role is unknown, so the overall operation is a save-call-store
 *   sequence on two memory locations.
 * @end */
void ptr_vec_const_riter_post_inc(uint32_t unused_r8, PtrVecRevIter *self,
                                  uint32_t unused_r10, uint32_t unused_r11,
                                  PtrVecRevIter *out_prev)
{
  void **prev = self->cur;
  (void)unused_r8;
  (void)unused_r10;
  (void)unused_r11;
  ptr_vec_const_riter_inc(self);
  out_prev->cur = prev;
}

/* @k10d ptr_vec_const_riter_dec @ 0x1045ce3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
void ptr_vec_const_riter_dec(PtrVecRevIter *self)
{
  self->cur = self->cur + 1;
}

/* @k10d ptr_vec_const_riter_post_dec @ 0x1045ce48
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the first word of param_2, calls ptr_vec_const_riter_dec on param_2, then
 *   stores the saved word into param_5.
 * summary:
 *   The function captures *param_2 into a local, invokes the single callee
 *   ptr_vec_const_riter_dec with param_2 as its argument, and writes the captured value
 *   to *param_5. param_1, param_3, and param_4 are unused. The callee's role is unknown, so
 *   the overall subsystem cannot be determined.
 * @end */
void ptr_vec_const_riter_post_dec(uint32_t unused_r8, PtrVecRevIter *self,
                                  uint32_t unused_r10, uint32_t unused_r11,
                                  PtrVecRevIter *out_prev)
{
  void **prev = self->cur;
  (void)unused_r8;
  (void)unused_r10;
  (void)unused_r11;
  ptr_vec_const_riter_dec(self);
  out_prev->cur = prev;
}
