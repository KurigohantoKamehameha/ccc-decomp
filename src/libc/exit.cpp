/* 0x0898C750 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct _atexit { struct _atexit *_next; int _ind; void (*_fns[32])(void); };
struct _reent { char pad[0x3C]; void (*__cleanup)(struct _reent *); char pad2[0x148 - 0x40]; struct _atexit *_atexit; struct _atexit _atexit0; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" void func_0896DB1C(int);
extern "C" void exit(int code){ struct _atexit *p; int n; for (p = D_08A2BCA4->_atexit; p; p = p->_next) for (n = p->_ind; --n >= 0;) (*p->_fns[n])(); if (D_08A2BCA4->__cleanup) (*D_08A2BCA4->__cleanup)(D_08A2BCA4); func_0896DB1C(code); }
