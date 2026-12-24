#include "game/design_parts.h"
#include "game/enemy_flag.h"
#include "game/field_obj.h"
#include "game/minimap.h"

struct Node { FieldObj *o; Node *next; Node *Next() { return next; } };
struct Lst { char p[0x230]; Node head; };
struct Ent { int kind; int f4; char p[8]; float x, y; char q[8]; float f20; int f24, f28; unsigned char f2C; };

struct Tb { short a, b; char p[16]; };

extern "C" { extern Lst *g_FieldObjLists[4]; extern EnemyFlag g_EnemyFlags; extern unsigned char g_MinimapLoaded; extern const char D_089BC328[]; Tb *Treasure_GetTable(void); int FieldObj_IsMinimapIcon(FieldObj *); int FieldObj_IsTrap(FieldObj *); int FieldObj_IsTreasure(FieldObj *); int FieldObj_IsRareTreasure(FieldObj *); int FieldObj_IsStairs(FieldObj *); int FieldObj_IsCheckpoint(FieldObj *); int FieldObj_IsDoor(FieldObj *); int FieldObj_IsRecovery(FieldObj *); int FieldObj_IsSwitch(FieldObj *); int FieldObj_IsEnemyFlagObj(FieldObj *); int FieldObj_IsEnemyFlag(FieldObj *); int FieldObj_IsWall(FieldObj *); void *BgField_GetDesign(void); DesignMarker *DesignData_FindMarker(void *, int); void *__vec_new(void *, int, int, void *); void *memset(void *, int, unsigned); int MinimapFlags_Get(EnemyFlag *, int, bool *); void MinimapFlags_Remove(EnemyFlag *, int); void *File_Load(const char *, int, int, int, int, int); }
extern "C" int Minimap_Load(Minimap *m)
{
    Tb *tb = Treasure_GetTable();
    int n = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *p = g_FieldObjLists[i]->head.Next(); p != &g_FieldObjLists[i]->head; p = p->next) {
            if (FieldObj_IsMinimapIcon(p->o)) n++;
        }
    }
    m->grid = (void *)((Ent *)__vec_new(0, n, sizeof(Ent), 0));
    memset(((Ent *)m->grid), 0, n * sizeof(Ent));
    int k = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *p = g_FieldObjLists[i]->head.Next(); p != &g_FieldObjLists[i]->head; p = p->next) {
            FieldObj *o = p->o;
            int ok = 0;
            int en = 0;
            if (FieldObj_IsTrap(o)) {
                ((Ent *)m->grid)[k].kind = 2;
                ((Ent *)m->grid)[k].f4 = o->id;
                ok = 1;
            } else if (FieldObj_IsTreasure(o)) {
                if (tb) {
                    DesignMarker *s = DesignData_FindMarker(BgField_GetDesign(), o->markerId);
                    if (!s) continue;
                    int id = s->id >> 16;
                    ((Ent *)m->grid)[k].kind = 0;
                    ((Ent *)m->grid)[k].f4 = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsRareTreasure(o)) {
                if (tb) {
                    DesignMarker *s = DesignData_FindMarker(BgField_GetDesign(), o->markerId);
                    if (!s) continue;
                    int id = s->id >> 16;
                    ((Ent *)m->grid)[k].kind = 1;
                    ((Ent *)m->grid)[k].f4 = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsStairs(o)) {
                ((Ent *)m->grid)[k].kind = 3;
                ok = 1;
            } else if (FieldObj_IsCheckpoint(o)) {
                ((Ent *)m->grid)[k].kind = 4;
                ok = 1;
            } else if (FieldObj_IsDoor(o)) {
                ((Ent *)m->grid)[k].kind = 5;
                ((Ent *)m->grid)[k].f20 = -o->rotation.y;
                ok = 1;
            } else if (FieldObj_IsRecovery(o)) {
                ((Ent *)m->grid)[k].kind = 6;
                ok = 1;
            } else if (FieldObj_IsSwitch(o)) {
                ((Ent *)m->grid)[k].kind = 7;
                ok = 1;
            } else if (FieldObj_IsEnemyFlagObj(o)) {
                ((Ent *)m->grid)[k].kind = 8;
                ok = 1;
                en = FieldObj_IsEnemyFlag(o);
            } else if (FieldObj_IsWall(o)) {
                ((Ent *)m->grid)[k].kind = 9;
                ok = 1;
            }
            if (ok) {
                ((Ent *)m->grid)[k].x = o->position.x;
                ((Ent *)m->grid)[k].y = o->position.z;
                ((Ent *)m->grid)[k].f20 = o->rotation.y;
                ((Ent *)m->grid)[k].f24 = o->id;
                ((Ent *)m->grid)[k].f28 = en;
                ((Ent *)m->grid)[k].f2C = 0;
                if (((Ent *)m->grid)[k].kind == 8) {
                    bool b = false;
                    if (MinimapFlags_Get(&g_EnemyFlags, en, &b)) {
                        ((Ent *)m->grid)[k].f28 = en;
                        ((Ent *)m->grid)[k].f2C = b;
                        MinimapFlags_Remove(&g_EnemyFlags, en);
                    }
                }
                k++;
            }
        }
    }
    m->files = (void *)n;
    m->resources = (void *)(File_Load(D_089BC328, 0, 0, -1, 0, 0));
    g_MinimapLoaded = 1;
    return 1;
}