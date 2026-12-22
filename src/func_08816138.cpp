struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
void Vfpu_Vec3Normalize(V *, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { V r; const V *q = &b; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
struct Chr { char p[0x10]; float radius; };
struct Actor { char p00[0x1C]; int flags; char p20[0x20]; int f40; char p44[0x2C]; int f70; char p74[0x1A0]; float ground; char p218[0x730]; Chr *chr; };
struct Fobj { char p00[0xEC]; int flags; char pF0[0x80]; V pos; char p180[0x24]; float radius; };
struct Node { Actor *actor; Node *next; };
struct FNode { Fobj *obj; FNode *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct FList { char p[0x230]; FNode head; };
struct FNode;
extern "C" {
extern Group g_ActorMgr[4];
extern FList *g_FieldObjLists[4];
int Field_HasFlag(int);
void Actor_GetPos(Actor *, V *);
void Actor_SetPosVec(Actor *, const V *);
int func_088F4128(const V *, const V *, float, float, float *);
void func_08816138(void)
{
    if (Field_HasFlag(0x10000000))
        return;
    for (int i = 0; i < 4; i++) {
        FNode *h = &g_FieldObjLists[i]->head;
        for (FNode *n = h->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            Fobj *o = n->obj;
            if (o->flags & 0x10000)
                continue;
            if (!(o->flags & 4))
                continue;
            for (int j = 0; j < 4; j++) {
                Node *head = &g_ActorMgr[j].head;
                for (Node *k = head->next; k != head; k = k->next) {
                    Actor *a = k->actor;
                    if (a->f40 & 0x4000)
                        continue;
                    if (!(a->flags & 0x1000) && a->f70 == 5)
                        continue;
                    if (a->flags & 0x40)
                        continue;
                    V pos, q, dir;
                    float push;
                    V n;
                    V *pn = &n;
                    Actor_GetPos(a, &pos);
                    q = o->pos;
                    q.y = 0.0f;
                    pos.y = 0.0f;
                    if (func_088F4128(&pos, &q, a->chr->radius, o->radius, &push)) {
                        Sub(n, pos, q);
                        dir = n;
                        Nrm(n, dir);
                        dir = n;
                        pos += dir * push;
                        pos.y = a->ground;
                        Actor_SetPosVec(a, &pos);
                    }
                }
            }
        }
    }
}
}
