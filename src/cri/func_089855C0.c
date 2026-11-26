/* 0x089855C0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_0898609C(void);
struct S { int (*f0)(int); int f4; void (*f8)(int); int fC; char p[0xC]; void (*f1C)(int); int f20; void (*f24)(int); int f28; char q[0xC]; int f38; int f3C; int f40; int f44; };
void func_089855C0(struct S* s){
 int done = 0;
 s->f44 = func_0898609C(); s->f38 = 1;
 if (s->f1C) s->f1C(s->f20);
 for (;;) {
  if ((s->f40 | done) == 0) { if (s->f8) s->f8(s->fC); }
  if (s->f40 != 0) break;
  if (s->f0) done = s->f0(s->f4);
 }
 if (s->f24) s->f24(s->f28);
 s->f3C = 1; }
