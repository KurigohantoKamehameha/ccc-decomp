#include "game/minimap.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/dungeon_map.h"
#include "game/enemy_flag.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/minimap_flags_funcs.h"
#include "game/minimap_funcs.h"
#include "game/minimap_globals.h"
#include "game/save_bit_funcs.h"
#include "game/treasure_funcs.h"
#include "game/vec.h"

extern "C" {
extern int __vec_delete(int, int, int, int, int, int);
void *__vec_new(void *, int, int, void *);
extern char D_08A2949C[];
extern int __record_needed_destruction(void *);
}

void Minimap_Release(MinimapMarks *minimapMarks)
{
    if (!(((int)minimapMarks->marks) == 0)) {
        __vec_delete(((int)minimapMarks->marks), -1, 0x30, 0, 0x1, 0);
        minimapMarks->marks = 0;
    }
    File_Free(minimapMarks->offsets);
    Minimap_ClearEnemyFlags();
    g_MinimapLoaded = 0;
}

void Minimap_ClearEnemyFlags(void)
{
    MinimapFlags_Clear(&g_EnemyFlags);
}

typedef struct Off {
    int dx;
    int dy;
} Off;

typedef struct RoomObj {
    char pad0[0x24];
    unsigned int flags;
} RoomObj;

typedef struct Room {
    char pad0[0x18];
    RoomObj *obj;
} Room;

typedef struct Cell {
    int used;
    int room;
    char pad8[0x14];
} Cell;

extern "C" {
extern Off D_08A29454[9];
}

void Minimap_RevealAround(Minimap *minimap, Vec3 *pos, int area)
{
    Off offs[9];
    int bits;
    memcpy(offs, D_08A29454, 0x48);
    bits = Area_GetSaveIndex(area);
    if (bits != -1 && minimap != 0) {
        int cx = (pos->x - ((DungeonMapGrid *)minimap->grid)->originX) * 0.25f;
        int cy = (pos->z - ((DungeonMapGrid *)minimap->grid)->originZ) * 0.25f;
        int i;
        for (i = 0; i < 9; i++) {
            int x = cx + offs[i].dx;
            int y;
            Cell *cell;
            RoomObj *obj;
            if (x < 0 || x >= ((DungeonMapGrid *)minimap->grid)->width)
                continue;
            y = cy + offs[i].dy;
            if (y < 0 || y >= ((DungeonMapGrid *)minimap->grid)->height)
                continue;
            cell = &((Cell *)minimap->cells)[y * ((DungeonMapGrid *)minimap->grid)->width + x];
            if (cell->used == 0)
                continue;
            obj = ((Room *)minimap->tiles)[cell->room].obj;
            if (obj != 0 && i != 0 && (obj->flags & 0x10000))
                continue;
            if (area == 0x6F)
                SaveBit_Set(bits, x, y - 1);
            else
                SaveBit_Set(bits, x, y);
        }
    }
}

void Minimap_RevealAll(int param_1, unsigned int param_2)
{
    int p0;
    int iVar1;
    int iVar2;
    int p2;
    int p1;

    p0 = Area_GetSaveIndex(param_2);
    if ((p0 != -1) && (param_1 != 0)) {
        p1 = 0;
        iVar2 = (int)*(short *)(*(int *)(param_1 + 4) + 0x24);
        if (p1 < iVar2) {
            iVar1 = (int)*(short *)(*(int *)(param_1 + 4) + 0x26);
            do {
                p2 = 0;
                if (p2 < iVar1) {
                    do {
                        SaveBit_Set(p0, p1, p2);
                        p2 = p2 + 1;
                        iVar1 = (int)*(short *)(*(int *)(param_1 + 4) + 0x26);
                    } while (p2 < iVar1);
                    iVar2 = (int)*(short *)(*(int *)(param_1 + 4) + 0x24);
                }
                p1 = p1 + 1;
            } while (p1 < iVar2);
        }
    }
}

MinimapMark *Minimap_FindEnemyFlag(MinimapMarks *minimapMarks, int key)
{
    int i;
    if (!minimapMarks)
        return 0;
    for (i = 0; i < minimapMarks->count; i++) {
        if (minimapMarks->marks[i].kind == 8 && minimapMarks->marks[i].flagId == key)
            return &minimapMarks->marks[i];
    }
    return 0;
}

