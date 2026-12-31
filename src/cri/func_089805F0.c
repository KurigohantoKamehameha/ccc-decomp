#include "game/addr.h"
struct S { int f0, f4, f8, fC, f10; char p[0x24]; long long f38; long long f40; char q[0xC]; signed char f54; char r[3]; signed char f58; char t[3]; int f5C; }; void func_08978954(Addr, int, int);
int func_089805F0(struct S* s){ if (s->f58 && s->f5C) func_08978954(s->f0, s->f10, s->f5C); if (s->f54) s->f8 = 7; else { s->f8 = 6; s->f40 = s->f38; } return 0; }
