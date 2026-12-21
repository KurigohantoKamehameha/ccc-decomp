struct Entry { int used; char p4[0x74]; int id; int kind; char p80[32]; int value; char q[28]; };
extern "C" Entry *D_08B64450;
extern "C" void func_08815060(int id, int value)
{
    Entry *entry = 0;
    int i = 0;
    Entry *cursor = D_08B64450 + i;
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
