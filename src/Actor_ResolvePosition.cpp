#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
struct Mat { V a, b, c, pos; };

extern "C" {
void Actor_GetPos(Actor *, V *); float Actor_GetYaw(Actor *); float func_08988F74(float); float func_08988E4C(float);
void *BgField_GetDesign(void); V *DesignData_FindStartMarker(void *, int); void Model_GetWorldMatrixById(void *, int, Mat *); Actor *Actor_FindByKind(int); void *BgField_GetNavigation(void); int NavGrid_FindNearbyCell(void *, V *, int, V *);
inline int Id2(const int &side) { int id = 0; switch (side) { case 0: id = g_GameState.entryPoint; break; case 1: id = 1; break; } return id; }
V *Actor_ResolvePosition(Actor *actor, int kind, V *out, float x, float y, float z)
{
    V t, p;
    Mat m;
    V found;
    switch (kind) {
    case 0:
        t.x = x; t.y = y; t.z = z;
        *out = t;
        break;
    case 1:
        t.x = x; t.y = y; t.z = z;
        Actor_GetPos(actor->leader, &p);
        t += p;
        *out = t;
        break;
    case 2:
        t.x = x; t.y = y; t.z = z;
        Actor_GetPos(actor->partner, &p);
        t += p;
        *out = t;
        break;
    case 3: {
        float dist = x;
        t.y = y;
        float ang = z * 0.017453292f;
        ang += Actor_GetYaw(actor->leader);
        t.x = func_08988F74(ang) * dist;
        t.z = func_08988E4C(ang) * dist;
        Actor_GetPos(actor->leader, &p);
        t += p;
        *out = t;
        break;
    }
    case 4:
        if (actor->flags & 0x4000) {
            void *map = BgField_GetDesign();
            V *q; int id = Id2(actor->group); q = DesignData_FindStartMarker(map, id);
            if (q) *out = *q;
            else { out->x = 0.0f; out->y = 0.0f; out->z = 0.0f; }
        } else return Actor_ResolvePosition(actor, 3, out, -1.5f, 0.0f, 0.0f);
        break;
    case 5:
        Model_GetWorldMatrixById(((char *)&actor->resource), 0, &m);
        Copy(*out, m.pos);
        break;
    case 6: {
        int ok = 0;
        Actor *b = Actor_FindByKind((actor->group ^ 1) * 2);
        if (b) {
            if (NavGrid_FindNearbyCell(BgField_GetNavigation(), (V *)&b->position, 2, &found)) {
                Copy(*out, found);
                ok = 1;
            }
        }
        if (!ok) *out = *(V *)&actor->position;
        break;
    }
    }
    return out;
}
}
