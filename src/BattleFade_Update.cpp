struct Fade { int total, cur, from, to, now; bool Run() const { return total >= 0; } bool Going() const { return total != cur; } };
template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int Lerp(const int &from, const int &to, const int &n, const int &t) {
unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}
extern "C" void BattleFade_Update(Fade *f)
{
    if (f->total > -1)
    {
        if (f->Going())
            { int to = f->to; f->now = Lerp(f->from, to, f->total, f->cur); }
        else
            f->now = f->to;
        ++f->cur;
        f->cur = Clamp<int>(f->cur, 0, f->total);
    }
}
