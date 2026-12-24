#include "game/battle_fade.h"
struct BattleFadeView : BattleFade {
    bool Run() const { return length >= 0; } bool Going() const { return length != time; }
};




template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int Lerp(const int &from, const int &to, const int &n, const int &t) {
unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}
extern "C" void BattleFade_Update(BattleFadeView *f)
{
    if (f->length > -1)
    {
        if (f->Going())
            { int to = f->to; f->color = Lerp(f->from, to, f->length, f->time); }
        else
            f->color = f->to;
        ++f->time;
        f->time = Clamp<int>(f->time, 0, f->length);
    }
}
