#include "game/funcs.h"
#include "game/actor_funcs.h"

struct Packet {
    unsigned char a;
    int b, c, d;
    void *skill;
    int f14, f18, f1C;
    unsigned char f20;
    int f24, f28, f2C, f30, f34, f38;
    float f3C;
    int f40;

    Packet()
    {
        d = -1;
        c = -1;
        a = 0;
        f18 = 0;
        f14 = 0;
        f1C = 0;
        f20 = 0;
        f40 = 0;
        f38 = 0;
        f34 = 0;
        f30 = 0;
        f2C = 0;
        f28 = 0;
        f24 = 0;
        f3C = 0;
    }
};

extern "C" int FieldStatus_IsKnownType(int);
extern "C" void FieldStatus_Add(void *, int, int, int);
extern "C" void Actor_ApplyFieldEffect(Packet *);

extern "C" int Player_UseSkill(void *skill, int arg)
{
    Actor_FindByKind(0);
    Packet p;
    int one = 1;
    p.b = one;
    p.skill = skill;
    if (FieldStatus_IsKnownType(SkillData_Get12((int)(skill))))
        FieldStatus_Add(skill, SkillData_Get12((int)(skill)), arg, 1);
    Actor_ApplyFieldEffect(&p);
    return one;
}
