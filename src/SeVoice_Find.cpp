#include "game/se_voice_funcs.h"

extern "C" {
struct E {
    char p[0x14];
    int serial;
    char q[0x28 - 0x18];
    unsigned char used;
    char r[3];
};
extern struct E *g_SeVoices;

int SeVoice_Find(int key)
{
    int i;
    int r = -1;
    for (i = 0; i < 32; i++) {
        if (g_SeVoices[i].used && g_SeVoices[i].serial == key) {
            r = i;
            break;
        }
    }
    return r;
}
}
