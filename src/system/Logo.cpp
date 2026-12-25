#include "game/logo.h"
#include "game/logo_funcs.h"
#include "game/logo_globals.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/surface_funcs.h"
#include "game/surface_setup.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern int s_interface_logo_0000_txb;
}

void Logo_LoadAssets(void)
{
    int mem;
    int logo;

    if (g_Logo == 0) {
        TexBank_Load((char *)&s_interface_logo_0000_txb, 0x195, 0);
        logo = 0;
        mem = (int)(Mem_New(0xC0));
        if (mem != 0) {
            Logo_Update((Logo *)mem);
            logo = mem;
        }
        g_Logo = (Logo *)logo;
    }
}

void Logo_Close(void)
{
    if (g_Logo == 0)
        return;
    Sound_StopStream((Sound *)g_Sound);
    TexBank_Free(0x195);
    g_Logo->done = 1;
    g_Logo = 0;
}

int Logo_IsDone(void)
{
    if (g_Logo == 0) {
        return 0;
    }
    return (g_Logo->flags & 1);
}

typedef struct UpdateSurface {
    Vec2A position;
    char pad10[16];
    unsigned int color;
    int mode, flags;
    char pad2C[12];
    int active;
    char pad3C[20];
} UpdateSurface;

typedef struct UpdateLogo {
    char pad[0x44];
    void *table;
    char gap[8];
    UpdateSurface surface;
    int fA0, fA4, fA8, fAC, fB0, fB4, fB8, index;
} UpdateLogo;

Logo *Logo_Update(Logo *logoArg)
{
    UpdateLogo *logo = (UpdateLogo *)logoArg;
    Task_Ctor((Task *)logo, 0);
    logo->table = Logo_vtable;
    UpdateSurface *surface = &logo->surface;
    Surface_Ctor((Surface *)surface);
    logo->fA0 = 0;
    logo->fB4 = 0;
    logo->fB8 = 0;
    logo->fA8 = 0;
    logo->fAC = 0;
    logo->fB0 = 0;
    logo->fA4 = 0;
    logo->index = 0;
    Vec2A origin;
    origin.x = origin.y = 0.0f;
    surface->position = origin;
    Surface_SetResource((Surface *)surface, g_LogoImages[logo->index]);
    logo->surface.color = 0xFFFFFFFFu;
    logo->surface.color &= 0xFFFFFF;
    logo->surface.mode = 1;
    logo->surface.flags = 0;
    logo->surface.active = 1;
    Task_AddChild((Task *)g_RootTask, (Task *)logo);
    Task_SetPriority((Task *)logo, 7);
    return (Logo *)logo;
}

void Logo_Dtor(Logo *logo, int flag)
{
    if (logo) {
        logo->vtable = Logo_vtable;
        Surface_Dtor((Surface *)logo->surface, 2);
        Task_Dtor((Task *)logo, 0);
        if (flag & 1)
            Mem_Free(logo);
    }
}

struct Timing {
    int wait;
    int hold;
};

struct Slideshow {
    char pad00[0x50];
    Surface image;
    int step;
    unsigned int flags;
    int timer;
    int frame, duration;
    int start, end;
    int index;

    bool FadeDone() const { return frame == duration; }
};

extern "C" {
extern const Timing g_LogoFrames[5];
}

void Logo_UpdateTask(Slideshow *show)
{
    switch (show->step) {
    case 0:
        show->step = 10;
        break;
    case 10:
        Logo_StartFade((Logo *)show, 0, 255, 15);
        ++show->step;
        break;
    case 11:
        if (show->FadeDone()) {
            show->timer = 0;
            ++show->step;
        }
        break;
    case 12: {
        const Timing &timing = g_LogoFrames[show->index];
        int wait = timing.wait;
        int hold = timing.hold;
        if (++show->timer == (int)((unsigned int)wait + hold))
            ++show->step;
        break;
    }
    case 13:
        Logo_StartFade((Logo *)show, 255, 0, 15);
        ++show->step;
        break;
    case 14:
        if (show->FadeDone()) {
            if (++show->index == 5) {
                show->step = 20;
            } else {
                Surface_SetResource(&show->image, g_LogoImages[show->index]);
                show->step = 10;
            }
        }
        break;
    case 20:
        show->flags |= 1;
        break;
    }
    if (show->frame < show->duration) {
        float progress = (float)++show->frame / show->duration;
        float alpha = (int)(show->start + (show->end - show->start) * progress);
        int color = show->image.color;
        int opacity = (int)((unsigned int)(int)alpha << 24) >> 24;
        show->image.color = (((unsigned int)opacity & 255) << 24) | (((color >> 16) & 255) << 16) |
                            (((color >> 8) & 255) << 8) | (color & 255);
    }
    if (show->step == 12) {
        int wait = g_LogoFrames[show->index].wait;
        if ((!wait || show->timer >= wait) && Logo_IsSkipPressed())
            show->step = 13;
    }
}

void Logo_Draw(Logo *logo)
{
    if (!((logo->flags & 1) != 0)) {
        Surface_Draw((Surface *)&logo->surface);
    }
}

void Logo_StartFade(Logo *logo, int fadeFrom, int fadeTo, int fadeLength)
{
    logo->fadeFrom = fadeFrom;
    logo->fadeTo = fadeTo;
    logo->fadeTime = 0;
    logo->fadeLength = fadeLength;
    logo->color = (((((((fadeFrom << 24) >> 24) & 0xFF) << 24) | (((logo->color >> 16) & 0xFF) << 16)) |
                       (((logo->color >> 8) & 0xFF) << 8)) |
                   (logo->color & 0xFF));
}

int Logo_IsSkipPressed(void)
{
    if (((g_Pad.btn[9].pressed == 0) & 0xFF) || ((g_Pad.btn[1].pressed == 0) & 0xFF)) {
        return 1;
    }
    return 0;
}
