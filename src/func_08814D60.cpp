extern "C" {
#include "game/chara_pack_entry.h"

extern int strcmp(const char *, const char *);
extern void func_08813F9C(CharaPackEntry *);

void func_08814D60(const char *name)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; ++i) {
        entry = &D_08B64450[i];
        if (entry->fields.data) {
            if (!strcmp(entry->fields.name, name)) {
                func_08813F9C(entry);
                break;
            }
            if (!strcmp(entry->fields.alias, name)) {
                func_08813F9C(entry);
                break;
            }
        }
    }
}
}
