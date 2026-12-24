struct Entry { int used; char p4[0x74]; int id; int kind; char p80[28]; int value; char q[32]; };
extern "C" Entry *g_CharaPackEntries;
extern "C" void func_08815014(int id, int value)
{
    Entry *entry = 0;
    int i = 0;
    Entry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->used && entry->id == id) {
            entry->value = value;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}
