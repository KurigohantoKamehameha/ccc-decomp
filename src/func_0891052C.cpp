extern "C" int D_08ADFB74[];
extern "C" int func_08910440(int);
template<class T> static inline void Clamp(T &v, const T &lo, const T &hi) { if (v < lo) v = lo; else if (hi < v) v = hi; }

extern "C" void func_0891052C(int i, int v)
{
    if (func_08910440(i)) {
        Clamp(v, 0, 0x7F);
        D_08ADFB74[i] = v;
    }
}
