#include "game/addr.h"
#include "game/unsized.h"
struct Toc { int table; };
struct Entry { int dir, name; };
extern const char D_08A2499C[UNSIZED], D_08A249F0[UNSIZED];
extern int func_0898114C(struct Toc *);
extern int func_08980A68(int, int, const char *);
extern int func_08980DCC(const char *, Addr, Addr);
extern int func_0898118C(struct Toc *, struct Entry *, int);
int func_08981508(struct Toc *toc, struct Entry *entry, const char *path)
{
    unsigned short low = 0, middle; int high, name, dir, r;
    high = func_0898114C(toc) - 1;
    for (;;) {
        middle = (low + high) / 2;
        name = func_08980A68(toc->table, middle, D_08A249F0);
        dir = func_08980A68(toc->table, middle, D_08A2499C);
        r = func_08980DCC(path, dir, name);
        if (r == 0) { entry->name = name; entry->dir = dir; func_0898118C(toc, entry, middle); return 1; }
        if (low >= high) return 0;
        if (r < 0) { if (middle != 0) { if (middle == low) return 0; middle--; } high = middle; } else low = middle + 1;
    }
}

