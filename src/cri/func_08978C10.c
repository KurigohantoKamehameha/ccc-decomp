#include "game/addr.h"
int func_08978C68(Addr, int*);
int func_08978C10(int a, int* out){ int t; int r = func_08978C68(a, &t); switch (t) { case 0: case 1: case 2: *out = 0; break; case 3: *out = 7; break; default: *out = -1; break; } return r; }
