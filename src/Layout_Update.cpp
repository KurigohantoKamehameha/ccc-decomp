#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" unsigned int D_08A2935C, g_PartOffset, g_PartResetMatrix, g_PartOverrideColor, g_PartOverrideRgb,
    g_PartPulse, g_LayoutFadingOut, g_LayoutFadeActive, g_LayoutFadedOut;

inline MobKey *Keys(Script *script)
{
    return (MobKey *)script->regs[0];
}

inline void SetB(LayoutPart *a, unsigned int v)
{
    a->color.rgba[3] = v & 0xFF;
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
            if (key->flags & 0x10000)
                Layout_SetPartFlags(layout, i, D_08A2935C);
            else {
                Layout_ClearPartFlags(layout, i, D_08A2935C);
                if (Layout_HasPartFlags(layout, i, g_PartOffset) == 1)
                    key->flags |= 0x10000;
            }
        }
    }
    Mob_UpdateOwnerParts(layout->mob);
    for (int i = 0; i < layout->partCount; i++) {
        LayoutPart *a = Layout_GetPartInfo(layout, i);
        if (a) {
            if (Layout_HasPartFlags(layout, i, g_PartResetMatrix) == 1)
                Mob_ResetPartMatrix(layout->mob->layout, i);
            if (Layout_HasPartFlags(layout, i, g_PartOverrideColor) == 1) {
                LayoutColor c = Layout_GetPartColor(layout, i);
                c = a->targetColor;
                Layout_SetPartColor(layout, i, c);
            } else if (Layout_HasPartFlags(layout, i, g_PartOverrideRgb) == 1) {
                LayoutColor c = Layout_GetPartColor(layout, i);
                c.rgba[0] = a->targetColor.rgba[0];
                c.rgba[1] = a->targetColor.rgba[1];
                c.rgba[2] = a->targetColor.rgba[2];
                Layout_SetPartColor(layout, i, c);
            }
            if (Layout_HasPartFlags(layout, i, g_PartPulse) == 1) {
                LayoutColor c = Layout_GetPartColor(layout, i);
                if (c.rgba[3] >= 0xFF) {
                    unsigned int v = a->color.rgba[3];
                    int sp = a->alphaStep;
                    v += sp;
                    if (sp > 0) {
                        if ((unsigned)v >= a->maxAlpha) {
                            a->alphaStep = -sp;
                            v = a->maxAlpha;
                        }
                    } else if (sp < 0) {
                        if ((int)v <= a->minAlpha) {
                            a->alphaStep = -sp;
                            v = a->minAlpha;
                        }
                    }
                    SetB(a, v);
                    Layout_SetPartColor(layout, i, a->color);
                }
            }
        }
    }
    for (int i = 0; i < layout->partCount; i++) {
        LayoutBind *s = &layout->binds[i];
        if (s->kind == 0)
            Layout_ApplySwapX(layout, s);
        else if (s->kind == 1)
            Layout_ApplySwapY(layout, s);
        else if (s->kind == 2)
            Layout_ApplySwapMatrix(layout, s);
        else if (s->kind == 3)
            Layout_ApplySwapAlpha(layout, s);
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
