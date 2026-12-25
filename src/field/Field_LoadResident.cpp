#include "game/named_id.h"
#include "game/bg_field.h"
#include "game/field_file.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
extern "C" {
struct Pak {
    int count;
    int f04;
    int f08;
    int f0C;
    FieldFileEntry recs[1];
};

struct Res {
    int id;
    void *data;

    Res() : id(-1), data(0) {}
};

struct Snd {
    int id;

    Snd() : id(-1) {}

    void Load(int);
};

struct RVec {
    int n;
    Res **items;
};

struct SVec {
    int n;
    Snd **items;
};

extern Pak *g_ResidentFile;
extern RVec g_ResidentEffects;
extern SVec g_ResidentSoundBanks;
extern const char D_08A20288[];
extern const char D_08A202AC[];
extern const char D_08A202D0[];
extern const char D_08A202E0[];

void EffectSystem_AddPack(void *, int, int);
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

inline void *operator new[](unsigned int size)
{
    return Mem_NewArray(size);
}

inline void Snd::Load(int k)
{
    Sound_LoadBank((Sound *)g_Sound, k);
    id = k;
}

inline int FindBank(const char *name)
{
    NamedId tab[2];
    tab[0].name = D_08A202D0;
    tab[0].id = 0x3E;
    tab[1].name = D_08A202E0;
    tab[1].id = 5;
    int id = -1;
    for (unsigned int i = 0; i < 2; i++) {
        if (!strcmp(tab[i].name, name)) {
            id = tab[i].id;
            break;
        }
    }
    return id;
}

void Field_LoadResident(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return;
    char path[0x100];
    int kind = bgField->residentKind;
    memset(path, 0, 0xFF);
    if (kind == 1) {
        sprintf(path, D_08A20288);
    } else {
        sprintf(path, D_08A202AC);
    }
    g_ResidentFile = (Pak *)File_Load(path, 0, 0, -1, 0, 0);
    if (!g_ResidentFile)
        return;
    FieldFileEntry *recs = g_ResidentFile->recs;
    FieldFileEntry *entry = recs;
    for (int i = 0; i < g_ResidentFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2:
            g_ResidentSoundBanks.n++;
            break;
        case 0:
            g_ResidentEffects.n++;
            break;
        }
    }
    entry = recs;
    if (g_ResidentSoundBanks.n > 0) {
        g_ResidentSoundBanks.items = new Snd *[g_ResidentSoundBanks.n];
        memset(g_ResidentSoundBanks.items, 0, g_ResidentSoundBanks.n * 4);
    }
    if (g_ResidentEffects.n > 0) {
        g_ResidentEffects.items = new Res *[g_ResidentEffects.n];
        memset(g_ResidentEffects.items, 0, g_ResidentEffects.n * 4);
    }
    int ia = 0, ib = 0;
    for (int i = 0; i < g_ResidentFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2: {
            Snd *s = new Snd;
            if (s) {
                s->Load(FindBank(entry->name));
                g_ResidentSoundBanks.items[ib] = s;
                ib++;
            }
            break;
        }
        case 0:
            g_ResidentEffects.items[ia] = new Res;
            g_ResidentEffects.items[ia]->data = File_Load(entry->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack(g_ResidentEffects.items[ia]->data, 1, 0);
            ia++;
            break;
        }
    }
}
