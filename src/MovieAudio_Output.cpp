#include "game/movie_audio.h"

struct MovieState { unsigned char skipping; char pad1[3]; int fadeFrame; };

extern "C" MovieState g_MoviePlayback;
extern "C" int D_08A2A170;
extern "C" void *g_MovieAudioOutput[2];
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" int func_08999F68(int, int, int, void *);
template<class T> static inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : (hi < v ? hi : v); }
extern "C" int MovieAudio_Output(MovieAudio *r, void *src)
{
    int vol;
    memcpy(g_MovieAudioOutput[D_08A2A170], src, r->bufferSize);
    r->readIndex = (r->readIndex + 1) % r->bufferCount;
    vol = 0x2500;
    if (g_MoviePlayback.skipping) {
        float t = (float)g_MoviePlayback.fadeFrame / 5.0f;
        float v = Clamp(t, 0.0f, 1.0f);
        vol = (int)(v * -9472.0f + 9472.0f);
    }
    func_08999F68(0, vol, vol, g_MovieAudioOutput[D_08A2A170]);
    D_08A2A170 ^= 1;
    return 0;
}
