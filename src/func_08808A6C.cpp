#include "game/funcs.h"
#include "game/actor.h"
inline void *operator new(unsigned n) { return Mem_New(n); }

struct Pack;
extern "C" void func_08808754(Pack *);
struct Pack {
    char data[0xC0];
    Pack() { func_08808754(this); }
};



extern "C" void func_0880B4AC(Actor *, int, int);
extern "C" void func_0880B4F8(Actor *, int, int, int);
extern "C" void func_0880B550(Actor *, int, int);
extern "C" void Actor_SetAccessoryFlags(Actor *, int, int);
extern "C" void func_08813454(int, Actor *);
extern "C" void func_08813640(int, Actor *);
extern "C" void Chara_SetDeathTextures(void *, int);

extern "C" void func_08808A6C(Actor *actor, int mode, int a, int b, int extra,
                              int first, int second, int x, int y)
{
    switch (mode) {
    case 0:
        actor->f9E4 = new Pack;
        func_0880B4AC(actor, a, b);
        func_0880B550(actor, first, second);
        Actor_SetAccessoryFlags(actor, x, y);
        func_08813454(first, actor);
        func_08813640(second, actor);
        break;
    case 1:
        actor->f9E4 = new Pack;
        func_0880B4F8(actor, a, b, extra);
        func_0880B550(actor, first, second);
        Actor_SetAccessoryFlags(actor, x, y);
        func_08813454(first, actor);
        func_08813640(second, actor);
        break;
    }
    if (actor->fA9C >= 2 && actor->fA9C < 4)
        Chara_SetDeathTextures(actor->textures, 0);
}
