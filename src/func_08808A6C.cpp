#include "game/funcs.h"
inline void *operator new(unsigned n) { return Mem_New(n); }

struct Pack;
extern "C" void func_08808754(Pack *);
struct Pack {
    char data[0xC0];
    Pack() { func_08808754(this); }
};

struct Actor {
    char pad[0x8E8];
    int id;
    char gap[0x9E4 - 0x8EC];
    Pack *pack;
    char tail[0xA9C - 0x9E8];
    int kind;
};

extern "C" void func_0880B4AC(Actor *, int, int);
extern "C" void func_0880B4F8(Actor *, int, int, int);
extern "C" void func_0880B550(Actor *, int, int);
extern "C" void Actor_SetAccessoryFlags(Actor *, int, int);
extern "C" void func_08813454(int, Actor *);
extern "C" void func_08813640(int, Actor *);
extern "C" void Chara_SetDeathTextures(int, int);

extern "C" void func_08808A6C(Actor *actor, int mode, int a, int b, int extra,
                              int first, int second, int x, int y)
{
    switch (mode) {
    case 0:
        actor->pack = new Pack;
        func_0880B4AC(actor, a, b);
        func_0880B550(actor, first, second);
        Actor_SetAccessoryFlags(actor, x, y);
        func_08813454(first, actor);
        func_08813640(second, actor);
        break;
    case 1:
        actor->pack = new Pack;
        func_0880B4F8(actor, a, b, extra);
        func_0880B550(actor, first, second);
        Actor_SetAccessoryFlags(actor, x, y);
        func_08813454(first, actor);
        func_08813640(second, actor);
        break;
    }
    if (actor->kind >= 2 && actor->kind < 4)
        Chara_SetDeathTextures(actor->id, 0);
}
