#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/vec_copy.h"
#include "game/state_prop.h"
#include "game/chunk_funcs.h"
#include "game/surface_funcs.h"

union Un {
    struct {
        unsigned char r, g, b, a;
    };

    unsigned int v;
};

struct Info {
    int a, b, c, d, e, f, g;
    bool h, i;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}

    int Index() const { return a * 2 + b; }
};

struct Mgr {
    char p[0x114];
    Info info;
};

extern "C" {
extern Mgr *g_Gallery;
extern const MethodValue Gallery_UpdateOpen_method, Gallery_UpdateSelect_method, Gallery_UpdatePrevPage_method,
    Gallery_UpdateNextPage_method, Gallery_UpdateView_method, Gallery_UpdateMovie_method, Gallery_UpdateClose_method;
extern const char *const g_GallerySampleParts[6];
extern const char *g_GalleryHelp00Part, *g_GalleryHelp01Part;
extern float g_LayoutTextOffsetY;
extern Pos2 g_LayoutTextScale;
bool Gallery_IsState(void *, const MethodValue &);
void Layout_SetPartAlphaNamed(Layout *, const char *, unsigned int);
void Layout_Draw(Layout *);
bool Gallery_IsEntryUnlocked(GalleryScreen *, int, int);
bool Gallery_IsEntryAlwaysShown(GalleryScreen *, int, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_DrawTextNamed(
    Layout *, const char *, const Pos2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned char);
}

extern "C" void Gallery_Draw(GalleryScreen *screen)
{
    Info info(g_Gallery->info);
    if (Gallery_IsState(((char *)&screen->state), Gallery_UpdateOpen_method) ||
        Gallery_IsState(((char *)&screen->state), Gallery_UpdateSelect_method) ||
        Gallery_IsState(((char *)&screen->state), Gallery_UpdatePrevPage_method) ||
        Gallery_IsState(((char *)&screen->state), Gallery_UpdateNextPage_method) ||
        Gallery_IsState(((char *)&screen->state), Gallery_UpdateView_method) ||
        Gallery_IsState(((char *)&screen->state), Gallery_UpdateMovie_method) ||
        Gallery_IsState(((char *)&screen->state), Gallery_UpdateClose_method)) {
        int id;
        if (info.h) {
            id = info.Index();
            for (unsigned int i = 0; i < 6; i++) {
                const char *n = g_GallerySampleParts[i];
                Un c;
                c.a = 0x80;
                if (i == id)
                    c.a = 0xFF;
                Layout_SetPartAlphaNamed(&screen->layout, n, c.v);
            }
        } else {
            for (unsigned int j = 0; j < 6; j++) {
                Un c;
                c.a = 0x80;
                Layout_SetPartAlphaNamed(&screen->layout, g_GallerySampleParts[j], c.v);
            }
        }
        Layout_Draw(&screen->layout);
        int e = info.e;
        int idx = info.Index();
        id = 100;
        if (Gallery_IsEntryUnlocked(screen, e, idx))
            id = info.e * 6 + info.a * 2 + info.b;
        else if (Gallery_IsEntryAlwaysShown(screen, e, idx))
            id = 0x65;
        const char *text = (const char *)Chunk_Find(((char *)&screen->text), id);
        if (text) {
            Layout_ShowPartNamed(&screen->layout, g_GalleryHelp00Part, true);
            Layout_DrawTextNamed(&screen->layout, g_GalleryHelp01Part, &g_LayoutTextScale, text,
                &Pos2(0.0f, g_LayoutTextOffsetY + 1.0f), 0, 3, 0xFFFFFFFF, 0);
        } else
            Layout_ShowPartNamed(&screen->layout, g_GalleryHelp00Part, false);
        if (Gallery_IsState(((char *)&screen->state), Gallery_UpdateView_method))
            Surface_Draw(&screen->image);
    }
}
