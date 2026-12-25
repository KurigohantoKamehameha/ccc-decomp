#include "game/screen_state.h"
#include "game/state_prop.h"
#include "game/gallery_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

struct Info {
    int a, b, c, d, e, f, g;
    bool h, i;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}

    int Index() const { return a * 2 + b; }
};

struct Gallery {
    char p[0x100];
    char state[0x14];
    Info info;
};

extern "C" {
extern const ScreenStateFunc Gallery_UpdatePrevPage_method;
extern const ScreenStateFunc Gallery_UpdateNextPage_method;
extern const ScreenStateFunc Gallery_UpdateView_method;
extern const ScreenStateFunc Gallery_UpdateMovie_method;
extern const ScreenStateFunc Gallery_UpdateClose_method;
}

void Gallery_UpdateSelect(Gallery *gallery)
{
    Info *cur = &gallery->info;
    if (MenuInput_IsCrossPressed(1)) {
        Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateClose_method, false);
    } else if (MenuInput_IsCirclePressed(-1)) {
        int e = cur->e, idx = cur->Index();
        if (Gallery_GetEntryPath((int)gallery, e, idx)) {
            Se_Play(SE_CONFIRM);
            Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateView_method, false);
        } else {
            int id = Gallery_GetEntryMovie((int)gallery, e, idx);
            if (id >= 0) {
                Se_Play(SE_CONFIRM);
                Info t = gallery->info;
                t.g = id;
                Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
                Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateMovie_method, false);
            } else
                Se_Play(SE_REFUSED);
        }
    } else {
        bool ch = false;
        Info t = gallery->info;
        int a = t.a, b = t.b, e = t.e;
        if (MenuInput_IsLPressed(1)) {
            t.c = 0;
            t.d = 0;
            Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdatePrevPage_method, false);
            if (--t.e < 0)
                t.e = 5;
            Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
            ch = true;
        } else if (MenuInput_IsRPressed(1)) {
            t.c = 0;
            t.d = 0;
            Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateNextPage_method, false);
            if (++t.e >= 6)
                t.e = 0;
            Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
            ch = true;
        } else {
            if (MenuInput_SelectLeftRightRepeat(&t.a, 2, 0, 1)) {
                if (a == 0 && t.a == 2) {
                    Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdatePrevPage_method, false);
                    if (--t.e < 0)
                        t.e = 5;
                    ch = true;
                } else if (a == 2 && t.a == 0) {
                    Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateNextPage_method, false);
                    if (++t.e >= 6)
                        t.e = 0;
                    ch = true;
                }
                Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
            }
            if (MenuInput_SelectUpDownWrap((Selection *)&t.b, 1, 0))
                Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
        }
        if (ch) {
            Info n = gallery->info;
            n.c = n.a;
            n.d = n.b;
            n.f = n.e;
            n.a = a;
            n.b = b;
            n.e = e;
            Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&n);
        }
    }
}
