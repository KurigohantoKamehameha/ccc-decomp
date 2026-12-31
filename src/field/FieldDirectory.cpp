#include "game/ref.h"
#include "game/field_directory.h"
#include "game/bust_tex_funcs.h"
#include "game/dungeon_icon_funcs.h"
#include "game/field_directory_funcs.h"
#include "game/field_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

FieldDirectory *FieldDirectory_Ctor(FieldDirectory *dir)
{
    dir->fileCount = 0;
    dir->nameCount = 0;
    memset(dir->entries, 0, sizeof(dir->entries));
    memset(dir->names, 0, sizeof(dir->names));
    return dir;
}

void FieldDirectory_Dtor(FieldDirectory *fieldDirectory, int flag)
{
    if (fieldDirectory && (flag & 1))
        Mem_Free(fieldDirectory);
}

typedef struct Rec {
    int id;
    unsigned int items[4];
    unsigned int text[2];
} Rec;

typedef struct Item {
    char b[0x30];
} Item;

#define TEXTS(buf)                                                                                                     \
    memset(buf, 0, 0x80);                                                                                              \
    BustTex_BuildFieldPath(buf, 0x80, j);                                                                              \
    if (strlen(buf)) {                                                                                                 \
        if (j == 0 || j == 1 || j == 0x28 || j == 0x29) {                                                              \
            memcpy(((char (*)[128]) & out->names)[m], buf, 0x80);                                                      \
            m++;                                                                                                       \
        } else {                                                                                                       \
            memcpy(&((Item *)&out->entries)[n], buf, 0x30);                                                            \
            n++;                                                                                                       \
        }                                                                                                              \
    }                                                                                                                  \
    DungeonIcon_BuildFieldPath(buf, 0x80, j);                                                                          \
    if (j == 0) {                                                                                                      \
        if (strlen(buf)) {                                                                                             \
            memcpy(((char (*)[128]) & out->names)[m], buf, 0x30);                                                      \
            m++;                                                                                                       \
        }                                                                                                              \
    } else if (strlen(buf)) {                                                                                          \
        memcpy(&((Item *)&out->entries)[n], buf, 0x30);                                                                \
        n++;                                                                                                           \
    }

struct ItemTab {
    int n;
    Item v[1];
};

struct RecTab {
    int n;
    Rec v[1];
};

static inline int HasI(Rec *record, int i, int j)
{
    int on = 0;
    if (j >= 0 && j < 32) {
        if (record[i].items[0] & (1 << j))
            on = 1;
    } else if (j >= 32 && j < 64) {
        if (record[i].items[1] & (1 << (j - 32)))
            on = 1;
    } else if (j >= 64 && j < 96) {
        if (record[i].items[2] & (1 << (j - 64)))
            on = 1;
    } else if (j >= 96 && j < 128) {
        if (record[i].items[3] & (1 << (j - 96)))
            on = 1;
    }
    return on;
}

bool FieldDirectory_Find(int id, FieldDirectory *out)
{
    if (!(*(REF(int) *)&g_FieldDirList) || !((int *)g_FieldFileList))
        return 0;
    ItemTab *table = (ItemTab *)((int *)g_FieldFileList);
    int fileCount = *((int *)g_FieldFileList);
    RecTab *rl = (RecTab *)(*(REF(int) *)&g_FieldDirList);
    Item *files = table->v;
    int recordCount = *(*(REF(int) *)&g_FieldDirList);
    Rec *record = rl->v;
    for (int i = 0; i < recordCount; i++) {
        if (record[i].id == id) {
            int n = 0, m = 0;
            for (int j = 0; j < fileCount; j++)
                if (HasI(record, i, j)) {
                    memcpy(&((Item *)&out->entries)[n], &files[j], sizeof(Item));
                    n++;
                }
            m = 0;
            for (int j = 0; j < 64; j++) {
                if (j >= 0 && j < 32) {
                    if (record[i].text[0] & (1 << j)) {
                        char buf[0x80];
                        TEXTS(buf)
                    }
                } else if (j >= 32 && j < 64) {
                    if (record[i].text[1] & (1 << (j - 32))) {
                        char buf[0x80];
                        TEXTS(buf)
                    }
                }
            }
            out->nameCount = m;
            out->fileCount = n;
            out->hasServantVariant =
                (record[i].text[0] & 1) || (record[i].text[1] & 0x100) || (record[i].text[1] & 0x200);
            out->hasSakuraVariant = (record[i].text[0] & 2) != 0;
            break;
        }
    }
    // Also when no record has the id; out then stays as the caller made it.
    return 1;
}
