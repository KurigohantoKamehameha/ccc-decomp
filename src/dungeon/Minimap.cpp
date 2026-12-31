#include "game/ref.h"
#include "game/addr.h"
#include "game/treasure.h"
#include "game/array_funcs.h"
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
extern char g_MinimapGlobalDtorNode[];
extern int __record_needed_destruction(void *);
}

void Minimap_Release(MinimapMarks *minimapMarks)
{
    if (minimapMarks->marks) {
        __vec_delete(minimapMarks->marks, -1, sizeof(MinimapMark), 0, 1, 0);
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
    REF(RoomObj) obj;
} Room;

typedef struct Cell {
    int used;
    int room;
    char pad8[0x14];
} Cell;

extern "C" {
extern Off g_MinimapRevealOffsets[9];
}

void Minimap_RevealAround(Minimap *minimap, Vec3 *pos, int area)
{
    Off offsets[9];
    int saveIndex;
    memcpy(offsets, g_MinimapRevealOffsets, 0x48);
    saveIndex = Area_GetSaveIndex(area);
    if (saveIndex != -1 && minimap != 0) {
        int cx = (pos->x - ((DungeonMapGrid *)minimap->grid)->originX) * 0.25f;
        int cy = (pos->z - ((DungeonMapGrid *)minimap->grid)->originZ) * 0.25f;
        int i;
        for (i = 0; i < 9; i++) {
            int x = cx + offsets[i].dx;
            int y;
            Cell *cell;
            RoomObj *obj;
            if (x < 0 || x >= ((DungeonMapGrid *)minimap->grid)->width)
                continue;
            y = cy + offsets[i].dy;
            if (y < 0 || y >= ((DungeonMapGrid *)minimap->grid)->height)
                continue;
            cell = &((Cell *)minimap->cells)[y * ((DungeonMapGrid *)minimap->grid)->width + x];
            if (cell->used == 0)
                continue;
            obj = ((Room *)minimap->tiles)[cell->room].obj;
            if (obj != 0 && i != 0 && (obj->flags & FIELD_OBJ_DISABLED))
                continue;
            if (area == 0x6F)
                SaveBit_Set(saveIndex, x, y - 1);
            else
                SaveBit_Set(saveIndex, x, y);
        }
    }
}

void Minimap_RevealAll(Minimap *minimap, unsigned int area)
{
    int saveIndex = Area_GetSaveIndex(area);
    if (saveIndex != -1 && minimap) {
        for (int x = 0; x < ((DungeonMapGrid *)minimap->grid)->width; x++) {
            for (int y = 0; y < ((DungeonMapGrid *)minimap->grid)->height; y++)
                SaveBit_Set(saveIndex, x, y);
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

void Minimap_SetEnemyFlag(Addr marks, int flagId, unsigned char on)
{
    MinimapMark *minimapMark;
    if (!g_MinimapLoaded) {
        MinimapFlags_Add(&g_EnemyFlags, flagId, on);
    } else {
        minimapMark = (MinimapMark *)Minimap_FindEnemyFlag((MinimapMarks *)marks, flagId);
        if (minimapMark)
            minimapMark->on = on;
    }
}

inline FieldObjNode *Next(FieldObjNode *self)
{
    return self->next;
}

int Minimap_Load(MinimapMarks *minimapMarks)
{
    TreasureEntry *table = Treasure_GetTable();
    int count = 0;
    for (int i = 0; i < 4; i++) {
        for (FieldObjNode *node = Next(&g_FieldObjLists[i]->head); node != &g_FieldObjLists[i]->head;
            node = node->next) {
            if (FieldObj_IsMinimapIcon(node->obj))
                count++;
        }
    }
    minimapMarks->marks = (MinimapMark *)__vec_new(0, count, sizeof(MinimapMark), 0);
    memset(minimapMarks->marks, 0, count * sizeof(MinimapMark));
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (FieldObjNode *node = Next(&g_FieldObjLists[i]->head); node != &g_FieldObjLists[i]->head;
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            int isShown = 0;
            int enemyFlagId = 0;
            if (FieldObj_IsTrap(fieldObj)) {
                minimapMarks->marks[index].kind = 2;
                minimapMarks->marks[index].id = fieldObj->id;
                isShown = 1;
            } else if (FieldObj_IsTreasure(fieldObj)) {
                if (table) {
                    DesignMarker *marker = DesignData_FindMarker((DesignData *)BgField_GetDesign(), fieldObj->markerId);
                    if (!marker)
                        continue;
                    int id = marker->id >> 16;
                    minimapMarks->marks[index].kind = 0;
                    minimapMarks->marks[index].id = table[id].flagId;
                    isShown = 1;
                }
            } else if (FieldObj_IsRareTreasure(fieldObj)) {
                if (table) {
                    DesignMarker *marker = DesignData_FindMarker((DesignData *)BgField_GetDesign(), fieldObj->markerId);
                    if (!marker)
                        continue;
                    int id = marker->id >> 16;
                    minimapMarks->marks[index].kind = 1;
                    minimapMarks->marks[index].id = table[id].flagId;
                    isShown = 1;
                }
            } else if (FieldObj_IsStairs(fieldObj)) {
                minimapMarks->marks[index].kind = 3;
                isShown = 1;
            } else if (FieldObj_IsCheckpoint(fieldObj)) {
                minimapMarks->marks[index].kind = 4;
                isShown = 1;
            } else if (FieldObj_IsDoor(fieldObj)) {
                minimapMarks->marks[index].kind = 5;
                minimapMarks->marks[index].angle = -fieldObj->rotation.y;
                isShown = 1;
            } else if (FieldObj_IsRecovery(fieldObj)) {
                minimapMarks->marks[index].kind = 6;
                isShown = 1;
            } else if (FieldObj_IsSwitch(fieldObj)) {
                minimapMarks->marks[index].kind = 7;
                isShown = 1;
            } else if (FieldObj_IsEnemyFlagObj(fieldObj)) {
                minimapMarks->marks[index].kind = 8;
                isShown = 1;
                enemyFlagId = FieldObj_GetEnemyFlagId(fieldObj);
            } else if (FieldObj_IsWall(fieldObj)) {
                minimapMarks->marks[index].kind = 9;
                isShown = 1;
            }
            if (isShown) {
                minimapMarks->marks[index].x = fieldObj->position.x;
                minimapMarks->marks[index].z = fieldObj->position.z;
                minimapMarks->marks[index].angle = fieldObj->rotation.y;
                minimapMarks->marks[index].objId = fieldObj->id;
                minimapMarks->marks[index].flagId = enemyFlagId;
                minimapMarks->marks[index].on = 0;
                if (minimapMarks->marks[index].kind == 8) {
                    bool isOn = false;
                    if (MinimapFlags_Get(&g_EnemyFlags, enemyFlagId, (unsigned char *)&isOn)) {
                        minimapMarks->marks[index].flagId = enemyFlagId;
                        minimapMarks->marks[index].on = isOn;
                        MinimapFlags_Remove(&g_EnemyFlags, enemyFlagId);
                    }
                }
                index++;
            }
        }
    }
    minimapMarks->count = count;
    minimapMarks->offsets = File_Load("interface/dungeon/minimap.bin", 0, 0, -1, 0, 0);
    g_MinimapLoaded = 1;
    return 1;
}

void Minimap_InitGlobal(void)
{
    MinimapFlags_Ctor(&g_EnemyFlags);
    __record_needed_destruction(&g_MinimapGlobalDtorNode);
}
