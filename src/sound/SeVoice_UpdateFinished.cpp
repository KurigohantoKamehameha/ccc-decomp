#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"

extern "C" {
struct V {
    char p[0x18];
    int handle;
    char q[0x28 - 0x1C];
    unsigned char used;
    char r[3];
};
extern struct V *g_SeVoices;

void SeVoice_UpdateFinished(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (g_SeVoices[i].used) {
            int status = sceSsVoiceGetStatus(g_SeVoices[i].handle);
            if (status < 0 || status == 1)
                g_SeVoices[i].used = 0;
        }
    }
}
}
