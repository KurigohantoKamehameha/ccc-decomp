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

extern "C" {
extern void Text_DrawFormatted(float, float, int, int, int, int, int, int, const char *, int, unsigned int, int, float,
    float, unsigned int, int, unsigned int, int, int);
extern unsigned int g_PartHasKeyOffset;
extern unsigned int g_PartResetMatrix;
int Gfx_DrawPoly(TexColorVertex *, float, float, int, int, int, int, int);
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
            Pos3W z(0.0f, 0.0f, 0.0f);
            *(Pos3W *)&layout->parts[i] = z;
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
    T *p;

    R(T *q) : p(q) {}
};

void Layout_SetVar(Layout *layout, int var, int value)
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

int Layout_SetPart(Layout *layout, int part, int image)
{
    if (part < 0)
        return 0;
    return Layout_SetMobPart(layout, part, image);
}

int Layout_SetPartNamed(Layout *layout, const char *name, int image)
{
    return Layout_SetPart(layout, Layout_FindPart(layout, name), image);
}

int Layout_SetPartSlot(Layout *layout, int part, int image, int index)
{
    if (part < 0)
        return 0;
    return Layout_SetMobPartSlot(layout, part, image, index);
}

int Layout_SetPartSlotNamed(Layout *layout, const char *name, int image, int index)
{
    return Layout_SetPartSlot(layout, Layout_FindPart(layout, name), image, index);
}

int Layout_ClearPartImage(Layout *layout, int part)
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

int Layout_SetPartImage(Layout *layout, int part, int image)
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

int Layout_GetPartImage(Layout *layout, int part, int *image)
{
    if (part < 0)
        return 0;
    return LayoutMob_GetPartImage(layout->mob, part, image);
}

int Layout_GetPartImageNamed(Layout *layout, const char *name, int *image)
{
    return Layout_GetPartImage(layout, Layout_FindPart(layout, name), image);
}

int Layout_SetPartOffset(Layout *layout, int part, const Vec2 *offset)
{
    Vec3W v;
    v.x = offset->x;
    v.y = offset->y;
    v.z = 0.0f;
    return Layout_SetPartOffset3(layout, part, &v);
}

int Layout_SetPartOffsetNamed(Layout *layout, const char *name, const Vec2 *offset)
{
    int part = Layout_FindPart(layout, name);
    if (part < 0)
        return 0;
    return Layout_SetPartOffset(layout, part, offset);
}

int Layout_SetPartOffset3(Layout *layout, int part, const Vec3W *offset)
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

int Layout_GetPartOffset3(Layout *layout, int part, Vec3W *offset)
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

void Layout_ResetPartOffset(Layout *layout, int part)
{
    Vec3W v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    Layout_SetPartOffset3(layout, part, &v);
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

extern "C" void Layout_SetPartFlags(Layout *layout, int part, unsigned int flags)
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

extern "C" void Layout_ClearPartFlags(Layout *layout, int part, unsigned int flags)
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

int Layout_HasPartFlags(Layout *layout, int part, unsigned int flags)
{
    LayoutPart *layoutPart = Layout_GetPartInfoConst(layout, part);
    if (!layoutPart)
        return 0;
    return (layoutPart->flags & flags) != 0;
}

void Layout_ReadPartPos3(Layout *layout, int part, Vec4 *pos)
{
    if (!layout->mob)
        return;
    if (part < 0)
        return;
    Mob_GetPartPos(layout->mob->layout, part, pos);
}

void Layout_GetPartPos3(Layout *layout, int part, Vec4 *pos)
{
    if (!layout->mob)
        return;
    if (part < 0)
        return;
    Mob_GetPartPos(layout->mob->layout, part, pos);
}

void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos)
{
    Vec4 v;
    if (!layout->mob || part < 0)
        return;
    Layout_ReadPartPos3(layout, part, &v);
    pos->x = v.x;
    pos->y = v.y;
}

void Layout_SetPartPos(Layout *layout, int part, const Vec2 *pos)
{
    Vec4 v;
    v.x = pos->x;
    v.y = pos->y;
    v.z = 0.0f;
    Layout_SetPartPos3(layout, part, &v);
}

void Layout_SetPartPos3(Layout *layout, int part, const Vec4 *pos)
{
    if (!layout->mob)
        return;
    Mob_SetPartPos(layout->mob->layout, part, pos);
}

void Layout_BindSwapX(Layout *layout, int first, int second)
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

void Layout_BindSwapMatrix(Layout *layout, int first, int second)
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

