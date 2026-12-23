extern "C" {
#include "game/save.h"
typedef struct { int f0, f4; } R;
typedef struct { char p[0x80]; R *f80; } Model;
typedef struct { char p[0xD0]; char a[0x40], b[0x40], c[0x40]; char q[0xEC]; int f27C; } S;
extern void LookAt_ApplyPendingSync(S *);
extern int Model_FindBone(Model *, int);
extern void *Model_GetBoneMatrix(Model *, int);
extern void *memcpy(void *, const void *, unsigned int);
extern int LookAt_IsActive(S *);
extern void LookAt_SyncBody(S *);
extern void LookAt_ApplyBones(S *, Model *);
extern void func_088115E0(S *, Model *);
extern void func_088115E8(S *, Model *);
void LookAt_UpdateBones(S *s, Model *m)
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
            memcpy(s->a, a, 0x40);
            memcpy(s->b, b, 0x40);
            memcpy(s->c, c, 0x40);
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
