#include "game/funcs.h"
#include "game/protos.h"
#include "game/mob.h"
#include "game/select.h"

extern "C" {
typedef struct Pad
{
    char pad00[0x54];
    int circlePressed;
    int pad58;
    int crossPressed;
} Pad;

extern void *g_Sound;
extern Pad g_Pad;
extern int Select_GetSelectedAreaId(Select *);
extern void ScreenFx_StartFade(int, unsigned int, int, int);
extern void Sound_SetStreamVolume(void *, int, int, int);
extern int Pad_IsMenuRepeat(Pad *, int);
extern void Select_PositionCursor(Select *, int);
extern int ScreenFx_IsFadeDone(void);
extern void Select_JumpToArea(Select *);
extern void Task_SetEnabled(Select *, int);
extern void FieldUi_Enable(void);
extern void Mob_Update(Mob *);
extern void RenderTask_UpdateAll(void *);
extern void Mob_UpdateParts(void *, int, int, int);
extern void MenuIndicator_Update(void *);
extern void Select_UpdateLayout(Select *);

static inline void play_se(int id, unsigned char bank)
{
    Sound_PlaySeIndex(g_Sound, id, bank, 0, 0x7F, 0x40);
}

void Select_Update(Select *s)
{
    switch (s->step) {
    case 0:
        ((Mob *)s->mob)->flags &= ~1;
        Mob_Play((int)((Mob *)s->mob), -1, 1, 0);
        s->step = 1;
        play_se(0, 0);
        break;
    case 1:
        if (((Mob *)s->mob)->flags & 2) {
            s->step = 0xA;
        }
        break;
    case 0xA: {
        int moved = 0;
        if ((unsigned char)(g_Pad.circlePressed == 0)) {
            int r = Select_GetSelectedAreaId(s);
            if (s->targetRow != s->row && r >= 0) {
                s->step = 0x14;
                ScreenFx_StartFade(0, 0xFF000000U, 0x10, 0);
                Sound_SetStreamVolume(g_Sound, 0, 0x10, 0x2A);
                play_se(3, 0);
            } else {
                play_se(7, 1);
            }
        } else if ((unsigned char)(g_Pad.crossPressed == 0)) {
            play_se(5, 0);
            Mob_Play((int)((Mob *)s->mob), -1, 2, 0);
            s->step = 0x1E;
        } else if (Pad_IsMenuRepeat(&g_Pad, 2)) {
            s->previousRow = s->row;
            s->row--;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4)) {
            s->previousRow = s->row;
            s->row++;
            moved = 1;
        }
        if (moved) {
            play_se(2, 1);
            if (s->row >= 5) {
                s->row = 0;
            } else if (s->row < 0) {
                s->row = 4;
            }
            Select_PositionCursor(s, 1);
        }
        break;
    }
    case 0x14:
        if (ScreenFx_IsFadeDone()) {
            Select_JumpToArea(s);
            Task_SetEnabled(s, 0);
        }
        break;
    case 0x1E:
        if (((Mob *)s->mob)->flags & 2) {
            GameState_Set(0);
            FieldUi_Enable();
            Task_SetEnabled(s, 0);
        }
        break;
    }
    Mob_Update(((Mob *)s->mob));
    RenderTask_UpdateAll(((Mob *)s->mob)->layout);
    Mob_UpdateParts(((Mob *)s->mob)->layout, 0, 0, 0);
    MenuIndicator_Update(s->indicator);
    Select_UpdateLayout(s);
}
}
