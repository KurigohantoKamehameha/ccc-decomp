#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/libc_funcs.h"
#include "game/portrait_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char s_fmt_s[UNSIZED];
}

void Portrait_LoadTexture(int bank, Addr path, Addr unused, int option)
{
    TexBank_Load((char *)path, bank, (option & 0xFF));
}

struct PortraitEntry {
    int id;
    int bank;
    REF(const char) format;
};

extern "C" {
extern struct PortraitEntry g_PortraitTable[UNSIZED];
extern struct PortraitEntry g_PortraitExTable[UNSIZED];
extern struct PortraitEntry g_PortraitEventTable[UNSIZED];
}

void *Portrait_Find(Addr id)
{
    PortraitEntry *entry = g_PortraitTable;
    for (unsigned i = 0; i < 4; i++, entry++)
        if (id == entry->id)
            return entry;
    return 0;
}

void *Portrait_FindEx(int id)
{
    PortraitEntry *entry = g_PortraitExTable;
    for (unsigned i = 0; i < 4; i++, entry++)
        if (id == entry->id)
            return entry;
    return 0;
}

void *Portrait_FindEvent(int id)
{
    PortraitEntry *entry = g_PortraitEventTable;
    for (unsigned i = 0; i < 13; i++, entry++)
        if (id == entry->id)
            return entry;
    return 0;
}

int Portrait_Load(int id, void *data, int variant, unsigned char alternate, unsigned char option)
{
    char path[128];
    PortraitEntry *entry;
    if (alternate)
        entry = (PortraitEntry *)Portrait_FindEx(id);
    else
        entry = (PortraitEntry *)Portrait_Find(id);
    if (entry) {
        int bank;
        memset(path, 0, 128);
        const char *format = entry->format;
        if (variant < 0) {
            sprintf(path, s_fmt_s, format);
            bank = entry->bank;
        } else {
            sprintf(path, format, variant);
            bank = entry->bank;
        }
        Portrait_LoadTexture(bank, (Addr)path, (Addr)data, option);
        return 1;
    }
    return 0;
}

void Portrait_Free(void *id)
{
    PortraitEntry *result = (PortraitEntry *)Portrait_Find((Addr)id);
    if (result == 0) {
        return;
    }
    TexBank_Free(result->bank);
}

int Portrait_LoadEvent(int id, void *data, int variant)
{
    char path[128];
    PortraitEntry *entry = (PortraitEntry *)Portrait_FindEvent(id);
    if (!entry)
        goto failure;
    memset(path, 0, sizeof(path));
    if (variant < 0)
        sprintf(path, s_fmt_s, entry->format);
    else
        sprintf(path, entry->format, variant);
    Portrait_LoadTexture(entry->bank, (Addr)path, (Addr)data, 0);
    return 1;
failure:
    return 0;
}

void Portrait_FreeEvent(int id)
{
    PortraitEntry *result = (PortraitEntry *)Portrait_FindEvent(id);
    if (result == 0) {
        return;
    }
    TexBank_Free(result->bank);
}
