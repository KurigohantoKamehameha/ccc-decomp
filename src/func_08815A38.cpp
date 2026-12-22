struct Vec { float x, y, z; int w; };
struct AVec { float x, y, z; int w; } __attribute__((aligned(16)));
struct Eq;
struct Actor { char p00[0x14]; int f14; char p18[4]; int flags; char p20[0x910]; Actor *f930, *f934; char p938[0x20]; int f958; char p95C[0x1230]; Eq *eq; int f1B90; };
struct S { int f0; Actor *actor; char slot[0x40]; int kind; char p[4]; Vec pos, rot; char q[0xC]; int f7C; char r[0x2C]; unsigned char fAC, fAD; };
struct GS { int f0, flags; char p[0x14]; int scene; };
extern "C" {
extern GS g_GameState;
extern float D_08B29650, D_08B29654, D_08B29658;
extern int D_08B2965C;
void Actor_GetPos(Actor *, AVec *); void Actor_SetPosVec(Actor *, const void *); void Actor_SetRotY(Actor *, float); void Actor_SetRotationVec(Actor *, const void *); float Actor_GetYaw(Actor *);
void *Chara_GetSlot(int); void *memcpy(void *, const void *, unsigned); Actor *Actor_FindByKind(int); void func_0882A074(Actor *);
int func_0896B24C(int); float func_08988F74(float); float func_08988E4C(float); void func_08827DC8(Actor *, int, int); void func_08829348(Actor *, int, Eq *, int); void func_08827D2C(Actor *, int); void func_088217C8(void *, int);
void func_08815A38(S *s)
{
    if ((g_GameState.flags & 0x40) || func_0896B24C(g_GameState.scene)) {
        if (s->actor) {
            Actor *o = 0;
            if (s->kind == 1)
                o = Actor_FindByKind(0);
            else if (s->kind == 3)
                o = Actor_FindByKind(2);
            if (o) {
                AVec p;
                float yaw = Actor_GetYaw(o);
                if (s->kind == 1 && (g_GameState.flags & 0x800) && D_08B2965C) {
                    p.x = D_08B29650;
                    p.y = D_08B29654;
                    p.z = D_08B29658;
                    D_08B2965C = 0;
                    g_GameState.flags &= ~0x800;
                } else {
                    Actor_GetPos(o, &p);
                    p.x -= func_08988F74(yaw) * 1.5f;
                    p.z -= func_08988E4C(yaw) * 1.5f;
                }
                s->actor->f930 = o;
                o->f934 = s->actor;
                Actor_SetPosVec(s->actor, &p);
                Actor_SetRotY(s->actor, yaw);
                s->actor->flags |= 0x10000;
                s->actor->f958 = 4;
            }
        }
        memcpy(s->slot, Chara_GetSlot(s->f7C), 0x20);
        if (s->fAC)
            Actor_SetPosVec(s->actor, &s->pos);
        if (g_GameState.flags & 0x40)
            func_08827DC8(s->actor, 1, 0);
        else
            func_08827DC8(s->actor, 0, 0);
        if (s->actor->f14 == 0x26) {
            s->actor->f1B90 = 0x40;
            func_08829348(s->actor, 1, s->actor->eq, 1);
            func_08827D2C(s->actor, 0);
            func_08827DC8(s->actor, 1, 0);
        }
        s->actor->flags |= 0x801000;
        func_0882A074(s->actor);
    } else {
        if (g_GameState.scene == 0x20 || g_GameState.scene == 0x21) {
            if (s->actor) {
                Actor *o = 0;
                if (s->kind == 1)
                    o = Actor_FindByKind(0);
                if (o) {
                    s->actor->f930 = o;
                    o->f934 = s->actor;
                    s->actor->flags |= 0x10000;
                    s->actor->f958 = 4;
                }
                func_08827DC8(s->actor, 0, 0);
                s->actor->flags |= 0x801000;
            }
        } else {
            void *q = Chara_GetSlot(s->f7C);
            func_08827DC8(s->actor, 0, 0);
            if (q)
                func_088217C8(q, 0);
        }
        memcpy(s->slot, Chara_GetSlot(s->f7C), 0x20);
        if (s->fAC)
            Actor_SetPosVec(s->actor, &s->pos);
        if (s->fAD)
            Actor_SetRotationVec(s->actor, &s->rot);
        g_GameState.flags &= ~0x800;
    }
}
}
