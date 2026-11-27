/* 0x08993290 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int D_08B6F500;
extern "C" int func_0896DC04(int);
struct _reent { int _errno; };
extern "C" int func_08993290(struct _reent *ptr, int a){ int ret; D_08B6F500 = 0; if ((ret = func_0896DC04(a)) == -1 && D_08B6F500 != 0) ptr->_errno = D_08B6F500; return ret; }
