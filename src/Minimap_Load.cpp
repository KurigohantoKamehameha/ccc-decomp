#include "game/design_parts.h"
#include "game/enemy_flag.h"
#include "game/field_obj.h"
#include "game/minimap.h"
#include "game/field_obj_list.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/minimap_flags_funcs.h"
#include "game/minimap_funcs.h"
#include "game/treasure_funcs.h"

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
void *__vec_new(void *, int, int, void *);
}

int Minimap_Load(MinimapMarks *minimapMarks)
{
    Tb *tb = (Tb *)Treasure_GetTable();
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
            } else if (FieldObj_IsTreasure((int)o)) {
                if (tb) {
                    DesignMarker *s = DesignData_FindMarker((DesignData *)BgField_GetDesign(), o->markerId);
                    if (!s)
                        continue;
                    int id = s->id >> 16;
                    minimapMarks->marks[k].kind = 0;
                    minimapMarks->marks[k].id = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsRareTreasure((int)o)) {
                if (tb) {
                    DesignMarker *s = DesignData_FindMarker((DesignData *)BgField_GetDesign(), o->markerId);
                    if (!s)
                        continue;
                    int id = s->id >> 16;
                    minimapMarks->marks[k].kind = 1;
                    minimapMarks->marks[k].id = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsStairs((int)o)) {
                minimapMarks->marks[k].kind = 3;
                ok = 1;
            } else if (FieldObj_IsCheckpoint((int)o)) {
                minimapMarks->marks[k].kind = 4;
                ok = 1;
            } else if (FieldObj_IsDoor((int)o)) {
                minimapMarks->marks[k].kind = 5;
                minimapMarks->marks[k].angle = -o->rotation.y;
                ok = 1;
            } else if (FieldObj_IsRecovery((int)o)) {
                minimapMarks->marks[k].kind = 6;
                ok = 1;
            } else if (FieldObj_IsSwitch((int)o)) {
                minimapMarks->marks[k].kind = 7;
                ok = 1;
            } else if (FieldObj_IsEnemyFlagObj(o)) {
                minimapMarks->marks[k].kind = 8;
                ok = 1;
                en = FieldObj_IsEnemyFlag((int)o);
            } else if (FieldObj_IsWall((int)o)) {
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
                    if (MinimapFlags_Get(&g_EnemyFlags, en, (unsigned char *)&b)) {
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