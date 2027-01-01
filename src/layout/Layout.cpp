#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/layout.h"
#include "game/array_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_bind_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_part_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/render_task.h"
#include "game/selection_parts.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

#ifdef CCC_PORT
#include "../../port/compat/menu_pointer.h"
#endif

extern "C" {
#ifdef CCC_PORT
int Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, const char *, int, int, int,
    unsigned int, int, int, Addr, Addr);
}

// The PSP passes floats and integers separately, so there the order may differ from the function.
inline void Text_DrawFormatted(float x, float y, int charWidth, int charHeight, int fadeSpan, int charDelay, int time,
    int wrap, const char *text, int align, unsigned int color, int blend, float scaleX, float scaleY,
    unsigned int image, int layer, unsigned int priority, int font, int rubyFont)
{
    Text_DrawFormatted(x, y, scaleX, scaleY, charWidth, charHeight, fadeSpan, charDelay, time, wrap, text, align,
        (int)color, blend, image, layer, (int)priority, font, rubyFont);
}

extern "C" {
#else
extern void Text_DrawFormatted(float, float, int, int, int, int, int, int, const char *, int, unsigned int, int, float,
    float, unsigned int, int, unsigned int, int, int);
#endif
extern unsigned int g_PartHasKeyOffset;
extern unsigned int g_PartResetMatrix;
int Gfx_DrawPoly(TexColorVertex *, float, float, Addr, int, int, int, int);
int Gfx_DrawTriangle(float, float, TexColorVertex *, int, int, int, int, int);
int Gfx_DrawTiledImage(float, float, TexColorVertex *, int, int, int, int, int);
void Gfx_SetRecolorGray(void);
void Gfx_SetRecolorSepia(void);
void Gfx_ClearRecolorMode(void);
void Gfx_SetRecolorFill(void);
}

void Layout_ReadPartPosColor(Layout *layout, int part, Vec4 *pos, LayoutColor *color)
{
    Layout_ReadPartPos3(layout, part, pos);
    color->word = Layout_GetPartColor(layout, part).word;
}

Layout *Layout_Ctor(Layout *layout)
{
    Layout_Init(layout);
    return layout;
}

void Layout_Dtor(Layout *layout, int flags)
{
    if (!layout)
        return;
    Layout_Delete(layout, 2);
    if (flags & 1)
        Mem_Free(layout);
}

Layout *Layout_Init(Layout *layout)
{
    layout->mob = 0;
    layout->flags = 0;
    layout->motion = -1;
    layout->resourceId = -1;
    layout->packId = -1;
    layout->imageBank = -1;
    layout->motionFrames = 0;
    layout->parts = 0;
    layout->binds = 0;
    layout->partCount = 0;
    layout->step = 0;
    layout->f2C = -1;
    layout->fade = 0.0f;
    layout->fadeStep = 0.0f;
    layout->pos.x = 0.0f;
    layout->pos.y = 0.0f;
    layout->shared = 1;
    return layout;
}

void Layout_Delete(Layout *layout, int flags)
{
    if (!layout)
        return;
    Layout_Release(layout);
    if (flags & 1)
        Mem_Free(layout);
}

void Layout_Setup(Layout *layout, int id, int packId, int bank, unsigned char reset, unsigned char shared)
{
    Layout_Release(layout);
    Script *script = LayoutRes_GetScript(id, bank, reset, shared);
    if (!script)
        return;
    if (shared == 1) {
        if (!Layout_CreateMob(layout, id, packId))
            return;
    } else {
        if (!Layout_CreateMobFromScript(layout, script, packId))
            return;
    }
    layout->resourceId = id;
    layout->resourceId = id;
    layout->packId = packId;
    layout->imageBank = bank;
    layout->shared = shared;
    if (layout->mob)
        layout->step = layout->mob->step;
    layout->partCount = Mob_GetPartCount(layout->mob->layout);
    if (layout->partCount <= 0)
        return;
    layout->parts = (LayoutPart *)__vec_new(0, layout->partCount, sizeof(LayoutPart), LayoutPart_Ctor);
    if (layout->parts) {
        for (int i = 0; i < layout->partCount; i++) {
            layout->parts[i].alphaStep = 0x20;
            Pos3W zero(0.0f, 0.0f, 0.0f);
            *(Pos3W *)&layout->parts[i] = zero;
            layout->parts[i].image = Mob_GetPartImage(layout->mob->layout, i, Layout_GetLayer(layout));
            layout->parts[i].flags = 0;
            layout->parts[i].maxAlpha = 0xFF;
            layout->parts[i].minAlpha = 0;
        }
    }
    layout->binds = (LayoutBind *)__vec_new(0, layout->partCount, sizeof(LayoutBind), LayoutBind_Ctor);
    if (layout->binds) {
        for (int i = 0; layout->partCount > i; ++i) {
            LayoutBind *layoutBind = layout->binds + i;
            layoutBind->first = -1;
            layoutBind->kind = layoutBind->second = -1;
        }
    }
}

int Layout_Release(Layout *layout)
{
    if (!layout->shared)
        Layout_ReturnScript(layout, layout->resourceId);
    layout->imageBank = -1;
    layout->packId = -1;
    layout->resourceId = -1;
    if (layout->binds) {
        __vec_delete(layout->binds, -1, sizeof(LayoutBind), 0, 1, 0);
        layout->binds = 0;
    }
    if (layout->parts) {
        __vec_delete(layout->parts, -1, sizeof(LayoutPart), 0, 1, 0);
        layout->parts = 0;
    }
    return Layout_DeleteMob(layout);
}

