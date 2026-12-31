#include "game/ref.h"
#include "game/addr.h"

struct X { char p[0x20]; int f20; }; struct Y { char p[0x1C]; int f1C; };
struct N { int f0; REF(struct N) f4; REF(struct N) f8; char p0[0x18 - 0xC]; int f18; char p1[0x20 - 0x1C]; int f20; char p2[0x3C - 0x24]; REF(struct Y) f3C; };
struct X* func_08974404(Addr); int func_08971888(struct N*); void func_0896F0D4(struct N*, Addr); void func_0896F03C(struct N*, Addr);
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
