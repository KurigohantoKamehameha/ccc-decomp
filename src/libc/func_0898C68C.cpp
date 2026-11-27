/* 0x0898C68C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct _atexit { struct _atexit *_next; int _ind; void (*_fns[32])(void); };
struct _reent { char pad[0x3C]; void (*__cleanup)(struct _reent *); char pad2[0x148 - 0x40]; struct _atexit *_atexit; struct _atexit _atexit0; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" void *malloc(unsigned);
extern "C" int func_0898C68C(void (*fn)(void)){ struct _atexit *p; if ((p = D_08A2BCA4->_atexit) == 0) D_08A2BCA4->_atexit = p = &D_08A2BCA4->_atexit0; if (p->_ind >= 32) { if ((p = (struct _atexit *) malloc(sizeof *p)) == 0) return -1; p->_ind = 0; p->_next = D_08A2BCA4->_atexit; D_08A2BCA4->_atexit = p; } p->_fns[p->_ind++] = fn; return 0; }
