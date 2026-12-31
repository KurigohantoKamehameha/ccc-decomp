#include "game/addr.h"
#include "game/unsized.h"
struct Toc { int table; };
struct Entry { int dir, name; };
extern const char D_08A2499C[UNSIZED], D_08A249F0[UNSIZED];
extern int func_0898114C(struct Toc *);
extern int func_08980A68(int, int, const char *);
extern int func_08980DCC(const char *, Addr, Addr);
extern int func_0898118C(struct Toc *, struct Entry *, int);

int func_08981348(struct Toc *toc, struct Entry *entry, const char *path)
{
    int i, count, name, dir;
    count = func_0898114C(toc);
    for (i = 0; i < count; i++) {
        name = func_08980A68(toc->table, i, D_08A249F0);
        dir = func_08980A68(toc->table, i, D_08A2499C);
        if (func_08980DCC(path, dir, name) == 0) {
            entry->name = name;
            entry->dir = dir;
            func_0898118C(toc, entry, i);
            return 1;
        }
    }
    return 0;
}
