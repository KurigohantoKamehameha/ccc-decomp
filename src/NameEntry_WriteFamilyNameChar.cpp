extern "C" {

typedef struct {
    int index;
    char family[12];
    char given[12];
    char nickname[12];
    unsigned char option, variant;
} NameValues;

typedef struct {
    char pad00[0x2A8];
    char state[0x14];
    NameValues names;
    char pad2E8[0x40];
    int first, last, nick;
    char pad334[0xC];
    unsigned char nextField;
} NameEntry;

extern void NameEntry_SetParam(void *, const NameValues *);
extern void Se_Play(int);

void NameEntry_WriteFamilyNameChar(NameEntry *entry, const char *character)
{
    if (!character)
        return;
    int next = entry->first + 1;
    if (next == 4)
        entry->nextField = 1;
    else if (next > 4)
        return;
    NameValues values;
    Se_Play(8);
    values.index = entry->names.index;
    int aI = 0;
    do {
        values.family[aI] = entry->names.family[aI];
        aI++;
    } while (aI < 12);
    for (int aI = 0; aI <= 11; aI++)
        values.given[aI] = entry->names.given[aI];
    for (int aI = 0; aI <= 11; ++aI)
        values.nickname[aI] = entry->names.nickname[aI];
    values.option = entry->names.option;
    values.variant = entry->names.variant;
    next = 2 * entry->first;
    values.given[next] = character[0];
    values.given[next + 1] = character[1];
    ++entry->first;
    NameEntry_SetParam(entry->state, &values);
}

}
