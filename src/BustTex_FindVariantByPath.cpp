#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern void Path_GetFileName(char *, char *);

typedef struct Entry
{
    int f0;
    const char *name;
    int id;
} Entry;

extern const Entry g_BustNames[1];

int BustTex_FindVariantByPath(const char *name)
{
    char buf[255];
    int result = -1;
    unsigned int i;
    memset(buf, 0, 255);
    Path_StripExt((void *)name, buf);
    Path_GetFileName(buf, buf);
    i = 0;
    const Entry *entry = g_BustNames;
    do {
        int different = strcmp(buf, entry->name);
        ++i;
        if (!different) {
            result = entry->id;
            break;
        }
        ++entry;
    } while (i < 110);
    return result;
}
}
