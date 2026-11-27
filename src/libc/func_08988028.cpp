/* 0x08988028 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct _reent { int _errno; int _stdin; int _stdout; int _stderr; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" char D_08A25F6C[1];
extern "C" char *func_08987F8C(int);
extern "C" int fprintf(int, const char *, ...);
extern "C" void func_08988028(int sig){ fprintf(D_08A2BCA4->_stderr, D_08A25F6C, func_08987F8C(1), func_08987F8C(sig)); }
