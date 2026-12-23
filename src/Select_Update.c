#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    unsigned int f00;
    void *f04;
} Mob;
typedef struct {
    char pad00[0x48];
    int f48;
    Mob *f4C;
    char f50[0x60];
    int fB0;
    int fB4;
    int fB8;
} Obj;
typedef struct {
    char pad00[0x54];
    int f54;
    int f58;
    int f5C;
} Pad;
extern void *g_Sound;
extern Pad g_Pad;
extern int Select_GetSelectedAreaId(Obj *);
extern void ScreenFx_StartFade(int, unsigned int, int, int);
extern void Sound_SetStreamVolume(void *, int, int, int);
extern int Pad_IsMenuRepeat(Pad *, int);
extern void Select_PositionCursor(Obj *, int);
extern int ScreenFx_IsFadeDone(void);
extern void Select_JumpToArea(Obj *);
extern void Task_SetEnabled(Obj *, int);
extern void FieldUi_Enable(void);
extern void func_088E6D64(Mob *);
extern void RenderTask_UpdateAll(void *);
extern void func_088E48E4(void *, int, int, int);
extern void MenuIndicator_Update(void *);
extern void Select_UpdateLayout(Obj *);
static inline void play_se(int id, unsigned char bank) {
    Sound_PlaySeIndex(g_Sound, id, bank, 0, 0x7F, 0x40);
}
void Select_Update(Obj *s) {
    switch (s->f48) {
    case 0:
        s->f4C->f00 &= ~1;
        Mob_Play(s->f4C, -1, 1, 0);
        s->f48 = 1;
        play_se(0, 0);
        break;
    case 1:
        if (s->f4C->f00 & 2) {
            s->f48 = 0xA;
        }
        break;
    case 0xA: {
        int moved = 0;
        if ((unsigned char)(g_Pad.f54 == 0)) {
            int r = Select_GetSelectedAreaId(s);
            if (s->fB0 != s->fB4 && r >= 0) {
                s->f48 = 0x14;
                ScreenFx_StartFade(0, 0xFF000000U, 0x10, 0);
                Sound_SetStreamVolume(g_Sound, 0, 0x10, 0x2A);
                play_se(3, 0);
            } else {
                play_se(7, 1);
            }
        } else if ((unsigned char)(g_Pad.f5C == 0)) {
            play_se(5, 0);
            Mob_Play(s->f4C, -1, 2, 0);
            s->f48 = 0x1E;
        } else if (Pad_IsMenuRepeat(&g_Pad, 2)) {
            s->fB8 = s->fB4;
            s->fB4--;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4)) {
            s->fB8 = s->fB4;
            s->fB4++;
            moved = 1;
        }
        if (moved) {
            play_se(2, 1);
            if (s->fB4 >= 5) {
                s->fB4 = 0;
            } else if (s->fB4 < 0) {
                s->fB4 = 4;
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
        if (s->f4C->f00 & 2) {
            GameState_Set(0);
            FieldUi_Enable();
            Task_SetEnabled(s, 0);
        }
        break;
    }
    func_088E6D64(s->f4C);
    RenderTask_UpdateAll(s->f4C->f04);
    func_088E48E4(s->f4C->f04, 0, 0, 0);
    MenuIndicator_Update(s->f50);
    Select_UpdateLayout(s);
}
