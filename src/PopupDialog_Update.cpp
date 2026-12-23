#include "game/layout.h"

struct GameState { int f0, f4; };
struct S { char p[0x10]; char l10[0x60]; char l70[0x70]; int fE0[6]; int fF8, fFC, f100, f104, f108, f10C; float f110; char q[0xD]; bool f121;
       int Se() const { return f104 == 0 ? (f108 >= 0 ? f108 : 3) : (f10C >= 0 ? f10C : 3); } };
extern "C" {
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionStopAt(void *, int);
bool MenuInput_IsUpDownPressed(void);
bool MenuInput_IsCrossPressed(int);
bool MenuInput_IsCirclePressed(int);
void Se_Play(int);
int Layout_IsMotionStop(void *);
extern GameState g_GameState;
void MenuIndicator_Release(void *);
void Layout_Release(void *);
void PopupDialog_PositionIcons(S *);
void Layout_Update(void *);
void MenuIndicator_Update(void *);
}
inline int Pressed(int n) { int r = MenuInput_IsCirclePressed(n); return r; }
extern "C" void PopupDialog_Update(S *s)
{
    if (s->fFC != -1) {
        switch (s->f100) {
        case 1:
            if (!s->f121) {
                switch (s->fFC) {
                case 0: case 1: case 2: Layout_PlayMotion(s->l10, 0, 1, 0); s->f121 = true; break;
                case 3: case 4: Layout_PlayMotion(s->l10, 1, 1, 0); s->f121 = true; break;
                case 5: case 6: Layout_PlayMotion(s->l10, 2, 1, 0); s->f121 = true; break;
                }
            } else {
                switch (s->fFC) {
                case 0: case 1: case 2: if (Layout_IsMotionStopAt(s->l10, 0) == 1) s->f100 = 2; break;
                case 3: case 4: if (Layout_IsMotionStopAt(s->l10, 1) == 1) s->f100 = 2; break;
                case 5: case 6: if (Layout_IsMotionStopAt(s->l10, 2) == 1) s->f100 = 2; break;
                }
                s->f110 += 0.25f;
                if (!(s->f110 < 1.0f)) s->f110 = 1.0f;
            }
            break;
        case 2:
            if (s->fFC == 3 || s->fFC == 4 || s->fFC == 5 || s->fFC == 6) {
                if (MenuInput_IsUpDownPressed()) s->f104 = s->f104 == 0;
                else if (MenuInput_IsCrossPressed(1)) s->f104 = 1;
            }
            if (s->fFC != 0) {
                int hit;
                if (s->fFC == 3 || s->fFC == 4 || s->fFC == 5 || s->fFC == 6) hit = Pressed(-1); else hit = MenuInput_IsCirclePressed(-1);
                if (hit) {
                    if (s->fFC == 3 || s->fFC == 4 || s->fFC == 5 || s->fFC == 6) Se_Play(s->Se()); else Se_Play(3);
                    s->f121 = false;
                    s->f100 = 3;
                }
            }
            break;
        case 3:
            s->f110 -= 0.25f;
            if (s->f110 <= 0.05f) s->f110 = 0.0f;
            if (!s->f121) {
                switch (s->fFC) {
                case 0: case 1: case 2: Layout_PlayMotion(s->l10, 0, 1, 1); break;
                case 3: case 4: Layout_PlayMotion(s->l10, 1, 1, 1); break;
                case 5: case 6: Layout_PlayMotion(s->l10, 2, 1, 1); break;
                }
                s->f121 = true;
            } else if (Layout_IsMotionStop(s->l10) == 1) {
                s->f121 = false;
                if (s->fF8 == 0) g_GameState.f0 = 0;
                for (int i = 5; i >= 0; i--) s->fE0[i] = 0;
                s->f100 = 0;
                MenuIndicator_Release(s->l70);
                Layout_Release(s->l10);
            }
            break;
        }
        PopupDialog_PositionIcons(s);
        Layout_Update(s->l10);
        MenuIndicator_Update(s->l70);
    }
}
