typedef struct FieldEntry {
    char pad0[0x10];
    unsigned int flags;
    char pad14[0x154 - 0x14];
    unsigned char alpha;
    char pad155[0x6A0 - 0x155];
    int active;
    int duration;
    int elapsed;
    float start;
    float end;
    char pad6B4[0x6C0 - 0x6B4];
} FieldEntry;

typedef struct FieldGroup {
    char pad0[8];
    FieldEntry *entries;
} FieldGroup;

void BgField_StartModelFade(FieldGroup *group, int index, int duration, float start, float end)
{
    FieldEntry *entry = &group->entries[index];
    if (entry) {
        entry->active = 1;
        entry->start = start; entry->end = end; entry->elapsed = 0; entry->duration = duration;
        entry->alpha = (int)(start * 255.0f); entry->flags |= 0x40;
    }
}