int Layout_SetImageBank(Layout *layout, int bank)
{
    return Layout_SetScriptFrame(layout, bank);
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

void Layout_SetVar(Layout *layout, int var, Addr value)
{
    if (var >= 0) {
        LayoutRes *res = LayoutRes_Find(layout->resourceId);
        if (res) {
            R<LayoutRes> saved(res);
            int vars = LayoutRes_CreateVars(res);
            res = saved.p;
            if (vars)
                Mob_SetVar(res, var, value);
        }
    }
}

void Layout_Draw(Layout *layout)
{
    if (Layout_HasFlags(layout, g_LayoutHidden) != 1)
        LayoutMob_Draw(layout->mob, layout->pos.x, layout->pos.y);
}

void Layout_PlayMotion(Layout *layout, int motion, bool restart, bool loop)
{
    Mob *mob = layout->mob;
    if (mob) {
        mob->flags &= ~1u;
        if (restart || layout->motion != motion) {
            layout->motion = motion;
            if (motion >= 0) {
                int count = Layout_GetMobFlags(layout);
                Mob *current = layout->mob;
                layout->motionFrames = count;
                Mob_Play(current, -1, ((volatile Layout *)layout)->motion, loop != 0);
            }
        }
    }
}

void Layout_TryPlayMotion(Layout *layout, int motion, bool restart, bool loop)
{
    if (layout->mob) {
        Layout_PlayMotion(layout, motion, restart, loop);
        layout->mob->flags |= MOB_LOOPS;
    }
}

int Layout_IsPlaying(Layout *layout)
{
    if (!layout->mob)
        return 0;
    if (layout->mob->flags & MOB_ENDED)
        return 0;
    return 1;
}

int Layout_IsPlayingMotion(Layout *layout, int motion)
{
    if (motion == layout->motion)
        return Layout_IsPlaying(layout);
    return 0;
}

bool Layout_IsMotionStop(Layout *layout)
{
    if (!layout->mob)
        return 0;
    if (!(layout->mob->flags & MOB_ENDED))
        return 0;
    return 1;
}

bool Layout_IsMotionStopAt(Layout *layout, int motion)
{
    if (motion == layout->motion)
        return Layout_IsMotionStop(layout);
    return 0;
}

int Layout_GetFrame(Layout *layout)
{
    if (!layout->mob)
        return 0;
    return layout->mob->time / 256;
}

int Layout_GetMobFlags(Layout *layout)
{
    return Mob_GetFlags(layout->mob);
}

void Layout_SkipToEnd(Layout *layout)
{
    if (!layout->mob)
        return;
    Mob_SetTime(layout->mob, -1);
}

void Layout_ReverseMotion(Layout *layout)
{
    layout->mob->flags ^= 0x20;
    layout->mob->flags &= ~MOB_ENDED;
}

void Layout_SetStep(Layout *layout, int step)
{
    if (layout->mob)
        layout->mob->step = step;
}

void Layout_ResetStep(Layout *layout)
{
    if (!layout->mob)
        return;
    layout->mob->step = layout->step;
}

void Layout_ShowPartImageNamed(Layout *layout, const char *name, bool show)
{
    Layout_ShowPartImage(layout, Layout_FindPart(layout, name), show);
}

void Layout_ShowPartNamed(Layout *layout, const char *name, bool show)
{
    Layout_ShowPart(layout, Layout_FindPart(layout, name), show);
}

int Layout_SetPart(Layout *layout, Addr part, Addr image)
{
    if (part < 0)
        return 0;
    return Layout_SetMobPart(layout, part, image);
}

int Layout_SetPartNamed(Layout *layout, const char *name, Addr image)
{
    return Layout_SetPart(layout, Layout_FindPart(layout, name), image);
}

int Layout_SetPartSlot(Layout *layout, Addr part, int image, int index)
{
    if (part < 0)
        return 0;
    return Layout_SetMobPartSlot(layout, part, image, index);
}

int Layout_SetPartSlotNamed(Layout *layout, const char *name, int image, int index)
{
    return Layout_SetPartSlot(layout, Layout_FindPart(layout, name), image, index);
}

int Layout_ClearPartImage(Layout *layout, Addr part)
{
    if (part < 0)
        return 0;
    Layout_SetMobPartImage(layout, part, -1);
    return 1;
}

int Layout_ClearPartImageNamed(Layout *layout, const char *name)
{
    return Layout_ClearPartImage(layout, Layout_FindPart(layout, name));
}

int Layout_SetPartImage(Layout *layout, Addr part, int image)
{
    if (part < 0)
        return 0;
    Layout_SetMobPartImage(layout, part, image);
    return 1;
}

int Layout_SetPartImageNamed(Layout *layout, const char *name, int image)
{
    return Layout_SetPartImage(layout, Layout_FindPart(layout, name), image);
}

int Layout_GetPartImage(Layout *layout, Addr part, int *image)
{
    if (part < 0)
        return 0;
    return LayoutMob_GetPartImage(layout->mob, part, image);
}

int Layout_GetPartImageNamed(Layout *layout, const char *name, int *image)
{
    return Layout_GetPartImage(layout, Layout_FindPart(layout, name), image);
}

int Layout_SetPartOffset(Layout *layout, Addr part, const Vec2 *offset)
{
    Vec3W offset3;
    offset3.x = offset->x;
    offset3.y = offset->y;
    offset3.z = 0.0f;
    return Layout_SetPartOffset3(layout, part, &offset3);
}

int Layout_SetPartOffsetNamed(Layout *layout, const char *name, const Vec2 *offset)
{
    Addr part = Layout_FindPart(layout, name);
    if (part < 0)
        return 0;
    return Layout_SetPartOffset(layout, part, offset);
}

int Layout_SetPartOffset3(Layout *layout, Addr part, const Vec3W *offset)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (!layoutPart)
        return 0;
    *(Vec3W *)layoutPart = *offset;
    Mob_SetPartOffset(layout->mob->layout, part, offset);
    Layout_SetPartFlags(layout, part, g_PartOffset);
    return 1;
}

int Layout_GetPartOffset3Named(Layout *layout, const char *name, Vec3W *offset)
{
    return Layout_GetPartOffset3(layout, Layout_FindPart(layout, name), offset);
}

int Layout_GetPartOffset3(Layout *layout, Addr part, Vec3W *offset)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        *offset = *(Vec3W *)layoutPart;
        return 1;
    }
    return 0;
}

void Layout_ResetPartOffsetNamed(Layout *layout, const char *name)
{
    Layout_ResetPartOffset(layout, Layout_FindPart(layout, name));
}

void Layout_ResetPartOffset(Layout *layout, Addr part)
{
    Vec3W zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    Layout_SetPartOffset3(layout, part, &zero);
    Layout_ClearPartFlags(layout, part, g_PartOffset);
}

void Layout_SetAllPartOffsets(Layout *layout, const Vec2 *offset)
{
    int i;
    if (!layout->parts)
        return;
    for (i = 0; i < layout->partCount; i++)
        Layout_SetPartOffset(layout, i, offset);
}

extern "C" void Layout_SetPartFlags(Layout *layout, Addr part, unsigned int flags)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        layoutPart->flags |= flags;
        if (flags & g_PartUseKeyOffsets)
            Layout_GetPart(layout, part)->flags |= RENDER_TASK_ALWAYS_KEYED;
        if (flags & g_PartBlendOverride) {
            MobPart *mobPart = Layout_GetPart(layout, part);
            mobPart->blend |= 0x100;
        }
    }
}

void Layout_SetPartFlagsNamed(Layout *layout, const char *name, unsigned int flags)
{
    Layout_SetPartFlags(layout, Layout_FindPart(layout, name), flags);
}

extern "C" void Layout_ClearPartFlags(Layout *layout, Addr part, unsigned int flags)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        layoutPart->flags &= ~flags;
        if (flags & g_PartUseKeyOffsets)
            Layout_GetPart(layout, part)->flags &= ~RENDER_TASK_ALWAYS_KEYED;
        if (flags & g_PartBlendOverride) {
            MobPart *mobPart = Layout_GetPart(layout, part);
            mobPart->blend &= ~0x100;
        }
    }
}

int Layout_HasPartFlags(Layout *layout, Addr part, unsigned int flags)
{
    LayoutPart *layoutPart = Layout_GetPartInfoConst(layout, part);
    if (!layoutPart)
        return 0;
    return (layoutPart->flags & flags) != 0;
}

void Layout_ReadPartPos3(Layout *layout, Addr part, Vec4 *pos)
{
    if (!layout->mob)
        return;
    if (part < 0)
        return;
    Mob_GetPartPos(layout->mob->layout, part, pos);
}

void Layout_GetPartPos3(Layout *layout, Addr part, Vec4 *pos)
{
    if (!layout->mob)
        return;
    if (part < 0)
        return;
    Mob_GetPartPos(layout->mob->layout, part, pos);
}

void Layout_GetPartPos(Layout *layout, Addr part, Vec2 *pos)
{
    Vec4 pos3;
    if (!layout->mob || part < 0)
        return;
    Layout_ReadPartPos3(layout, part, &pos3);
    pos->x = pos3.x;
    pos->y = pos3.y;
}

void Layout_SetPartPos(Layout *layout, Addr part, const Vec2 *pos)
{
    Vec4 pos3;
    pos3.x = pos->x;
    pos3.y = pos->y;
    pos3.z = 0.0f;
    Layout_SetPartPos3(layout, part, &pos3);
}

void Layout_SetPartPos3(Layout *layout, Addr part, const Vec4 *pos)
{
    if (!layout->mob)
        return;
    Mob_SetPartPos(layout->mob->layout, part, pos);
}

void Layout_BindSwapX(Layout *layout, Addr first, Addr second)
{
    if (layout->mob && first >= 0 && second >= 0) {
        LayoutBind *layoutBind = Layout_FindFreeBind(layout);
        if (layoutBind) {
            layoutBind->first = first;
            layoutBind->second = second;
            layoutBind->kind = 0;
        }
    }
}

void Layout_BindSwapMatrix(Layout *layout, Addr first, Addr second)
{
    if (layout->mob && first >= 0 && second >= 0) {
        LayoutBind *layoutBind = Layout_FindFreeBind(layout);
        if (layoutBind) {
            layoutBind->first = first;
            layoutBind->second = second;
            layoutBind->kind = 2;
        }
    }
}

