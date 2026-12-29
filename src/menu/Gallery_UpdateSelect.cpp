#include "game/gallery_screen.h"
#include "game/screen_state.h"
#include "game/state_prop.h"
#include "game/gallery_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

inline int Index(const GalleryScreenParams *galleryScreenParams)
{
    return galleryScreenParams->column * 2 + galleryScreenParams->row;
}

struct Gallery {
    char p[0x100];
    char state[0x14];
    GalleryScreenParams info;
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
    GalleryScreenParams *cur = &gallery->info;
    if (MenuInput_IsCrossPressed(1)) {
        Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateClose_method, false);
    } else if (MenuInput_IsCirclePressed(-1)) {
        int e = cur->option, idx = Index(cur);
        if (Gallery_GetEntryPath((int)gallery, e, idx)) {
            Se_Play(SE_CONFIRM);
            Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateView_method, false);
        } else {
            int id = Gallery_GetEntryMovie((int)gallery, e, idx);
            if (id >= 0) {
                Se_Play(SE_CONFIRM);
                GalleryScreenParams t = gallery->info;
                t.voice = id;
                Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
                Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateMovie_method, false);
            } else
                Se_Play(SE_REFUSED);
        }
    } else {
        bool ch = false;
        GalleryScreenParams t = gallery->info;
        int a = t.column, b = t.row, e = t.option;
        if (MenuInput_IsLPressed(1)) {
            t.image = 0;
            t.motion = 0;
            Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdatePrevPage_method, false);
            if (--t.option < 0)
                t.option = 5;
            Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
            ch = true;
        } else if (MenuInput_IsRPressed(1)) {
            t.image = 0;
            t.motion = 0;
            Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateNextPage_method, false);
            if (++t.option >= 6)
                t.option = 0;
            Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
            ch = true;
        } else {
            if (MenuInput_SelectLeftRightRepeat(&t.column, 2, 0, 1)) {
                if (a == 0 && t.column == 2) {
                    Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdatePrevPage_method, false);
                    if (--t.option < 0)
                        t.option = 5;
                    ch = true;
                } else if (a == 2 && t.column == 0) {
                    Gallery_SetState((ScreenState *)gallery->state, Gallery_UpdateNextPage_method, false);
                    if (++t.option >= 6)
                        t.option = 0;
                    ch = true;
                }
                Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
            }
            if (MenuInput_SelectUpDownWrap((Selection *)&t.row, 1, 0))
                Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&t);
        }
        if (ch) {
            GalleryScreenParams n = gallery->info;
            n.image = n.column;
            n.motion = n.row;
            n.index = n.option;
            n.column = a;
            n.row = b;
            n.option = e;
            Gallery_SetParam((ScreenState *)gallery->state, (const GalleryScreenParams *)&n);
        }
    }
}
