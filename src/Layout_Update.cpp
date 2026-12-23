#include "game/layout_funcs.h"

extern "C" unsigned int D_08A2935C, D_08A29360, D_08A2934C, D_08A29358, D_08A29354, D_08A29350, D_08A29344, D_08A29340, D_08A29348;
inline MobKey *Keys(Script *script) { return (MobKey *)script->regs[0]; }
inline void SetB(LayoutPart *a, unsigned int v) { a->color.rgba[3] = v & 0xFF; }
void Layout_Update(Layout *l)
{
    int i = 0;
    if (!l->mob)
        return;
    Mob_Update(l->mob);
    void *data = l->mob->layout;
    data = (void *)((Script *)data)->regs[0];
    if (data) {
        MobKey *key = (MobKey *)data;
        for (i = 0; i < l->partCount; i++, key++) {
            if (key->flags & 0x10000)
                func_088B74E4(l, i, D_08A2935C);
            else {
                func_088B75CC(l, i, D_08A2935C);
                if (func_088B7680(l, i, D_08A29360) == 1)
                    key->flags |= 0x10000;
            }
        }
    }
    Mob_UpdateOwnerParts(l->mob);
    for (int i = 0; i < l->partCount; i++) {
        LayoutPart *a = func_088B8A24(l, i);
        if (a) {
            if (func_088B7680(l, i, D_08A2934C) == 1)
                Mob_ResetPartMatrix(l->mob->layout, i);
            if (func_088B7680(l, i, D_08A29358) == 1) {
                LayoutColor c = Layout_GetPartColor(l, i);
                c = a->targetColor;
                Layout_SetPartColor(l, i, c);
            } else if (func_088B7680(l, i, D_08A29354) == 1) {
                LayoutColor c = Layout_GetPartColor(l, i);
                c.rgba[0] = a->targetColor.rgba[0];
                c.rgba[1] = a->targetColor.rgba[1];
                c.rgba[2] = a->targetColor.rgba[2];
                Layout_SetPartColor(l, i, c);
            }
            if (func_088B7680(l, i, D_08A29350) == 1) {
                LayoutColor c = Layout_GetPartColor(l, i);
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
                    Layout_SetPartColor(l, i, a->color);
                }
            }
        }
    }
    for (int i = 0; i < l->partCount; i++) {
        LayoutBind *s = &l->binds[i];
        if (s->kind == 0)
            func_088B8AD0(l, s);
        else if (s->kind == 1)
            func_088B8B88(l, s);
        else if (s->kind == 2)
            func_088B8C40(l, s);
        else if (s->kind == 3)
            func_088B8E50(l, s);
    }
    if (func_088B8838(l, D_08A29344)) {
        l->fade -= l->fadeStep;
        if (l->fade < 0.0f) {
            l->fade = 0.0f;
            Layout_SetFlags(l, D_08A29348);
        } else {
            Layout_ClearFlags(l, D_08A29348);
        }
        for (int i = 0; i < l->partCount; i++) {
            LayoutColor c = Layout_GetPartColor(l, i);
            c.rgba[3] = (int)(l->fade * (c.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(l, i, c);
        }
    } else if (func_088B8838(l, D_08A29340)) {
        for (int i = 0; i < l->partCount; i++) {
            LayoutColor c = Layout_GetPartColor(l, i);
            c.rgba[3] = (int)((float)l->f2C * (c.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(l, i, c);
        }
    }
}
