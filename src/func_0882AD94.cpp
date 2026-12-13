extern "C" int rand(void);

namespace {

struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

}

struct Actor {
    char pad[0xC];
    int state;
    char pad10[0xC];
    unsigned int flags;
    char pad20[0x914];
    Actor *parent;
};
extern "C" int func_08966F90(void);
extern "C" int func_0882AD94(Actor *actor)
{
    if (actor->state) {
        return 0;
    }
    unsigned int flags = actor->flags;
    if (!(flags & 0x14000)) {
        return 0;
    }
    if ((flags & 0x4000) && !actor->parent) {
        return 0;
    }
    if (func_08966F90() & 0x20) {
        return 1;
    }
    Random random;
    if (random.Next() % 30 < 10) {
        return 1;
    }
    return 0;
}