void Layout_BindSwapAlpha(Layout *layout, Addr first, Addr second)
{
    if (layout->mob && first >= 0 && second >= 0) {
        LayoutBind *layoutBind = Layout_FindFreeBind(layout);
        if (layoutBind) {
            layoutBind->first = first;
            layoutBind->second = second;
            layoutBind->kind = 3;
        }
    }
}

void Layout_ResetParts(Layout *layout)
{
    if (!layout->binds)
        return;
    memset(layout->binds, -1, layout->partCount * sizeof(LayoutBind));
}

LayoutColor Layout_GetPartColor(Layout *layout, Addr part)
{
    Mob *mob = layout->mob;
    if (mob && part >= 0 && layout->motion >= 0)
        return Mob_GetPartColor(mob->layout, part);
    {
        LayoutColor none;
        none.word = 0;
        return none;
    }
}

LayoutColor Layout_GetPartColorNamed(Layout *layout, const char *name)
{
    return Layout_GetPartColor(layout, Layout_FindPart(layout, name));
}

void Layout_SetPartColor(Layout *layout, Addr part, LayoutColor color)
{
    Mob *mob = layout->mob;
    if (mob)
        Mob_SetPartColor(mob->layout, part, color);
}

void Layout_SetPartColorNamed(Layout *layout, const char *name, LayoutColor color)
{
    Layout_SetPartColor(layout, Layout_FindPart(layout, name), color);
}

void Layout_SetPartRgb(Layout *layout, Addr part, LayoutColor rgb)
{
    if (part >= 0) {
        LayoutColor color = Layout_GetPartColor(layout, part);
        color.rgba[0] = rgb.rgba[0];
        color.rgba[1] = rgb.rgba[1];
        color.rgba[2] = rgb.rgba[2];
        Layout_SetPartColor(layout, part, color);
    }
}

void Layout_SetPartRgbNamed(Layout *layout, const char *name, LayoutColor rgb)
{
    Layout_SetPartRgb(layout, Layout_FindPart(layout, name), rgb);
}

void Layout_SetPartAlpha(Layout *layout, Addr part, LayoutColor alpha)
{
    if (layout->mob) {
        LayoutColor color = Layout_GetPartColor(layout, part);
        color.rgba[3] = alpha.rgba[3];
        Layout_SetPartColor(layout, part, color);
    }
}

void Layout_SetPartAlphaNamed(Layout *layout, const char *name, LayoutColor alpha)
{
    Layout_SetPartAlpha(layout, Layout_FindPart(layout, name), alpha);
}

void Layout_MulPartAlpha(Layout *layout, Addr part, LayoutColor alpha)
{
    if (layout->mob) {
        LayoutColor color = Layout_GetPartColor(layout, part);
        float target = alpha.rgba[3];
        float current = color.rgba[3];
        current /= 255.0f;
        target /= 255.0f;
        color.rgba[3] = (unsigned char)(int)(current * target * 255.0f);
        Layout_SetPartColor(layout, part, color);
    }
}

void Layout_OverridePartRgb(Layout *layout, Addr part, LayoutColor target)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        unsigned int next = target.word;
        LayoutColor old = Layout_GetPartColor(layout, part);
        *(unsigned int *)&layoutPart->startColor = old.word;
        *(unsigned int *)&layoutPart->targetColor = next;
        Layout_SetPartFlags(layout, part, g_PartOverrideRgb);
    }
}

LayoutColor Layout_GetPartRgbOverride(Layout *layout, Addr part)
{
    LayoutColor color = {0};
    if (!Layout_HasPartFlags(layout, part, g_PartOverrideRgb))
        return color;
    LayoutPart *layoutPart = Layout_GetPartInfoConst(layout, part);
    if (!layoutPart)
        return color;
    color = layoutPart->targetColor;
    return color;
}

void Layout_OverridePartColor(Layout *layout, Addr part, LayoutColor target)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        unsigned int next = target.word;
        LayoutColor old = Layout_GetPartColor(layout, part);
        *(unsigned int *)&layoutPart->startColor = old.word;
        *(unsigned int *)&layoutPart->targetColor = next;
        Layout_SetPartFlags(layout, part, g_PartOverrideColor);
    }
}

void Layout_OverridePartColorNamed(Layout *layout, const char *name, LayoutColor target)
{
    Layout_OverridePartColor(layout, Layout_FindPart(layout, name), target);
}

void Layout_ClearPartColorOverride(Layout *layout, Addr part)
{
    if (!Layout_GetPartInfo(layout, part))
        return;
    Layout_ClearPartFlags(layout, part, g_PartOverrideColor);
}

void Layout_ClearPartColorOverrideNamed(Layout *layout, const char *name)
{
    Layout_ClearPartColorOverride(layout, Layout_FindPart(layout, name));
}

void Layout_SetPartPulseStep(Layout *layout, Addr part, int step)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        unsigned int size = abs(step);
        size &= 0xFF;
        if (layoutPart->alphaStep < 0)
            size = -size;
        layoutPart->alphaStep = size;
    }
}

void Layout_SetPartPulseStepNamed(Layout *layout, const char *name, int step)
{
    Layout_SetPartPulseStep(layout, Layout_FindPart(layout, name), step);
}

static inline float Clamp(const float &value, const float &minimum, const float &maximum)
{
    float result = minimum;
    if (minimum <= value) {
        result = maximum < value ? maximum : value;
    }
    return result;
}

void Layout_StartFadeOut(Layout *layout, float usedFade, float step)
{
    float minimum = 0.0f;
    float maximum = 1.0f;
    float clampedFade = Clamp(usedFade, minimum, maximum);
    layout->fade = clampedFade;
    float clampedStep = Clamp(step, minimum, maximum);
    layout->fadeStep = clampedStep;
    Layout_SetFlags(layout, g_LayoutFadeActive);
    Layout_SetFlags(layout, g_LayoutFadingOut);
}

void Layout_ClearFade(Layout *layout)
{
    layout->fade = 0.0f;
    layout->fadeStep = 0.0f;
    Layout_ClearFlags(layout, g_LayoutFadingOut);
    Layout_ClearFlags(layout, g_LayoutFadeActive);
}

int Layout_IsFadedOut(Layout *layout)
{
    return Layout_HasFlags(layout, g_LayoutFadedOut);
}

void Layout_SetPartPriority(Layout *layout, Addr part, int priority)
{
    if (part < 0)
        return;
    if (!layout->mob)
        return;
    Mob_SetPartPriority(layout->mob->layout, part, priority);
}

void Layout_SetPartPriorityNamed(Layout *layout, const char *name, int priority)
{
    Layout_SetPartPriority(layout, Layout_FindPart(layout, name), priority);
}

int Layout_GetPartPriority(Layout *layout, Addr part)
{
    if (part < 0 || !layout->mob)
        return -1;
    return Mob_GetPartPriority(layout->mob->layout, part);
}

int Layout_GetPartPriorityNamed(Layout *layout, const char *name)
{
    return Layout_GetPartPriority(layout, Layout_FindPart(layout, name));
}

void Layout_SetLayer(Layout *layout, int layer)
{
    Script *script = Layout_GetScript(layout);
    if (script)
        script->layer = layer;
}

int Layout_GetLayer(Layout *layout)
{
    int layer = 0;
    Script *script = Layout_GetScriptConst(layout);
    if (script)
        layer = script->layer;
    return layer;
}

void Layout_DrawText(Layout *layout, const Vec2 *pos, const Vec2 *size, const char *text, unsigned int color, int limit,
    unsigned int base)
{
    int style = Layout_GetPartPriority(layout, 0);
    if (style < 0) {
        return;
    }

    float left = (float)(int)pos->x;
    float top = (float)(int)pos->y;
    int x = (int)size->x;
    int y = (int)size->y;
    const float scale = 1.0f;
    int font = Layout_GetLayer(layout);
    Text_DrawFormatted(left, top, x, y, 0, 0, 0, BY_LANGUAGE(0x18, 0x3B), text, limit, color, 0, scale, scale, 0x200000,
        font, base + style, 0, 0);
}

