#include "game/vec.h"
#include "game/chara_rotation_list.h"

extern "C" {
typedef struct RotationList
{
    int id;
    CharaRotation *entries;
    int count;
    unsigned char active;
} RotationList;

typedef struct Part
{
    char pad[0xE0];
    short id;
} Part;

extern void Vfpu_QuatFromAxisAngle(void *, Vec4A *, float);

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
            Vfpu_QuatFromAxisAngle(output, &axis, list->entries[i].angle);
        }
    }
}
}
