#include "game/vec.h"

struct C { float r, g, b, a; };
struct G { char p[816]; float x, y, z; char q[956 - 828]; int kind; };
struct O { char p[0x40]; Vec3A pos; char q[224 - 0x50]; void (*cb)(void); char r[12]; void *act; char s[304 - 244]; C col; };
extern "C" { extern G *D_08A27468; void *Actor_FindByKind(int); Vec3WA *Actor_BackupPos(void *); void Actor_GetPos(void *, Vec3WA *); float Vfpu_Sqrtf(float); void FieldEffect_IsVisible(void); }
inline Vec3WA Pos(void *a) { Vec3WA r; Vec3WA *p = Actor_BackupPos(a); if (p) r = *p; return r; }
inline Vec3WA GPos(G *g) { Vec3WA r; r.x = g->x; r.y = g->y; r.z = g->z; return r; }
extern "C" int FieldEffect_UpdateDistanceFade(O *o, int kind, float dist)
{
    C c; Vec3WA d; Vec3WA pos; Vec3WA t; Vec3WA u; Vec3WA *pu = &u;
    void *act;
    int ret = 1;
    void *a = Actor_FindByKind(D_08A27468->kind);
    act = o->act;
    if (dist < 0.0f || !act) return 0;
    switch (kind) {
    case 3: case 4: case 6: case 7: { Vec3WA *p = Actor_BackupPos(act); if (p) t = *p; pos = t; } break;
    case 5: pos.x = o->pos.x; pos.y = o->pos.y; pos.z = o->pos.z; break;
    }
    float x = pos.x, y = pos.y, z = pos.z;
    if (a) Actor_GetPos(a, &d); else { G *g = D_08A27468; u.x = g->x; u.y = g->y; u.z = g->z; d = u; }
    d.x -= x; d.y -= y; d.z -= z;
    float k = (dist - Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z)) / 5.0f;
    if (k > 1.0f) k = 1.0f; else if (k <= 0.0f) k = 0.0f;
    c.r = 1.0f; c.g = 1.0f; c.b = 1.0f; c.a = k;
    o->col = c;
    if (k == 0.0f) { o->cb = FieldEffect_IsVisible; ret = 0; } else o->cb = 0;
    return ret;
}
