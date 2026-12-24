struct Entry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[28];
    int value;
    char q[32];
};

extern "C" Entry *g_CharaPackEntries;
extern "C" void CharaPackEntry_SaveTransform(Entry *);

extern "C" void CharaPack_SaveTransformById(int id)
{
    Entry *entry = 0;
    int i = 0;
    Entry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->used && entry->id == id) {
            CharaPackEntry_SaveTransform(entry);
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}
