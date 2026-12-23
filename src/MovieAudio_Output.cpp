struct MovieState { unsigned char f0; char pad1[3]; int f4; };
struct Ring { char p0[0x10]; int pos; char p14[4]; int count; int size; };
extern "C" MovieState D_08B6C740;
extern "C" int D_08A2A170;
extern "C" void *D_08AEFDCC[2];
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" int func_08999F68(int, int, int, void *);
template<class T> static inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : (hi < v ? hi : v); }
extern "C" int MovieAudio_Output(Ring *r, void *src)
{
    int vol;
    memcpy(D_08AEFDCC[D_08A2A170], src, r->size);
    r->pos = (r->pos + 1) % r->count;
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
