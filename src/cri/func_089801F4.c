/* 0x089801F4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void func_089788F4(int, int, int*); int func_08978928(int, int); int func_08978984(int, int, int, int, int*); void func_08985F94(int);
struct S { int f0; int f4; int f8; int fC; int f10; char p[0x55 - 0x14]; signed char f55, f56; char q[0x5C - 0x57]; int f5C; };
int func_089801F4(struct S* s){
 int st; int r;
 if (s->f4) { s->f8 = 2; return 1; }
 if (s->f55) { func_089788F4(s->f0, s->f10, &st); r = st; if (r == 0) { s->f8 = 7; return 0; } }
 if (s->f56) {
  r = func_08978928(s->f0, s->f10);
  if (r == -2) { func_08985F94(10); return 0; }
  if (r == 0) s->f8 = 6; else s->f8 = 7;
  return 0;
 }
 if (s->f5C) { func_089788F4(s->f0, s->f5C, &st); r = st; if (r) func_08978928(s->f0, s->f5C); }
 r = func_08978984(s->f0, s->f10, 4, 1, &s->f4);
 if (r == -2) { func_08985F94(10); return 0; }
 if (r != 0 || s->f4 == 0) s->f8 = 7; else s->f8 = 2;
 return 0; }
