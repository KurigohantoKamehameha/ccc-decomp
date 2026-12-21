extern "C" {
#include "game/battle.h"
struct P { int f0; char p4[0x10]; int f14; int kind; char p1C[0x34]; int f50; char p54[0x11FC]; int f1250, f1254; };
int func_08866618(P *, int);
void func_088570F4(int, int, int, int, int, int, int);
void func_08857C98(int, P *);
inline bool Busy(int *f) { return (*f & 8) || (*f & 0x10); }
int func_08869624(P *p, int a, int b, int c, int d)
{
    if (a >= 0 && func_08866618(p, d)) {
        if (!((p->kind == 0x17 || p->kind == 0x19 || p->kind == 0x16) && p->f50 == 0x1F)
            && !((p->kind == 0x24 || p->kind == 0x25 || p->kind == 0x26) && p->f50 == 0x1B)
            && !(p->kind == 0x17 && p->f50 == 0x1F)
            && !(p->kind == 0x11 && (p->f50 == 0x1A || p->f50 == 0x1B))
            && !(p->kind == 0x14 && p->f50 == 0x19)
            && !(p->kind == 0x27 && p->f50 == 0x1F)) {
            Battle *battle = Battle_Get();
            if (battle)
                func_088570F4(battle->f3E0, p->f14, p->f1250, a, b, c, p->f1254);
        }
        Battle *battle = Battle_Get();
        if (battle && !Busy(battle->f330))
            func_08857C98(battle->f3E0, p);
    }
    return 0;
}
}
