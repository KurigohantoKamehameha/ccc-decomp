/* 0x089854E4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { char p[0x10]; void (*f10)(int); int f14; char q[0x1C]; int f34; int f38; int f3C; int f40; }; void func_08985F94(int); void func_08985EF8(int); void func_0898D2BC(void*, int, int);
void func_089854E4(struct S* s){ for (;;) { s->f40 = 1; if (s->f3C != 0) break; if (s->f10) s->f10(s->f14); func_08985F94(10); } if (s->f34) { func_08985EF8(s->f34); s->f34 = 0; } func_0898D2BC(s, 0, 0x48); }
