/* 0x08984CA0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
extern char D_08A254BC[1]; void func_089848EC(int, const char*); void func_08984744(void*);
struct S { int f0; int f4; char p[0xC]; signed char* f14; void* f18; };
void func_08984CA0(struct S* s){ int i; for (i = 0; i < s->f4; i++) { if (s->f14[i]) break; } if (i != s->f4) func_089848EC(0, D_08A254BC); if (s->f18) { func_08984744(s->f18); s->f18 = 0; } }
