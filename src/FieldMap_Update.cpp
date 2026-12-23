#include "game/script.h"

struct Slot { int flags; char p[0xC]; char body[0x6B0]; };
struct S { Slot *slots; void *script; char p[0x58]; int total, cur, from, to, color; void Fin(int c) { color = c; total = cur = -1; } void Sc(int c) { color = c; } int Gc() const { return color; } void Rs() { total = cur = -1; } };
extern "C" { void Model_Update(void *); void FieldMap_SetColor(S *, int); }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int Lerp(const int &from, const int &to, const int &n, const int &t) {
unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}
extern "C" void FieldMap_Update(S *s)
{
    if (s->script)
    {
        Script_Update((Script *)s->script, 0);
        for (int i = 0; i < 5; i++)
            if (s->slots[i].flags & 1)
                Model_Update(s->slots[i].body);
        if (s->total >= 0)
        {
            if (s->total != s->cur)
                s->color = Lerp(s->from, s->to, s->total, s->cur);
            else
            {
                s->color = s->to;
                s->Rs(); FieldMap_SetColor(s, s->color);
            }
            s->cur++;
            s->cur = Clamp(s->cur, 0, s->total);
        }
    }
}
