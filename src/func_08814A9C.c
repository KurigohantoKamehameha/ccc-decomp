#include "game/chara_pack_entry.h"

extern void func_08813AC8(CharaPackEntry *);
extern void func_08813B90(CharaPackEntry *, int);
void func_08814A9C(int id)
{
    CharaPackEntry tmp;
    CharaPackEntry *current = 0;
    int i = 0;
    CharaPackEntry *entry = D_08B64450 + i;
    do {
        current = entry;
        if (current->fields.secondaryId == id && current->fields.data) {
            func_08813AC8(&tmp);
            *entry = tmp;
            func_08813B90(&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}
