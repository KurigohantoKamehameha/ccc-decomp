#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/actor_funcs.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} V(const Vec3WA &o) : x(o.x), y(o.y), z(o.z) {} };

struct Cam { char _0[0x330]; V target, eye; };
extern "C" { extern Cam *g_Camera;}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" int BattleUnit_GetTurnTargetPos(BattleUnit *unit, int k, V *o)
{
    V *pa;
    int r = 0;
    V c;
    V *pc = &c;
    switch (k)
    {
    case 0:
        break;
    case 1:
        {
            BattleUnit *u = unit->foe;
            if (u)
            {
                V t(u->position);
                *o = t;
                r = 1;
            }
            break;
        }
    case 2:
        {
            int j = -1;
            Battle *b = Battle_Get();
            if (b)
            {
                int e = unit->side;
                if (e == 0 && b->units.At(2))
                    j = 2;
                else
                    if (e == 1 && b->units.At(3))
                        j = 3;
                    else
                        if (2 == e && b->units.At(0))
                            j = 0;
                        else
                            if (e == 3 && b->units.At(1))
                                j = 1;
            }
            if (j != -1)
            {
                BattleUnit *u;
                u = b->units.At(j);
                V t(u->position);
                *o = t;
                r = 1;
            }
            break;
        }
    case 3:
        *o = *(V *)&unit->turnPoint;
        r = 1;
        break;
    case 4:
        {
            BattleUnit *w = unit;
            V *q = (V *)Actor_BackupPos(unit->actor);
            V a(*q);
            pa = &a;
            V b(w->position);
            V *pb = &b;
            if (!(a.x == b.x && a.y == b.y && a.z == b.z))
            {
                *o = b;
                r = 1;
            }
            break;
        }
    case 5:
        Copy(c, g_Camera->eye);
        *o = c;
        r = 1;
        break;
    case 6:
        Copy(c, g_Camera->target);
        *o = c;
        r = 1;
        break;
    }
    return r;
}