void Layout_DrawFormattedText(Layout *layout, const Vec2 *pos, const Vec2 *size, const char *text, int fontSize,
    unsigned int color, int limit, unsigned int base)
{
    int style = Layout_GetPartPriority(layout, 0);
    if (style < 0) {
        return;
    }

    float left = pos->x;
    float top = pos->y;
    int x = (int)size->x;
    int y = (int)size->y;
    const float scale = 1.0f;
    int font = Layout_GetLayer(layout);
    Text_DrawFormatted(
        left, top, x, y, 0, 0, 0, fontSize, text, limit, color, 0, scale, scale, 0x200000, font, base + style, 0, 0);
}

void Layout_DrawWrappedText(Layout *layout, const Vec2 *pos, const Vec2 *size, const char *text, int wrapWidth,
    int lineHeight, int visibleCount, int fontSize, unsigned int color, int limit, unsigned int base)
{
    int style = Layout_GetPartPriority(layout, 0);
    if (style < 0) {
        return;
    }

    float left = pos->x;
    float top = pos->y;
    int x = (int)size->x;
    int y = (int)size->y;
    const float scale = 1.0f;
    int font = Layout_GetLayer(layout);
    Text_DrawFormatted(left, top, x, y, wrapWidth, lineHeight, visibleCount, fontSize, text, limit, color, 0, scale,
        scale, 0x200000, font, base + style, 0, 0);
}

void Layout_SetFlags(Layout *layout, unsigned int flags)
{
    layout->flags |= flags;
    if (flags & g_LayoutUseKeyOffsets)
        Mob_SetPartFlags(layout->mob->layout, 0x200);
}

void Layout_ClearFlags(Layout *layout, unsigned int flags)
{
    layout->flags &= ~flags;
    if (flags & g_LayoutUseKeyOffsets)
        Mob_ClearPartFlags(layout->mob->layout, 0x200);
}

int Layout_HasFlags(Layout *layout, unsigned int flags)
{
    return (layout->flags & flags) != 0;
}

void Layout_SetPriority(Layout *layout, int priority)
{
    if (!layout->mob)
        return;
    Mob_SetPriority(layout->mob->layout, priority);
}

void Layout_NegatePriorities(Layout *layout)
{
    if (!layout->mob)
        return;
    Mob_NegatePriorities(layout->mob->layout);
}

void Layout_RestorePriorities(Layout *layout)
{
    if (!layout->mob)
        return;
    Mob_RestorePriorities(layout->mob->layout);
}

LayoutPart *Layout_GetPartInfoConst(Layout *layout, Addr part)
{
    LayoutPart *parts = layout->parts;
    if (parts && part >= 0 && part < layout->partCount)
        return parts + part;
    return 0;
}

int Layout_FindPartIndex(Layout *layout, const char *name)
{
    if (!layout->mob)
        return -1;
    return Mob_FindPart(layout->mob->layout, name);
}

Addr Layout_FindPart(Layout *layout, const char *name)
{
    if (!layout->mob)
        return -1;
    return Mob_FindPart(layout->mob->layout, name);
}

Script *Layout_GetScript(Layout *layout)
{
    if (!layout->mob)
        return 0;
    return layout->mob->layout;
}

Script *Layout_GetScriptConst(Layout *layout)
{
    if (!layout->mob)
        return 0;
    return layout->mob->layout;
}

MobPart *Layout_GetPart(Layout *layout, Addr part)
{
    if (!layout->mob)
        return 0;
    if (!layout->mob->layout)
        return 0;
    if (!layout->mob->layout->tasks)
        return 0;
    if (part < 0)
        return 0;
    if (!(part < layout->partCount))
        return 0;
    return (MobPart *)layout->mob->layout->tasks + part;
}

Mob *Layout_GetMob(Layout *layout)
{
    return layout->mob;
}

LayoutPart *Layout_GetPartInfo(Layout *layout, Addr part)
{
    LayoutPart *parts = layout->parts;
    if (parts && part >= 0 && part < layout->partCount)
        return parts + part;
    return 0;
}

LayoutBind *Layout_FindFreeBind(Layout *layout)
{
    int i;
    if (!layout->binds)
        return 0;
    for (i = 0; i < layout->partCount; i++) {
        LayoutBind *layoutBind = &layout->binds[i];
        if (layoutBind->second < 0 && layoutBind->first < 0 && layoutBind->kind == -1)
            return layoutBind;
    }
    return 0;
}

void Layout_ApplySwapX(Layout *layout, LayoutBind *bind)
{
    short first = bind->first;
    short second = bind->second;
    if ((first | second) < 0)
        return;
    Vec2W firstPos, secondPos;
    firstPos.x = 0.0f;
    firstPos.y = 0.0f;
    Layout_GetPartPos(layout, first, (Vec2 *)&firstPos);
    secondPos.x = 0.0f;
    secondPos.y = 0.0f;
    Layout_GetPartPos(layout, second, (Vec2 *)&secondPos);
    float oldX = firstPos.x;
    firstPos.x = secondPos.x;
    secondPos.x = oldX;
    Layout_SetPartPos(layout, first, (Vec2 *)&firstPos);
    Layout_SetPartPos(layout, second, (Vec2 *)&secondPos);
}

void Layout_ApplySwapY(Layout *layout, LayoutBind *bind)
{
    short first = bind->first;
    short second = bind->second;
    if ((first | second) < 0)
        return;
    Vec2W firstPos, secondPos;
    firstPos.x = 0.0f;
    firstPos.y = 0.0f;
    Layout_GetPartPos(layout, first, (Vec2 *)&firstPos);
    secondPos.x = 0.0f;
    secondPos.y = 0.0f;
    Layout_GetPartPos(layout, second, (Vec2 *)&secondPos);
    float oldY = firstPos.y;
    firstPos.y = secondPos.y;
    secondPos.y = oldY;
    Layout_SetPartPos(layout, first, (Vec2 *)&firstPos);
    Layout_SetPartPos(layout, second, (Vec2 *)&secondPos);
}

inline void Swap(float *a, float *b)
{
    float old = *a;
    *a = *b;
    *b = old;
}

void Layout_ApplySwapMatrix(Layout *layout, LayoutBind *bind)
{
    int first = bind->first;
    int second = bind->second;
    if (first >= 0 && second >= 0) {
        float *firstMatrix = 0;
        float *secondMatrix = 0;
        Mob_GetPartMatrix(layout->mob->layout, first, &firstMatrix);
        Mob_GetPartMatrix(layout->mob->layout, second, &secondMatrix);
        Swap(&firstMatrix[0], &secondMatrix[0]);
        Swap(&firstMatrix[1], &secondMatrix[1]);
        Swap(&firstMatrix[2], &secondMatrix[2]);
        Swap(&firstMatrix[3], &secondMatrix[3]);
        Swap(&firstMatrix[4], &secondMatrix[4]);
        Swap(&firstMatrix[5], &secondMatrix[5]);
        Swap(&firstMatrix[6], &secondMatrix[6]);
        Swap(&firstMatrix[7], &secondMatrix[7]);
        Swap(&firstMatrix[8], &secondMatrix[8]);
        Swap(&firstMatrix[9], &secondMatrix[9]);
        Swap(&firstMatrix[10], &secondMatrix[10]);
        Swap(&firstMatrix[11], &secondMatrix[11]);
        Mob_SetPartMatrix(layout->mob->layout, first, firstMatrix);
        Mob_SetPartMatrix(layout->mob->layout, second, secondMatrix);
    }
}

void Layout_ApplySwapAlpha(Layout *layout, LayoutBind *bind)
{
    int first = bind->first;
    int second = bind->second;
    if ((first | second) < 0)
        return;
    {
        LayoutColor firstColor = Mob_GetPartColor(layout->mob->layout, first);
        LayoutColor secondColor = Mob_GetPartColor(layout->mob->layout, second);
        unsigned char alpha = firstColor.rgba[3];
        firstColor.rgba[3] = secondColor.rgba[3];
        secondColor.rgba[3] = alpha;
        Mob_SetPartColor(layout->mob->layout, first, firstColor);
        Mob_SetPartColor(layout->mob->layout, second, secondColor);
    }
}

