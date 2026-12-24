extern "C" int rand(void);
extern "C" void *memset(void *, int, unsigned);

struct __attribute__((aligned(16))) Position {
    float x, y, z;
    Position() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct ActorState {
    char pad00[0x344];
    int state, count;
    char pad34C[4];
    Position first;
    float range;
    char pad364[12];
    Position second;
    char pad380[16];
    Position third;
    int ids[3], timer;
    float distance;
    char pad3B4[8];
    int pauseTime, aiCycleWait, aiCycleActive, f3C8, autoBattleTimer, aiTimer, delay;
    char pad3D8[8];
};

extern "C" void Actor_InitAiScript(ActorState *);

struct Random {
    unsigned state;
    Random() : state(rand()) {}
    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

extern "C" void Actor_ResetAi(ActorState *actor)
{
    memset((char *)actor + 0x260, 0, 0x180);
    actor->count = 0;
    Position zero;
    actor->first = zero;
    actor->third = zero;
    actor->second = zero;
    actor->ids[0] = -1;
    actor->ids[1] = -1;
    actor->ids[2] = -1;
    actor->state = 0;
    actor->range = 5.0f;
    actor->distance = 15.0f;
    actor->pauseTime = 0;
    actor->timer = 0;
    actor->aiCycleWait = 0;
    actor->aiCycleActive = 0;
    actor->f3C8 = 0;
    actor->autoBattleTimer = 0;
    actor->aiTimer = 0;
    Random random;
    actor->delay = random.Next() % 900 + 900;
    Actor_InitAiScript(actor);
}
