#include "game/sound.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}
#ifdef __cplusplus
extern "C" {
#endif

int Sound_PlaySe(Sound *s, int id, int a, int b, unsigned char flag, int c, int vol, int pan)
{
    if (id < 0 || id >= 0xF1 || s->banks[id] == -1)
        return 0;
    vol = Clamp(vol, 0, 0x7F);
    vol = (int)((float)vol * ((float)s->seVolume / 10.0f));
    pan = Clamp(pan, 0, 0x7F);
    return SeVoice_Play(s->banks[id], a, b, c, vol, pan, flag);
}
#ifdef __cplusplus
}
#endif