typedef struct E {
    char p[0x2C];
    unsigned char b;
} E;

void Minimap_SetEnemyFlag(int a, int b, unsigned char v)
{
    E *e;
    if (!g_MinimapLoaded) {
        MinimapFlags_Add((EnemyFlag *)((char *)&g_EnemyFlags), b, v);
    } else {
        e = (E *)Minimap_FindEnemyFlag((MinimapMarks *)a, b);
        if (e)
            e->b = v;
    }
}

struct Node {
    FieldObj *o;
    Node *next;

    Node *Next() { return next; }
};

struct Tb {
    short a, b;
    char p[16];
};

int Minimap_Load(MinimapMarks *minimapMarks)
{
    Tb *tb = (Tb *)Treasure_GetTable();
    int n = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *node = (*(Node *)&g_FieldObjLists[i]->head).Next(); node != ((Node *)&g_FieldObjLists[i]->head);
            node = node->next) {
            if (FieldObj_IsMinimapIcon(node->o))
                n++;
        }
    }
    minimapMarks->marks = (MinimapMark *)__vec_new(0, n, sizeof(MinimapMark), 0);
    memset(minimapMarks->marks, 0, n * sizeof(MinimapMark));
    int k = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *node = (*(Node *)&g_FieldObjLists[i]->head).Next(); node != ((Node *)&g_FieldObjLists[i]->head);
            node = node->next) {
            FieldObj *fieldObj = node->o;
            int ok = 0;
            int en = 0;
            if (FieldObj_IsTrap(fieldObj)) {
                minimapMarks->marks[k].kind = 2;
                minimapMarks->marks[k].id = fieldObj->id;
                ok = 1;
            } else if (FieldObj_IsTreasure(fieldObj)) {
                if (tb) {
                    DesignMarker *marker = DesignData_FindMarker((DesignData *)BgField_GetDesign(), fieldObj->markerId);
                    if (!marker)
                        continue;
                    int id = marker->id >> 16;
                    minimapMarks->marks[k].kind = 0;
                    minimapMarks->marks[k].id = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsRareTreasure(fieldObj)) {
                if (tb) {
                    DesignMarker *marker = DesignData_FindMarker((DesignData *)BgField_GetDesign(), fieldObj->markerId);
                    if (!marker)
                        continue;
                    int id = marker->id >> 16;
                    minimapMarks->marks[k].kind = 1;
                    minimapMarks->marks[k].id = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsStairs(fieldObj)) {
                minimapMarks->marks[k].kind = 3;
                ok = 1;
            } else if (FieldObj_IsCheckpoint(fieldObj)) {
                minimapMarks->marks[k].kind = 4;
                ok = 1;
            } else if (FieldObj_IsDoor(fieldObj)) {
                minimapMarks->marks[k].kind = 5;
                minimapMarks->marks[k].angle = -fieldObj->rotation.y;
                ok = 1;
            } else if (FieldObj_IsRecovery(fieldObj)) {
                minimapMarks->marks[k].kind = 6;
                ok = 1;
            } else if (FieldObj_IsSwitch(fieldObj)) {
                minimapMarks->marks[k].kind = 7;
                ok = 1;
            } else if (FieldObj_IsEnemyFlagObj(fieldObj)) {
                minimapMarks->marks[k].kind = 8;
                ok = 1;
                en = FieldObj_IsEnemyFlag(fieldObj);
            } else if (FieldObj_IsWall(fieldObj)) {
                minimapMarks->marks[k].kind = 9;
                ok = 1;
            }
            if (ok) {
                minimapMarks->marks[k].x = fieldObj->position.x;
                minimapMarks->marks[k].z = fieldObj->position.z;
                minimapMarks->marks[k].angle = fieldObj->rotation.y;
                minimapMarks->marks[k].objId = fieldObj->id;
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
    minimapMarks->offsets = File_Load("interface/dungeon/minimap.bin", 0, 0, -1, 0, 0);
    g_MinimapLoaded = 1;
    return 1;
}

void Minimap_InitGlobal(void)
{
    MinimapFlags_Ctor((&g_EnemyFlags));
    __record_needed_destruction((&D_08A2949C));
}
