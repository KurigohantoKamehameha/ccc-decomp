#include "game/stl.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"

struct P {
    int f0, f4;
    void *header, *body;
    int id;

    int Id() const { return id; }
};

struct Snd {
    List<P *> l;
};

extern "C" {
extern char D_08A1BF94[1], D_08A1BF9C[1];
}

int Sound_LoadPbd(Sound *sound, const char *n)
{
    Snd *s = (Snd *)sound;
    char a[256], b[256];
    strcpy(a, n);
    strcat(a, D_08A1BF94);
    strcpy(b, n);
    strcat(b, D_08A1BF9C);
    P *p = (P *)Mem_New(0x14);
    p->header = Sound_LoadFile(s, a);
    p->body = Sound_LoadFile(s, b);
    p->id = SeVoice_BindBank((int)p, (int)p->header, (int)p->body);
    int bad = 0;
    if (p->id < 0)
        bad = 1;
    if (bad) {
        if (p->header)
            File_Free(p->header);
        if (p->body)
            File_Free(p->body);
        if (p)
            Mem_Free(p);
        return -1;
    }
    s->l.push_back(p);
    return p->Id();
}
