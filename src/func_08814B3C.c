typedef struct { int words[2]; } Block;
typedef union {
    struct { void *data; char pad[0x74]; int id1, id2; } fields;
    Block blocks[24];
} Entry;
extern Entry *D_08B64450;
extern void CharaPack_Release(Entry *);
extern void func_08813AC8(Entry *);
extern void func_08813B90(Entry *, int);
void func_08814B3C(int id)
{
    Entry tmp;
    int i = 0;
    Entry *entry = D_08B64450 + i;
    do {
        Entry *current = entry;
        if (current && current->fields.id2 == id && current->fields.data) {
            CharaPack_Release(current);
            func_08813AC8(&tmp);
            *entry = tmp;
            func_08813B90(&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}
