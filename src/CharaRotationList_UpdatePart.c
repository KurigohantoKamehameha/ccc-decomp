typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Position;

typedef struct {
    int id;
    float x, y, z, speed, angle;
} Rotation;

typedef struct {
    int id;
    Rotation *entries;
    int count;
    unsigned char active;
} RotationList;

typedef struct {
    char pad[0xE0];
    short id;
} Part;

extern void func_08999998(void *, Position *, float);

void CharaRotationList_UpdatePart(RotationList *list, int index, Part *part, int flags, void *output)
{
    if (!list->active || !list->entries || list->count <= 0) return;
    int i;
    for (i = 0; i < list->count; ++i) {
        if (part->id == list->entries[i].id) {
            Rotation *entry = &list->entries[i];
            list->entries[i].angle += entry->speed;
            Position axis;
            axis.x = 0.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            axis.w = 1.0f;
            axis.x = entry->x;
            axis.y = entry->y;
            axis.z = entry->z;
            func_08999998(output, &axis, list->entries[i].angle);
        }
    }
}