void Layout_BindSwapAlpha(Layout *layout, int first, int second)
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

LayoutColor Layout_GetPartColor(Layout *layout, int part)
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

void Layout_SetPartColor(Layout *layout, int part, LayoutColor color)
{
    Mob *mob = layout->mob;
    if (mob)
        Mob_SetPartColor(mob->layout, part, color);
}

void Layout_SetPartColorNamed(Layout *layout, const char *name, LayoutColor color)
{
    Layout_SetPartColor(layout, Layout_FindPart(layout, name), color);
}

void Layout_SetPartRgb(Layout *layout, int part, LayoutColor rgb)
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

void Layout_SetPartAlpha(Layout *layout, int part, LayoutColor alpha)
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

void Layout_MulPartAlpha(Layout *layout, int part, LayoutColor alpha)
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

void Layout_OverridePartRgb(Layout *layout, int part, LayoutColor target)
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

LayoutColor Layout_GetPartRgbOverride(Layout *layout, int part)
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

void Layout_OverridePartColor(Layout *layout, int part, LayoutColor target)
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

void Layout_ClearPartColorOverride(Layout *layout, int part)
{
    if (!Layout_GetPartInfo(layout, part))
        return;
    Layout_ClearPartFlags(layout, part, g_PartOverrideColor);
}

void Layout_ClearPartColorOverrideNamed(Layout *layout, const char *name)
{
    Layout_ClearPartColorOverride(layout, Layout_FindPart(layout, name));
}

void Layout_SetPartPulseStep(Layout *layout, int part, int step)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        unsigned int n = abs(step);
        n &= 0xFF;
        if (layoutPart->alphaStep < 0)
            n = -n;
        layoutPart->alphaStep = n;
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

void Layout_StartFadeOut(Layout *layout, float x, float y)
{
    float minimum = 0.0f;
    float maximum = 1.0f;
    float clampedX = Clamp(x, minimum, maximum);
    layout->fade = clampedX;
    float clampedY = Clamp(y, minimum, maximum);
    layout->fadeStep = clampedY;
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

void Layout_SetPartPriority(Layout *layout, int part, int priority)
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

int Layout_GetPartPriority(Layout *layout, int part)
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
    Text_DrawFormatted(
        left, top, x, y, 0, 0, 0, 0x18, text, limit, color, 0, scale, scale, 0x200000, font, base + style, 0, 0);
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

LayoutPart *Layout_GetPartInfoConst(Layout *layout, int part)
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

int Layout_FindPart(Layout *layout, const char *name)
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

MobPart *Layout_GetPart(Layout *layout, int part)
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

LayoutPart *Layout_GetPartInfo(Layout *layout, int part)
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
    short a = bind->first;
    short b = bind->second;
    if ((a | b) < 0)
        return;
    Vec2W u, v;
    u.x = 0.0f;
    u.y = 0.0f;
    Layout_GetPartPos(layout, a, (Vec2 *)&u);
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_GetPartPos(layout, b, (Vec2 *)&v);
    float t = u.x;
    u.x = v.x;
    v.x = t;
    Layout_SetPartPos(layout, a, (Vec2 *)&u);
    Layout_SetPartPos(layout, b, (Vec2 *)&v);
}

void Layout_ApplySwapY(Layout *layout, LayoutBind *bind)
{
    short a = bind->first;
    short b = bind->second;
    if ((a | b) < 0)
        return;
    Vec2W u, v;
    u.x = 0.0f;
    u.y = 0.0f;
    Layout_GetPartPos(layout, a, (Vec2 *)&u);
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_GetPartPos(layout, b, (Vec2 *)&v);
    float t = u.y;
    u.y = v.y;
    v.y = t;
    Layout_SetPartPos(layout, a, (Vec2 *)&u);
    Layout_SetPartPos(layout, b, (Vec2 *)&v);
}

inline void Swap(float *a, float *b)
{
    float t = *a;
    *a = *b;
    *b = t;
}

void Layout_ApplySwapMatrix(Layout *layout, LayoutBind *bind)
{
    int i = bind->first;
    int j = bind->second;
    if (i >= 0 && j >= 0) {
        float *a = 0;
        float *b = 0;
        Mob_GetPartMatrix(layout->mob->layout, i, &a);
        Mob_GetPartMatrix(layout->mob->layout, j, &b);
        Swap(&a[0], &b[0]);
        Swap(&a[1], &b[1]);
        Swap(&a[2], &b[2]);
        Swap(&a[3], &b[3]);
        Swap(&a[4], &b[4]);
        Swap(&a[5], &b[5]);
        Swap(&a[6], &b[6]);
        Swap(&a[7], &b[7]);
        Swap(&a[8], &b[8]);
        Swap(&a[9], &b[9]);
        Swap(&a[10], &b[10]);
        Swap(&a[11], &b[11]);
        Mob_SetPartMatrix(layout->mob->layout, i, a);
        Mob_SetPartMatrix(layout->mob->layout, j, b);
    }
}

