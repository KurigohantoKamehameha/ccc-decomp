#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
#include "game/vec_copy.h"
extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; const Pos3W *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(Pos3W &a, const Pos3W &b) { Pos3W n; Pos3W *p = &n; Add(n, a, b); a = n; }
struct Mat { Pos3W a, b, c, pos; };

extern "C" {
void Actor_GetPos(Actor *, Pos3W *); float Actor_GetYaw(Actor *); float func_08988F74(float); float func_08988E4C(float);
void *BgField_GetDesign(void); Pos3W *DesignData_FindStartMarker(void *, int); void Model_GetWorldMatrixById(void *, int, Mat *); Actor *Actor_FindByKind(int); void *BgField_GetNavigation(void); int NavGrid_FindNearbyCell(void *, Pos3W *, int, Pos3W *);
inline int Id2(const int &side) { int id = 0; switch (side) { case 0: id = g_GameState.entryPoint; break; case 1: id = 1; break; } return id; }
Pos3W *Actor_ResolvePosition(Actor *actor, int kind, Pos3W *out, float x, float y, float z)
{
    Pos3W t, p;
    Mat m;
    Pos3W found;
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
            Pos3W *q; int id = Id2(actor->group); q = DesignData_FindStartMarker(map, id);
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
            if (NavGrid_FindNearbyCell(BgField_GetNavigation(), (Pos3W *)&b->position, 2, &found)) {
                Copy(*out, found);
                ok = 1;
            }
        }
        if (!ok) *out = *(Pos3W *)&actor->position;
        break;
    }
    }
    return out;
}
}
