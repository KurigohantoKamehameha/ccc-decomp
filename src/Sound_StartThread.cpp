#include "game/sound_funcs.h"
#include "game/se_globals.h"
#include "game/se_voice_globals.h"

extern "C" {
typedef struct Th Th;

struct Th {
    int id;
};

extern char D_089BE8AC[1];
extern char SeVoice_ThreadMain[];
int sceKernelCreateThread(char *, void *, int, int, int, void *);
int sceKernelStartThread(int, int, void *);

int Sound_StartThread(void)
{
    int created;
    int id;
    struct Th *t;
    g_SeVoiceThreadRunning = 1;
    created = sceKernelCreateThread(D_089BE8AC, SeVoice_ThreadMain, 0x11, 0x1000, 0, 0);
    t = (Th *)g_SeVoices;
    t->id = created;
    if (t->id < 0) {
        return -1;
    }
    id = t->id;
    if (sceKernelStartThread(id, 0, 0)) {
        return -1;
    }
    return 0;
}
}
