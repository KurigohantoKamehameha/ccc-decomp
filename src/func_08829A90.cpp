extern "C" {
struct __attribute__((aligned(16))) Vec { float x, y, z; int w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct Actor { char p[0xC]; int kind; char q[4]; int f14, f18; char r[0x974]; char name[4]; };
struct N { Actor *data; N *next; };
struct Mgr { char p[0x2520]; N head; };
extern Mgr g_ActorMgr;
void Actor_GetPos(Actor *, Vec *);
int strcmp(const char *, const char *);
int func_0882171C(Actor *, int);
int func_08821E64(int);
int func_08822230(Actor *, Actor *);
void *func_089617B4(void);
int func_08918F5C(void *, Vec *, Vec *);
void Vfpu_Vec3Sub(Vec *, Vec *, Vec *);
float Vfpu_Sqrtf(float);
}
struct VC : Vec { VC(float a, float b, float c) { x = a; y = b; z = c; } };
inline void SubTo(Vec &o, const Vec &a, const Vec &b) { V3 r; Vfpu_Vec3Sub((Vec *)&r, (Vec *)&a, (Vec *)&b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" Actor *func_08829A90(Actor *self, float *out, int team, const char *name)
{
    Actor *best = 0;
    float bestDist = 99999.9f;
    Vec pos, p, d;
    Actor_GetPos(self, &pos);
    for (N *n = g_ActorMgr.head.next; n != &g_ActorMgr.head; n = n->next) {
        Actor *b_a = n->data;
        if (self->f18 == 1 && (b_a->kind == 2 || b_a->kind == 3))
            continue;
        if (name && strcmp(b_a->name, name))
            continue;
        float dist;
        if (!func_0882171C(b_a, 0))
            continue;
        if (!func_08821E64(b_a->f14))
            continue;
        if (team != -1 && func_08822230(self, b_a) != team)
            continue;
        Actor_GetPos(b_a, &p);
        int c = func_08918F5C(func_089617B4(), &pos, &p);
        if (c == -1 || c < 4) {
            Vec u;
            Vec *pu = &u;
            SubTo(u, pos, p);
            d = u;
            dist = Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        } else
            dist = c * 4;
        if (dist > bestDist)
            continue;
        best = b_a;
        bestDist = dist;
    }
    if (out)
        *out = bestDist;
    return best;
}
