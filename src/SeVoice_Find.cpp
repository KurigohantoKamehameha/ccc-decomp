#include "game/se_voice_funcs.h"
#include "game/se_globals.h"

extern "C" {
struct E {
    char p[0x14];
    int serial;
    char q[0x28 - 0x18];
    unsigned char used;
    char r[3];
};

int SeVoice_Find(int key)
{
    int i;
    int r = -1;
    for (i = 0; i < 32; i++) {
        if (((E *)g_SeVoices)[i].used && ((E *)g_SeVoices)[i].serial == key) {
            r = i;
            break;
        }
    }
    return r;
}
}
