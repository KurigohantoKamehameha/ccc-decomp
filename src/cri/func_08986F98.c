/* 0x08986F98 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
struct E { int a, h; }; struct S { int f0; char p[0x30]; int f34; struct E e[4]; int f58; int f5C; }; void func_089870A0(int, int); void func_08987B04(struct S*, int);
void func_08986F98(struct S* s){ int h = s->f0; int i; if ((s->f34 != 0) & (h != 0)) func_089870A0(h, s->f5C); for (i = 0; i < 4; i++) { if (s->e[i].h) func_08987B04(s, i); } func_089870A0(h, s->f58); }
