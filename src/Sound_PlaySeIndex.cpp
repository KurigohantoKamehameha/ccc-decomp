#include "game/sound.h"
#include "game/sound_funcs.h"

extern "C" {
typedef struct SeEntry {
    int bank;
    int a;
    int b;
} SeEntry;

extern SeEntry g_SeTable[0x351];

int Sound_PlaySeIndex(Sound *s, int id, unsigned char c, int d, int e, int f)
{
    if (id >= 0 && id < 0x351) {
        SeEntry se = g_SeTable[id];
        if (s->banks[se.bank] != -1)
            return Sound_PlaySe(s, se.bank, se.a, se.b, c, d, e, f);
    }
    return 0;
}
}
