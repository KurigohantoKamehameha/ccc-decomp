#include "game/libc_funcs.h"
#include "game/portrait_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char s_fmt_s[1];
}

void Portrait_LoadTexture(int p0, int p1, int p2, int p3)
{
    TexBank_Load((char *)p1, p0, (p3 & 0xFF));
}

struct R {
    int key;
    int a;
    int b;
};

extern "C" {
extern struct R g_PortraitTable[1];
}

extern void *Portrait_Find(int k)
{
    struct R *p = g_PortraitTable;
    for (unsigned i = 0; i < 4; i++, p++)
        if (k == p->key)
            return p;
    return 0;
}

extern "C" {
extern struct R g_PortraitExTable[1];
}

extern void *Portrait_FindEx(int k)
{
    struct R *p = g_PortraitExTable;
    for (unsigned i = 0; i < 4; i++, p++)
        if (k == p->key)
            return p;
    return 0;
}

extern "C" {
extern struct R g_PortraitEventTable[1];
}

extern void *Portrait_FindEvent(int k)
{
    struct R *p = g_PortraitEventTable;
    for (unsigned i = 0; i < 13; i++, p++)
        if (k == p->key)
            return p;
    return 0;
}

typedef struct Entry {
    int f0;
    void *context;
    const char *format;
} Entry;

int Portrait_Load(int id, void *data, int n, unsigned char alternate, unsigned char option)
{
    char path[128];
    Entry *entry;
    if (alternate)
        entry = (Entry *)Portrait_FindEx(id);
    else
        entry = (Entry *)Portrait_Find(id);
    if (entry) {
        void *context;
        memset(path, 0, 128);
        const char *format = entry->format;
        if (n < 0) {
            sprintf(path, s_fmt_s, format);
            context = entry->context;
        } else {
            sprintf(path, format, n);
            context = entry->context;
        }
        Portrait_LoadTexture((int)context, (int)path, (int)data, option);
        return 1;
    }
    return 0;
}

struct S1 {
    char pad0[0x4];
    int bank;
};

void Portrait_Free(void *arg0)
{
    S1 *result = (S1 *)Portrait_Find((int)arg0);
    if (result == 0) {
        return;
    }
    TexBank_Free(result->bank);
}

int Portrait_LoadEvent(int id, void *data, int n)
{
    char path[128];
    Entry *entry = (Entry *)Portrait_FindEvent(id);
    if (!entry)
        goto failure;
    memset(path, 0, sizeof(path));
    if (n < 0)
        sprintf(path, s_fmt_s, entry->format);
    else
        sprintf(path, entry->format, n);
    Portrait_LoadTexture((int)entry->context, (int)path, (int)data, 0);
    return 1;
failure:
    return 0;
}

void Portrait_FreeEvent(int arg0)
{
    S1 *result = (S1 *)Portrait_FindEvent(arg0);
    if (result == 0) {
        return;
    }
    TexBank_Free(result->bank);
}
