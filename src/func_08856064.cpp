template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void func_08856064(int *x, int *y)
{
    *x = Clamp<int>(*x, -179, 179);
    *y = Clamp<int>(*y, -124, 124);
}
