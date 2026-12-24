extern "C" {
#include "game/save.h"
#include "game/actor_motion.h"
typedef struct { int f0, f4; } R;
typedef struct { char p[0x80]; R *f80; } Model;

extern void LookAt_ApplyPendingSync(ActorMotion *);
extern int Model_FindBone(Model *, int);
extern void *Model_GetBoneMatrix(Model *, int);
extern void *memcpy(void *, const void *, unsigned int);
extern int LookAt_IsActive(ActorMotion *);
extern void LookAt_SyncBody(ActorMotion *);
extern void LookAt_ApplyBones(ActorMotion *, Model *);
extern void func_088115E0(ActorMotion *, Model *);
extern void func_088115E8(ActorMotion *, Model *);
void LookAt_UpdateBones(ActorMotion *s, Model *m)
{
    LookAt_ApplyPendingSync(s);
    if (m) {
        void *a, *b, *c;
        if (m->f80)
            s->f27C = m->f80->f4;
        a = Model_GetBoneMatrix(m, Model_FindBone(m, 4));
        b = Model_GetBoneMatrix(m, Model_FindBone(m, 2));
        c = Model_GetBoneMatrix(m, Model_FindBone(m, 3));
        if (a && b && c) {
            memcpy(((char *)&s->fD0), a, 0x40);
            memcpy(((char *)&s->f110), b, 0x40);
            memcpy(((char *)&s->f150), c, 0x40);
        }
    }
    if (!(g_GameState.flags & 8)) {
        if (!LookAt_IsActive(s))
            LookAt_SyncBody(s);
        else
            LookAt_ApplyBones(s, m);
    } else {
        func_088115E0(s, m);
        func_088115E8(s, m);
    }
}
}
