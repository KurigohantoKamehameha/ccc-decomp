extern "C" {
#include "game/actor.h"
#include "game/funcs.h"

struct __attribute__((aligned(16))) Position {
    float x, y, z;
};

struct SpawnActor {
    char pad00[0x1C];
    unsigned flags;
    char pad20[0x50];
    int state, timer, flag;
    char pad7C[0xE4 - 0x7C];
    int counter;
    char padE8[0x350 - 0xE8];
    Position home;
    char pad360[0x8DC - 0x360];
    unsigned *status;
};

extern int g_Sound;
int func_08805724(int);
void Vfpu_Vec3Sub(Position *, const Vec3 *, const Position *);
void func_0891205C(int, int, Position *, float, float, float, float);
void Actor_SetPosVec(SpawnActor *, Position *);
void func_0882A3C8(SpawnActor *, int);
void func_08808CC4(SpawnActor *);
void func_0880BAC0(SpawnActor *, int, int, int, int);
void func_088178F0(SpawnActor *, int, int);
int Chara_GetMaxHp(SpawnActor *);
void func_08826D0C(SpawnActor *, int);
int Chara_GetHp(SpawnActor *);
void func_088271B0(SpawnActor *, int);

static inline void PlaySpawnSound(Position &origin, const Position *position)
{
    if (position) origin = *position;
    func_0891205C(g_Sound, 63, &origin, 5.0f, 24.0f, 1.0f, 0.0f);
}

void func_08829E4C(SpawnActor *actor)
{
    if (Flag_Get(73)) return;
    if (!(actor->flags & 0x40000000)) return;
    if (actor->flag == -1 || func_08805724(actor->flag)) return;
    if (--actor->timer > 0) return;
    Actor *player = Actor_FindByKind(0);
    if (player) {
        Position delta, origin, diff;
        Vfpu_Vec3Sub(&diff, &player->target, &actor->home);
        delta.x = diff.x;
        delta.y = diff.y;
        delta.z = diff.z;
        float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 64.0f) {
            actor->timer = 0;
            return;
        }
        if (distance < 144.0f) {
            PlaySpawnSound(origin, &actor->home);
        }
    }
    Actor_SetPosVec(actor, &actor->home);
    func_0882A3C8(actor, 0);
    func_08808CC4(actor);
    actor->flags &= ~0x40000080u;
    func_0880BAC0(actor, 10, 3, 0, -1);
    func_088178F0(actor, 0, 0);
    func_08826D0C(actor, Chara_GetMaxHp(actor));
    func_088271B0(actor, Chara_GetHp(actor));
    actor->state = 5;
    actor->counter = 0;
    actor->flags |= 0x2000;
    *actor->status &= ~4u;
}
}