inline void SetPartAlpha(LayoutPart *layoutPart, unsigned int alpha)
{
    layoutPart->color.rgba[3] = alpha & 0xFF;
}

void Layout_Update(Layout *layout)
{
    int i = 0;
    if (!layout->mob)
        return;
    Mob_Update(layout->mob);
    void *data = layout->mob->layout;
    data = (void *)AS_POINTER(((Script *)data)->regs[0]);
    if (data) {
        MobKey *key = (MobKey *)data;
        for (i = 0; i < layout->partCount; i++, key++) {
            if (key->flags & MOB_KEY_CHANGED)
                Layout_SetPartFlags(layout, i, g_PartHasKeyOffset);
            else {
                Layout_ClearPartFlags(layout, i, g_PartHasKeyOffset);
                if (Layout_HasPartFlags(layout, i, g_PartOffset) == 1)
                    key->flags |= MOB_KEY_CHANGED;
            }
        }
    }
    Mob_UpdateOwnerParts(layout->mob);
    for (int i = 0; i < layout->partCount; i++) {
        LayoutPart *layoutPart = Layout_GetPartInfo(layout, i);
        if (layoutPart) {
            if (Layout_HasPartFlags(layout, i, g_PartResetMatrix) == 1)
                Mob_ResetPartMatrix(layout->mob->layout, i);
            if (Layout_HasPartFlags(layout, i, g_PartOverrideColor) == 1) {
                LayoutColor color = Layout_GetPartColor(layout, i);
                color = layoutPart->targetColor;
                Layout_SetPartColor(layout, i, color);
            } else if (Layout_HasPartFlags(layout, i, g_PartOverrideRgb) == 1) {
                LayoutColor color = Layout_GetPartColor(layout, i);
                color.rgba[0] = layoutPart->targetColor.rgba[0];
                color.rgba[1] = layoutPart->targetColor.rgba[1];
                color.rgba[2] = layoutPart->targetColor.rgba[2];
                Layout_SetPartColor(layout, i, color);
            }
            if (Layout_HasPartFlags(layout, i, g_PartPulse) == 1) {
                LayoutColor color = Layout_GetPartColor(layout, i);
                if (color.rgba[3] >= 0xFF) {
                    unsigned int alpha = layoutPart->color.rgba[3];
                    int alphaStep = layoutPart->alphaStep;
                    alpha += alphaStep;
                    if (alphaStep > 0) {
                        if ((unsigned)alpha >= layoutPart->maxAlpha) {
                            layoutPart->alphaStep = -alphaStep;
                            alpha = layoutPart->maxAlpha;
                        }
                    } else if (alphaStep < 0) {
                        if ((int)alpha <= layoutPart->minAlpha) {
                            layoutPart->alphaStep = -alphaStep;
                            alpha = layoutPart->minAlpha;
                        }
                    }
                    SetPartAlpha(layoutPart, alpha);
                    Layout_SetPartColor(layout, i, layoutPart->color);
                }
            }
        }
    }
    for (int i = 0; i < layout->partCount; i++) {
        LayoutBind *layoutBind = &layout->binds[i];
        if (layoutBind->kind == 0)
            Layout_ApplySwapX(layout, layoutBind);
        else if (layoutBind->kind == 1)
            Layout_ApplySwapY(layout, layoutBind);
        else if (layoutBind->kind == 2)
            Layout_ApplySwapMatrix(layout, layoutBind);
        else if (layoutBind->kind == 3)
            Layout_ApplySwapAlpha(layout, layoutBind);
    }
    if (Layout_HasFlags(layout, g_LayoutFadingOut)) {
        layout->fade -= layout->fadeStep;
        if (layout->fade < 0.0f) {
            layout->fade = 0.0f;
            Layout_SetFlags(layout, g_LayoutFadedOut);
        } else {
            Layout_ClearFlags(layout, g_LayoutFadedOut);
        }
        for (int i = 0; i < layout->partCount; i++) {
            LayoutColor color = Layout_GetPartColor(layout, i);
            color.rgba[3] = (int)(layout->fade * (color.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(layout, i, color);
        }
    } else if (Layout_HasFlags(layout, g_LayoutFadeActive)) {
        for (int i = 0; i < layout->partCount; i++) {
            LayoutColor color = Layout_GetPartColor(layout, i);
            color.rgba[3] = (int)((float)layout->f2C * (color.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(layout, i, color);
        }
    }
}

bool Layout_CreateMob(Layout *layout, int id, int packId)
{
    Script *script = LayoutRes_Get(id, 1);
    if (!script)
        return 0;
    Layout_CreateMobFromScript(layout, script, packId);
    return 1;
}

int Layout_DeleteMob(Layout *layout)
{
    if (!layout->mob)
        return 0;
    Mob_Delete(layout->mob);
    layout->mob = 0;
    return 1;
}

void Layout_ReturnScript(Layout *layout, int id)
{
    if (!layout->mob)
        return;
    if (!layout->mob->layout)
        return;
    LayoutRes_ReturnCopy(id, layout->mob->layout);
}

int Layout_SetScriptFrame(Layout *layout, int bank)
{
    if (!layout->mob)
        return 0;
    if (!layout->mob->layout)
        return 0;
    Mob_SetFrame(layout->mob->layout, bank);
    return 1;
}

int Layout_SetMobPart(Layout *layout, Addr part, Addr image)
{
    if (layout->mob) {
        Script *script = layout->mob->layout;
        if (script) {
            Mob_SetPartFrame(script, part, image >> 16);
            Mob_SetPartImage(script, part, 0, image);
            return 1;
        }
    }
    return 0;
}

int Layout_SetMobPartSlot(Layout *layout, Addr part, int image, int index)
{
    if (layout->mob) {
        Script *script = layout->mob->layout;
        if (script) {
            Mob_SetPartFrame(script, part, image >> 16);
            Mob_SetPartImage(script, part, index, image);
            return 1;
        }
    }
    return 0;
}

void Layout_SetMobPartImage(Layout *layout, Addr part, int image)
{
    if (!layout->mob)
        return;
    if (!layout->mob->layout)
        return;
    Mob_SetPartImage(layout->mob->layout, part, 0, image);
}

extern "C" void Layout_InitGlobals(void)
{
    g_ScreenCenter.x = 240.0f;
    g_ScreenCenter.y = 136.0f;
    g_ScreenCenter.z = 0.0f;
    g_LayoutTextOffsetY = 7.5f;
    g_LayoutTextScale.x = 15.0f;
    g_LayoutTextScale.y = 15.0f;
}

struct MobLayout;

struct Obj3CE;
struct MobPart;
typedef void (*PartCallback)(struct Obj3CE *, struct MobPart *, int, int);

struct Obj3CE {
    char pad0[0x60];
    REF(REF_OF(PartCallback)) partCallbacks;
    char pad64[0x20];
    int partCount;
    REF(struct MobPart) parts;
};

int Layout_DrawFrame(MobLayout *mobLayout, MobPart *mobPart, int color, int overridesColor, float x, float y)
{
    Obj3CE *owner = (Obj3CE *)mobLayout;
    int i, count;
    REF_OF(PartCallback) * callbacks;
    int *images;
    if (!mobPart->images) {
        return 1;
    }
    images = mobPart->images;
    {
        int frameOffset = images[1] * 3 + 2;
        images += frameOffset;
    }
    callbacks = owner->partCallbacks;
    if (*images == 0) {
        return 1;
    }
    count = 0;
    for (i = 0; i < owner->partCount; i++) {
        int *partIndex;
        for (partIndex = images + 1; *partIndex != -1; partIndex++) {
            struct MobPart *part = &owner->parts[*partIndex];
            if (part->drawOrder != i)
                continue;
            if (!(part->flags & RENDER_TASK_NO_IMAGE)) {
                if (overridesColor) {
                    Layout_DrawPart((MobLayout *)owner, part, color, *partIndex, x, y);
                } else {
                    Layout_DrawPart((MobLayout *)owner, part, part->color.word, *partIndex, x, y);
                }
                if (callbacks) {
                    if (callbacks[*partIndex]) {
                        callbacks[*partIndex](owner, part, color, overridesColor);
                    }
                }
            }
            count++;
            if (owner->partCount == count) {
                i = 0x100;
                break;
            }
        }
    }
    return 2;
}

int Layout_GetPartOffset(
    MobLayout *mobLayout, int index, RenderTask *renderTask, float *offset, float *scale, float *rotation)
{
    float *extraAngle = (float *)(((RenderTask *)renderTask)->data);
    struct MobKey *keys = ((struct MobKey *)mobLayout->keys);
    int applied = 0;
    if (renderTask->parent != -1) {
        offset[1] += (float)(mobLayout->parts)[renderTask->parent].childOffsetY;
        applied = (mobLayout->parts)[renderTask->parent].flags & RENDER_TASK_KEY_APPLIED;
    }
    if (keys) {
        struct MobKey *key = &keys[index];
        if (((key->flags & MOB_KEY_CHANGED) | applied) || (renderTask->flags & RENDER_TASK_ALWAYS_KEYED)) {
            if (key->rotX != 0.0f) {
                rotation[0] += key->rotX;
                renderTask->rotation[0].flags |= TASK_TRACK_USED;
            }
            if (key->rotY != 0.0f) {
                rotation[1] += key->rotY;
                renderTask->rotation[1].flags |= TASK_TRACK_USED;
            }
            if (key->rotZ != 0.0f) {
                rotation[2] += key->rotZ;
                renderTask->rotation[2].flags |= TASK_TRACK_USED;
            }
            offset[0] += key->x;
            offset[1] += key->y;
            if (renderTask->flags & RENDER_TASK_HAS_OFFSET) {
                offset[0] += renderTask->position[0].offset;
                offset[1] += renderTask->position[1].offset;
            }
            scale[0] += key->scaleX;
            scale[1] += key->scaleY;
            renderTask->scale[0].flags |= TASK_TRACK_USED;
            renderTask->scale[1].flags |= TASK_TRACK_USED;
            key->flags &= ~MOB_KEY_CHANGED;
            applied = 1;
        }
    } else {
        applied = 1;
    }
    if (*extraAngle != 0.0f) {
        rotation[2] += *extraAngle;
        renderTask->rotation[2].flags |= TASK_TRACK_USED;
    }
    return applied;
}

struct Frame {
    int id;
    float x, y;
};

struct Cam {
    float scale;
    float f4[3];
    float x, y;
};

inline Vec2WA ToCamera(float x, float y)
{
    Vec2WA pos;
    pos.x = x - ((Cam *)g_LayoutCamera)->x;
    pos.y = y - ((Cam *)g_LayoutCamera)->y;
    return pos;
}

#define TOVIEW(E, M)                                                                                                   \
    if (E->flags & RENDER_TASK_USES_CAMERA) {                                                                          \
        Vec2WA d;                                                                                                      \
        d = ToCamera(M.m[3][0], M.m[3][1]);                                                                            \
        M.m[3][0] = d.x;                                                                                               \
        M.m[3][1] = d.y;                                                                                               \
        if (((Cam *)g_LayoutCamera)->scale != 1.0f)                                                                    \
            Vfpu_Mat4Mul(&M, &g_LayoutCameraMatrix, &M);                                                               \
        E->baseX = M.m[3][0];                                                                                          \
        E->baseY = M.m[3][1];                                                                                          \
        E->baseZ = M.m[3][2];                                                                                          \
    }
#define SPOS(k, i)                                                                                                     \
    v[k].x = out[i].x;                                                                                                 \
    v[k].y = out[i].y
#define SUV(k, i)                                                                                                      \
    v[k].u = uv[i].x;                                                                                                  \
    v[k].v = uv[i].y
#define PT(i, X, Y, U, V)                                                                                              \
    pos[i].x = X;                                                                                                      \
    pos[i].y = Y;                                                                                                      \
    pos[i].z = 0.0f;                                                                                                   \
    uv[i].x = U;                                                                                                       \
    uv[i].y = V;

#define TRIANGLE(a, b, c)                                                                                              \
    SPOS(0, a);                                                                                                        \
    SPOS(1, b);                                                                                                        \
    SPOS(2, c);                                                                                                        \
    SUV(0, a);                                                                                                         \
    SUV(1, b);                                                                                                         \
    SUV(2, c);                                                                                                         \
    Gfx_DrawTriangle(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
#define QUAD(a, b, c, d)                                                                                               \
    SPOS(0, a);                                                                                                        \
    SPOS(1, b);                                                                                                        \
    SPOS(2, c);                                                                                                        \
    SPOS(3, d);                                                                                                        \
    SUV(0, a);                                                                                                         \
    SUV(1, b);                                                                                                         \
    SUV(2, c);                                                                                                         \
    SUV(3, d);                                                                                                         \
    Gfx_DrawPoly(v, x, y, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);

int Layout_DrawPartA(MobLayout *mobLayout, MobPart *mobPart, int color, int no, float x, float y)
{
    Mat44A m, w, pm, r, q;
    if (mobPart->parent == -1)
        return 1;
    int *anim = mobPart->images;
    int k = mobPart->imageIndex * 3;
    k += 2;
    Frame *fr = (Frame *)&anim[k];
    int id = anim[k];
    memcpy(&m, ((Mat44A *)&mobPart->mtx), sizeof(Mat44A));
    TOVIEW(mobPart, m)
    MobPart *par = &((MobPart *)mobLayout->parts)[mobPart->parent];
    if (par) {
        memcpy(&pm, ((Mat44A *)&par->mtx), sizeof(Mat44A));
        TOVIEW(par, pm)
    } else {
        memcpy(&pm, ((Mat44A *)&mobPart->mtx), sizeof(Mat44A));
    }
    if (id != -1) {
        id = mobPart->frame >> 16 << 16 | (id & 0xFFFF);
        TexRef *img = TexBank_GetImage(id);
        if (img) {
            Vec4A uv[11];
            Vec4A pos[11];
            Vec4A out[11];
            Vec4A p, t;
            TexColorVertex v[4];
            int i;
            Vfpu_Mat4Identity(&r);
            t.x = 0.0f;
            t.y = fr->y + (float)par->childOffsetY;
            t.z = 0.0f;
            t.w = 1.0f;
            Vfpu_Mat4Translate(&r, &r, &t);
            Vfpu_Mat4Mul(&pm, &pm, &r);
            memcpy(&q, ((Mat44A *)&par->mtx), sizeof(Mat44A));
            if (((Cam *)g_LayoutCamera)->scale != 1.0f)
                Vfpu_Mat4Mul(&q, &g_LayoutCameraMatrix, &q);
            q.m[3][0] = 0.0f;
            q.m[3][1] = 0.0f;
            p.x = fr->x;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&t, &q, &p);
            p.x = t.x;
            p.y = t.y;
            Vfpu_Mat4Identity(&w);
            t.x = 0.0f;
            t.y = fr->y;
            t.z = 0.0f;
            t.w = 1.0f;
            Vfpu_Mat4Translate(&w, &w, &t);
            Vfpu_Mat4Mul(&m, &m, &w);
            float height = (float)img->height;
            float width = (float)img->width;
            float halfWidth = (float)img->halfWidth;
            float halfHeight = (float)img->halfHeight;
            float off = height * fr->y / height;
            PT(0, halfWidth, -halfHeight, width, 0.0f)
            PT(1, 0.0f, -halfHeight, width * 0.5f, 0.0f)
            PT(2, -halfWidth, -halfHeight, 0.0f, 0.0f)
            PT(3, halfWidth, -fr->y, width, height * 0.5f - off)
            PT(4, 0.0f, -fr->y, width * 0.5f, height * 0.5f - off)
            PT(5, -halfWidth, -fr->y - 15.0f, 0.0f, height * 0.5f + height * 0.5f * pos[5].y / halfHeight)
            PT(6, halfWidth, -fr->y, width, uv[3].y)
            PT(7, -halfWidth, 15.0f - fr->y, 0.0f, height * 0.5f + height * 0.5f * pos[7].y / halfHeight)
            PT(8, halfWidth, halfHeight, width, height)
            PT(9, 0.0f, halfHeight, width * 0.5f, height)
            PT(10, -halfWidth, halfHeight, 0.0f, height)
            for (i = 0; i < 11; i++)
                pos[i].w = 1.0f;
            if (pos[5].y < pos[0].y)
                pos[5].y = pos[0].y;
            if (pos[7].y > pos[10].y)
                pos[7].y = pos[10].y;
            if (mobPart) {
                for (i = 0; i < 6; i++) {
                    Vfpu_Mat4TransformVec4(&t, &m, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
                for (i = 6; i < 11; i++) {
                    Vfpu_Mat4TransformVec4(&t, &pm, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
            } else {
                for (i = 0; i < 11; i++) {
                    Vfpu_Mat4TransformVec4(&t, &m, &pos[i]);
                    out[i].x = pos[i].x;
                    out[i].y = pos[i].y;
                }
            }
            for (i = 0; i < 4; i++) {
                v[i].z = 0.0f;
                v[i].color = color;
            }
            TRIANGLE(4, 5, 7)
            TRIANGLE(3, 4, 6)
            QUAD(6, 4, 8, 9)
            QUAD(4, 7, 9, 10)
            QUAD(0, 1, 3, 4)
            QUAD(1, 2, 4, 5)
        }
    }
    return 1;
}

int Layout_DrawPartB(MobLayout *mobLayout, MobPart *mobPart, int color, int no, float x, float y)
{
    Mat44A m, w, pm, r, q;
    if (mobPart->parent == -1)
        return 1;
    int *anim = mobPart->images;
    int k = mobPart->imageIndex * 3;
    k += 2;
    Frame *fr = (Frame *)&anim[k];
    int id = anim[k];
    memcpy(&m, ((Mat44A *)&mobPart->mtx), sizeof(Mat44A));
    TOVIEW(mobPart, m)
    MobPart *par = &((MobPart *)mobLayout->parts)[mobPart->parent];
    if (par) {
        memcpy(&pm, ((Mat44A *)&par->mtx), sizeof(Mat44A));
        TOVIEW(par, pm)
    } else {
        memcpy(&pm, ((Mat44A *)&mobPart->mtx), sizeof(Mat44A));
    }
    if (id != -1) {
        id = mobPart->frame >> 16 << 16 | (id & 0xFFFF);
        TexRef *img = TexBank_GetImage(id);
        if (img) {
            Vec4A uv[11];
            Vec4A pos[11];
            Vec4A out[11];
            Vec4A p, t;
            TexColorVertex v[4];
            int i;
            Vfpu_Mat4Identity(&r);
            t.x = 0.0f;
            t.y = fr->y + (float)par->childOffsetY;
            t.z = 0.0f;
            t.w = 1.0f;
            Vfpu_Mat4Translate(&r, &r, &t);
            Vfpu_Mat4Mul(&pm, &pm, &r);
            memcpy(&q, &par->mtx, sizeof(Mat44A));
            if (((Cam *)g_LayoutCamera)->scale != 1.0f)
                Vfpu_Mat4Mul(&q, &g_LayoutCameraMatrix, &q);
            q.m[3][0] = 0.0f;
            q.m[3][1] = 0.0f;
            p.x = fr->x;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&t, &q, &p);
            p.x = t.x;
            p.y = t.y;
            Vfpu_Mat4Identity(&w);
            t.x = 0.0f;
            t.y = fr->y;
            t.z = 0.0f;
            t.w = 1.0f;
            Vfpu_Mat4Translate(&w, &w, &t);
            Vfpu_Mat4Mul(&m, &m, &w);
            float height = (float)img->height;
            float width = (float)img->width;
            float halfWidth = (float)img->halfWidth;
            float halfHeight = (float)img->halfHeight;
            float off = height * fr->y / height;
            PT(0, -halfWidth, -halfHeight, 0.0f, 0.0f)
            PT(1, 0.0f, -halfHeight, width * 0.5f, 0.0f)
            PT(2, halfWidth, -halfHeight, width, 0.0f)
            PT(3, -halfWidth, -fr->y, 0.0f, height * 0.5f - off)
            PT(4, 0.0f, -fr->y, width * 0.5f, height * 0.5f - off)
            PT(5, halfWidth, -fr->y - 15.0f, width, height * 0.5f + height * 0.5f * pos[5].y / halfHeight)
            PT(6, -halfWidth, -fr->y, 0.0f, uv[3].y)
            PT(7, halfWidth, 15.0f - fr->y, width, height * 0.5f + height * 0.5f * pos[7].y / halfHeight)
            PT(8, -halfWidth, halfHeight, 0.0f, height)
            PT(9, 0.0f, halfHeight, width * 0.5f, height)
            PT(10, halfWidth, halfHeight, width, height)
            if (pos[5].y < pos[0].y)
                pos[5].y = pos[0].y;
            if (pos[7].y > pos[10].y)
                pos[7].y = pos[10].y;
            for (i = 0; i < 11; i++)
                pos[i].w = 1.0f;
            if (mobPart) {
                for (i = 0; i < 6; i++) {
                    Vfpu_Mat4TransformVec4(&t, &m, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
                for (i = 6; i < 11; i++) {
                    Vfpu_Mat4TransformVec4(&t, &pm, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
            } else {
                for (i = 0; i < 11; i++) {
                    Vfpu_Mat4TransformVec4(&t, &m, &pos[i]);
                    out[i].x = pos[i].x;
                    out[i].y = pos[i].y;
                }
            }
            for (i = 0; i < 4; i++) {
                v[i].z = 0.0f;
                v[i].color = color;
            }
            TRIANGLE(4, 5, 7)
            TRIANGLE(3, 4, 6)
            QUAD(0, 1, 3, 4)
            QUAD(1, 2, 4, 5)
            QUAD(6, 4, 8, 9)
            QUAD(4, 7, 9, 10)
        }
    }
    return 1;
}

inline void DrawQuad(
    TexColorVertex *vertex, TexRef *img, int id, MobLayout *layout, MobPart *part, int a, float x, float y)
{
    if (((Texture *)img->texture)->image->flags & TEX_IMAGE_TILED)
        Gfx_DrawTiledImage(x, y, vertex, a, part->flip, id, layout->layer, part->priority);
    else
        Gfx_DrawPoly(vertex, x, y, a, part->flip, id, layout->layer, part->priority);
}

#define DRAW_COLORED(COLOR, TEX_A)                                                                                     \
    for (i = 0; i < 4; i++)                                                                                            \
        quad[i].color = COLOR;                                                                                         \
    DrawQuad(quad, image, id, layout, part, TEX_A, x, y);
#define CORNER(i, X, Y)                                                                                                \
    corners[i].x = X;                                                                                                  \
    corners[i].y = Y;                                                                                                  \
    corners[i].z = 0.0f;                                                                                               \
    corners[i].w = 1.0f;
#define VPOS(i, X, Y)                                                                                                  \
    quad[i].x = X;                                                                                                     \
    quad[i].y = Y;                                                                                                     \
    quad[i].z = 0.0f;
#define VUV(i, U, V)                                                                                                   \
    quad[i].u = U;                                                                                                     \
    quad[i].v = V;

int Layout_DrawPart(MobLayout *layout, MobPart *part, int color, int index, float x, float y)
{
    int alpha = color >> 24 & 0xFF;
    if (!alpha)
        return 1;
    if (part->flags & 8)
        return Layout_DrawPartA(layout, part, color, index, x, y);
    if (part->flags & 0x10)
        return Layout_DrawPartB(layout, part, color, index, x, y);
    int i;
    Mat44A matrix;
    MobKey *keys = ((MobKey *)layout->keys);
    int id = part->imageIndex * 3 + 2;
    Mat44A move;
    Frame *frame = (Frame *)(part->images + id);
    id = (part->flags & RENDER_TASK_LINKED_FRAME) ? part->frame : part->images[id];
    memcpy(&matrix, ((Mat44A *)&part->mtx), sizeof(Mat44A));
    TOVIEW(part, matrix)
    if (id != -1) {
        id = part->frame >> 16 << 16 | (id & 0xFFFF);
        TexRef *image = TexBank_GetImage(id);
        if (image) {
            float growX = 0.0f;
            float growY = growX;
            if (keys) {
                if (keys[index].flags & MOB_KEY_GROWS_LEFT)
                    growX = -((float)image->halfWidth * keys[index].scaleX * (1.0f / (keys[index].scaleX + 1.0f)));
                else if (keys[index].flags & MOB_KEY_GROWS_RIGHT)
                    growX = (float)image->halfWidth * keys[index].scaleX * (1.0f / (keys[index].scaleX + 1.0f));
                if (keys[index].flags & MOB_KEY_GROWS_UP)
                    growY = -((float)image->halfHeight * keys[index].scaleY * (1.0f / (keys[index].scaleY + 1.0f)));
                else if (keys[index].flags & MOB_KEY_GROWS_DOWN)
                    growY = (float)image->halfHeight * keys[index].scaleY * (1.0f / (keys[index].scaleY + 1.0f));
            }
            Vec4A point;
            Vec4A corners[4];
            TexColorVertex quad[4];
            point.x = frame->x + growX;
            point.y = frame->y + growY;
            point.z = 0.0f;
            point.w = 1.0f;
            Vfpu_Mat4Identity(&move);
            Vfpu_Mat4Translate(&move, &move, &point);
            Vfpu_Mat4Mul(&matrix, &matrix, &move);
            VUV(0, 0.0f, 0.0f)
            VUV(1, (float)image->width, 0.0f)
            VUV(2, 0.0f, (float)image->height)
            VUV(3, (float)image->width, (float)image->height)
            if (part) {
                CORNER(0, -(float)image->halfWidth, -(float)image->halfHeight)
                CORNER(1, (float)image->halfWidth, -(float)image->halfHeight)
                CORNER(2, -(float)image->halfWidth, (float)image->halfHeight)
                CORNER(3, (float)image->halfWidth, (float)image->halfHeight)
                for (i = 0; i < 4; i++) {
                    Vfpu_Mat4TransformVec4(&point, &matrix, &corners[i]);
                    VPOS(i, point.x, point.y)
                }
            } else {
                VPOS(0, -(float)image->halfWidth, -(float)image->halfHeight)
                VPOS(1, (float)image->halfWidth, -(float)image->halfHeight)
                VPOS(2, -(float)image->halfWidth, (float)image->halfHeight)
                VPOS(3, (float)image->halfWidth, (float)image->halfHeight)
            }
#ifdef CCC_PORT
            MenuPointer_ReportPicture(id, alpha, quad[0].x, quad[0].y, quad[3].x, quad[3].y);
#endif
            if (keys) {
                if (part->flags & 0x1000) {
                    GfxCmd_PushCallback((Addr)Gfx_SetRecolorGray, layout->layer, part->priority);
                    GfxCmd_PushRecolor(0xFF000000, layout->layer, part->priority);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (keys[index].flags & MOB_KEY_SEPIA) {
                    GfxCmd_PushCallback((Addr)Gfx_SetRecolorSepia, layout->layer, part->priority);
                    GfxCmd_PushRecolor(color, layout->layer, part->priority);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (keys[index].flags & MOB_KEY_GRAY) {
                    GfxCmd_PushCallback((Addr)Gfx_SetRecolorGray, layout->layer, part->priority);
                    GfxCmd_PushRecolor(color, layout->layer, part->priority);
                    color = alpha << 24 | 0xFFFFFF;
                }
            }
            DRAW_COLORED(color, part->blend)
            if (keys) {
                if ((keys[index].flags & (MOB_KEY_SEPIA | MOB_KEY_GRAY)) || (part->flags & 0x1000))
                    GfxCmd_PushCallback((Addr)Gfx_ClearRecolorMode, layout->layer, part->priority);
                if (keys[index].color2 >> 24 & 0xFF) {
                    GfxCmd_PushCallback((Addr)Gfx_SetRecolorFill, layout->layer, part->priority);
                    GfxCmd_PushRecolor(keys[index].color2, layout->layer, part->priority);
                    DRAW_COLORED(keys[index].color2, 0)
                    GfxCmd_PushCallback((Addr)Gfx_ClearRecolorMode, layout->layer, part->priority);
                }
            }
        }
    }
    return 1;
}

extern bool Layout_ShowPartImage(Layout *layout, Addr part, bool show)
{
    LayoutPart *p = Layout_GetPartInfo(layout, part);
    if (!p)
        return false;
    if (show == 1)
        Layout_SetMobPartImage(layout, part, p->image);
    else
        Layout_SetMobPartImage(layout, part, -1);
    return true;
}

extern bool Layout_ShowPart(Layout *layout, Addr part, bool show)
{
    MobPart *task = Layout_GetPart(layout, part);
    if (!task)
        return false;
    if (show == true)
        task->flags &= ~RENDER_TASK_NO_IMAGE;
    else
        task->flags |= RENDER_TASK_NO_IMAGE;
    return true;
}

static inline Pos2W Scaled(const Vec2A &v, float factor)
{
    return Vfpu_Vec2Scale(&v, factor);
}

void Layout_SetPartScale(Layout *layout, Addr part, const Vec2A *scale)
{
    if (layout->mob) {
        Script *script = layout->mob->layout;
        Pos2W v = Scaled(*scale, 100.0f);
        Mob_SetPartScale(script, part, (Vec2A *)&v);
    }
}

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

extern void Layout_DrawTextNamed(Layout *layout, const char *part, const Vec2 *size, const char *text,
    const Vec2 *offset, int limit, unsigned int priority, unsigned int color, bool tint)
{
    Addr index = Layout_FindPart(layout, part);
    if (index < 0) {
        return;
    }
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, index, (Vec2 *)&pos);
    pos = pos + *(const Pos2W *)offset;
    LayoutColor shade;
    LayoutColor current;
    unsigned int rgba = color;
    if (!tint) {
        shade = Layout_GetPartColor(layout, index);
        rgba = shade.word;
    } else {
        current = Layout_GetPartColor(layout, index);
        rgba = (current.rgba[3] << 24) | (((rgba >> 16) & 0xFF) << 16) | (((rgba >> 8) & 0xFF) << 8) | (rgba & 0xFF);
    }
    Layout_DrawText(layout, (const Vec2 *)&pos, (const Vec2 *)size, text, rgba, limit, priority);
}

bool Layout_CreateMobFromScript(Layout *layout, Script *script, int packId)
{
    if (!script)
        return false;
    Mob *mob = Mob_CreateOrFail(1, script, -1, 0, 0);
    if (!mob)
        return false;
    layout->mob = mob;
    *mob->packs = packId;
    return true;
}

LayoutPart *LayoutPart_Ctor(LayoutPart *layoutPart)
{
    int none = -1;
    layoutPart->x = 0.0f;
    layoutPart->y = 0.0f;
    layoutPart->z = 0.0f;
    layoutPart->image = none;
    layoutPart->flags = 0;
    layoutPart->f24 = none;
    layoutPart->alphaStep = 0;
    layoutPart->startColor.word = none;
    layoutPart->color.word = none;
    layoutPart->targetColor.word = none;
    layoutPart->maxAlpha = 0xFF;
    layoutPart->minAlpha = 0;
    return layoutPart;
}

LayoutBind *LayoutBind_Ctor(LayoutBind *layoutBind)
{
    layoutBind->first = -1;
    layoutBind->second = -1;
    layoutBind->kind = -1;
    return layoutBind;
}
