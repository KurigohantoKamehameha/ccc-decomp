extern "C" {
struct Vec { float x, y, z; int w; };
struct V3 { float x, y, z; };
struct Blk { int v[8]; };
struct AVec { float x, y, z; int w; AVec() {} AVec &operator=(const V3 &o) { x = o.x; y = o.y; z = o.z; return *this; } AVec(float a, float b, float c) { x = a; y = b; z = c; } } __attribute__((aligned(16)));
struct Actor { char p[0x1C]; int flags; char q[0x910]; Actor *f930, *f934; char r[0x20]; int f958; };
struct S { int f0; Actor *actor; char slot[0x40]; int kind; char p[4]; Vec pos, rot; char q[0xC]; int f7C; char r[0x14]; int f94; char t[0x14]; unsigned char fAC, fAD; };
struct GS { int f0, flags, f8, fC, f10; };
struct Sv { char p[0xEA0]; float x, y, z, yaw; };
struct Pt { float x, y, z; int w; int f10; float yaw; };
extern GS g_GameState;
extern Sv g_Save;
void *func_08961778(void);
Pt *func_088F5B60(void *, int);
void Actor_SetPosVec(Actor *, const void *);
void Actor_SetRotY(Actor *, float);
void Actor_SetRotationVec(Actor *, const void *);
void *Chara_GetSlot(int);
void *memcpy(void *, const void *, unsigned int);
Actor *Actor_FindByKind(int);
void func_0881FCA0(Actor *);
void Actor_GetPos(Actor *, AVec *);
void func_08961920(AVec *);
void func_0882A074(Actor *);
inline void *Slot(S *s) { return Chara_GetSlot(s->f7C); }
inline void Set(AVec *p, float x, float y, float z) { p->x = x; p->y = y; p->z = z; }
inline void Set2(AVec &p, const float &x, const float &y, const float &z) { p.x = x; p.y = y; p.z = z; }
inline void Copy(AVec *p, const float *f) { p->x = f[0]; p->y = f[1]; p->z = f[2]; }
inline void CopySlot(S *s, void *d) { void *q = Chara_GetSlot(s->f7C); memcpy(d, q, 0x20); }
void func_088157E4(S *s)
{
    void *m = func_08961778();
    s->actor->flags |= 0x5000;
    if (s->kind == 2)
        s->actor->flags |= 0x800000;
    if (s->kind == 0 && (g_GameState.flags & 0x800)) {
        AVec p;
        float x = g_Save.x, y = g_Save.y;
        AVec *pPtr = &p;
        pPtr->x = x;
        float z = g_Save.z;
        pPtr->y = y;
        p.z = z;
        Actor_SetPosVec(s->actor, pPtr);
        Actor_SetRotY(s->actor, g_Save.yaw);
    } else if (m) {
        int id = g_GameState.f10;
        if (s->f94 != -1)
            id = s->f94;
        Pt *q = func_088F5B60(m, id);
        if (q) {
            Actor_SetPosVec(s->actor, q);
            Actor_SetRotY(s->actor, q->yaw);
        } else {
            AVec z(0, 0, 0);
            Actor_SetPosVec(s->actor, &z);
            Actor_SetRotY(s->actor, 0);
        }
    }
    void *src = Slot(s);
    memcpy(s->slot, src, 0x20);
    if (s->fAC)
        Actor_SetPosVec(s->actor, &s->pos);
    if (s->fAD)
        Actor_SetRotationVec(s->actor, &s->rot);
    if (s->kind == 0) {
        Actor *o = Actor_FindByKind(1);
        if (o) {
            o->f930 = s->actor;
            s->actor->f934 = o;
            o->flags |= 0x10000;
        }
    } else if (s->kind == 2) {
        Actor *o = Actor_FindByKind(3);
        if (o) {
            o->f930 = s->actor;
            s->actor->f934 = o;
            o->flags |= 0x10000;
        }
    }
    func_0881FCA0(s->actor);
    s->actor->f958 = 4;
    if (g_GameState.flags & 0x40) {
        AVec p;
        Actor_GetPos(s->actor, &p);
        func_08961920(&p);
    }
    func_0882A074(s->actor);
}
}
