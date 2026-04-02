/*
 * Usage:
 *   VEC_DEFINE(int,    IntVec)
 *   VEC_DEFINE(float,  FloatVec)
 *   VEC_DEFINE(char *, StrVec)
 *
 * vec functions for main c types are generic:
 *   IntVec v = vec_init(IntVec);   // init
 *   vec_push(v, 42);               // push  to back
 *   vec_push(v, 7);
 *   v.data[0]
 *   v.len
 *   v.cap
 *   vec_pop(v)                     // delete and return last elem
 *   vec_free(v)
 *   vec_reserve(v, 64)
 *   vec_clear(v)
 */

#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static inline size_t _vec_next_cap(size_t cap, size_t need) {
	if (cap == 0)
		cap = 4;
	while (cap < need)
		cap += cap / 2 + 1; /* ~1.5x growth */
	return cap;
}

#define VEC_DEFINE(T, Name)                                                    \
                                                                               \
	typedef struct {                                                           \
		T *data;                                                               \
		size_t len;                                                            \
		size_t cap;                                                            \
	} Name;                                                                    \
                                                                               \
	/* extend to given size */                                                 \
	static inline void Name##_reserve(Name *v, size_t min_cap) {               \
		if (v->cap >= min_cap)                                                 \
			return;                                                            \
		size_t new_cap = _vec_next_cap(v->cap, min_cap);                       \
		v->data = (T *)realloc(v->data, new_cap * sizeof(T));                  \
		v->cap = new_cap;                                                      \
	}                                                                          \
                                                                               \
	/* push to end */                                                          \
	static inline void Name##_push(Name *v, T val) {                           \
		Name##_reserve(v, v->len + 1);                                         \
		v->data[v->len++] = val;                                               \
	}                                                                          \
                                                                               \
	/* deletes and returns last element */                                     \
	static inline T Name##_pop(Name *v) { return v->data[--v->len]; }          \
                                                                               \
	/* insert to position, all others are shifted to the right */              \
	static inline void Name##_insert(Name *v, size_t idx, T val) {             \
		Name##_reserve(v, v->len + 1);                                         \
		memmove(v->data + idx + 1, v->data + idx, (v->len - idx) * sizeof(T)); \
		v->data[idx] = val;                                                    \
		v->len++;                                                              \
	}                                                                          \
                                                                               \
	/* remove on index others are shifted to left */                           \
	static inline void Name##_remove(Name *v, size_t idx) {                    \
		memmove(v->data + idx, v->data + idx + 1,                              \
				(v->len - idx - 1) * sizeof(T));                               \
		v->len--;                                                              \
	}                                                                          \
                                                                               \
	/* clear vec (without memory deallocation) */                              \
	static inline void Name##_clear(Name *v) { v->len = 0; }                   \
                                                                               \
	/* free memory */                                                          \
	static inline void Name##_free(Name *v) {                                  \
		free(v->data);                                                         \
		v->data = NULL;                                                        \
		v->len = 0;                                                            \
		v->cap = 0;                                                            \
	}

/* main typed vectors */
VEC_DEFINE(int, IntVec)
VEC_DEFINE(unsigned int, UIntVec)
VEC_DEFINE(long, LongVec)
VEC_DEFINE(float, FloatVec)
VEC_DEFINE(double, DoubleVec)
VEC_DEFINE(char, CharVec)
VEC_DEFINE(char *, StrVec)
VEC_DEFINE(void *, PtrVec)

/* default init */
#define vec_init(Name) ((Name){0})

/*
 * Generic functions
 */
#define vec_push(v, val)                                                       \
	_Generic((v),                                                              \
		IntVec: IntVec_push,                                                   \
		UIntVec: UIntVec_push,                                                 \
		LongVec: LongVec_push,                                                 \
		FloatVec: FloatVec_push,                                               \
		DoubleVec: DoubleVec_push,                                             \
		CharVec: CharVec_push,                                                 \
		StrVec: StrVec_push,                                                   \
		PtrVec: PtrVec_push)(&(v), (val))

#define vec_pop(v)                                                             \
	_Generic((v),                                                              \
		IntVec: IntVec_pop,                                                    \
		UIntVec: UIntVec_pop,                                                  \
		LongVec: LongVec_pop,                                                  \
		FloatVec: FloatVec_pop,                                                \
		DoubleVec: DoubleVec_pop,                                              \
		CharVec: CharVec_pop,                                                  \
		StrVec: StrVec_pop,                                                    \
		PtrVec: PtrVec_pop)(&(v))

#define vec_insert(v, idx, val)                                                \
	_Generic((v),                                                              \
		IntVec: IntVec_insert,                                                 \
		UIntVec: UIntVec_insert,                                               \
		LongVec: LongVec_insert,                                               \
		FloatVec: FloatVec_insert,                                             \
		DoubleVec: DoubleVec_insert,                                           \
		CharVec: CharVec_insert,                                               \
		StrVec: StrVec_insert,                                                 \
		PtrVec: PtrVec_insert)(&(v), (idx), (val))

#define vec_remove(v, idx)                                                     \
	_Generic((v),                                                              \
		IntVec: IntVec_remove,                                                 \
		UIntVec: UIntVec_remove,                                               \
		LongVec: LongVec_remove,                                               \
		FloatVec: FloatVec_remove,                                             \
		DoubleVec: DoubleVec_remove,                                           \
		CharVec: CharVec_remove,                                               \
		StrVec: StrVec_remove,                                                 \
		PtrVec: PtrVec_remove)(&(v), (idx))

#define vec_reserve(v, n)                                                      \
	_Generic((v),                                                              \
		IntVec: IntVec_reserve,                                                \
		UIntVec: UIntVec_reserve,                                              \
		LongVec: LongVec_reserve,                                              \
		FloatVec: FloatVec_reserve,                                            \
		DoubleVec: DoubleVec_reserve,                                          \
		CharVec: CharVec_reserve,                                              \
		StrVec: StrVec_reserve,                                                \
		PtrVec: PtrVec_reserve)(&(v), (n))

#define vec_clear(v)                                                           \
	_Generic((v),                                                              \
		IntVec: IntVec_clear,                                                  \
		UIntVec: UIntVec_clear,                                                \
		LongVec: LongVec_clear,                                                \
		FloatVec: FloatVec_clear,                                              \
		DoubleVec: DoubleVec_clear,                                            \
		CharVec: CharVec_clear,                                                \
		StrVec: StrVec_clear,                                                  \
		PtrVec: PtrVec_clear)(&(v))

#define vec_free(v)                                                            \
	_Generic((v),                                                              \
		IntVec: IntVec_free,                                                   \
		UIntVec: UIntVec_free,                                                 \
		LongVec: LongVec_free,                                                 \
		FloatVec: FloatVec_free,                                               \
		DoubleVec: DoubleVec_free,                                             \
		CharVec: CharVec_free,                                                 \
		StrVec: StrVec_free,                                                   \
		PtrVec: PtrVec_free)(&(v))

#define vec_foreach(v, it)                                                     \
	for (size_t _i = 0; _i < (v).len && ((it) = (v).data[_i], 1); _i++)
