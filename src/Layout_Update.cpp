extern "C" {
union Color { int word; unsigned char rgba[4]; };
struct Part { int p[12]; int f30; };
struct Mob { char p[0x50]; Part *parts; Part *Get() { return parts; } };
struct Handle { int f0; Mob *mob; };
struct Anim { char p[0x18]; Color f18, f1C; int f20, f24, speed; unsigned char max, min; };
struct Swap { short a, b; int type; };
struct L { Handle *h; char p[0x1C]; Swap *swaps; int count; int f28, f2C; float f30, f34; };
extern int D_08A2935C, D_08A29360, D_08A2934C, D_08A29358, D_08A29354, D_08A29350, D_08A29344, D_08A29340, D_08A29348;
void Mob_Update(Handle *); void func_088B74E4(L *, int, int); void func_088B75CC(L *, int, int); int func_088B7680(L *, int, int); void Mob_UpdateOwnerParts(Handle *); Anim *func_088B8A24(L *, int); void Mob_ResetPartMatrix(Mob *, int); Color Layout_GetPartColor(L *, int); void Layout_SetPartColor(L *, int, Color); void Layout_SetPartAlpha(L *, int, Color);
void func_088B8AD0(L *, Swap *); void func_088B8B88(L *, Swap *); void func_088B8C40(L *, Swap *); void func_088B8E50(L *, Swap *); int func_088B8838(L *, int); void Layout_SetFlags(L *, int); void Layout_ClearFlags(L *, int);
inline void SetB(Anim *a, unsigned int v) { a->f18.rgba[3] = v & 0xFF; }
void Layout_Update(L *l)
{
    int i = 0;
    if (!l->h)
        return;
    Mob_Update(l->h);
    Mob *m = l->h->mob;
    m = (Mob *)m->parts;
    if (m) {
        Part *p = (Part *)m;
        for (i = 0; i < l->count; i++, p++) {
            if (p->f30 & 0x10000)
                func_088B74E4(l, i, D_08A2935C);
            else {
                func_088B75CC(l, i, D_08A2935C);
                if (func_088B7680(l, i, D_08A29360) == 1)
                    p->f30 |= 0x10000;
            }
        }
    }
    Mob_UpdateOwnerParts(l->h);
    for (int i = 0; i < l->count; i++) {
        Anim *a = func_088B8A24(l, i);
        if (a) {
            if (func_088B7680(l, i, D_08A2934C) == 1)
                Mob_ResetPartMatrix(l->h->mob, i);
            if (func_088B7680(l, i, D_08A29358) == 1) {
                Color c = Layout_GetPartColor(l, i);
                c = a->f1C;
                Layout_SetPartColor(l, i, c);
            } else if (func_088B7680(l, i, D_08A29354) == 1) {
                Color c = Layout_GetPartColor(l, i);
                c.rgba[0] = a->f1C.rgba[0];
                c.rgba[1] = a->f1C.rgba[1];
                c.rgba[2] = a->f1C.rgba[2];
                Layout_SetPartColor(l, i, c);
            }
            if (func_088B7680(l, i, D_08A29350) == 1) {
                Color c = Layout_GetPartColor(l, i);
                if (c.rgba[3] >= 0xFF) {
                    unsigned int v = a->f18.rgba[3];
                    int sp = a->speed;
                    v += sp;
                    if (sp > 0) {
                        if ((unsigned)v >= a->max) {
                            a->speed = -sp;
                            v = a->max;
                        }
                    } else if (sp < 0) {
                        if ((int)v <= a->min) {
                            a->speed = -sp;
                            v = a->min;
                        }
                    }
                    SetB(a, v);
                    Layout_SetPartColor(l, i, a->f18);
                }
            }
        }
    }
    for (int i = 0; i < l->count; i++) {
        Swap *s = &l->swaps[i];
        if (s->type == 0)
            func_088B8AD0(l, s);
        else if (s->type == 1)
            func_088B8B88(l, s);
        else if (s->type == 2)
            func_088B8C40(l, s);
        else if (s->type == 3)
            func_088B8E50(l, s);
    }
    if (func_088B8838(l, D_08A29344)) {
        l->f30 -= l->f34;
        if (l->f30 < 0.0f) {
            l->f30 = 0.0f;
            Layout_SetFlags(l, D_08A29348);
        } else {
            Layout_ClearFlags(l, D_08A29348);
        }
        for (int i = 0; i < l->count; i++) {
            Color c = Layout_GetPartColor(l, i);
            c.rgba[3] = (int)(l->f30 * (c.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(l, i, c);
        }
    } else if (func_088B8838(l, D_08A29340)) {
        for (int i = 0; i < l->count; i++) {
            Color c = Layout_GetPartColor(l, i);
            c.rgba[3] = (int)((float)l->f2C * (c.rgba[3] / 255.0f) * 255.0f);
            Layout_SetPartAlpha(l, i, c);
        }
    }
}
}
