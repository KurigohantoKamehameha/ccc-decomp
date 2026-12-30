#include "game/unsized.h"
struct _reent { int _errno; int _stdin; int _stdout; int _stderr; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" char D_08A25F6C[UNSIZED];
extern "C" char *__0FKerror_text6Nan_error_code(int);
extern "C" int fprintf(int, const char *, ...);
extern "C" void func_08988028(int sig){ fprintf(D_08A2BCA4->_stderr, D_08A25F6C, __0FKerror_text6Nan_error_code(1), __0FKerror_text6Nan_error_code(sig)); }
