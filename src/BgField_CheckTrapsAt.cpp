#include "game/vec.h"
#include "game/bg_field.h"
struct Actor { char p[0x40]; int f40, f44; char q[0x9C]; int fE4; char r[0x938]; Vec3WA pos; };
struct Grid { char p[0x24]; short w, h; float ox, oz; };
struct Cell { int n; int idx[6]; };
struct Ref { char p[0x24]; int f24; };
struct Ent { char p[24]; Ref *ref; };
struct Map { void **objs; Grid *grid; void *res; int fC, f10; Ent *ents; int f18, f1C; Cell *cells; };

struct GS { int f0, flags; };
struct Pt { int z, x, w; };
extern "C" { extern GS g_GameState; extern void *g_Sound; char *Field_Get(void); int DesignData_GetPartCount(void *); bool FieldTrap_IsPoisonOn(void); bool FieldTrap_IsStanOn(void); bool FieldTrap_IsZoneOn(void); void Sound_PlaySeIndex(void *, int, bool, int, int, int); void FieldEffect_SpawnAt(int, Vec3WA *); void FieldStatus_Add(int, int, int, int); void FieldTrap_SpawnPoison(Actor *); void FieldTrap_SetPoisonOn(void); void FieldTrap_SpawnStanTrap(Actor *); void FieldTrap_SetStanOn(void); void BgField_SpawnGroundEffect(BgField *); void FieldTrap_SetZoneOn(void); void FieldTrap_ClearZoneOn(void); void BgField_DeleteGroundEffect(BgField *); }
inline void Se(int id, bool f = false) { Sound_PlaySeIndex(g_Sound, id, f, 0, 0x7F, 0x40); }
extern "C" void BgField_CheckTrapsAt(BgField *o, Actor *a, float size)
{
    if (!(o->flags & 4) || !(g_GameState.flags & 0x40) || !(o->flags & 1) || !((Map *)o->map)) return;
    if (!(Field_Get() + 0x160)) return;
    Grid *g = ((Map *)o->map)->grid;
    float ox = g->ox, oz = g->oz;
    int c1 = (int)((a->pos.x - ox) / size);
    int h = g->h;
    int c0 = g->w;
    int c2 = (int)((a->pos.z - oz) / size);
    DesignData_GetPartCount(((Map *)o->map)->res);
    if (c1 < 0 || c1 >= c0 || c2 < 0 || c2 >= h) return;
    Map *m = ((Map *)o->map);
    Ent *ents = m->ents;
    Cell *cells = m->cells;
    if (!ents) return;
    int k = c0 * c2 + c1;
    for (int i = 0; i < 1; i++) {
        int fl = ents[cells[k].idx[i]].ref->f24;
        if (fl & 0x1000000) {
            if (FieldTrap_IsPoisonOn()) continue;
            int fx = 0x22C3000;
            Se(0x20F);
            FieldEffect_SpawnAt(fx, &a->pos);
            FieldEffect_SpawnAt(0x2000050, &a->pos);
            FieldStatus_Add(-1, 3, 0, 0);
            FieldTrap_SpawnPoison(a);
            FieldTrap_SetPoisonOn();
            a->f40 |= 0x20;
            a->f44 |= 0x80;
        } else if (fl & 0x2000000) {
            if (FieldTrap_IsStanOn()) continue;
            int fx = 0x22C3000;
            Se(0x210);
            FieldEffect_SpawnAt(fx, &a->pos);
            FieldEffect_SpawnAt(0x200005A, &a->pos);
            a->fE4 = 0x3C;
            FieldTrap_SpawnStanTrap(a);
            a->f40 |= 0x20;
            a->f44 |= 0x100;
            FieldTrap_SetStanOn();
            FieldStatus_Add(-1, 4, 0, 0);
        } else if (fl & 0x4000000) {
            if (FieldTrap_IsZoneOn()) continue;
            int fx = 0x22C300A;
            Se(0x211);
            FieldEffect_SpawnAt(fx, &a->pos);
            BgField_SpawnGroundEffect(o);
            FieldTrap_SetZoneOn();
            FieldStatus_Add(-1, 0x2E, 0, 0);
        } else {
            if (!FieldTrap_IsZoneOn()) continue;
            FieldTrap_ClearZoneOn();
            BgField_DeleteGroundEffect(o);
        }
    }
}