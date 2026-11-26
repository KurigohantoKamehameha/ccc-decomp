/* 0x0897CEE0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S; typedef void (*CB)(int, struct S*, int, int, long long, int);
struct S { int f0; int f4; char p0[4]; int fC; char p1[4]; int f14; char p2[8]; int f20; char p3[0x58 - 0x24]; int f58; char p4[0x64 - 0x5C]; signed char f64, f65, f66, f67, f68, f69, f6A, f6B; char p5[0x74 - 0x6C]; CB f74; int f78; };
extern int D_08AF1504; void func_089789C0(int, int); int func_0897D18C(struct S*);
int func_0897CEE0(struct S* s){
 int doit = 0;
 if (s->f66) doit = 1; else if (s->f6B && s->f64) doit = 1;
 if (doit) {
  if (D_08AF1504) return 0;
  if (s->f74) s->f74(s->f78, s, 5, s->f20, 0, 0);
  func_089789C0(s->f0, s->f4);
  if (s->f74) s->f74(s->f78, s, 6, s->f20, 0, 0);
  s->f4 = 0; s->f6B = 0;
 }
 if (s->f64) { s->fC = 7; s->f14 = 3; }
 else if (s->f68) s->fC = 4;
 else if (s->f69) s->fC = 5;
 else { s->f58 = func_0897D18C(s); s->fC = 6; }
 return 0; }
