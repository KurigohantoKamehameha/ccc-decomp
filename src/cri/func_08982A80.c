#include "game/addr.h"
#include "game/unsized.h"
struct Groups { char pad00[0xC]; int table; char pad10[8]; int count; };
extern const char D_08A24A68[UNSIZED], D_08A24A70[UNSIZED];
extern int strlen(const char *);
extern const char *func_08980A68(int, int, const char *);
extern int func_08980A10(int, int, const char *);
extern int func_08980C78(const char *, int, const char *, int);

int func_08982A80(struct Groups *groups, const char *name, int *index, int *align)
{
    int i, length;
    const char *entry;
    if (name == 0) {
        *index = -1;
        *align = -1;
        return 1;
    }
    *align = 0;
    length = strlen(name);
    for (i = 0; i < groups->count; i++) {
        entry = func_08980A68(groups->table, i, D_08A24A68);
        if (entry != 0 && length == strlen(entry) && func_08980C78(name, length, entry, length) == 0) {
            *index = i;
            *align = func_08980A10(groups->table, i, D_08A24A70);
            if (*align <= 0)
                *align = 1;
            return 1;
        }
    }
    return 0;
}
