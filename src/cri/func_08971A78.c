/* 0x08971A78 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct X { char p[0x20]; int f20; }; struct Y { char p[0x1C]; int f1C; };
struct N { int f0; struct N* f4; struct N* f8; char p0[0x18 - 0xC]; int f18; char p1[0x20 - 0x1C]; int f20; char p2[0x3C - 0x24]; struct Y* f3C; };
struct X* func_08974404(int); int func_08971888(struct N*); void func_0896F0D4(struct N*, int); void func_0896F03C(struct N*, int);
int func_08971A78(struct N* n, int arg){
 int cnt = 0;
 if (n == 0) return 0;
 if (n->f20 == 0) return 0;
 do {
  struct N* cur = n; struct X* x = 0;
  n = n->f4;
  if (cur->f20 == 0) break;
  if (cur->f8) cnt += func_08971A78(cur->f8, arg);
  if (cur->f18 == 4) x = func_08974404(cur->f3C->f1C);
  else if (cur->f18 == 5) cnt += func_08971888(cur);
  else continue;
  if (x && x->f20 == 0) { func_0896F0D4(cur->f8, arg); cnt++; func_0896F03C(cur, arg); }
 } while (n);
 return cnt; }
