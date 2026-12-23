extern "C" {
#include "game/actor.h"
#include "game/funcs.h"
#include "game/vec.h"

extern "C" Actor *Actor_FindByKind(int);



extern int g_Sound;
int func_08805724(int);
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3A *);
void Sound_PlaySeAtPos(int, int, Vec3A *, float, float, float, float);
void Actor_SetPosVec(Actor *, Vec3A *);
void func_0882A3C8(Actor *, int);
void func_08808CC4(Actor *);
void func_0880BAC0(Actor *, int, int, int, int);
void func_088178F0(Actor *, int, int);
int Chara_GetMaxHp(Actor *);
void func_08826D0C(Actor *, int);
int Chara_GetHp(Actor *);
void func_088271B0(Actor *, int);

static inline void PlaySpawnSound(Vec3A &origin, const Vec3A *position)
{
    if (position) origin = *position;
    Sound_PlaySeAtPos(g_Sound, 63, &origin, 5.0f, 24.0f, 1.0f, 0.0f);
}

void func_08829E4C(Actor *actor)
{
    if (Flag_Get(73)) return;
    if (!(actor->flags & 0x40000000)) return;
    if (actor->f78 == -1 || func_08805724(actor->f78)) return;
    if (--actor->f74 > 0) return;
    Actor *player = Actor_FindByKind(0);
    if (player) {
        Vec3A delta, origin, diff;
        Vfpu_Vec3Sub(&diff, &player->position, &actor->spawnPos);
        delta.x = diff.x;
        delta.y = diff.y;
        delta.z = diff.z;
        float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 64.0f) {
            actor->f74 = 0;
            return;
        }
        if (distance < 144.0f) {
            PlaySpawnSound(origin, &actor->spawnPos);
        }
    }
    Actor_SetPosVec(actor, &actor->spawnPos);
    func_0882A3C8(actor, 0);
    func_08808CC4(actor);
    actor->flags &= ~0x40000080u;
    func_0880BAC0(actor, 10, 3, 0, -1);
    func_088178F0(actor, 0, 0);
    func_08826D0C(actor, Chara_GetMaxHp(actor));
    func_088271B0(actor, Chara_GetHp(actor));
    actor->f70 = 5;
    actor->fE4 = 0;
    actor->flags |= 0x2000;
    *((unsigned *)actor->model) &= ~4u;
}
}
