struct __attribute__((aligned(16))) Vec { float x, y, z; int w; }; struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct Actor { char p[0x18]; int side; int flags; char q[0x20]; int f40, f44, f48; char r[0x9D4]; Vec pos; };
struct Node { Actor *actor; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
extern "C" {
extern Group g_ActorMgr[4];
int func_0882171C(Actor *, int);
void Vfpu_Vec3Sub(V3 *, const Vec *, const Vec *);
float Vfpu_Sqrtf(float);
}
inline void SubTo(Vec &o, const Vec &a, const Vec &b) { V3 r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
inline float Len(const Vec &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" Actor *func_088210D4(Actor *self, float range)
{
    Actor *best = 0;
    float nearest = 99999.9f;
    Vec d;
    for (int i = 0; i < 4; i++) {
        if (self->side == i)
            continue;
        Node *head = &g_ActorMgr[i].head;
        for (Node *n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->f48 & 2)
                continue;
            if (a->f40 & 0x400)
                continue;
            if (a->flags & 0x10000)
                continue;
            if (!func_0882171C(a, 0))
                continue;
            Vec u;
            Vec *pu = &u;
            SubTo(u, self->pos, a->pos);
            d = u;
            float value = Len(d);
            if (value > range)
                continue;
            if (value > nearest)
                continue;
            nearest = value;
            best = a;
        }
    }
    return best;
}
