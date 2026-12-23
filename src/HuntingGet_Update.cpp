#include "game/pad.h"
struct Mob {
    unsigned int flags;
    void *parts;
};
struct Area {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x13];
    Mob *mob;
    unsigned int flags;
    char pad50[4];
    int state;
    int step;
};
struct Ctl { char pad[0x4C]; unsigned int flags; };

extern "C" Ctl *D_08A29438;
inline bool Idle() { return g_Pad.btn[9].pressed == 0; }
extern "C" int Pak_PendingCount(void);
extern "C" void Hunting_LoadAssets2(Area *);
extern "C" int HuntingGet_GetMotion(Area *, int);
extern "C" void Mob_Play(Mob *, int, int, int);
extern "C" void func_088E6D64(Mob *);
extern "C" void func_088E48E4(void *, int, int, int);
extern "C" void HuntingGet_PlaySe(Area *);

extern "C" void HuntingGet_Update(Area *a)
{
    switch (a->state) {
    case 0:
        if (Pak_PendingCount()) return;
        Hunting_LoadAssets2(a);
        a->state = 10;
    case 10:
        switch (a->step) {
        case 10:
            Mob_Play(a->mob, -1, HuntingGet_GetMotion(a, 0), 0);
            a->step = 11;
            break;
        case 11:
            if (a->mob->flags & 2) a->step = 12;
            break;
        case 12: {
            bool go = false;
            if (Idle() && !(a->flags & 1)) go = true;
            if (D_08A29438->flags & 2) go = true;
            if (go) {
                Mob_Play(a->mob, -1, HuntingGet_GetMotion(a, 1), 0);
                a->step = 13;
            }
            break;
        }
        case 13:
            if (a->mob->flags & 2) {
                a->done = 1;
                a->state = 20;
                return;
            }
            break;
        }
        func_088E6D64(a->mob);
        func_088E48E4(a->mob->parts, 0, 0, 0);
        if (a->step == 11) HuntingGet_PlaySe(a);
        break;
    }
}
