#include "game/ref.h"

struct Entry { int key, value; };
extern REF(struct Entry) D_08AF0F70;
extern int D_08AF0F74;

void func_08974094(struct Entry *entry)
{
    int i = entry - D_08AF0F70;
    for (i = D_08AF0F74 - i - 1; i > 0; i--) {
        struct Entry *next = entry + 1;
        entry->key = next->key;
        entry->value = entry[1].value;
        entry++;
    }
    entry->key = 0;
    entry->value = 0;
}
