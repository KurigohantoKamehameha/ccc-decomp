#include "game/sg_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

struct VG {
    int group;
    const int *voices;

    int Group() const { return group; }

    const int *Ids() const { return voices; }

    int Id(int i) const { return voices[i]; }
};

extern "C" {
extern VG g_SgVoices[12];
}

inline void Pl(int id)
{
    int z = 0;
    Sound_PlayVoice((SoundView *)g_Sound, id, 1, z, 0, 0x7F);
}

void Sg_PlayVoice(void *sg, int voice)
{
    int group = Sg_GetVoiceGroup((int)sg, Sg_GetSelectedUnlockedIndex((Sg *)sg));
    for (unsigned int i = 0; i < 12; i++) {
        const VG &e = g_SgVoices[i];
        if (e.group == group) {
            const int *ids = e.voices;
            int v = voice;
            if (v >= 0 && v <= 10)
                Pl(ids[v]);
            break;
        }
    }
}
