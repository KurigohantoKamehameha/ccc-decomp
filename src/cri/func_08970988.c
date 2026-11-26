/* 0x08970988 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0,f4,f8,fC,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34; }; void func_089706F8(int, int*, int*, int*);
void func_08970988(struct S* s){ int e; int* q = &s->f30; int* p = &s->f2C; s->f8 = 0; s->fC = 0; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f30 = 0; s->f24 = 0; s->f20 = s->f28; e = 0; func_089706F8(s->f28, p, q, &e); if (e != 0) s->f0 = 6; s->f34 = e; }
