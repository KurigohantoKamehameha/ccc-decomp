extern "C" int D_08ADFB74[];
extern "C" int At3_IsPlaying(int);
template<class T> static inline void Clamp(T &v, const T &lo, const T &hi) { if (v < lo) v = lo; else if (hi < v) v = hi; }

extern "C" void At3_SetVolume(int i, int v)
{
    if (At3_IsPlaying(i)) {
        Clamp(v, 0, 0x7F);
        D_08ADFB74[i] = v;
    }
}
