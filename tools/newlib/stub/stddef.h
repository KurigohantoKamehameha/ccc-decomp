#ifndef _STUB_STDDEF
#define _STUB_STDDEF
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef int wchar_t;
#ifndef NULL
#define NULL 0
#endif
#define offsetof(t, m) ((size_t)&((t *)0)->m)
#endif
#if defined(__need_wint_t) && !defined(_STUB_WINT)
#define _STUB_WINT
typedef unsigned int wint_t;
#endif
#undef __need_wint_t
#undef __need_size_t
#undef __need_wchar_t
#undef __need_NULL
#undef __need_ptrdiff_t
