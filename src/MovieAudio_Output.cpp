#include "game/movie_audio.h"

struct MovieState { unsigned char f0; char pad1[3]; int f4; };

extern "C" MovieState D_08B6C740;
extern "C" int D_08A2A170;
extern "C" void *D_08AEFDCC[2];
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" int func_08999F68(int, int, int, void *);
template<class T> static inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : (hi < v ? hi : v); }
extern "C" int MovieAudio_Output(MovieAudio *r, void *src)
{
    int vol;
    memcpy(D_08AEFDCC[D_08A2A170], src, r->bufferSize);
    r->readIndex = (r->readIndex + 1) % r->bufferCount;
    vol = 0x2500;
    if (D_08B6C740.f0) {
        float t = (float)D_08B6C740.f4 / 5.0f;
        float v = Clamp(t, 0.0f, 1.0f);
        vol = (int)(v * -9472.0f + 9472.0f);
    }
    func_08999F68(0, vol, vol, D_08AEFDCC[D_08A2A170]);
    D_08A2A170 ^= 1;
    return 0;
}
