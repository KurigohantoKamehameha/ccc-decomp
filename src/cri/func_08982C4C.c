#include "game/addr.h"

int func_08982C4C(const char* s, int* pos, int* len){ const char* p; int n = 0; if (s[*pos] == '/') (*pos)++; p = (const char*)(*pos + (Addr)s); for (;;) { char c = *p++; if (c == '/' || c == 0) break; n++; } *len = n; { int r = 1; if (n == 0) r = 0; return r; } }
