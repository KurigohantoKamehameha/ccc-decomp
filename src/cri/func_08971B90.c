#include "game/ref.h"
#include "game/addr.h"

struct N { REF(struct N) f0; REF(struct N) f4; char p[0x18]; int f20; char q[0xC]; int f30; }; struct L { REF(struct N) head; }; struct G { char p[4]; REF(struct N) f4; REF(struct N) f8; char q[0xC]; int f18; char r[4]; int f20; char s[0x18]; REF(struct L) f3C; }; extern REF(struct G) D_08AF0D30;
int func_0896F1FC(struct N*); void func_0896F0D4(Addr, Addr); void func_0896F03C(void*, Addr); int func_08971A78(struct N*, int);
int func_08971B90(struct N* s, Addr a){ if (func_0896F1FC(s) != 0) return 0; if (((int*)s)[6] == 0) return 0; func_0896F0D4(((int*)s)[2], a); func_0896F03C(s, a); while (func_08971A78(D_08AF0D30->f8, 0) != 0) ; return 1; }
