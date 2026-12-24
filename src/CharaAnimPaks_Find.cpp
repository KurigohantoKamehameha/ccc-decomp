#include "game/chara_anim_paks.h"

struct Row {
    int a, b, c;
};

struct Dir {
    int v[8];
    Dir();
    ~Dir();
};

struct Entry {
    int a;
    char name[0x7C];
    Entry();
    ~Entry();
};

extern "C" {
extern const char s_fmt_04d[1];
void AnimArcHeader_Ctor(void *);
int AnimArc_ReadHeader(int, void *);
void AnimArcHeader_Dtor(void *, int);
void AnimArcEntry_Ctor(void *);
int AnimArc_GetEntry(int, void *, int);
void AnimArcEntry_Dtor(void *, int);
int CharaAnimPaks_GetCount(CharaAnimPaks *);
char *Str_FindLastChar(char *, int);
int sprintf(char *, const char *, ...);
void *memset(void *, int, unsigned int);
int strncmp(const char *, const char *, unsigned int);
}

inline Dir::Dir()
{
    AnimArcHeader_Ctor(this);
}

inline Dir::~Dir()
{
    AnimArcHeader_Dtor(this, 2);
}

inline Entry::Entry()
{
    AnimArcEntry_Ctor(this);
}

inline Entry::~Entry()
{
    AnimArcEntry_Dtor(this, 2);
}

extern "C" Row *CharaAnimPaks_Find(CharaAnimPaks *paks, int id)
{
    if (!(*(int *)&paks->file))
        return 0;
    Dir st;
    if (!AnimArc_ReadHeader((*(int *)&paks->file), &st))
        return 0;
    char name[8];
    memset(name, 0, 8);
    sprintf(name, s_fmt_04d, id);
    int n = CharaAnimPaks_GetCount(paks);
    for (int i = 0; i < n; i++) {
        Entry e;
        if (AnimArc_GetEntry((*(int *)&paks->file), &e, i)) {
            char *p = Str_FindLastChar(e.name, '/');
            if (p && !strncmp(name, p + 1, 4))
                return &((Row *)paks->anims)[i];
        }
    }
    return 0;
}
