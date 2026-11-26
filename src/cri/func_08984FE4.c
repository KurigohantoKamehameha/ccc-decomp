/* 0x08984FE4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A25508[1]; void func_089848EC(int, const char*); struct S { int f0, f4, f8, fC, f10; char* f14; };
void func_08984FE4(struct S* s, int a){ char* p = s->f14 + (a - s->f10) / s->f0; if (*p == 0) { func_089848EC(0, D_08A25508); return; } *p = 0; s->f8--; }
