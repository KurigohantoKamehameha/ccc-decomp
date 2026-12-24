#include "game/script.h"
#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/model_funcs.h"
#include "game/script_funcs.h"

struct FieldMapView : FieldMap {
    void Fin(int c)
    {
        color = c;
        fadeLength = fadeTime = -1;
    }

    void Sc(int c) { color = c; }

    int Gc() const { return color; }

    void Rs() { fadeLength = fadeTime = -1; }
};

struct Slot {
    int flags;
    char p[0xC];
    char body[0x6B0];
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Lerp(const int &from, const int &to, const int &n, const int &t)
{
    unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
    unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
    unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
    unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
    return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}

void FieldMap_Update(FieldMapView *view)
{
    if (view->script) {
        Script_Update((Script *)view->script, 0);
        for (int i = 0; i < 5; i++)
            if (((Slot *)view->models)[i].flags & 1)
                Model_Update((Model *)(((Slot *)view->models)[i].body));
        if (view->fadeLength >= 0) {
            if (view->fadeLength != view->fadeTime)
                view->color = Lerp(view->fadeFrom, view->fadeTo, view->fadeLength, view->fadeTime);
            else {
                view->color = view->fadeTo;
                view->Rs();
                FieldMap_SetColor(view, view->color);
            }
            view->fadeTime++;
            view->fadeTime = Clamp(view->fadeTime, 0, view->fadeLength);
        }
    }
}
