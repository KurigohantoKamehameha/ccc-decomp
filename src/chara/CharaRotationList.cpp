#include "game/chara_rotation_list.h"
#include "game/chara_rotation_list_funcs.h"
#include "game/chara_rotation_list_globals.h"
#include "game/mem_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char D_08A2D460[1];
}

void *CharaRotationList_Ctor(CharaRotationList *list)
{
    list->vtable = &CharaRotationList_vtable;
    list->entries = 0;
    list->count = 0;
    list->active = 1;
    return list;
}

void CharaRotationList_Dtor(CharaRotationList *list, int f)
{
    if (list) {
        list->vtable = (void *)CharaRotationList_vtable;
        CharaRotationList_Clear(list);
        list->vtable = (void *)D_08A2D460;
        if (f & 1)
            Mem_Free(list);
    }
}

struct S1 {
    char pad0[0x4];
    int entries;
    int count;
};

void CharaRotationList_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (!(p0->entries == 0)) {
        Mem_FreeHeap3((void *)p0->entries);
        p0->entries = 0;
    }
    p0->count = 0;
}

typedef struct RotationList {
    int id;
    CharaRotation *entries;
    int count;
    unsigned char active;
} RotationList;

typedef struct Part {
    char pad[0xE0];
    short id;
} Part;

void CharaRotationList_UpdatePart(RotationList *list, int index, Part *part, int flags, void *output)
{
    if (!list->active || !list->entries || list->count <= 0)
        return;
    int i;
    for (i = 0; i < list->count; ++i) {
        if (part->id == list->entries[i].id) {
            CharaRotation *entry = &list->entries[i];
            list->entries[i].angle += entry->speed;
            Vec4A axis;
            axis.x = 0.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            axis.w = 1.0f;
            axis.x = entry->x;
            axis.y = entry->y;
            axis.z = entry->z;
            Vfpu_QuatFromAxisAngle((Vec4 *)output, &axis, list->entries[i].angle);
        }
    }
}

int CharaRotationList_ReturnTrue(void)
{
    return 1;
}