void Layout_ApplySwapAlpha(Layout *layout, LayoutBind *bind)
{
    int first = bind->first;
    int second = bind->second;
    if ((first | second) < 0)
        return;
    {
        LayoutColor a = Mob_GetPartColor(layout->mob->layout, first);
        LayoutColor b = Mob_GetPartColor(layout->mob->layout, second);
        unsigned char alpha = a.rgba[3];
        a.rgba[3] = b.rgba[3];
        b.rgba[3] = alpha;
        Mob_SetPartColor(layout->mob->layout, first, a);
        Mob_SetPartColor(layout->mob->layout, second, b);
    }
}

inline void SetB(LayoutPart *layoutPart, unsigned int v)
{
    layoutPart->color.rgba[3] = v & 0xFF;
}

void Layout_Update(Layout *layout)
{
    int i = 0;
    if (!layout->mob)
        return;
    Mob_Update(layout->mob);
    void *data = layout->mob->layout;
    data = (void *)((Script *)data)->regs[0];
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
                LayoutColor c = Layout_GetPartColor(layout, i);
                c = layoutPart->targetColor;
                Layout_SetPartColor(layout, i, c);
            } else if (Layout_HasPartFlags(layout, i, g_PartOverrideRgb) == 1) {
                LayoutColor c = Layout_GetPartColor(layout, i);
                c.rgba[0] = layoutPart->targetColor.rgba[0];
                c.rgba[1] = layoutPart->targetColor.rgba[1];
                c.rgba[2] = layoutPart->targetColor.rgba[2];
                Layout_SetPartColor(layout, i, c);
            }
            if (Layout_HasPartFlags(layout, i, g_PartPulse) == 1) {
                LayoutColor c = Layout_GetPartColor(layout, i);
                if (c.rgba[3] >= 0xFF) {
                    unsigned int v = layoutPart->color.rgba[3];
                    int alphaStep = layoutPart->alphaStep;
                    v += alphaStep;
                    if (alphaStep > 0) {
                        if ((unsigned)v >= layoutPart->maxAlpha) {
                            layoutPart->alphaStep = -alphaStep;
                            v = layoutPart->maxAlpha;
                        }
                    } else if (alphaStep < 0) {
                        if ((int)v <= layoutPart->minAlpha) {
                            layoutPart->alphaStep = -alphaStep;
                            v = layoutPart->minAlpha;
                        }
                    }
                    SetB(layoutPart, v);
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
            LayoutColor c = Layout_GetPartColor(layout, i);
            c.rgba[3] = (int)(layout->fade * (c.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(layout, i, c);
        }
    } else if (Layout_HasFlags(layout, g_LayoutFadeActive)) {
        for (int i = 0; i < layout->partCount; i++) {
            LayoutColor c = Layout_GetPartColor(layout, i);
            c.rgba[3] = (int)((float)layout->f2C * (c.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(layout, i, c);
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

int Layout_SetMobPart(Layout *layout, int part, int image)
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

int Layout_SetMobPartSlot(Layout *layout, int part, int image, int index)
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

void Layout_SetMobPartImage(Layout *layout, int part, int image)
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

struct Obj3CE {
    char pad0[0x60];
    void (**partCallbacks)(struct Obj3CE *, struct MobPart *, int, int);
    char pad64[0x20];
    int partCount;
    struct MobPart *parts;
};

int Layout_DrawFrame(MobLayout *mobLayout, MobPart *mobPart, int a2, int a3, float f0, float f1)
{
    Obj3CE *a0 = (Obj3CE *)mobLayout;
    int i, count;
    void (**cbs)(struct Obj3CE *, struct MobPart *, int, int);
    int *images;
    if (!mobPart->images) {
        return 1;
    }
    images = mobPart->images;
    {
        int off = images[1] * 3 + 2;
        images += off;
    }
    cbs = a0->partCallbacks;
    if (*images == 0) {
        return 1;
    }
    count = 0;
    for (i = 0; i < a0->partCount; i++) {
        int *q;
        for (q = images + 1; *q != -1; q++) {
            struct MobPart *part = &a0->parts[*q];
            if (part->drawOrder != i)
                continue;
            if (!(part->flags & RENDER_TASK_NO_IMAGE)) {
                if (a3) {
                    Layout_DrawPart((MobLayout *)a0, part, a2, *q, f0, f1);
                } else {
                    Layout_DrawPart((MobLayout *)a0, part, part->color.word, *q, f0, f1);
                }
                if (cbs) {
                    if (cbs[*q]) {
                        cbs[*q](a0, part, a2, a3);
                    }
                }
            }
            count++;
            if (a0->partCount == count) {
                i = 0x100;
                break;
            }
        }
    }
    return 2;
}

int Layout_GetPartOffset(MobLayout *mobLayout, int a1, RenderTask *renderTask, float *a3, float *t0, float *t1)
{
    float *t2 = (float *)(((RenderTask *)renderTask)->data);
    struct MobKey *f50 = ((struct MobKey *)mobLayout->keys);
    int flag = 0;
    if (renderTask->parent != -1) {
        a3[1] += (float)(mobLayout->parts)[renderTask->parent].childOffsetY;
        flag = (mobLayout->parts)[renderTask->parent].flags & RENDER_TASK_KEY_APPLIED;
    }
    if (f50) {
        struct MobKey *key = &f50[a1];
        if (((key->flags & MOB_KEY_CHANGED) | flag) || (renderTask->flags & RENDER_TASK_ALWAYS_KEYED)) {
            if (key->rotX != 0.0f) {
                t1[0] += key->rotX;
                renderTask->rotation[0].flags |= TASK_TRACK_USED;
            }
            if (key->rotY != 0.0f) {
                t1[1] += key->rotY;
                renderTask->rotation[1].flags |= TASK_TRACK_USED;
            }
            if (key->rotZ != 0.0f) {
                t1[2] += key->rotZ;
                renderTask->rotation[2].flags |= TASK_TRACK_USED;
            }
            a3[0] += key->x;
            a3[1] += key->y;
            if (renderTask->flags & RENDER_TASK_HAS_OFFSET) {
                a3[0] += renderTask->position[0].offset;
                a3[1] += renderTask->position[1].offset;
            }
            t0[0] += key->scaleX;
            t0[1] += key->scaleY;
            renderTask->scale[0].flags |= TASK_TRACK_USED;
            renderTask->scale[1].flags |= TASK_TRACK_USED;
            key->flags &= ~MOB_KEY_CHANGED;
            flag = 1;
        }
    } else {
        flag = 1;
    }
    if (*t2 != 0.0f) {
        t1[2] += *t2;
        renderTask->rotation[2].flags |= TASK_TRACK_USED;
    }
    return flag;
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

inline Vec2WA ToCam(float x, float y)
{
    Vec2WA r;
    r.x = x - ((Cam *)g_LayoutCamera)->x;
    r.y = y - ((Cam *)g_LayoutCamera)->y;
    return r;
}

#define TOVIEW(E, M)                                                                                                   \
    if (E->flags & RENDER_TASK_USES_CAMERA) {                                                                          \
        Vec2WA d;                                                                                                      \
        d = ToCam(M.m[3][0], M.m[3][1]);                                                                               \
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
        v[i].color = COLOR;                                                                                            \
    DrawQuad(v, img, id, o, e, TEX_A, x, y);
#define CORNER(i, X, Y)                                                                                                \
    c[i].x = X;                                                                                                        \
    c[i].y = Y;                                                                                                        \
    c[i].z = 0.0f;                                                                                                     \
    c[i].w = 1.0f;
#define VPOS(i, X, Y)                                                                                                  \
    v[i].x = X;                                                                                                        \
    v[i].y = Y;                                                                                                        \
    v[i].z = 0.0f;
#define VUV(i, U, V)                                                                                                   \
    v[i].u = U;                                                                                                        \
    v[i].v = V;

int Layout_DrawPart(MobLayout *o, MobPart *e, int color, int no, float x, float y)
{
    int alpha = color >> 24 & 0xFF;
    if (!alpha)
        return 1;
    if (e->flags & 8)
        return Layout_DrawPartA(o, e, color, no, x, y);
    if (e->flags & 0x10)
        return Layout_DrawPartB(o, e, color, no, x, y);
    int i;
    Mat44A m;
    MobKey *ext = ((MobKey *)o->keys);
    int id = e->imageIndex * 3 + 2;
    Mat44A t;
    Frame *fr = (Frame *)(e->images + id);
    id = (e->flags & RENDER_TASK_LINKED_FRAME) ? e->frame : e->images[id];
    memcpy(&m, ((Mat44A *)&e->mtx), sizeof(Mat44A));
    TOVIEW(e, m)
    if (id != -1) {
        id = e->frame >> 16 << 16 | (id & 0xFFFF);
        TexRef *img = TexBank_GetImage(id);
        if (img) {
            float dx = 0.0f;
            float dy = dx;
            if (ext) {
                if (ext[no].flags & MOB_KEY_GROWS_LEFT)
                    dx = -((float)img->halfWidth * ext[no].scaleX * (1.0f / (ext[no].scaleX + 1.0f)));
                else if (ext[no].flags & MOB_KEY_GROWS_RIGHT)
                    dx = (float)img->halfWidth * ext[no].scaleX * (1.0f / (ext[no].scaleX + 1.0f));
                if (ext[no].flags & MOB_KEY_GROWS_UP)
                    dy = -((float)img->halfHeight * ext[no].scaleY * (1.0f / (ext[no].scaleY + 1.0f)));
                else if (ext[no].flags & MOB_KEY_GROWS_DOWN)
                    dy = (float)img->halfHeight * ext[no].scaleY * (1.0f / (ext[no].scaleY + 1.0f));
            }
            Vec4A p;
            Vec4A c[4];
            TexColorVertex v[4];
            p.x = fr->x + dx;
            p.y = fr->y + dy;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4Identity(&t);
            Vfpu_Mat4Translate(&t, &t, &p);
            Vfpu_Mat4Mul(&m, &m, &t);
            VUV(0, 0.0f, 0.0f)
            VUV(1, (float)img->width, 0.0f)
            VUV(2, 0.0f, (float)img->height)
            VUV(3, (float)img->width, (float)img->height)
            if (e) {
                CORNER(0, -(float)img->halfWidth, -(float)img->halfHeight)
                CORNER(1, (float)img->halfWidth, -(float)img->halfHeight)
                CORNER(2, -(float)img->halfWidth, (float)img->halfHeight)
                CORNER(3, (float)img->halfWidth, (float)img->halfHeight)
                for (i = 0; i < 4; i++) {
                    Vfpu_Mat4TransformVec4(&p, &m, &c[i]);
                    VPOS(i, p.x, p.y)
                }
            } else {
                VPOS(0, -(float)img->halfWidth, -(float)img->halfHeight)
                VPOS(1, (float)img->halfWidth, -(float)img->halfHeight)
                VPOS(2, -(float)img->halfWidth, (float)img->halfHeight)
                VPOS(3, (float)img->halfWidth, (float)img->halfHeight)
            }
            if (ext) {
                if (e->flags & 0x1000) {
                    GfxCmd_PushCallback((int)Gfx_SetRecolorGray, o->layer, e->priority);
                    GfxCmd_PushRecolor(0xFF000000, o->layer, e->priority);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (ext[no].flags & MOB_KEY_SEPIA) {
                    GfxCmd_PushCallback((int)Gfx_SetRecolorSepia, o->layer, e->priority);
                    GfxCmd_PushRecolor(color, o->layer, e->priority);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (ext[no].flags & MOB_KEY_GRAY) {
                    GfxCmd_PushCallback((int)Gfx_SetRecolorGray, o->layer, e->priority);
                    GfxCmd_PushRecolor(color, o->layer, e->priority);
                    color = alpha << 24 | 0xFFFFFF;
                }
            }
            DRAW_COLORED(color, e->blend)
            if (ext) {
                if ((ext[no].flags & (MOB_KEY_SEPIA | MOB_KEY_GRAY)) || (e->flags & 0x1000))
                    GfxCmd_PushCallback((int)Gfx_ClearRecolorMode, o->layer, e->priority);
                if (ext[no].color2 >> 24 & 0xFF) {
                    GfxCmd_PushCallback((int)Gfx_SetRecolorFill, o->layer, e->priority);
                    GfxCmd_PushRecolor(ext[no].color2, o->layer, e->priority);
                    DRAW_COLORED(ext[no].color2, 0)
                    GfxCmd_PushCallback((int)Gfx_ClearRecolorMode, o->layer, e->priority);
                }
            }
        }
    }
    return 1;
}

extern bool Layout_ShowPartImage(Layout *layout, int part, bool show)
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

extern bool Layout_ShowPart(Layout *layout, int part, bool show)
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

void Layout_SetPartScale(Layout *layout, int part, const Vec2A *scale)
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
    int index = Layout_FindPart(layout, part);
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
