/* 0x08925434 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[8]; int *p; char pc[0x70 - 12]; int f70; int f74; };
extern "C" int func_08966F90(void);
extern "C" int *func_08925434(S *s){ if (((*s->p >> 8) & 0xFF) == 0) { int v = func_08966F90(); s->f70 = v; s->f74 = v; s->p++; } return s->p; }
