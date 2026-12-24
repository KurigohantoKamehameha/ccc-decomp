#include "game/layout.h"

struct Info { int a, b, c, d, e; unsigned char f, g, h; unsigned char i; void Reset() { b = 0; } void Mark() { i = 1; } Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {} };

struct S { char p[0x50]; Layout lay; char q[0x180]; char seq[0x10]; int state; Info info; char r[0x64]; char asset[0x14]; int f2D4; char t[0x3630 - 0x2D8]; int entryIds[27]; int entryCount; };
extern "C" {
extern const char Sg_UpdateClose_method[1], s_chr_img[1];
int MenuInput_IsCrossPressed(unsigned int); int MenuInput_IsCirclePressed(int); void Sg_SetState(void *, const char *, int); void Sg_SetPhase(void *, int); void Sg_SetParam(void *, Info *); char *Sg_GetCharaPakName(S *, int); void Pak_Request(char *, int, int, int, int);
void Layout_PlayMotion(Layout *, int, bool, bool); int Layout_IsMotionStop(Layout *); int MenuInput_SelectUpDownWrap(Info *, int, int); void SgAsset_Request(void *, int, int); int Sg_IsAllUnlocked(S *); void Sg_RotateListForward(S *); void Sg_RotateListBack(S *);
int Layout_GetFrame(Layout *); void Sg_RefreshListParts(S *); void Sg_RefreshUnlockedList(S *); int Pak_PendingCount(void); void Sg_LoadChara(S *, int); int SgAsset_IsLoaded(void *); void Layout_SetPartNamed(Layout *, const char *, int);
inline void Finish(S *s, Info *cur, void *asset) {
    if (SgAsset_IsLoaded(s->asset)) {
        if (!cur->i) {
            Layout_SetPartNamed(&s->lay, s_chr_img, s->f2D4 << 16);
            cur->i = 1;
        }
    } else {
        cur->i = 0;
    }
}
enum { NONE, NEXT, PREV };
void Sg_UpdateSelect(S *menu)
{
    Info cur = menu->info;
    switch (menu->state) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetState(menu->seq, Sg_UpdateClose_method, 0);
        } else if (MenuInput_IsCirclePressed(3)) {
            char *name = Sg_GetCharaPakName(menu, menu->entryIds[cur.a]);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(&menu->lay, 5, 1, 0);
                Sg_SetPhase(menu->seq, 2);
            }
        } else {
            int n = menu->entryCount; if (n >= 2) { int cur0 = cur.a; int old = n - 1;
                int r = MenuInput_SelectUpDownWrap(&cur, old, 0);
                if (r) {
                    SgAsset_Request(menu->asset, cur.a, menu->entryIds[cur.a]);
                    if (r == 1) {
                        if (Sg_IsAllUnlocked(menu) == 1) {
                            Layout_PlayMotion(&menu->lay, 2, 1, 0);
                            Sg_RotateListForward(menu);
                        } else if (cur0 == 0) {
                            Layout_PlayMotion(&menu->lay, 4, 1, 0);
                        } else {
                            Layout_PlayMotion(&menu->lay, 2, 1, 0);
                            Sg_RotateListForward(menu);
                        }
                    } else if (r == 2) {
                        if (Sg_IsAllUnlocked(menu) == 1) {
                            Layout_PlayMotion(&menu->lay, 1, 1, 0);
                            Sg_RotateListBack(menu);
                        } else if (cur0 == old) {
                            Layout_PlayMotion(&menu->lay, 3, 1, 0);
                        } else {
                            Layout_PlayMotion(&menu->lay, 1, 1, 0);
                            Sg_RotateListBack(menu);
                        }
                    }
                    Sg_SetPhase(menu->seq, 1);
                }
            }
        }
        break;
    case 1: {
        Layout *l = &menu->lay;
        int m = menu->lay.motion;
        if (Layout_GetFrame(l) == 5) {
            switch (m) {
            case 3: Sg_RefreshListParts(menu); break;
            case 4: Sg_RefreshUnlockedList(menu); break;
            }
        }
        if (Layout_IsMotionStop(l)) Sg_SetPhase(menu->seq, 0);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&menu->lay) && !Pak_PendingCount()) {
            Sg_SetPhase(menu->seq, 0);
            Sg_LoadChara(menu, menu->entryIds[cur.a]);
            cur.b = 0;
        }
        break;
    }
    Finish(menu, &cur, menu->asset);
    Sg_SetParam(menu->seq, &cur);
}
}
