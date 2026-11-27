/* 0x0898C338 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct _reent { int _errno; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" int *__errno(void){ return &D_08A2BCA4->_errno; }
