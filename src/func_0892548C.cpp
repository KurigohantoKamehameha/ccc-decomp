/* 0x0892548C — matches SNC 1.2.7503.0 -O2 CPP. */

struct S { char pad[8]; int *p; char pc[0x70 - 12]; int f70; int f74; };
extern "C" int func_08806D18(void);
extern "C" int *func_0892548C(S *s){ if (((*s->p >> 8) & 0xFF) == 5) { int v = func_08806D18(); s->f70 = v; s->f74 = v; s->p++; } return s->p; }

