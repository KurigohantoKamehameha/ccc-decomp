#include "game/addr.h"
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
    Addr mem;
    Addr logo;

    if (g_Logo == 0) {
        TexBank_Load((char *)&s_interface_logo_0000_txb, 0x195, 0);
        logo = 0;
        mem = (Addr)(Mem_New(0xC0));
        if (mem != 0) {
            Logo_Ctor((Logo *)mem);
            logo = mem;
        }
        g_Logo = (Logo *)logo;
    }
}

void Logo_Close(void)
{
    if (g_Logo == 0)
        return;
    Sound_StopEffects((Sound *)g_Sound);
    TexBank_Free(0x195);
    g_Logo->done = 1;
    g_Logo = 0;
}

int Logo_IsDone(void)
{
    if (g_Logo == 0) {
        return 0;
    }
    return (g_Logo->flags & LOGO_DONE);
}

Logo *Logo_Ctor(Logo *logo)
{
    Task_Ctor((Task *)logo, 0);
    logo->vtable = Logo_vtable;
    Surface *surface = &logo->surface;
    Surface_Ctor(surface);
    logo->step = LOGO_START;
    logo->fadeFrom = 0;
    logo->fadeTo = 0;
    logo->timer = 0;
    logo->fadeTime = 0;
    logo->fadeLength = 0;
    logo->flags = 0;
    logo->index = 0;
    Vec2A origin;
    origin.x = origin.y = 0.0f;
    *(Vec2A *)&surface->pos = origin;
    Surface_SetResource(surface, g_LogoImages[logo->index]);
    logo->surface.color = 0xFFFFFFFFu;
    logo->surface.color &= 0xFFFFFF;
    logo->surface.layer = 1;
    logo->surface.priority = 0;
    logo->surface.enabled = 1;
    Task_AddChild((Task *)g_RootTask, (Task *)logo);
    Task_SetPriority((Task *)logo, 7);
    return logo;
}

void Logo_Dtor(Logo *logo, int flag)
{
    if (logo) {
        logo->vtable = Logo_vtable;
        Surface_Dtor(&logo->surface, 2);
        Task_Dtor((Task *)logo, 0);
        if (flag & 1)
            Mem_Free(logo);
    }
}

struct Timing {
    int wait;
    int hold;
};

static inline bool FadeDone(const Logo *show)
{
    return show->fadeTime == show->fadeLength;
}

extern "C" {
extern const Timing g_LogoFrames[LOGO_COUNT];
}

void Logo_UpdateTask(Logo *show)
{
    switch (show->step) {
    case LOGO_START:
        show->step = LOGO_FADE_IN;
        break;
    case LOGO_FADE_IN:
        Logo_StartFade(show, 0, 255, 15);
        ++show->step;
        break;
    case LOGO_WAIT_FADE_IN:
        if (FadeDone(show)) {
            show->timer = 0;
            ++show->step;
        }
        break;
    case LOGO_SHOW: {
        const Timing &timing = g_LogoFrames[show->index];
        int wait = timing.wait;
        int hold = timing.hold;
        if (++show->timer == (int)((unsigned int)wait + hold))
            ++show->step;
        break;
    }
    case LOGO_FADE_OUT:
        Logo_StartFade(show, 255, 0, 15);
        ++show->step;
        break;
    case LOGO_WAIT_FADE_OUT:
        if (FadeDone(show)) {
            if (++show->index == LOGO_COUNT) {
                show->step = LOGO_END;
            } else {
                Surface_SetResource(&show->surface, g_LogoImages[show->index]);
                show->step = LOGO_FADE_IN;
            }
        }
        break;
    case LOGO_END:
        show->flags |= LOGO_DONE;
        break;
    }
    if (show->fadeTime < show->fadeLength) {
        float progress = (float)++show->fadeTime / show->fadeLength;
        float alpha = (int)(show->fadeFrom + (show->fadeTo - show->fadeFrom) * progress);
        int color = show->surface.color;
        int opacity = (int)((unsigned int)(int)alpha << 24) >> 24;
        show->surface.color = (((unsigned int)opacity & 255) << 24) | (((color >> 16) & 255) << 16) |
                              (((color >> 8) & 255) << 8) | (color & 255);
    }
    if (show->step == LOGO_SHOW) {
        int wait = g_LogoFrames[show->index].wait;
        if ((!wait || show->timer >= wait) && Logo_IsSkipPressed())
            show->step = LOGO_FADE_OUT;
    }
}

void Logo_Draw(Logo *logo)
{
    if (!((logo->flags & LOGO_DONE) != 0)) {
        Surface_Draw(&logo->surface);
    }
}

void Logo_StartFade(Logo *logo, int fadeFrom, int fadeTo, int fadeLength)
{
    logo->fadeFrom = fadeFrom;
    logo->fadeTo = fadeTo;
    logo->fadeTime = 0;
    logo->fadeLength = fadeLength;
    logo->surface.color = (((((((fadeFrom << 24) >> 24) & 0xFF) << 24) | (((logo->surface.color >> 16) & 0xFF) << 16)) |
                               (((logo->surface.color >> 8) & 0xFF) << 8)) |
                           (logo->surface.color & 0xFF));
}

int Logo_IsSkipPressed(void)
{
    if (((g_Pad.btn[PAD_CIRCLE].pressed == PAD_PRESSED) & 0xFF) ||
        ((g_Pad.btn[PAD_START].pressed == PAD_PRESSED) & 0xFF)) {
        return 1;
    }
    return 0;
}
