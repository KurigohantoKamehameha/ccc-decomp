#include "game/design_parts.h"
#include "game/enemy_flag.h"
#include "game/field_obj.h"
#include "game/minimap.h"
#include "game/field_obj_list.h"

struct Node {
    FieldObj *o;
    Node *next;

    Node *Next() { return next; }
};

struct Tb {
    short a, b;
    char p[16];
};

extern "C" {
extern FieldObjList *g_FieldObjLists[4];
extern EnemyFlag g_EnemyFlags;
extern unsigned char g_MinimapLoaded;
extern const char D_089BC328[];
Tb *Treasure_GetTable(void);
int FieldObj_IsMinimapIcon(FieldObj *);
int FieldObj_IsTrap(FieldObj *);
int FieldObj_IsTreasure(FieldObj *);
int FieldObj_IsRareTreasure(FieldObj *);
int FieldObj_IsStairs(FieldObj *);
int FieldObj_IsCheckpoint(FieldObj *);
int FieldObj_IsDoor(FieldObj *);
int FieldObj_IsRecovery(FieldObj *);
int FieldObj_IsSwitch(FieldObj *);
int FieldObj_IsEnemyFlagObj(FieldObj *);
int FieldObj_IsEnemyFlag(FieldObj *);
int FieldObj_IsWall(FieldObj *);
void *BgField_GetDesign(void);
DesignMarker *DesignData_FindMarker(void *, int);
void *__vec_new(void *, int, int, void *);
void *memset(void *, int, unsigned);
int MinimapFlags_Get(EnemyFlag *, int, bool *);
void MinimapFlags_Remove(EnemyFlag *, int);
void *File_Load(const char *, int, int, int, int, int);
}

extern "C" int Minimap_Load(MinimapMarks *minimapMarks)
{
    Tb *tb = Treasure_GetTable();
    int n = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *p = (*(Node *)&g_FieldObjLists[i]->head).Next(); p != ((Node *)&g_FieldObjLists[i]->head);
            p = p->next) {
            if (FieldObj_IsMinimapIcon(p->o))
                n++;
        }
    }
    minimapMarks->marks = (MinimapMark *)__vec_new(0, n, sizeof(MinimapMark), 0);
    memset(minimapMarks->marks, 0, n * sizeof(MinimapMark));
    int k = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *p = (*(Node *)&g_FieldObjLists[i]->head).Next(); p != ((Node *)&g_FieldObjLists[i]->head);
            p = p->next) {
            FieldObj *o = p->o;
            int ok = 0;
            int en = 0;
            if (FieldObj_IsTrap(o)) {
                minimapMarks->marks[k].kind = 2;
                minimapMarks->marks[k].id = o->id;
                ok = 1;
            } else if (FieldObj_IsTreasure(o)) {
                if (tb) {
                    DesignMarker *s = DesignData_FindMarker(BgField_GetDesign(), o->markerId);
                    if (!s)
                        continue;
                    int id = s->id >> 16;
                    minimapMarks->marks[k].kind = 0;
                    minimapMarks->marks[k].id = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsRareTreasure(o)) {
                if (tb) {
                    DesignMarker *s = DesignData_FindMarker(BgField_GetDesign(), o->markerId);
                    if (!s)
                        continue;
                    int id = s->id >> 16;
                    minimapMarks->marks[k].kind = 1;
                    minimapMarks->marks[k].id = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsStairs(o)) {
                minimapMarks->marks[k].kind = 3;
                ok = 1;
            } else if (FieldObj_IsCheckpoint(o)) {
                minimapMarks->marks[k].kind = 4;
                ok = 1;
            } else if (FieldObj_IsDoor(o)) {
                minimapMarks->marks[k].kind = 5;
                minimapMarks->marks[k].angle = -o->rotation.y;
                ok = 1;
            } else if (FieldObj_IsRecovery(o)) {
                minimapMarks->marks[k].kind = 6;
                ok = 1;
            } else if (FieldObj_IsSwitch(o)) {
                minimapMarks->marks[k].kind = 7;
                ok = 1;
            } else if (FieldObj_IsEnemyFlagObj(o)) {
                minimapMarks->marks[k].kind = 8;
                ok = 1;
                en = FieldObj_IsEnemyFlag(o);
            } else if (FieldObj_IsWall(o)) {
                minimapMarks->marks[k].kind = 9;
                ok = 1;
            }
            if (ok) {
                minimapMarks->marks[k].x = o->position.x;
                minimapMarks->marks[k].z = o->position.z;
                minimapMarks->marks[k].angle = o->rotation.y;
                minimapMarks->marks[k].objId = o->id;
                minimapMarks->marks[k].flagId = en;
                minimapMarks->marks[k].on = 0;
                if (minimapMarks->marks[k].kind == 8) {
                    bool b = false;
                    if (MinimapFlags_Get(&g_EnemyFlags, en, &b)) {
                        minimapMarks->marks[k].flagId = en;
                        minimapMarks->marks[k].on = b;
                        MinimapFlags_Remove(&g_EnemyFlags, en);
                    }
                }
                k++;
            }
        }
    }
    minimapMarks->count = n;
    minimapMarks->offsets = File_Load(D_089BC328, 0, 0, -1, 0, 0);
    g_MinimapLoaded = 1;
    return 1;
}