#include "game/ref.h"
#include "game/unsized.h"
struct Header { int f00, f04; unsigned base; char pad0C[0x68]; unsigned short version; };
struct Toc { int table, count; REF(struct Header) header; };
struct Entry { int dir, name, size, extract; long long offset; int id, user, crc; };
extern const char D_08A24978[UNSIZED], D_08A249A4[UNSIZED], D_08A2499C[UNSIZED], D_08A249F0[UNSIZED], D_08A249FC[UNSIZED], D_08A24A08[UNSIZED], D_08A24A14[UNSIZED], D_08A24A20[UNSIZED], D_08A24A24[UNSIZED], D_08A24A30[UNSIZED];
extern int D_08A2B7F8;
extern void func_089848EC(int, const char *);
extern int func_08980A68(int, int, const char *);
extern int func_089809B8(int, int, const char *);
extern long long func_08980954(int, int, const char *);

int func_0898118C(struct Toc *toc, struct Entry *entry, int index)
{
    int table = toc->table;
    if (table == 0) {
        func_089848EC(0, D_08A24978);
        return 0;
    }
    if (index >= toc->count) {
        func_089848EC(0, D_08A249A4);
        return 0;
    }
    entry->dir = func_08980A68(table, index, D_08A2499C);
    entry->name = func_08980A68(table, index, D_08A249F0);
    entry->size = func_089809B8(table, index, D_08A249FC);
    entry->extract = func_089809B8(table, index, D_08A24A08);
    if (toc->header->version >= 8)
        entry->offset = func_08980954(table, index, D_08A24A14) + toc->header->base;
    else
        entry->offset = func_08980954(table, index, D_08A24A14) + 0x800;
    entry->id = func_089809B8(table, index, D_08A24A20);
    entry->user = func_08980A68(table, index, D_08A24A24);
    entry->crc = func_089809B8(table, index, D_08A24A30);
    if (entry->size == 0 || D_08A2B7F8 != 1)
        entry->crc = 0;
    if (entry->size != 0 && entry->extract == 0)
        entry->extract = entry->size;
    return 1;
}
