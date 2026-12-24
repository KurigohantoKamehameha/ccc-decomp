#include "game/layout.h"
#include "game/sg.h"

extern "C" {
extern const char Sg_UpdateClose_method[1], s_chr_img[1];
int MenuInput_IsCrossPressed(unsigned int);
int MenuInput_IsCirclePressed(int);
void Sg_SetState(void *, const char *, int);
void Sg_SetPhase(void *, int);
void Sg_SetParam(void *, SgParams *);
char *Sg_GetCharaPakName(Sg *, int);
void Pak_Request(char *, int, int, int, int);
void Layout_PlayMotion(Layout *, int, bool, bool);
int Layout_IsMotionStop(Layout *);
int MenuInput_SelectUpDownWrap(SgParams *, int, int);
void SgAsset_Request(void *, int, int);
int Sg_IsAllUnlocked(Sg *);
void Sg_RotateListForward(Sg *);
void Sg_RotateListBack(Sg *);
int Layout_GetFrame(Layout *);
void Sg_RefreshListParts(Sg *);
void Sg_RefreshUnlockedList(Sg *);
int Pak_PendingCount(void);
void Sg_LoadChara(Sg *, int);
int SgAsset_IsLoaded(void *);
void Layout_SetPartNamed(Layout *, const char *, int);

inline void Finish(Sg *s, SgParams *cur, void *asset)
{
    if (SgAsset_IsLoaded(&s->asset)) {
        if (!cur->imageShown) {
            Layout_SetPartNamed(&s->layout, s_chr_img, s->asset.bank << 16);
            cur->imageShown = 1;
        }
    } else {
        cur->imageShown = 0;
    }
}

enum {
    NONE,
    NEXT,
    PREV
};

void Sg_UpdateSelect(Sg *menu, int arg1)
{
    SgParams cur = menu->params;
    switch (menu->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetState(&menu->state, Sg_UpdateClose_method, 0);
        } else if (MenuInput_IsCirclePressed(3)) {
            char *name = Sg_GetCharaPakName(menu, menu->entryIds[cur.entry]);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(&menu->layout, 5, 1, 0);
                Sg_SetPhase(&menu->state, 2);
            }
        } else {
            int n = menu->entryCount;
            if (n >= 2) {
                int cur0 = cur.entry;
                int old = n - 1;
                int r = MenuInput_SelectUpDownWrap(&cur, old, 0);
                if (r) {
                    SgAsset_Request(&menu->asset, cur.entry, menu->entryIds[cur.entry]);
                    if (r == 1) {
                        if (Sg_IsAllUnlocked(menu) == 1) {
                            Layout_PlayMotion(&menu->layout, 2, 1, 0);
                            Sg_RotateListForward(menu);
                        } else if (cur0 == 0) {
                            Layout_PlayMotion(&menu->layout, 4, 1, 0);
                        } else {
                            Layout_PlayMotion(&menu->layout, 2, 1, 0);
                            Sg_RotateListForward(menu);
                        }
                    } else if (r == 2) {
                        if (Sg_IsAllUnlocked(menu) == 1) {
                            Layout_PlayMotion(&menu->layout, 1, 1, 0);
                            Sg_RotateListBack(menu);
                        } else if (cur0 == old) {
                            Layout_PlayMotion(&menu->layout, 3, 1, 0);
                        } else {
                            Layout_PlayMotion(&menu->layout, 1, 1, 0);
                            Sg_RotateListBack(menu);
                        }
                    }
                    Sg_SetPhase(&menu->state, 1);
                }
            }
        }
        break;
    case 1: {
        Layout *l = &menu->layout;
        int m = menu->layout.motion;
        if (Layout_GetFrame(l) == 5) {
            switch (m) {
            case 3:
                Sg_RefreshListParts(menu);
                break;
            case 4:
                Sg_RefreshUnlockedList(menu);
                break;
            }
        }
        if (Layout_IsMotionStop(l))
            Sg_SetPhase(&menu->state, 0);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&menu->layout) && !Pak_PendingCount()) {
            Sg_SetPhase(&menu->state, 0);
            Sg_LoadChara(menu, menu->entryIds[cur.entry]);
            cur.menuRow = 0;
        }
        break;
    }
    Finish(menu, &cur, &menu->asset);
    Sg_SetParam(&menu->state, &cur);
}
}
